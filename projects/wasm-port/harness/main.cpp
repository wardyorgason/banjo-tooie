// Headless WebAssembly harness for Banjo-Tooie (recompiled with N64Recomp).
//
// Links the recompiled game with the Emscripten build of N64ModernRuntime and
// supplies a renderer that only counts display lists, audio that discards its
// samples and input that reports no controller.  The purpose is to see how far
// the game boots under wasm and where it stops.

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cinttypes>
#include <memory>
#include <string>
#include <atomic>
#include <chrono>
#include <vector>
#include <algorithm>
#include <cmath>
#include <unistd.h>
#include <sys/stat.h>
#include <filesystem>
#include <thread>

#include "ultramodern/ultra64.h"
#include "ultramodern/ultramodern.hpp"
#include "librecomp/game.hpp"
#include "librecomp/overlays.hpp"
#include "recomp.h"
#include "bt_config.h"
#include "btlog.h"
#include "btweb_render.hpp"
extern "C" {
#include "bt_record.h"   /* DEC-112: bt_record_export (capture) and
                          * bt_record_errors (the exit fills line) */
}

extern "C" void recomp_entrypoint(uint8_t* rdram, recomp_context* ctx);

// Defined in register_overlays.cpp (includes RecompiledFuncs/recomp_overlays.inl).
void register_bt_overlays();

static std::atomic<uint64_t> display_list_count{ 0 };
static std::atomic<uint64_t> screen_update_count{ 0 };
static std::atomic<uint64_t> audio_sample_count{ 0 };
static std::atomic<uint32_t> game_thread_count{ 0 };

#ifdef BT_WEB
#include "web_io.hpp"
#include <emscripten/console.h>
#endif

extern "C" uint8_t* bt_get_rdram(void);

// Node only: `node bt.js --pad` reports a controller in port 1 with nothing
// pressed (the browser build always has one), to test that path headless.
static bool node_pad_connected = false;

// ---------------------------------------------------------------- renderer --

#ifdef BT_WEB
namespace web_capture {
static bool active = false;
static uint64_t start_vi = 0;
static uint32_t snapshot_index = 0;
static std::vector<uint8_t> events;
static char cap_name[64];
static std::atomic<uint32_t> capture_state{ 0 }; // 0 idle, 1 recording, 2 finalizing
extern "C" uint32_t bt_web_capture_status(void) { return capture_state.load(std::memory_order_acquire); }
static void append32(uint32_t value) {
    for (unsigned i = 0; i < 4; ++i) events.push_back((uint8_t)(value >> (i * 8)));
}
static void start(uint64_t vi) {
    active = true;
    capture_state.store(1, std::memory_order_release);
    btweb::stats.capture_request.store(0, std::memory_order_release);
    start_vi = vi;
    snapshot_index = 0;
    events.clear();
    emscripten_out("[capture] started at VI");
}
static void on_dl(const OSTask* task) {
    if (capture_state.load(std::memory_order_acquire) != 1 || task == nullptr) return;
    uint8_t* rdram = bt_get_rdram();
    if (rdram == nullptr) return;
    append32(1);
    const uint32_t fields[16] = {
        (uint32_t)task->t.type, (uint32_t)task->t.flags,
        (uint32_t)task->t.ucode_boot, (uint32_t)task->t.ucode_boot_size,
        (uint32_t)task->t.ucode, (uint32_t)task->t.ucode_size,
        (uint32_t)task->t.ucode_data, (uint32_t)task->t.ucode_data_size,
        (uint32_t)task->t.dram_stack, (uint32_t)task->t.dram_stack_size,
        (uint32_t)task->t.output_buff, (uint32_t)task->t.output_buff_size,
        (uint32_t)task->t.data_ptr, (uint32_t)task->t.data_size,
        (uint32_t)task->t.yield_data_ptr, (uint32_t)task->t.yield_data_size };
    for (uint32_t field : fields) append32(field);
    const uint32_t index = snapshot_index++;
    append32(index);
    char name[64], cap[64];
    snprintf(cap_name, sizeof(cap_name), "cap_%llu", (unsigned long long)start_vi);
    snprintf(cap, sizeof(cap), "%s", cap_name);
    snprintf(name, sizeof(name), "rdram_%u.bin", index);
    btweb::capture_file(cap, name, rdram, 0x800000);
    if (const char* phaseb = getenv("BT_PHASEB")) {
        if (phaseb[0] != '\0') {
            static std::vector<uint8_t> records(4u + (size_t)BT_REC_MAX * (sizeof(BtRecord) + sizeof(uint32_t)));
            const size_t bytes = bt_record_export(records.data(), records.size());
            snprintf(name, sizeof(name), "records_%u.bin", index);
            if (bytes) btweb::capture_file(cap, name, records.data(), bytes);
        }
    }
}
static constexpr uint64_t kCaptureVis = 30;
/* DEC-130: the capture's last VI event is start_vi + 29, and bt_replay shows
 * the frame presented at that VI. update_screen asks this on the gfx thread,
 * before the present, for every VI.
 *
 * The canvas changes only at a VI that has a new frame. At 20 or 30 frames a
 * second the last VI of the capture often has no new frame, and the canvas
 * then still shows an earlier present. So the result is:
 *   0  not in a capture;
 *   1  in the capture: if this VI presents, keep a copy of the canvas;
 *   2  the capture's last VI: keep a copy if this VI presents, then save the
 *      newest copy as page.png.
 * The cap name is written for 1 and 2. */
extern "C" int bt_web_capture_shot(uint64_t vi, char* cap, size_t size) {
    if (!active || capture_state.load(std::memory_order_acquire) != 1 ||
        vi < start_vi || vi > start_vi + kCaptureVis - 1) return 0;
    snprintf(cap, size, "cap_%llu", (unsigned long long)start_vi);
    return vi == start_vi + kCaptureVis - 1 ? 2 : 1;
}
static void on_vi(uint64_t vi) {
    if (!active && btweb::take_capture_request()) {
        start(vi);
        snprintf(cap_name, sizeof(cap_name), "cap_%llu", (unsigned long long)start_vi);
    }
    if (!active) return;
    if (vi >= start_vi + kCaptureVis) {
        btweb::capture_file(cap_name, "events.bin", events.data(), events.size());
        btweb::finish_capture_file(cap_name);
        active = false;
        capture_state.store(2, std::memory_order_release);
        return;
    }
    append32(2);
    append32((uint32_t)vi);
    const auto* regs = ultramodern::renderer::get_vi_regs();
    const auto* words = reinterpret_cast<const uint32_t*>(regs);
    for (unsigned i = 0; i < 14; ++i) append32(words[i]);
}
}
extern "C" void bt_capture_dl(const OSTask* task) { web_capture::on_dl(task); }
extern "C" void bt_capture_vi(uint64_t vi) { web_capture::on_vi(vi); }
#endif

