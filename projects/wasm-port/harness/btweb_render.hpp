// Port-side factory for the opt-in bt renderer.
#pragma once

#include <cstdint>
#include <memory>

#include "ultramodern/ultramodern.hpp"

namespace btweb {

std::unique_ptr<ultramodern::renderer::RendererContext> create_bt_renderer_context(
    uint8_t* rdram, ultramodern::renderer::WindowHandle window_handle);
bool bt_renderer_backend_ready();
void bt_renderer_frame_stats(uint64_t& tasks, uint64_t& tris, uint64_t& errors);
#ifdef BT_WEB
// DEC-115: the page's arguments, kept so the renderer can read --texpack=
// (set by web_io.cpp's parse_args before the renderer is created).
void set_program_args(int argc, char** argv);
#endif

// DEC-114: internal resolution scale of the bt renderer, 1..4. Default 1.
// The page passes ?scale=N (parsed into --scale=N); Node reads BT_SCALE.
// Values outside 1..4 clamp into the range. The definitions live in
// btweb_render.cpp, which both the bt and the bt_web target compile.
int render_scale();
void set_render_scale(int scale);

} // namespace btweb
