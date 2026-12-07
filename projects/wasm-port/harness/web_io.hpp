// Browser-side I/O for the bt_web build (web_io.cpp): page statistics, Web
// Audio output through a shared ring buffer, keyboard/gamepad input written by
// the page, and the renderer wrapper that runs GLideN64 on the browser main
// thread.
#pragma once

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <memory>

#include "ultramodern/ultramodern.hpp"

namespace btweb {

// Shared with the page (web/index.html reads it as a Uint32Array at the
// address announced by announce_to_page()).  Keep the field order: the page
// uses fixed indices.
struct Stats {
    std::atomic<uint32_t> magic;          // 0  'BTWS'
    std::atomic<uint32_t> version;        // 1
    std::atomic<uint32_t> display_lists;  // 2
    std::atomic<uint32_t> vi_frames;      // 3
    std::atomic<uint32_t> audio_samples;  // 4  low 32 bits
    std::atomic<uint32_t> audio_freq;     // 5  AI frequency set by the game
    std::atomic<uint32_t> game_threads;   // 6  game threads created
    std::atomic<uint32_t> renderer_state; // 7  0 none, 1 creating, 2 ok, 3 failed
    std::atomic<uint32_t> render_mode;    // 8  1 main thread, 2 proxied GL
    std::atomic<uint32_t> gfx_iterations; // 9
    std::atomic<uint32_t> memory_mb;      // 10 wasm memory size
    std::atomic<uint32_t> overlay_calls;  // 11 overlay syscalls dispatched
    std::atomic<uint32_t> main_started;   // 12 1 once main() ran
    // Frame diagnostics (gliden64_get_frame_stats), updated after each screen update.
    std::atomic<uint32_t> presents;       // 13 GLideN64 frames drawn to the default framebuffer and swapped
    std::atomic<uint32_t> render_calls;   // 14 renderBuffer calls
    std::atomic<uint32_t> render_black;   // 15 no VI update: cleared black
    std::atomic<uint32_t> render_nobuf;   // 16 no frame buffer at the VI origin
    std::atomic<uint32_t> render_badsize; // 17 buffer removed (source outside its texture)
    std::atomic<uint32_t> gl_errors;      // 18 GL errors seen at the probes
    std::atomic<uint32_t> gl_last_error;  // 19
    std::atomic<uint32_t> frame_hash;     // 20 hash of the default framebuffer (every 30 VI)
    std::atomic<uint32_t> frame_changes;  // 21 times the hash changed
    std::atomic<uint32_t> frame_nonblack; // 22 non-black share of the probed frame, 1/1000
    std::atomic<uint32_t> commits;        // 23 proxied frames committed to the canvas
    std::atomic<uint32_t> drawn_origin;   // 24 VI origin of the last drawn frame
    std::atomic<uint32_t> drawn_size;     // 25 its buffer width << 16 | height
    std::atomic<uint32_t> audio_peak;     // 26 game audio peak |sample| since the page last reset it
    std::atomic<uint32_t> origin_changes; // 27 VI origin changes seen at screen updates
    std::atomic<uint32_t> capture_request; // 28 page requests a capture at the next VI
};

extern Stats stats;

enum class RenderMode : uint32_t { Main = 1, Proxy = 2, Bt = 3 };

// Parses --render=main|proxy|bt from argv (the page passes Module.arguments).
// The --scale=N argument of DEC-114 is read in main.cpp, which both targets
// compile.
void parse_args(int argc, char** argv);
RenderMode render_mode();

// Tells the page where the shared blocks live (Module.btAttach on the main
// browser thread).
void announce_to_page();

// Queue one capture file to the page for an asynchronous POST on its main thread.
void capture_file(const char* cap, const char* file, const uint8_t* data, size_t size);
bool take_capture_request();
void finish_capture_file(const char* cap);

// Audio callbacks (ultramodern::audio_callbacks_t).
void queue_samples(int16_t* samples, size_t sample_count);
size_t get_frames_remaining();
void set_frequency(uint32_t freq);

// Input callbacks (ultramodern::input::callbacks_t).
void poll_input();
bool get_input(int controller, uint16_t* buttons, float* x, float* y);
void set_rumble(int controller, bool on);
ultramodern::input::connected_device_info_t get_connected_device_info(int controller);

// Wraps a renderer so that it is created and called on the browser main
// thread (each call is proxied synchronously from the runtime's gfx thread).
std::unique_ptr<ultramodern::renderer::RendererContext> create_on_main_thread(
    uint8_t* rdram, ultramodern::renderer::WindowHandle window_handle, bool developer_mode);

} // namespace btweb