#ifndef BT_WEB
// Node probe: BT_CAPTURE="vi:count[,vi:count...]" records, for each window of
// screen updates, every display list (task header + an 8 MB RDRAM snapshot) and
// every screen update (VI registers) to /dump/cap_<vi>/ (pre.js mounts
// BT_DUMP_HOST_DIR there).  wasm/native/replay feeds these to a native
// GLideN64 and writes the frames as images.
extern "C" uint8_t* bt_get_rdram(void);
namespace capture {
struct Window { uint64_t start, count; };
static std::vector<Window> windows;
static bool parsed = false;
static FILE* events = nullptr;
static bool memory_sink = false;
static std::vector<uint8_t> memory_events;
static std::vector<std::pair<std::string, std::vector<uint8_t>>> memory_files;
static uint64_t cur_start = 0;
static int snapshot_index = 0;

static void parse() {
    if (parsed) return;
    parsed = true;
    memory_sink = getenv("BT_CAPTURE_MEMORY") != nullptr;
    if (memory_sink) {
        const char* sink_path = getenv("BT_CAPTURE_SINK");
        if (sink_path == nullptr || sink_path[0] != '/') {
            fprintf(stderr, "[capture] BT_CAPTURE_MEMORY requires an absolute BT_CAPTURE_SINK path in the mounted /dump filesystem\n");
            memory_sink = false;
        }
    }
    if (const char* s = getenv("BT_CAPTURE")) {
        const char* q = s;
        while (*q) {
            char* e = nullptr;
            uint64_t a = strtoull(q, &e, 10);
            uint64_t c = 30;
            if (e && *e == ':') c = strtoull(e + 1, &e, 10);
            windows.push_back({ a, c });
            q = e;
            if (*q == ',') q++; else break;
        }
    }
}

// Called with the VI count before the screen update at that count.
static void put32(uint32_t value);
static void on_vi(uint64_t vi) {
    parse();
    if (events != nullptr && vi >= cur_start + windows[0].count) {
        // window ended
        printf("[capture] finalizing VI %llu (%d snapshots)\n", (unsigned long long)cur_start, snapshot_index);
        if (memory_sink) {
            std::filesystem::path cap_dir = std::filesystem::path(getenv("BT_CAPTURE_SINK")) /
                (std::string("cap_") + std::to_string(cur_start));
            std::error_code ec;
            std::filesystem::create_directories(cap_dir, ec);
            if (ec) fprintf(stderr, "[capture] sink directory: %s\n", ec.message().c_str());
            auto write = [&](const std::filesystem::path& path, const uint8_t* data, size_t size) {
                FILE* output = fopen(path.string().c_str(), "wb");
                if (output) { fwrite(data, 1, size, output); fclose(output); }
                else fprintf(stderr, "[capture] sink open failed: %s\n", path.string().c_str());
            };
            for (const auto& item : memory_files) write(cap_dir / item.first, item.second.data(), item.second.size());
            write(cap_dir / "events.bin", memory_events.data(), memory_events.size());
            events = nullptr;
        } else {
            fclose(events);
            events = nullptr;
        }
        printf("[capture] window at VI %llu done (%d snapshots)\n", (unsigned long long)cur_start, snapshot_index);
        windows.erase(windows.begin());
    }
    if (events == nullptr && !windows.empty() && vi >= windows[0].start) {
        cur_start = vi;
        snapshot_index = 0;
        char dir[64];
        snprintf(dir, sizeof(dir), "/dump/cap_%llu", (unsigned long long)vi);
        mkdir(dir, 0755);
        char name[96];
        snprintf(name, sizeof(name), "%s/events.bin", dir);
        memory_events.clear();
        memory_files.clear();
        events = fopen(name, "wb");
        printf("[capture] window at VI %llu started: %s\n", (unsigned long long)vi,
               events ? name : "(open failed)");
    }
}

static void put32(uint32_t v) {
    fwrite(&v, 4, 1, events);
    if (memory_sink) {
        for (unsigned i = 0; i < 4; ++i) memory_events.push_back((uint8_t)(v >> (i * 8)));
    }
}

static void on_dl(const OSTask* task) {
    if (events == nullptr) return;
    uint8_t* rdram = bt_get_rdram();
    if (rdram == nullptr) return;
    put32(1);
    const uint32_t f[16] = {
        (uint32_t)task->t.type, (uint32_t)task->t.flags,
        (uint32_t)task->t.ucode_boot, (uint32_t)task->t.ucode_boot_size,
        (uint32_t)task->t.ucode, (uint32_t)task->t.ucode_size,
        (uint32_t)task->t.ucode_data, (uint32_t)task->t.ucode_data_size,
        (uint32_t)task->t.dram_stack, (uint32_t)task->t.dram_stack_size,
        (uint32_t)task->t.output_buff, (uint32_t)task->t.output_buff_size,
        (uint32_t)task->t.data_ptr, (uint32_t)task->t.data_size,
        (uint32_t)task->t.yield_data_ptr, (uint32_t)task->t.yield_data_size };
    fwrite(f, 4, 16, events);
    if (memory_sink) {
        for (uint32_t field : f) {
            const auto* bytes = reinterpret_cast<const uint8_t*>(&field);
            memory_events.insert(memory_events.end(), bytes, bytes + sizeof(field));
        }
    }
    put32((uint32_t)snapshot_index);
    char name[96];
    snprintf(name, sizeof(name), "/dump/cap_%llu/rdram_%d.bin", (unsigned long long)cur_start, snapshot_index++);
    if (memory_sink) {
        char rel[64];
        snprintf(rel, sizeof(rel), "rdram_%d.bin", snapshot_index - 1);
        memory_files.push_back({ rel, std::vector<uint8_t>(rdram, rdram + 0x800000) });
        if (FILE* r = fopen(name, "wb")) {
            fwrite(memory_files.back().second.data(), 1, memory_files.back().second.size(), r);
            fclose(r);
        }
    } else if (FILE* r = fopen(name, "wb")) {
        fwrite(rdram, 1, 0x800000, r);
        fclose(r);
    }
    // DEC-112: with phase B on (BT_PHASEB set), the markers in this display
    // list point into the host record ring, which bt_replay in another process
    // cannot see unless the ring travels with the capture (bt_record_export,
    // DEC-111). Without BT_PHASEB there are no markers, so no file: the
    // capture stays exactly as it was.
    if (const char* phaseb = getenv("BT_PHASEB")) {
        if (phaseb[0] != '\0') {
            static std::vector<uint8_t> recBuf;
            const size_t cap = 4u + (size_t)BT_REC_MAX * (sizeof(BtRecord) + sizeof(uint32_t));
            if (recBuf.empty()) recBuf.resize(cap);
            snprintf(name, sizeof(name), "/dump/cap_%llu/records_%d.bin",
                     (unsigned long long)cur_start, snapshot_index - 1);
            const size_t n = bt_record_export(recBuf.data(), recBuf.size());
            if (memory_sink && n > 0) memory_files.push_back({ std::string("records_") + std::to_string(snapshot_index - 1) + ".bin",
                std::vector<uint8_t>(recBuf.begin(), recBuf.begin() + n) });
            if (FILE* r = fopen(name, "wb")) {
                if (n > 0) fwrite(recBuf.data(), 1, n, r);
                fclose(r);
            }
            printf("[capture] wrote %s (%zu bytes of records)\n", name, n);
        }
    }
    if (!memory_sink) fflush(events);
}

static void on_screen(uint64_t vi) {
    if (events == nullptr) return;
    const ultramodern::renderer::ViRegs* regs = ultramodern::renderer::get_vi_regs();
    put32(2);
    put32((uint32_t)vi);
    fwrite(regs, sizeof(*regs), 1, events);
    if (memory_sink) {
        const auto* bytes = reinterpret_cast<const uint8_t*>(regs);
        memory_events.insert(memory_events.end(), bytes, bytes + sizeof(*regs));
    }
    fflush(events);
}
} // namespace capture

