#include "btweb_render.hpp"

#include <atomic>
#include <chrono>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <utility>

#include "web_io.hpp"
#include "btlog.h"

#ifdef BT_WEB
#include <emscripten/console.h>
#include <emscripten/em_asm.h>
#include <emscripten/html5.h>
#include <emscripten/proxying.h>
#include <emscripten/threading.h>
#endif

extern "C" {
#include "bt_frame.h"
#include "bt_gfx.h"
#include "bt_record.h"
#include "texpack.h"
#include "btmesh_cache.h"   /* phase C (C5): load_meshpack */
}

// DEC-112/122: capture hooks save display lists and VI updates for replay.
extern "C" void bt_capture_dl(const OSTask* task);
extern "C" void bt_capture_vi(uint64_t vi);
#ifdef BT_WEB
/* DEC-130: main.cpp's web capture. 1: this VI is in a capture, so keep a copy
 * of the canvas if it presents; 2: also the capture's last VI, so save the
 * newest copy as page.png. 0: no capture. */
extern "C" int bt_web_capture_shot(uint64_t vi, char* cap, size_t size);
#endif

namespace btweb {
namespace {

static void renderer_print(const char* fmt, ...) {
    char line[1024];
    va_list ap;
    va_start(ap, fmt);
    std::vsnprintf(line, sizeof(line), fmt, ap);
    va_end(ap);
    size_t length = std::strlen(line);
    while (length > 0 && (line[length - 1] == '\n' || line[length - 1] == '\r')) {
        line[--length] = '\0';
    }
#ifdef BT_WEB
    emscripten_out(line);
#else
    std::printf("%s\n", line);
    std::fflush(stdout);
#endif
}

constexpr int kFrameWidth = 304;
constexpr int kFrameHeight = 228;
constexpr uint32_t kRdramSize = 0x00800000u;
std::atomic<uint64_t> g_tasks{0}, g_tris{0}, g_errors{0};
/* DEC-112: GBI FILLRECTs and marker-drawn fills, summed over the run. */
std::atomic<uint64_t> g_fillrects{0}, g_hostFills{0};
/* Phase C: mesh markers the frame path saw, drew from a converted mesh, and
 * left to the original G_DL (BtFrameStats meshMarkers/meshDraws/meshMisses). */
std::atomic<uint64_t> g_meshMarkers{0}, g_meshDraws{0}, g_meshMisses{0};
std::atomic<bool> g_backend_ready{false};
/* DEC-117: how long send_dl (the synchronous proxy to the main thread) and
 * update_screen (the present) take. Microseconds are kept in integers so the
 * counters can be atomics. send_dl samples come from the gfx thread and
 * present samples from the main thread; the frame line resets both windows. */
std::atomic<uint64_t> g_send_n{0}, g_send_us_sum{0}, g_send_us_max{0};
std::atomic<uint64_t> g_update_n{0}, g_update_us_sum{0}, g_update_us_max{0};
/* DEC-117: VIs dropped because the previous present was still queued. Counted
 * here, not in web_io.cpp's Stats, so the Node target (which does not compile
 * web_io.cpp) links as well. */
std::atomic<uint32_t> g_presents_dropped{0};

static double now_ms() {
#ifdef BT_WEB
    return emscripten_get_now();
#else
    using clock = std::chrono::steady_clock;
    return std::chrono::duration<double, std::milli>(clock::now().time_since_epoch()).count();
#endif
}

/* DEC-120: one btlog line the first time a display list is drawn and one the
 * first time a present runs, so the ring (and Node stderr) shows them early. */
std::atomic<bool> g_first_send_dl_logged{false};
std::atomic<bool> g_first_present_logged{false};

static void log_first_send_dl() {
    if (!g_first_send_dl_logged.exchange(true, std::memory_order_relaxed)) {
        btlog("[bt-render] first send_dl: drawing\n");
    }
}

static void log_first_present() {
    if (!g_first_present_logged.exchange(true, std::memory_order_relaxed)) {
        btlog("[bt-render] first present\n");
    }
}

static void add_sample(std::atomic<uint64_t>& n, std::atomic<uint64_t>& sum,
                       std::atomic<uint64_t>& maxv, double ms) {
    const uint64_t us = ms > 0.0 ? (uint64_t)(ms * 1000.0) : 0;
    n.fetch_add(1, std::memory_order_relaxed);
    sum.fetch_add(us, std::memory_order_relaxed);
    uint64_t prev = maxv.load(std::memory_order_relaxed);
    while (us > prev && !maxv.compare_exchange_weak(prev, us)) {
    }
}
#ifdef BT_WEB
/* The page's Module.arguments, kept so load_texpack can find --texpack=.
 * Set by set_program_args from web_io.cpp's parse_args, which runs before the
 * renderer is created. */
int g_argc = 0;
char** g_argv = nullptr;
#endif

/* DEC-117: the renderer's fine-grained end-frame phases (codes from 100,
 * bt_frame.h) go into the same btlog phase the page's worker watches, so a
 * stalled MAIN STALLED line names the exact call instead of the whole
 * FRAME_END_FRAME window. */
static void phase_hook(int code, uint32_t arg) { btlog_set_phase(code, arg); }

class BtRendererContext final : public ultramodern::renderer::RendererContext {
public:
    explicit BtRendererContext(uint8_t* rdram) : rdram_(rdram) {
        chosen_api = ultramodern::renderer::GraphicsApi::OpenGLES;
        setup_result = ultramodern::renderer::SetupResult::Success;
        bt_frame_set_phase_hook(phase_hook);
#ifdef BT_WEB
        on_main_thread([&] { initialize_backend(); });
#else
        renderer_print("[bt-render] no WebGL backend in Node; decoding tasks only");
#endif
        // DEC-114: the internal resolution scale (1..4) comes from ?scale=N on
        // the page or BT_SCALE under Node (read and clamped in main.cpp).
        const int scale = btweb::render_scale();
        renderer_print("[bt-render] internal resolution scale: %d (N64 frame %dx%d)",
            scale, kFrameWidth, kFrameHeight);
        const BtFrameDesc frame = { rdram_, kRdramSize, 1, kFrameWidth, kFrameHeight, scale };
        frame_ready_ = bt_frame_init(&frame) == 0;
        if (!frame_ready_) renderer_print("[bt-render] bt_frame_init failed");
        load_texpack();
    }

