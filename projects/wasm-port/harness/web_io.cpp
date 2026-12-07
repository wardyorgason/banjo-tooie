// Browser-side I/O for bt_web.  See web_io.hpp.
//
// Everything the page touches lives in three static blocks in wasm memory
// (stats, audio ring, input).  Static data sits in the low part of the
// (shared) wasm memory, so the page and the AudioWorklet can keep views on the
// SharedArrayBuffer they get once, even if the memory grows later.

#include "web_io.hpp"

#include <cinttypes>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <string>
#include <vector>

#include <emscripten.h>
#include <emscripten/console.h>
#include <emscripten/proxying.h>
#include <emscripten/threading.h>

#include "bt_config.h"

#include "gliden64_context.hpp"
#include "btlog.h"
#include "btweb_render.hpp"

// GLideN64 settings from the page (defined in gliden64_glue.cpp).
extern "C" int bt_gl_fbemu, bt_gl_copy, bt_gl_swap, bt_gl_depth;
extern "C" const char* bt_gl_settings;

namespace btweb {

Stats stats{};

// ------------------------------------------------------------------ audio --
//
// Single producer (the runtime's audio path, queue_samples) and single
// consumer (web/audio_worklet.js).  Positions are free-running frame counters;
// the slot is pos & (capacity - 1).  Layout (Int32 indices) is fixed: the
// worklet reads it.

constexpr uint32_t audio_capacity_frames = 16384; // power of two, ~0.74 s at 22050 Hz

struct AudioRing {
    std::atomic<uint32_t> write_pos;       // 0
    std::atomic<uint32_t> read_pos;        // 1 (written by the worklet)
    std::atomic<uint32_t> src_rate;        // 2 AI frequency (Hz)
    std::atomic<uint32_t> consumer_active; // 3 set by the worklet when it runs
    std::atomic<uint32_t> underruns;       // 4 (worklet) output frames with no data
    std::atomic<uint32_t> dropped_frames;  // 5 frames dropped because the ring was full / too far ahead
    uint32_t capacity_frames;              // 6
    uint32_t reserved;                     // 7
    float data[audio_capacity_frames * 2]; // interleaved L, R
};

static AudioRing audio_ring{};

// Keep at most this much audio queued (in seconds of game audio): beyond it the
// game is running ahead of the output (e.g. the tab was in the background), so
// newer chunks are dropped instead of building up latency.
constexpr float audio_max_latency_s = 0.25f;

void set_frequency(uint32_t freq) {
    printf("[audio] sample frequency set to %u\n", (unsigned)freq);
    audio_ring.src_rate.store(freq);
    stats.audio_freq.store(freq);
}

void queue_samples(int16_t* samples, size_t sample_count) {
    stats.audio_samples.fetch_add((uint32_t)sample_count, std::memory_order_relaxed);
    uint32_t peak = 0;
    for (size_t i = 0; i < sample_count; i++) {
        const int v = samples[i];
        const uint32_t a = (uint32_t)(v < 0 ? -v : v);
        if (a > peak) peak = a;
    }
    if (peak > stats.audio_peak.load(std::memory_order_relaxed))
        stats.audio_peak.store(peak, std::memory_order_relaxed);
    if (audio_ring.consumer_active.load(std::memory_order_acquire) == 0) {
        return; // No Web Audio output yet (no user gesture): discard, as under Node.
    }

    const uint32_t frames = (uint32_t)(sample_count / 2);
    const uint32_t write = audio_ring.write_pos.load(std::memory_order_relaxed);
    const uint32_t read = audio_ring.read_pos.load(std::memory_order_acquire);
    const uint32_t queued = write - read;
    const uint32_t rate = audio_ring.src_rate.load(std::memory_order_relaxed);
    const uint32_t max_queued = (uint32_t)(audio_max_latency_s * (float)(rate ? rate : 22050));
    if (queued > max_queued || queued + frames > audio_capacity_frames) {
        audio_ring.dropped_frames.fetch_add(frames, std::memory_order_relaxed);
        return;
    }

    // The runtime keeps RDRAM word-swapped, so each 32-bit stereo frame reads
    // back as (R, L): swap the channels (as BanjoRecomp's queue_samples does).
    constexpr float scale = 1.0f / 32768.0f;
    for (uint32_t i = 0; i < frames; i++) {
        const uint32_t slot = (write + i) & (audio_capacity_frames - 1);
        audio_ring.data[slot * 2 + 0] = (float)samples[i * 2 + 1] * scale;
        audio_ring.data[slot * 2 + 1] = (float)samples[i * 2 + 0] * scale;
    }
    audio_ring.write_pos.store(write + frames, std::memory_order_release);
}

size_t get_frames_remaining() {
    if (audio_ring.consumer_active.load(std::memory_order_acquire) == 0) {
        return 0;
    }
    const uint32_t queued = audio_ring.write_pos.load(std::memory_order_relaxed) -
                            audio_ring.read_pos.load(std::memory_order_acquire);
    // Report one VI less than is queued (BanjoRecomp does the same), so the
    // game generates enough samples to cover a late audio frame.
    const uint32_t rate = audio_ring.src_rate.load(std::memory_order_relaxed);
    const uint32_t frames_per_vi = (rate ? rate : 22050) / 60;
    return queued > frames_per_vi ? queued - frames_per_vi : 0;
}

// ------------------------------------------------------------------ input --
//
// Written by the page (keyboard + Gamepad API) on the browser main thread,
// read by the game's joy thread.  Layout (32-bit indices) is fixed.

struct InputBlock {
    std::atomic<uint32_t> buttons[4];   // 0..3  N64 button bits
    std::atomic<float> stick_x[4];      // 4..7  -1..1, right positive
    std::atomic<float> stick_y[4];      // 8..11 -1..1, up positive
    std::atomic<uint32_t> connected[4]; // 12..15
    std::atomic<uint32_t> polls;        // 16 incremented on every game poll
};

static InputBlock input_block{};

void poll_input() {
    input_block.polls.fetch_add(1, std::memory_order_relaxed);
}

bool get_input(int controller, uint16_t* buttons, float* x, float* y) {
    if (controller < 0 || controller >= 4 || input_block.connected[controller].load() == 0) {
        return false;
    }
    *buttons = (uint16_t)input_block.buttons[controller].load(std::memory_order_relaxed);
    *x = input_block.stick_x[controller].load(std::memory_order_relaxed);
    *y = input_block.stick_y[controller].load(std::memory_order_relaxed);
    return true;
}

void set_rumble(int, bool) {
}

ultramodern::input::connected_device_info_t get_connected_device_info(int controller) {
    if (controller >= 0 && controller < 4 && input_block.connected[controller].load() != 0) {
        return { ultramodern::input::Device::Controller, ultramodern::input::Pak::None };
    }
    return { ultramodern::input::Device::None, ultramodern::input::Pak::None };
}

// ------------------------------------------------------------- start / args --

static RenderMode g_render_mode = RenderMode::Main;

void parse_args(int argc, char** argv) {
    // DEC-115: keep the arguments for the renderer, which reads --texpack=
    // (btweb_render.cpp) when the bt renderer is created later.
    set_program_args(argc, argv);
    for (int i = 1; i < argc; i++) {
        const std::string arg = argv[i];
        if (arg == "--render=proxy") {
            g_render_mode = RenderMode::Proxy;
        }
        else if (arg == "--render=main") {
            g_render_mode = RenderMode::Main;
        }
        else if (arg == "--render=bt") {
            g_render_mode = RenderMode::Bt;
        }
        else if (arg.rfind("--gl-", 0) == 0 && arg.find('=') != std::string::npos) {
            // GLideN64 settings (game/gliden64_glue.cpp).
            const std::string key = arg.substr(5, arg.find('=') - 5);
            const int value = std::atoi(arg.c_str() + arg.find('=') + 1);
            if (key == "fbemu") bt_gl_fbemu = value;
            else if (key == "copy") bt_gl_copy = value;
            else if (key == "swap") bt_gl_swap = value;
            else if (key == "depth") bt_gl_depth = value;
            else if (key == "set") {
                static std::string settings;
                settings = arg.substr(arg.find('=') + 1);
                bt_gl_settings = settings.c_str();
            }
            printf("[web] GLideN64 setting %s = %d\n", key.c_str(), value);
        }
    }
    stats.render_mode.store((uint32_t)g_render_mode);
    const char* mode = g_render_mode == RenderMode::Main
        ? "main (GLideN64 on the browser main thread)"
        : g_render_mode == RenderMode::Proxy
            ? "proxy (GL calls proxied from the gfx thread)"
            : "bt renderer";
    printf("[web] render mode: %s\n", mode);
}

RenderMode render_mode() {
    return g_render_mode;
}

namespace {
struct CaptureMessage { std::string cap, file; std::vector<uint8_t> bytes; bool complete; };
extern "C" uint32_t bt_web_capture_status(void);
void capture_message_main(void* raw) {
    CaptureMessage* message = static_cast<CaptureMessage*>(raw);
    if (message->complete) {
        if (bt_web_capture_status() == 2) {
            EM_ASM({ if (Module['btCaptureComplete']) Module['btCaptureComplete'](UTF8ToString($0)); }, message->cap.c_str());
        }
    } else {
        EM_ASM({
            if (Module['btCaptureFile']) Module['btCaptureFile'](UTF8ToString($0), UTF8ToString($1), $2, $3);
        }, message->cap.c_str(), message->file.c_str(), message->bytes.data(), message->bytes.size());
    }
    delete message;
}
}

void capture_file(const char* cap, const char* file, const uint8_t* data, size_t size) {
    const bool complete = file[0] == '\0';
    auto* message = new CaptureMessage{ cap, file, {}, complete };
    if (!complete && size != 0) message->bytes.assign(data, data + size);
    emscripten_proxy_async(emscripten_proxy_get_system_queue(),
        emscripten_main_runtime_thread_id(), capture_message_main, message);
}

bool take_capture_request() {
    return stats.capture_request.exchange(0, std::memory_order_acq_rel) != 0;
}

void finish_capture_file(const char* cap) {
    auto* message = new CaptureMessage{ cap, "", {}, true };
    emscripten_proxy_async(emscripten_proxy_get_system_queue(),
        emscripten_main_runtime_thread_id(), capture_message_main, message);
}

void announce_to_page() {
    stats.magic.store(0x53575442u); // "BTWS" little endian
    stats.version.store(1);
    stats.main_started.store(1);
    stats.capture_request.store(0);
    audio_ring.capacity_frames = audio_capacity_frames;
    // Port 1 is always plugged in: the keyboard (and the first gamepad) drive it.
    input_block.connected[0].store(1);

    btlog("[web] announce_to_page: stats, audio ring and input ready\n");
    MAIN_THREAD_EM_ASM({
        if (Module['btAttach']) {
            Module['btAttach']({ stats: $0, audioRing: $1, input: $2, audioCapacity: $3,
                                 logRing: $4, logRingSize: $5, logPhase: $6, logPhaseSize: $7 });
        }
    }, &stats, &audio_ring, &input_block, audio_capacity_frames,
       btlog_ring(), btlog_ring_size(), btlog_phase(), btlog_phase_size());
}

// --------------------------------------------------------------- renderer --

namespace {

void renderer_error(const char* message) {
    emscripten_err(message);
}

void run_function(void* arg) {
    (*static_cast<std::function<void()>*>(arg))();
}

// Runs f on the browser main thread and waits for it.
void on_main_thread(std::function<void()> f) {
    if (emscripten_is_main_browser_thread()) {
        f();
        return;
    }
    if (!emscripten_proxy_sync(emscripten_proxy_get_system_queue(), emscripten_main_runtime_thread_id(),
            run_function, &f)) {
        renderer_error("[renderer] could not run a call on the browser main thread");
    }
}

// DEC-117: same as run_function, but frees the heap copy made by
// on_main_thread_async after it has run.
void run_function_owned(void* arg) {
    std::function<void()>* fn = static_cast<std::function<void()>*>(arg);
    (*fn)();
    delete fn;
}

// DEC-117: queue f for the browser main thread without waiting for it. The
// caller must keep `f` alive until it has run (the present path owns it until
// it clears its in-flight flag).
void on_main_thread_async(std::function<void()> f) {
    if (emscripten_is_main_browser_thread()) {
        f();
        return;
    }
    emscripten_proxy_async(emscripten_proxy_get_system_queue(),
        emscripten_main_runtime_thread_id(), run_function_owned, new std::function<void()>(std::move(f)));
}

class MainThreadRenderer : public ultramodern::renderer::RendererContext {
public:
    MainThreadRenderer(uint8_t* rdram, ultramodern::renderer::WindowHandle window_handle, bool developer_mode) {
        on_main_thread([&] {
            gliden64_set_proxy_context(false);
            inner_ = btweb::render_mode() == btweb::RenderMode::Bt
                ? btweb::create_bt_renderer_context(rdram, window_handle)
                : gliden64_create_render_context(rdram, window_handle, developer_mode);
            valid_ = inner_->valid();
            setup_result = inner_->get_setup_result();
            chosen_api = inner_->get_chosen_api();
            if (btweb::render_mode() == btweb::RenderMode::Bt) {
                btweb::stats.render_mode.store(3);
                btweb::stats.renderer_state.store(btweb::bt_renderer_backend_ready() ? 2 : 3);
            }
        });
    }
    ~MainThreadRenderer() override {
        on_main_thread([&] { inner_.reset(); });
    }
    bool valid() override { return valid_; }
    bool update_config(const ultramodern::renderer::GraphicsConfig& a, const ultramodern::renderer::GraphicsConfig& b) override {
        bool result = false;
        on_main_thread([&] { result = inner_->update_config(a, b); });
        return result;
    }
    void enable_instant_present() override {
        on_main_thread([&] { inner_->enable_instant_present(); });
    }
    void send_dl(const OSTask* task) override {
        /* DEC-117: synchronous, because bt_frame_draw_task reads RDRAM that
         * the game thread may change as soon as this returns. The time spent is
         * counted inside the bt renderer (btweb_render.cpp), which both targets
         * compile and whose send_dl wraps this proxy. DEC-120: the phase marks
         * the main-thread task, so a stall names what it was running. */
        on_main_thread([&] {
            btlog_set_phase(BTPH_SEND_DL_BEGIN, (uint32_t)(uintptr_t)task);
            inner_->send_dl(task);
            btlog_set_phase(BTPH_SEND_DL_END, (uint32_t)(uintptr_t)task);
        });
    }
    void send_dummy_workload(uint32_t fb) override {
        on_main_thread([&] { inner_->send_dummy_workload(fb); });
    }
    void update_screen() override {
        /* DEC-117: the bt path does not wait for its present. At 16.6 ms per VI
         * a present that takes longer than one VI used to pile whole-frame
         * tasks on the main thread for ever, and the page never returned to its
         * event loop. Now a VI that arrives while the previous present is still
         * queued is dropped and counted; send_dl stays synchronous. GLideN64
         * (?render=main, ?render=proxy) is not changed: it keeps the
         * synchronous call below. */
        if (btweb::render_mode() != btweb::RenderMode::Bt) {
            on_main_thread([&] {
                btlog_set_phase(BTPH_UPDATE_SCREEN_BEGIN, 0);
                inner_->update_screen();
                btlog_set_phase(BTPH_UPDATE_SCREEN_END, 0);
            });
            return;
        }
        if (present_pending_.exchange(true, std::memory_order_acq_rel)) {
            btweb::record_present_dropped();
            return;
        }
        const double t0 = emscripten_get_now();
        /* The task is queued on the same system queue as the synchronous
         * proxies, so it runs before a later shutdown proxy (FIFO). `this` and
         * inner_ outlive it: the renderer is destroyed only after the gfx
         * thread exits, which is behind that shutdown proxy. */
        on_main_thread_async([this, t0] {
            btlog_set_phase(BTPH_UPDATE_SCREEN_BEGIN, 0);
            inner_->update_screen();
            btlog_set_phase(BTPH_UPDATE_SCREEN_END, 0);
            btweb::record_update_ms(emscripten_get_now() - t0);
            present_pending_.store(false, std::memory_order_release);
        });
    }
    void shutdown() override {
        on_main_thread([&] { inner_->shutdown(); });
    }
    // Constants in GLideN64Context: no need to cross threads.
    uint32_t get_display_framerate() const override { return 60; }
    float get_resolution_scale() const override { return 1.0f; }

private:
    std::unique_ptr<ultramodern::renderer::RendererContext> inner_;
    bool valid_ = false;
    std::atomic<bool> present_pending_{false};
};

} // namespace

std::unique_ptr<ultramodern::renderer::RendererContext> create_on_main_thread(
    uint8_t* rdram, ultramodern::renderer::WindowHandle window_handle, bool developer_mode) {
    return std::make_unique<MainThreadRenderer>(rdram, window_handle, developer_mode);
}

} // namespace btweb