// DEC-112: the capture also has to work under the bt renderer, which is the
// only renderer whose display lists contain phase B markers. Without these
// hooks a phase B capture would only ever come from the counting stub, where
// nothing is drawn.
extern "C" void bt_capture_dl(const OSTask* task) { capture::on_dl(task); }
extern "C" void bt_capture_vi(uint64_t vi)
{
    capture::on_vi(vi);
    capture::on_screen(vi);
}
#endif

class CountingRenderer : public ultramodern::renderer::RendererContext {
public:
    CountingRenderer() {
        setup_result = ultramodern::renderer::SetupResult::Success;
        chosen_api = ultramodern::renderer::GraphicsApi::Auto;
    }

    bool valid() override { return true; }

    bool update_config(const ultramodern::renderer::GraphicsConfig&, const ultramodern::renderer::GraphicsConfig&) override {
        return true;
    }

    void enable_instant_present() override {}

    void send_dl(const OSTask* task) override {
#ifndef BT_WEB
        capture::on_dl(task);
#endif
        uint64_t n = ++display_list_count;
        if (n <= 10 || (n % 100) == 0) {
            printf("[renderer] display list #%" PRIu64 ": task type %u, dl at 0x%08X\n",
                n, (unsigned)task->t.type, (unsigned)task->t.data_ptr);
            fflush(stdout);
        }
    }

    void send_dummy_workload(uint32_t) override {}

    void update_screen() override {
        uint64_t n = ++screen_update_count;
#ifndef BT_WEB
        capture::on_vi(n);
        capture::on_screen(n);
#endif
        // Probe: does the VI origin (the framebuffer the VI scans out) change?
        const ultramodern::renderer::ViRegs* vi = ultramodern::renderer::get_vi_regs();
        if (vi->VI_ORIGIN_REG != last_origin_) {
            ++origin_changes_;
            if (origin_changes_ <= 40) {
                printf("[vi-probe] VI frame %" PRIu64 ": origin 0x%08X -> 0x%08X, width %u, status 0x%X\n",
                    n, last_origin_, vi->VI_ORIGIN_REG, vi->VI_WIDTH_REG, vi->VI_STATUS_REG);
            }
            last_origin_ = vi->VI_ORIGIN_REG;
        }
        if ((n % 60) == 0) {
            char line[256];
            snprintf(line, sizeof(line),
                "[renderer] VI frame %" PRIu64 ": %" PRIu64 " display lists so far, %" PRIu64 " audio samples\n",
                n, display_list_count.load(), audio_sample_count.load());
            printf("%s", line);
            fflush(stdout);
            btlog("%s", line);
        }
        if ((n % 600) == 0) {
            printf("[vi-probe] VI frame %" PRIu64 ": %" PRIu64 " origin changes so far, origin 0x%08X\n",
                n, origin_changes_, last_origin_);
        }
    }