    ~BtRendererContext() override { shutdown(); }

    bool valid() override { return true; }
    bool update_config(const ultramodern::renderer::GraphicsConfig&,
                       const ultramodern::renderer::GraphicsConfig&) override { return true; }
    void enable_instant_present() override {}

    void send_dl(const OSTask* task) override {
        /* DEC-117: time the whole call (the synchronous proxy and the decode),
         * so the frame line says what the gfx thread waited for. The timer wraps
         * the body, not only the proxy: under Node there is no proxy and the
         * decode is the work. */
        const double t0 = now_ms();
        if (task != nullptr && task->t.type == 1 && frame_ready_) {
            bt_capture_dl(task);          /* DEC-112/122: save the list with its markers */
            /* DEC-117: the frame-open check moved inside draw_task. update_screen
             * is asynchronous now, so a present queued at the previous VI may
             * still be waiting on the main thread when this runs; only the main
             * thread, in queue order, knows whether the frame is open. */
            auto draw_task = [&] {
                btlog_set_phase(BTPH_SEND_DL_BEGIN, 0);
                log_first_send_dl();
                if (backend_ready_ && !gfx_frame_open_.load(std::memory_order_relaxed)) {
                    btlog_set_phase(BTPH_FRAME_BEGIN, 0);
                    bt_frame_begin(kFrameWidth, kFrameHeight, 0);
                    gfx_frame_open_.store(true, std::memory_order_relaxed);
                }
                BtFrameStats stats{};
                const int rc = bt_frame_draw_task(task->t.data_ptr, &stats);
                const uint64_t tasks = ++g_tasks;
                const uint64_t tris = g_tris.fetch_add(stats.tris) + stats.tris;
                const uint64_t errors = g_errors.fetch_add(stats.errors + (rc < 0 ? 1u : 0u)) + stats.errors + (rc < 0 ? 1u : 0u);
                /* DEC-112: fills on the GBI path and fills from markers, for the
                 * run logs (fillrects off == fillrects + hostFills on). */
                g_fillrects.fetch_add(stats.fillrects, std::memory_order_relaxed);
                g_hostFills.fetch_add(stats.hostFills, std::memory_order_relaxed);
                g_meshMarkers.fetch_add(stats.meshMarkers, std::memory_order_relaxed);
                g_meshDraws.fetch_add(stats.meshDraws, std::memory_order_relaxed);
                g_meshMisses.fetch_add(stats.meshMisses, std::memory_order_relaxed);
                if ((tasks % 300) == 0) {
                    renderer_print("[bt-render] tasks=%llu tris=%llu errors=%llu",
                        (unsigned long long)tasks, (unsigned long long)tris, (unsigned long long)errors);
                    btlog("[bt-render] tasks=%llu tris=%llu errors=%llu\n",
                        (unsigned long long)tasks, (unsigned long long)tris, (unsigned long long)errors);
                }
                btlog_set_phase(BTPH_SEND_DL_END, 0);
            };
#ifdef BT_WEB
            if (backend_ready_) on_main_thread(draw_task);
            else draw_task();
#else
            draw_task();
#endif
        }
        btweb::record_send_dl_ms(now_ms() - t0);
    }

