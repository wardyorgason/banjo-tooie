// Port-side factory for the opt-in bt renderer.
#pragma once

#include <cstdint>
#include <memory>

#include "ultramodern/ultramodern.hpp"

namespace btweb {

std::unique_ptr<ultramodern::renderer::RendererContext> create_bt_renderer_context(
    uint8_t* rdram, ultramodern::renderer::WindowHandle window_handle);
bool bt_renderer_backend_ready();
// DEC-112: fillrects/hostFills are the run totals of GBI FILLRECTs and of
// fills drawn from a BT_REC_FILL marker (phaseb.cpp's replacements).
void bt_renderer_frame_stats(uint64_t& tasks, uint64_t& tris, uint64_t& errors,
                             uint64_t& fillrects, uint64_t& hostFills);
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

// DEC-112: the phase B group list (BT_PHASEB under Node, --phaseb= from the
// page), stored by main() before the game starts; read once by
// bt_phaseb_enabled in phaseb.cpp.
void phaseb_set(const char* list);

} // namespace btweb

// DEC-112: is phase B group `group` on for this run (in the list AND the bt
// renderer selected)? Defined in phaseb.cpp (C, so the file stays callable
// from C later).
extern "C" int bt_phaseb_enabled(const char* group);
// DEC-112: total records the replacements pushed this run (0 when no group is
// on). Defined in phaseb.cpp.
extern "C" uint64_t bt_phaseb_pushes(void);