    void shutdown() override {}

    uint32_t get_display_framerate() const override { return 60; }
    float get_resolution_scale() const override { return 1.0f; }
private:
    uint32_t last_origin_ = 0xFFFFFFFFu;
    uint64_t origin_changes_ = 0;
};

#ifdef BT_WEB
#include "gliden64_context.hpp"
#include "btweb_render.hpp"

// Browser build: GLideN64 (WebGL2) draws into the page's #canvas.  The display
// list / VI counters still run so the console log shows progress.
class CountingGLideN64 : public ultramodern::renderer::RendererContext {
public:
    explicit CountingGLideN64(std::unique_ptr<ultramodern::renderer::RendererContext> inner) : inner_(std::move(inner)) {
        setup_result = inner_->get_setup_result();
        chosen_api = inner_->get_chosen_api();
    }
    bool valid() override { return inner_->valid(); }
    bool update_config(const ultramodern::renderer::GraphicsConfig& a, const ultramodern::renderer::GraphicsConfig& b) override {
        return inner_->update_config(a, b);
    }
    void enable_instant_present() override { inner_->enable_instant_present(); }
    void send_dl(const OSTask* task) override {
        uint64_t n = ++display_list_count;
        btweb::stats.display_lists.store((uint32_t)n, std::memory_order_relaxed);
        if (n <= 3 || (n % 300) == 0) {
            printf("[renderer] display list #%" PRIu64 "\n", n);
        }
        inner_->send_dl(task);
    }
    void send_dummy_workload(uint32_t fb) override { inner_->send_dummy_workload(fb); }
    void update_screen() override {
        uint64_t n = ++screen_update_count;
        btweb::stats.vi_frames.store((uint32_t)n, std::memory_order_relaxed);
        if ((n % 600) == 0) {
            printf("[renderer] VI frame %" PRIu64 ": %" PRIu64 " display lists\n", n, display_list_count.load());
        }
        inner_->update_screen();
        const uint32_t origin = ultramodern::renderer::get_vi_regs()->VI_ORIGIN_REG;
        if (origin != last_origin_) {
            last_origin_ = origin;
            btweb::stats.origin_changes.fetch_add(1, std::memory_order_relaxed);
        }
        uint32_t fs[16];
        gliden64_get_frame_stats(fs);
        btweb::stats.commits.store(fs[0], std::memory_order_relaxed);
        btweb::stats.gl_errors.store(fs[1], std::memory_order_relaxed);
        btweb::stats.gl_last_error.store(fs[2], std::memory_order_relaxed);
        btweb::stats.frame_hash.store(fs[3], std::memory_order_relaxed);
        btweb::stats.frame_changes.store(fs[4], std::memory_order_relaxed);
        btweb::stats.frame_nonblack.store(fs[5], std::memory_order_relaxed);
        btweb::stats.render_calls.store(fs[8], std::memory_order_relaxed);
        btweb::stats.render_black.store(fs[9], std::memory_order_relaxed);
        btweb::stats.render_nobuf.store(fs[10], std::memory_order_relaxed);
        btweb::stats.render_badsize.store(fs[11], std::memory_order_relaxed);
        btweb::stats.presents.store(fs[12], std::memory_order_relaxed);
        btweb::stats.drawn_origin.store(fs[13], std::memory_order_relaxed);
        btweb::stats.drawn_size.store((fs[14] << 16) | (fs[15] & 0xFFFF), std::memory_order_relaxed);
    }
    void shutdown() override { inner_->shutdown(); }
    uint32_t get_display_framerate() const override { return inner_->get_display_framerate(); }
    float get_resolution_scale() const override { return inner_->get_resolution_scale(); }
private:
    std::unique_ptr<ultramodern::renderer::RendererContext> inner_;
    uint32_t last_origin_ = 0xFFFFFFFFu;
};

static std::unique_ptr<ultramodern::renderer::RendererContext> create_render_context(
    uint8_t* rdram, ultramodern::renderer::WindowHandle window_handle, bool developer_mode) {
    const bool bt_mode = btweb::render_mode() == btweb::RenderMode::Bt;
    const bool main_thread = btweb::render_mode() != btweb::RenderMode::Proxy;
    printf("[renderer] creating the GLideN64 WebGL2 renderer on %s (%s)\n",
        window_handle.canvas_selector ? window_handle.canvas_selector : "(null)",
        main_thread ? "on the browser main thread" : "GL proxied to the browser main thread");
    btweb::stats.renderer_state.store(1);
    std::unique_ptr<ultramodern::renderer::RendererContext> inner;
    if (bt_mode) {
        inner = btweb::create_on_main_thread(rdram, window_handle, developer_mode);
        btweb::stats.render_mode.store(3);
    }
    else if (main_thread) {
        inner = btweb::create_on_main_thread(rdram, window_handle, developer_mode);
    }
    else {
        gliden64_set_proxy_context(true);
        inner = gliden64_create_render_context(rdram, window_handle, developer_mode);
    }
    const bool ok = inner->valid();
    btweb::stats.renderer_state.store(ok ? 2 : 3);
    printf("[renderer] GLideN64 setup %s\n", ok ? "ok" : "FAILED");
    return std::make_unique<CountingGLideN64>(std::move(inner));
}
#else
static std::unique_ptr<ultramodern::renderer::RendererContext> create_render_context(
    uint8_t* rdram, ultramodern::renderer::WindowHandle window_handle, bool) {
    const char* render = std::getenv("BT_RENDER");
    if (render != nullptr && std::strcmp(render, "bt") == 0) {
        printf("[renderer] selecting bt renderer from BT_RENDER=bt\n");
        fflush(stdout);
        return btweb::create_bt_renderer_context(rdram, window_handle);
    }
    printf("[renderer] creating the counting renderer stub\n");
    fflush(stdout);
    return std::make_unique<CountingRenderer>();
}
#endif