    void send_dummy_workload(uint32_t) override {}

    void update_screen() override {
        /* DEC-106: ultramodern sets ViRegs just before this call (events.cpp:413)
         * and get_vi_regs returns those same regs (events.cpp:145). The value is
         * the raw VI_ORIGIN; bt_frame treats 0 as "VI not set up" and presents
         * the last screen buffer (frame_rdp.c:427), so the call is harmless
         * before the first VI swap. */
        const uint32_t vi_origin = ultramodern::renderer::get_vi_regs()->VI_ORIGIN_REG;
        const uint64_t frame = frames_ + 1;
#ifdef BT_WEB
        /* DEC-130: is this VI in an F9 capture, or its last VI? */
        char shot_cap[64];
        const int shot = bt_web_capture_shot(frame, shot_cap, sizeof(shot_cap));
#endif
        if (backend_ready_ && gfx_frame_open_.load(std::memory_order_relaxed)) {
#ifdef BT_WEB
            on_main_thread([&] {
                if (frame_ready_) {
                    btlog_set_phase(BTPH_FRAME_END_FRAME, (uint32_t)frame);
                    note_vi_origin(vi_origin, frame);
                    bt_frame_end_frame();
                }
                bt_frame_end();
                /* DEC-117: present into the real canvas. At ?scale=N the page
                 * makes the backing store 640*N x 480*N (web/index.html), so
                 * this is where the scaled frame reaches the canvas. */
                btlog_set_phase(BTPH_PRESENT_BEGIN, (uint32_t)frame);
                log_first_present();
                int cw = 640, ch = 480;
                emscripten_get_canvas_element_size("#canvas", &cw, &ch);
                bt_present(cw > 0 ? cw : 640, ch > 0 ? ch : 480);
                /* DEC-130: keep a copy of what the canvas shows now. The
                 * WebGL drawing buffer is only readable in the task that drew
                 * it, and toBlob copies the canvas when it is called. */
                if (shot != 0) {
                    EM_ASM({ if (Module['btCaptureCanvas']) Module['btCaptureCanvas'](UTF8ToString($0)); },
                           shot_cap);
                }
                btlog_set_phase(BTPH_PRESENT_END, (uint32_t)frame);
                gfx_frame_open_.store(false, std::memory_order_relaxed);
            });
#else
            if (frame_ready_) {
                btlog_set_phase(BTPH_FRAME_END_FRAME, (uint32_t)frame);
                note_vi_origin(vi_origin, frame);
                bt_frame_end_frame();
            }
            bt_frame_end();
            gfx_frame_open_.store(false, std::memory_order_relaxed);
#endif
        }
        else if (frame_ready_) {
#ifdef BT_WEB
            on_main_thread([&] {
                btlog_set_phase(BTPH_FRAME_END_FRAME, (uint32_t)frame);
                note_vi_origin(vi_origin, frame);
                bt_frame_end_frame();
            });
#else
            btlog_set_phase(BTPH_FRAME_END_FRAME, (uint32_t)frame);
            note_vi_origin(vi_origin, frame);
            bt_frame_end_frame();
#endif
        }
#ifdef BT_WEB
        /* DEC-130: the capture's last VI. Save the newest copy of the canvas:
         * that is what the canvas shows at this VI, also when this VI had no
         * new frame (the canvas then still shows the earlier present). */
        if (shot == 2 && backend_ready_) {
            on_main_thread([&] {
                EM_ASM({ if (Module['btCaptureCanvasSave']) Module['btCaptureCanvasSave'](UTF8ToString($0)); },
                       shot_cap);
            });
        }
#endif
        bt_capture_vi(frame);          /* DEC-112/122: same count as the stub's */
        ++frames_;
        if ((frames_ % 60) == 0) {
            uint64_t tasks, tris, errors, fillrects, hostFills;
            char line[512];
            int n;
            bt_renderer_frame_stats(tasks, tris, errors, fillrects, hostFills);
            /* DEC-117: take the timing windows for the last 60 frames and
             * start new ones, so each line reports its own second. */
            const uint64_t send_n = g_send_n.exchange(0, std::memory_order_relaxed);
            const uint64_t send_sum = g_send_us_sum.exchange(0, std::memory_order_relaxed);
            const uint64_t send_max = g_send_us_max.exchange(0, std::memory_order_relaxed);
            const uint64_t upd_n = g_update_n.exchange(0, std::memory_order_relaxed);
            const uint64_t upd_sum = g_update_us_sum.exchange(0, std::memory_order_relaxed);
            const uint64_t upd_max = g_update_us_max.exchange(0, std::memory_order_relaxed);
            const uint32_t dropped = g_presents_dropped.exchange(0, std::memory_order_relaxed);
            /* DEC-120: build the line once, then write it to stdout and to the
             * btlog ring (the page's worker posts the ring to the server). */
            n = snprintf(line, sizeof(line),
                "[bt-render] frame=%llu tasks=%llu tris=%llu errors=%llu",
                (unsigned long long)frames_, (unsigned long long)tasks,
                (unsigned long long)tris, (unsigned long long)errors);
            n += snprintf(line + (n > 0 ? n : 0), sizeof(line) - (size_t)(n > 0 ? n : 0),
                " senddl-ms=%.1f/%.1f update-ms=%.1f/%.1f presented=%llu dropped=%u",
                send_n ? (double)send_sum / (1000.0 * (double)send_n) : 0.0,
                (double)send_max / 1000.0,
                upd_n ? (double)upd_sum / (1000.0 * (double)upd_n) : 0.0,
                (double)upd_max / 1000.0,
                (unsigned long long)upd_n, dropped);
            /* DEC-112: fills only appear in the line when there are some, so a
             * run without fills logs as it did before. */
            if (fillrects != 0 || hostFills != 0) {
                n += snprintf(line + (n > 0 ? n : 0), sizeof(line) - (size_t)(n > 0 ? n : 0),
                    " fillrects=%llu hostFills=%llu",
                    (unsigned long long)fillrects, (unsigned long long)hostFills);
            }
            /* Phase C: the mesh counts appear once a run sees mesh markers. */
            if (g_meshMarkers.load(std::memory_order_relaxed) != 0) {
                n += snprintf(line + (n > 0 ? n : 0), sizeof(line) - (size_t)(n > 0 ? n : 0),
                    " meshMarkers=%llu meshDraws=%llu meshMisses=%llu",
                    (unsigned long long)g_meshMarkers.load(std::memory_order_relaxed),
                    (unsigned long long)g_meshDraws.load(std::memory_order_relaxed),
                    (unsigned long long)g_meshMisses.load(std::memory_order_relaxed));
            }
            /* DEC-112: the record ring's health as soon as a run pushes records
             * or fails to serve one (a timed-out run never reaches the exit
             * line, so these are read here). */
            if (bt_phaseb_pushes() != 0 || bt_record_errors() != 0) {
                n += snprintf(line + (n > 0 ? n : 0), sizeof(line) - (size_t)(n > 0 ? n : 0),
                    " pushes=%llu record-errors=%u",
                    (unsigned long long)bt_phaseb_pushes(),
                    (unsigned)bt_record_errors());
            }
            /* DEC-115: with no pack loaded nothing about packs appears, so a
             * run without BT_TEXPACK / --texpack logs as it did before. */
            if (bt_texpack_active()) {
                const BtTexpackStats ts = bt_texpack_stats();
                n += snprintf(line + (n > 0 ? n : 0), sizeof(line) - (size_t)(n > 0 ? n : 0),
                    " texpack-hits=%ld texpack-misses=%ld texpack-decoded=%ld",
                    ts.hits, ts.misses, ts.decoded);
            }
            renderer_print("%s", line);
            btlog("%s\n", line);
        }
    }

