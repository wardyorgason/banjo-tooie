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
// True when the page passed the argument `name` exactly (e.g. "--phasec").
bool has_arg(const char* name);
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

// DEC-117: the timing fields of the "[bt-render] frame=" line. record_* takes
// one sample; the counts and the average/max are printed as senddl-ms=avg/max
// and update-ms=avg/max. update samples are recorded by web_io.cpp's
// MainThreadRenderer; send_dl times itself, so they also work under Node.
void record_send_dl_ms(double ms);
void record_update_ms(double ms);

// DEC-117: a VI was dropped because the previous present was still queued
// (web_io.cpp's asynchronous update_screen). The frame line prints and resets
// the count. Kept here because the Node target does not compile web_io.cpp.
void record_present_dropped();

// Phase C (C5): load the converted mesh pack once at startup, for every
// renderer (main() calls it before the game starts). The folder comes from
// --meshpack= on the page or BT_MESHPACK under Node (pre.js mounts the host
// folder at /meshpack), the same way load_texpack finds the texture pack.
// Logs "[bt-render] meshpack loaded meshes=N from DIR". Without a folder it
// does nothing and logs nothing.
void load_meshpack();

} // namespace btweb

// DEC-112: is phase B group `group` on for this run (in the list AND the bt
// renderer selected)? Defined in phaseb.cpp (C, so the file stays callable
// from C later).
extern "C" int bt_phaseb_enabled(const char* group);
// DEC-112: total records the replacements pushed this run (0 when no group is
// on). Defined in phaseb.cpp.
extern "C" uint64_t bt_phaseb_pushes(void);
// Phase C (C5): is the phase C path on for this run (BT_PHASEC=1, read once)?
// Defined in phaseb.cpp.
extern "C" int bt_phasec_enabled(void);
// Phase C (C5): mesh markers written, geo commands whose asset id did not
// resolve, and mesh records the ring refused. Defined in phaseb.cpp; all zero
// while phase C is off.
extern "C" uint64_t bt_phasec_markers(void);
extern "C" uint64_t bt_phasec_unresolved(void);
extern "C" uint64_t bt_phasec_push_fails(void);