// ------------------------------------------------------------------- audio --

// Node probe: per-second level of the game's audio, and a WAV of the first
// seconds when BT_WAV_PATH is set (pre.js sets it when BT_DUMP_HOST_DIR is given).
static std::vector<int16_t> wav_samples;
static bool wav_written = false;
static uint32_t wav_rate = 22050;
static uint64_t level_frames = 0;
static int level_peak = 0;
static double level_sumsq = 0;
static uint64_t level_nonzero = 0;
static int level_second = 0;

static void write_wav(const char* path) {
    FILE* f = fopen(path, "wb");
    if (f == nullptr) {
        printf("[audio-probe] cannot write %s\n", path);
        return;
    }
    const uint32_t data_bytes = (uint32_t)(wav_samples.size() * 2);
    auto u32 = [&](uint32_t v) { fwrite(&v, 4, 1, f); };
    auto u16 = [&](uint16_t v) { fwrite(&v, 2, 1, f); };
    fwrite("RIFF", 1, 4, f); u32(36 + data_bytes); fwrite("WAVE", 1, 4, f);
    fwrite("fmt ", 1, 4, f); u32(16); u16(1); u16(2); u32(wav_rate); u32(wav_rate * 4); u16(4); u16(16);
    fwrite("data", 1, 4, f); u32(data_bytes);
    fwrite(wav_samples.data(), 2, wav_samples.size(), f);
    fclose(f);
    printf("[audio-probe] wrote %s: %u frames at %u Hz\n", path, (unsigned)(wav_samples.size() / 2), (unsigned)wav_rate);
}

// Node stall watchdog (BT_STALL_MS=<ms>): reports each gap between audio
// buffers longer than the limit, with a profile of the game threads during the
// gap when the build has BT_TRACE.
extern "C" void bt_trace_profile_sample(void);
extern "C" void bt_trace_profile_flush(void);
static std::atomic<double> stall_last_audio_ms{ 0.0 };
static double stall_now_ms() {
    using clock = std::chrono::steady_clock;
    return std::chrono::duration<double, std::milli>(clock::now().time_since_epoch()).count();
}
static void stall_watchdog_start() {
    const char* s = getenv("BT_STALL_MS");
    if (s == nullptr) return;
    const double limit = atof(s);
    static double t0 = stall_now_ms();
    std::thread([limit] {
        bool stalled = false;
        for (;;) {
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
            const double last = stall_last_audio_ms.load();
            if (last == 0.0) continue;
            const double gap = stall_now_ms() - last;
            if (gap > limit) {
                stalled = true;
                bt_trace_profile_sample();
            } else if (stalled) {
                stalled = false;
                printf("[stall] audio gap ended at t=%.3f s\n", (stall_now_ms() - t0) / 1000.0);
                bt_trace_profile_flush();
            }
        }
    }).detach();
}

static void queue_samples(int16_t* samples, size_t sample_count) {
    {
        const double now = stall_now_ms();
        const double last = stall_last_audio_ms.exchange(now);
        static const double limit = getenv("BT_STALL_MS") ? atof(getenv("BT_STALL_MS")) : 1e30;
        if (last != 0.0 && now - last > limit) {
            printf("[stall] audio gap %.0f ms\n", now - last);
        }
    }
    audio_sample_count += sample_count;
    // Same order as btweb::queue_samples: each 32-bit frame reads back as (R, L).
    const char* wav_path = getenv("BT_WAV_PATH");
    const size_t wav_frames_max = (size_t)wav_rate * (getenv("BT_WAV_SECONDS") ? atoi(getenv("BT_WAV_SECONDS")) : 8);
    for (size_t i = 0; i + 1 < sample_count; i += 2) {
        const int16_t l = samples[i + 1];
        const int16_t r = samples[i];
        const int a = std::max(std::abs((int)l), std::abs((int)r));
        level_peak = std::max(level_peak, a);
        level_sumsq += (double)l * l + (double)r * r;
        if (l != 0 || r != 0) level_nonzero++;
        level_frames++;
        if (wav_path != nullptr && !wav_written) {
            wav_samples.push_back(l);
            wav_samples.push_back(r);
            if (wav_samples.size() / 2 >= wav_frames_max) {
                write_wav(wav_path);
                wav_written = true;
                wav_samples.clear();
            }
        }
        if (level_frames >= wav_rate) {
            ++level_second;
            printf("[audio-probe] second %d: peak %d (%.1f dBFS), rms %.1f, non-zero frames %.1f%%\n",
                level_second, level_peak, level_peak ? 20.0 * std::log10(level_peak / 32768.0) : -999.0,
                std::sqrt(level_sumsq / (2.0 * level_frames)), 100.0 * level_nonzero / level_frames);
            level_frames = 0; level_peak = 0; level_sumsq = 0; level_nonzero = 0;
        }
    }
}

static size_t get_frames_remaining() {
    return 0;
}