    void shutdown() override {
        if (frame_ready_) {
            bt_frame_shutdown();
            frame_ready_ = false;
        }
        /* DEC-115: the pack's counters, printed once at exit and only when a
         * pack was loaded (bt_view/bt_replay print the same line). */
        if (bt_texpack_active()) {
            const BtTexpackStats ts = bt_texpack_stats();
            renderer_print("[bt-render] texpack entries=%d hits=%ld misses=%ld decoded=%ld bad-png=%ld",
                ts.entries, ts.hits, ts.misses, ts.decoded, ts.badPng);
        }
        if (backend_ready_) {
#ifdef BT_WEB
            on_main_thread([&] { bt_shutdown(); });
#else
            bt_shutdown();
#endif
            backend_ready_ = false;
            g_backend_ready.store(false);
        }
    }

    uint32_t get_display_framerate() const override { return 60; }
    float get_resolution_scale() const override { return 1.0f; }

private:
    /* DEC-106: tell bt_frame which buffer the VI shows, just before presenting.
     * Called on the thread that runs bt_frame_end_frame so the origin and the
     * present see the same state. */
    static void note_vi_origin(uint32_t origin, uint64_t frame) {
        bt_frame_set_vi_origin(origin);
        if ((frame % 600) == 0) {
            renderer_print("[bt-render] frame=%llu vi_origin=0x%08X",
                (unsigned long long)frame, (unsigned)origin);
        }
    }