static void set_frequency(uint32_t freq) {
    if (freq != 0) wav_rate = freq;
    printf("[audio] sample frequency set to %u\n", (unsigned)freq);
    fflush(stdout);
}

// ------------------------------------------------------------------- input --

static void poll_input() {}

// Node only: BT_PAD_SCRIPT="ms:buttons[,ms:buttons...]" (N64 button bits)
// presses the pad from each time on, measured from the first input poll, for
// --pad runs.  A malformed entry is skipped with a warning.
namespace padscript {
struct Step { uint64_t ms; uint16_t buttons; };
static std::vector<Step> steps;
static bool parsed = false;
static bool started = false;
static std::chrono::high_resolution_clock::time_point t0;

static void parse() {
    parsed = true;
    const char* s = getenv("BT_PAD_SCRIPT");
    if (s == nullptr) return;
    const char* q = s;
    while (*q) {
        const char* comma = strchr(q, ',');
        const size_t len = comma != nullptr ? (size_t)(comma - q) : strlen(q);
        char entry[64];
        bool ok = len < sizeof(entry);
        if (ok) {
            memcpy(entry, q, len);
            entry[len] = '\0';
            char* e = nullptr;
            const unsigned long long ms = strtoull(entry, &e, 10);
            ok = e != entry && *e == ':';
            if (ok) {
                const char* bs = e + 1;
                const unsigned long long b = strtoull(bs, &e, 10);
                ok = e != bs;
                if (ok) {
                    steps.push_back({ (uint64_t)ms, (uint16_t)b });
                }
            }
        }
        if (!ok) {
            printf("bt-wasm: pad script: skipped malformed entry at byte %d\n", (int)(q - s));
        }
        q += len;
        if (*q == ',') q++;
    }
    printf("bt-wasm: pad script with %d steps\n", (int)steps.size());
    fflush(stdout);
}

// With BT_PAD_FRAMES set, the step times are screen updates instead of
// milliseconds, so a slow build presses the same buttons at the same game
// frames.
static bool use_frames = false;
static uint64_t frames_at_start = 0;

static uint16_t buttons_now() {
    if (!parsed) parse();
    if (steps.empty()) return 0;
    if (!started) {
        started = true;
        t0 = std::chrono::high_resolution_clock::now();
        frames_at_start = screen_update_count.load();
        use_frames = getenv("BT_PAD_FRAMES") != nullptr;
    }
    uint64_t ms;
    if (use_frames) {
        ms = (screen_update_count.load() - frames_at_start) * 1000 / 60;
    } else {
        ms = (uint64_t)std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::high_resolution_clock::now() - t0).count();
    }
    uint16_t b = 0;
    for (const Step& st : steps) if (ms >= st.ms) b = st.buttons;
    return b;
}
} // namespace padscript

static bool get_input(int controller, uint16_t* buttons, float* x, float* y) {
    if (controller == 0 && node_pad_connected) {
        *buttons = padscript::buttons_now();
        *x = 0.0f;
        *y = 0.0f;
        return true;
    }
    return false;
}

static void set_rumble(int, bool) {}

static ultramodern::input::connected_device_info_t get_connected_device_info(int controller) {
    if (controller == 0 && node_pad_connected) {
        return { ultramodern::input::Device::Controller, ultramodern::input::Pak::None };
    }
    return { ultramodern::input::Device::None, ultramodern::input::Pak::None };
}

// --------------------------------------------------------------------- gfx --

static ultramodern::gfx_callbacks_t::gfx_data_t create_gfx() { return nullptr; }

#ifdef BT_WEB
static const char bt_canvas_selector[] = "#canvas";
#endif

static ultramodern::renderer::WindowHandle create_window(ultramodern::gfx_callbacks_t::gfx_data_t) {
#ifdef BT_WEB
    return ultramodern::renderer::WindowHandle{ bt_canvas_selector };
#else
    return ultramodern::renderer::WindowHandle{};
#endif
}

static std::atomic<uint64_t> gfx_update_count{ 0 };

extern "C" void bt_trace_dump(const char* reason);
extern "C" void bt_probe_state(uint64_t n, const uint32_t* addrs, int count);
extern "C" void bt_probe_ram_dump(uint64_t n);
extern "C" uint64_t bt_overlay_call_count();

static void update_gfx(void*) {
    uint64_t n = ++gfx_update_count;
#ifdef BT_WEB
    if ((n % 64) == 0) {
        btweb::stats.gfx_iterations.store((uint32_t)n, std::memory_order_relaxed);
        btweb::stats.memory_mb.store((uint32_t)(__builtin_wasm_memory_size(0) / 16), std::memory_order_relaxed);
        btweb::stats.overlay_calls.store((uint32_t)bt_overlay_call_count(), std::memory_order_relaxed);
    }
#endif
    if ((n % 600) == 0) {
        printf("[main] gfx loop iteration %" PRIu64 ": %" PRIu64 " display lists, %" PRIu64 " VI frames, "
               "%" PRIu64 " audio samples, %u MB wasm memory, heap top %u MB\n",
            n, display_list_count.load(), screen_update_count.load(), audio_sample_count.load(),
            (unsigned)(__builtin_wasm_memory_size(0) / 16), (unsigned)((uintptr_t)sbrk(0) >> 20));
        fflush(stdout);
        // DEC-112: with a group list set, state the record counters on every
        // renderer (the frame line only exists on the bt renderer). Runs with
        // no group log exactly as before.
        {
            const char* phaseb = std::getenv("BT_PHASEB");
            if (phaseb != nullptr && phaseb[0] != '\0') {
                printf("[phaseb] gfx iteration %" PRIu64 ": groups=%s pushes=%llu record-errors=%u\n",
                    n, phaseb, (unsigned long long)bt_phaseb_pushes(),
                    (unsigned)bt_record_errors());
                fflush(stdout);
            }
        }
        // Phase C (C5): mesh markers, unresolved asset ids and refused mesh
        // records, on every renderer. Printed unconditionally so a run with
        // BT_PHASEC unset states its zero as the comparison.
        printf("[phasec] gfx iteration %" PRIu64 ": markers=%llu unresolved=%llu push-fails=%llu\n",
            n, (unsigned long long)bt_phasec_markers(),
            (unsigned long long)bt_phasec_unresolved(),
            (unsigned long long)bt_phasec_push_fails());
        fflush(stdout);
    }
#ifndef BT_WEB
    // Node state probe: BT_PROBE_ADDRS (pre.js passes it from the environment) = comma list of hex addresses.
    {
        static std::vector<uint32_t> probe_addrs;
        static bool probe_parsed = false;
        if (!probe_parsed) {
            probe_parsed = true;
            if (const char* s = getenv("BT_PROBE_ADDRS")) {
                std::string str(s);
                size_t pos = 0;
                while (pos < str.size()) {
                    size_t comma = str.find(',', pos);
                    if (comma == std::string::npos) comma = str.size();
                    probe_addrs.push_back((uint32_t)strtoul(str.substr(pos, comma - pos).c_str(), nullptr, 16));
                    pos = comma + 1;
                }
            }
        }
        if (!probe_addrs.empty() && (n % 30) == 0) {
            bt_probe_state(n, probe_addrs.data(), (int)probe_addrs.size());
        }
        bt_probe_ram_dump(n);
    }
#endif
    // A few timed snapshots of where the game code is spending its time.
    if (n == 1200 || n == 6000 || (n % 30000) == 0) {
        bt_trace_dump("gfx loop snapshot");
    }
}

// ---------------------------------------------------------------- rsp/audio --

// Recompiled audio microcode (rsp/n_aspMain.cpp, RSPRecomp output).  Its text
// is DMAed by rspboot to IMEM 0x1080 and its data to DMEM 0.
RspExitReason n_aspMain(uint8_t* rdram, uint32_t ucode_addr);

static RspUcodeFunc* get_rsp_microcode(const OSTask* task) {
    printf("[rsp] task type %u submitted: ucode 0x%08X size 0x%X, data 0x%08X size 0x%X, "
           "boot 0x%08X size 0x%X, output 0x%08X size 0x%X\n",
        (unsigned)task->t.type, (unsigned)task->t.ucode, (unsigned)task->t.ucode_size,
        (unsigned)task->t.ucode_data, (unsigned)task->t.ucode_data_size,
        (unsigned)task->t.ucode_boot, (unsigned)task->t.ucode_boot_size,
        (unsigned)task->t.output_buff, (unsigned)task->t.output_buff_size);
    fflush(stdout);

    switch (task->t.type) {
    case M_AUDTASK:
        return n_aspMain;
    default:
        printf("[rsp] task type %u submitted, no microcode available\n", (unsigned)task->t.type);
        fflush(stdout);
        return nullptr;
    }
}

// ------------------------------------------------------------------ threads --

static std::string get_game_thread_name(const OSThread* t) {
    // Called once per game thread the runtime creates.
    uint32_t n = ++game_thread_count;
#ifdef BT_WEB
    btweb::stats.game_threads.store(n);
#endif
    printf("[threads] game thread %d created (%u so far)\n", (int)t->id, (unsigned)n);
    return "[Game] " + std::to_string(t->id);
}

// ---------------------------------------------------------------- callbacks --

static void message_box(const char* msg) {
    fprintf(stderr, "[error] %s\n", msg);
    fflush(stderr);
}