    /* DEC-115: load the replacement texture pack (DEC-107) after bt_frame_init.
     * Node reads BT_TEXPACK from the environment through NODEFS (the pack lives
     * on the host file system, like the ROM at /rom); the web build reads the
     * --texpack= argument, which the page passes after it fetched the pack into
     * MEMFS at /texpack (web/index.html, web_pre.js). A pack that will not load
     * is reported once and ignored: the run draws the originals. */
    void load_texpack() {
        const char* dir = nullptr;
#ifdef BT_WEB
        for (int i = 0; i < g_argc && dir == nullptr; i++) {
            const char* arg = g_argv[i];
            if (std::strncmp(arg, "--texpack=", 10) == 0 && arg[10] != '\0') dir = arg + 10;
        }
#else
        dir = std::getenv("BT_TEXPACK");
#endif
        if (dir == nullptr || dir[0] == '\0') return;
        /* DEC-120: the phase marks the pack load, the one main-thread task that
         * can take seconds and has no counter of its own. */
        btlog_set_phase(BTPH_TEXPACK_LOAD, 0);
        if (bt_texpack_load(dir) == 0) {
            const BtTexpackStats ts = bt_texpack_stats();
            renderer_print("[bt-render] texpack loaded entries=%d from %s", ts.entries, dir);
            btlog("[bt-render] texpack loaded entries=%d from %s\n", ts.entries, dir);
        } else {
            renderer_print("[bt-render] warning: texpack %s: %s (using the original textures)",
                dir, bt_texpack_error());
            btlog("[bt-render] warning: texpack %s: %s (using the original textures)\n",
                dir, bt_texpack_error());
        }
        btlog_set_phase(BTPH_IDLE, 0);
    }

#ifdef BT_WEB
    template <typename F>
    static void run_on_main(void* arg) { (*static_cast<F*>(arg))(); }

    template <typename F>
    static void on_main_thread(F&& f) {
        if (emscripten_is_main_browser_thread()) {
            f();
            return;
        }
        auto fn = std::forward<F>(f);
        if (!emscripten_proxy_sync(emscripten_proxy_get_system_queue(),
                emscripten_main_runtime_thread_id(), run_on_main<decltype(fn)>, &fn)) {
            renderer_print("[bt-render] could not run a call on the browser main thread");
        }
    }

    void initialize_backend() {
        EmscriptenWebGLContextAttributes attributes;
        emscripten_webgl_init_context_attributes(&attributes);
        attributes.majorVersion = 2;
        attributes.minorVersion = 0;
        attributes.alpha = 0;
        attributes.depth = 1;
        attributes.stencil = 0;
        attributes.antialias = 0;
        attributes.enableExtensionsByDefault = 1;
        attributes.proxyContextToMainThread = EMSCRIPTEN_WEBGL_CONTEXT_PROXY_DISALLOW;
        attributes.renderViaOffscreenBackBuffer = 0;
        const EMSCRIPTEN_WEBGL_CONTEXT_HANDLE context = emscripten_webgl_create_context("#canvas", &attributes);
        if (context <= 0) {
            renderer_print("[bt-render] WebGL2 context creation failed: %d; decoding tasks without drawing", (int)context);
            return;
        }
        if (emscripten_webgl_make_context_current(context) != EMSCRIPTEN_RESULT_SUCCESS) {
            renderer_print("[bt-render] could not make WebGL2 context current; decoding tasks without drawing");
            return;
        }
        const BtInitDesc init = { kFrameWidth, kFrameHeight, btweb::render_scale(), nullptr };
        backend_ready_ = bt_init(&init) == 0;
        g_backend_ready.store(backend_ready_);
        if (!backend_ready_) renderer_print("[bt-render] bt_init failed; decoding tasks without drawing");
    }
#endif

    uint8_t* rdram_;
    bool backend_ready_ = false;
    bool frame_ready_ = false;
    std::atomic<bool> gfx_frame_open_{false};
    uint64_t frames_ = 0;
};

} // namespace

// DEC-114: the scale lives here (not in web_io.cpp) because the Node target
// compiles this file but not web_io.cpp. main.cpp reads BT_SCALE and --scale=
// and stores the value through set_render_scale; the renderer prints it again
// at init.
static int g_render_scale = 1;

int btweb::render_scale() {
    return g_render_scale;
}

void btweb::set_render_scale(int scale) {
    g_render_scale = scale < 1 ? 1 : (scale > 4 ? 4 : scale);
}

// Phase C (C5): the converted mesh pack (C4), for every renderer: main() calls
// this once before the game starts, so the mesh cache is filled whether or not
// the bt renderer is selected. Node reads BT_MESHPACK (pre.js mounts the host
// folder at /meshpack); the page passes --meshpack= after it fetched the pack
// into MEMFS (set_program_args runs before main reaches this point). The
// folder that will not load logs meshes=0 and the run decodes as before.
void btweb::load_meshpack() {
    const char* dir = nullptr;
#ifdef BT_WEB
    for (int i = 0; i < g_argc && dir == nullptr; i++) {
        const char* arg = g_argv[i];
        if (std::strncmp(arg, "--meshpack=", 11) == 0 && arg[11] != '\0') dir = arg + 11;
    }
#else
    dir = std::getenv("BT_MESHPACK");
#endif
    if (dir == nullptr || dir[0] == '\0') return;
    const int meshes = btmesh_cache_load_dir(dir);
    renderer_print("[bt-render] meshpack loaded meshes=%d from %s", meshes, dir);
    btlog("[bt-render] meshpack loaded meshes=%d from %s\n", meshes, dir);
}

std::unique_ptr<ultramodern::renderer::RendererContext> create_bt_renderer_context(
    uint8_t* rdram, ultramodern::renderer::WindowHandle) {
    return std::make_unique<BtRendererContext>(rdram);
}

bool bt_renderer_backend_ready() { return g_backend_ready.load(); }

#ifdef BT_WEB
void set_program_args(int argc, char** argv) {
    g_argc = argc;
    g_argv = argv;
}

bool has_arg(const char* name) {
    for (int i = 0; i < g_argc; i++) {
        if (std::strcmp(g_argv[i], name) == 0) return true;
    }
    return false;
}
#endif

void bt_renderer_frame_stats(uint64_t& tasks, uint64_t& tris, uint64_t& errors,
                             uint64_t& fillrects, uint64_t& hostFills) {
    tasks = g_tasks.load();
    tris = g_tris.load();
    errors = g_errors.load();
    fillrects = g_fillrects.load(std::memory_order_relaxed);
    hostFills = g_hostFills.load(std::memory_order_relaxed);
}

/* DEC-117: the send_dl sample is taken inside BtRendererContext::send_dl; the
 * present sample comes from web_io.cpp's asynchronous update_screen. */
void record_send_dl_ms(double ms) {
    add_sample(g_send_n, g_send_us_sum, g_send_us_max, ms);
}

void record_update_ms(double ms) {
    add_sample(g_update_n, g_update_us_sum, g_update_us_max, ms);
}

void record_present_dropped() {
    g_presents_dropped.fetch_add(1, std::memory_order_relaxed);
}

} // namespace btweb