int main(int argc, char** argv) {
    setvbuf(stdout, nullptr, _IONBF, 0);
    printf("bt-wasm: starting\n");
    fflush(stdout);
    for (int i = 1; i < argc; i++) {
        if (std::strcmp(argv[i], "--pad") == 0) {
            node_pad_connected = true;
            printf("bt-wasm: controller 1 connected (--pad)\n");
        }
    }
    // DEC-114: the bt renderer's internal resolution scale (1..4). Both targets
    // land here: the page turns ?scale=N into --scale=N (Module.arguments), and
    // Node reads BT_SCALE from the environment. An argument wins over the
    // environment, and a value outside 1..4 clamps into the range.
    {
        int scale = 1;
        if (const char* env = std::getenv("BT_SCALE")) {
            const int value = std::atoi(env);
            scale = value < 1 ? 1 : (value > 4 ? 4 : value);
            printf("[bt-render] BT_SCALE=%d -> scale %d\n", value, scale);
        }
        for (int i = 1; i < argc; i++) {
            if (std::strncmp(argv[i], "--scale=", 8) == 0) {
                const int value = std::atoi(argv[i] + 8);
                scale = value < 1 ? 1 : (value > 4 ? 4 : value);
                printf("[bt-render] --scale=%d -> scale %d\n", value, scale);
            }
        }
        btweb::set_render_scale(scale);
        printf("[bt-render] internal resolution scale: %d\n", scale);
        fflush(stdout);
    }
    // DEC-112: the phase B group list, read once before the game starts (the
    // replacements in phaseb.cpp check it through bt_phaseb_enabled). Node
    // reads BT_PHASEB; the page passes ?phaseb= as --phaseb= (an argument
    // wins over the environment, like --scale= above).
    {
        const char* list = std::getenv("BT_PHASEB");
        for (int i = 1; i < argc; i++) {
            if (std::strncmp(argv[i], "--phaseb=", 9) == 0) {
                list = argv[i] + 9;
                printf("[phaseb] --phaseb=%s\n", list);
            }
        }
        btweb::phaseb_set(list);
        if (list != nullptr && list[0] != '\0') {
            printf("[phaseb] groups: %s\n", list);
            fflush(stdout);
        }
    }
    // Phase C (C5): load the converted mesh pack once, before the game starts,
    // so it is in the cache for any renderer (not only the bt one).
#ifdef BT_WEB
    btweb::parse_args(argc, argv);
    btweb::announce_to_page();
#endif
    btweb::load_meshpack();
    fflush(stdout);

    // The ROM is made visible at /rom (a NODEFS mount or NODERAWFS).  The runtime
    // looks for <game_id>.z64 inside the config path and hashes it.
    const char* rom_dir = "/rom";
    if (const char* env = getenv("BT_ROM_DIR")) {
        rom_dir = env;
    }
    recomp::register_config_path(rom_dir);
    printf("bt-wasm: config path %s\n", rom_dir);
    fflush(stdout);

    recomp::GameEntry game{
        .rom_hash = BT_ROM_HASH,
        .internal_name = "BANJO TOOIE",
        .display_name = "Banjo-Tooie",
        .game_id = u8"banjotooie_decompressed",
        .mod_game_id = "bt",
        .save_type = recomp::SaveType::AllowAll,
        .is_enabled = true,
        .decompression_routine = nullptr,
        .has_compressed_code = false,
        .entrypoint_address = (gpr)(int32_t)BT_ENTRYPOINT,
        .entrypoint = recomp_entrypoint,
    };
    recomp::register_game(game);

    register_bt_overlays();

    recomp::rsp::callbacks_t rsp_callbacks{
        .get_rsp_microcode = get_rsp_microcode,
    };

    ultramodern::renderer::callbacks_t renderer_callbacks{
        .create_render_context = create_render_context,
    };

    ultramodern::gfx_callbacks_t gfx_callbacks{
        .create_gfx = create_gfx,
        .create_window = create_window,
        .update_gfx = update_gfx,
    };

#ifdef BT_WEB
    // Web Audio (web/audio_worklet.js) and keyboard/gamepad input from the page.
    ultramodern::audio_callbacks_t audio_callbacks{
        .queue_samples = btweb::queue_samples,
        .get_frames_remaining = btweb::get_frames_remaining,
        .set_frequency = btweb::set_frequency,
    };

    ultramodern::input::callbacks_t input_callbacks{
        .poll_input = btweb::poll_input,
        .get_input = btweb::get_input,
        .set_rumble = btweb::set_rumble,
        .get_connected_device_info = btweb::get_connected_device_info,
    };
    (void)queue_samples; (void)get_frames_remaining; (void)set_frequency;
    (void)poll_input; (void)get_input; (void)set_rumble; (void)get_connected_device_info;
#else
    ultramodern::audio_callbacks_t audio_callbacks{
        .queue_samples = queue_samples,
        .get_frames_remaining = get_frames_remaining,
        .set_frequency = set_frequency,
    };

    ultramodern::input::callbacks_t input_callbacks{
        .poll_input = poll_input,
        .get_input = get_input,
        .set_rumble = set_rumble,
        .get_connected_device_info = get_connected_device_info,
    };
#endif

    ultramodern::events::callbacks_t events_callbacks{};

    ultramodern::error_handling::callbacks_t error_handling_callbacks{
        .message_box = message_box,
    };

    ultramodern::threads::callbacks_t threads_callbacks{
        .get_game_thread_name = get_game_thread_name,
    };

    recomp::Configuration config{};
    // recomp::start only launches a game when one is named on the command line.
    static char arg0[] = "bt";
    static char arg1[] = "--game";
    static char arg2[] = "bt";
    static char* start_argv[] = { arg0, arg1, arg2, nullptr };
    config.argc = 3;
    config.argv = start_argv;
    config.project_version = recomp::Version{ 0, 1, 0 };
#ifdef BT_WEB
    config.window_handle = ultramodern::renderer::WindowHandle{ bt_canvas_selector };
#else
    config.window_handle = ultramodern::renderer::WindowHandle{};
#endif
    config.rsp_callbacks = rsp_callbacks;
    config.renderer_callbacks = renderer_callbacks;
    config.audio_callbacks = audio_callbacks;
    config.input_callbacks = input_callbacks;
    config.gfx_callbacks = gfx_callbacks;
    config.events_callbacks = events_callbacks;
    config.error_handling_callbacks = error_handling_callbacks;
    config.threads_callbacks = threads_callbacks;

#ifndef BT_WEB
    stall_watchdog_start();
#endif
    recomp::start(config);

    printf("bt-wasm: recomp::start returned: %" PRIu64 " display lists, %" PRIu64 " VI frames\n",
        display_list_count.load(), screen_update_count.load());
    fflush(stdout);
    // DEC-112: the run totals the fills comparison reads (phase B off vs on):
    // fillrects counts GBI FILLRECTs, hostFills fills drawn from markers, and
    // pushes/record-errors say how many records the replacements made and how
    // many markers could not be served.
    {
        uint64_t tasks, tris, errors, fillrects, hostFills;
        btweb::bt_renderer_frame_stats(tasks, tris, errors, fillrects, hostFills);
        printf("bt-wasm: fills: fillrects=%llu hostFills=%llu (tris=%llu errors=%llu "
               "record-errors=%u pushes=%llu)\n",
            (unsigned long long)fillrects, (unsigned long long)hostFills,
            (unsigned long long)tris, (unsigned long long)errors,
            (unsigned)bt_record_errors(), (unsigned long long)bt_phaseb_pushes());
        fflush(stdout);
    }
    return 0;
}
