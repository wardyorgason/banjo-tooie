/*
 * gl_readback: an offscreen sokol_gfx render target that can be read back as
 * RGBA8 via the backend's native GL texture. Used by bt_smoke now, and by
 * bt_read_screen_rgba8 in later tasks.
 *
 * Why not read the default framebuffer: a pbuffer used for a surfaceless EGL
 * context is single-buffered, and what glReadPixels returns from it is not
 * reliable across drivers. Rendering into our own texture and reading that
 * texture through our own GL framebuffer is deterministic.
 *
 * Only the GL backend is supported (SOKOL_GLCORE / SOKOL_GLES3); that includes
 * the browser build (WebGL2), which compiles gl_readback_web.c, a shim over
 * gl_readback.c (DEC-130).
 */
#ifndef BTREND_GL_READBACK_H
#define BTREND_GL_READBACK_H

#include <stdint.h>
#include "sokol_gfx.h"

typedef struct {
    sg_image color;
    sg_view  color_att;
    sg_view  color_tex;
    sg_image depth;
    sg_view  depth_att;
    int w, h;
    int ready;
    unsigned read_fbo;   /* GL framebuffer for readback, made on first read */
} BtGlTarget;

/* Create a w x h RGBA8 colour image plus a depth image and the views for them. */
int  bt_gl_target_create(BtGlTarget *t, int w, int h);
void bt_gl_target_destroy(BtGlTarget *t);

/* Begin an offscreen pass that clears to rgba (RGBA8, 0-255) and targets t. */
void bt_gl_target_begin(const BtGlTarget *t, const uint8_t rgba[4]);

/* Read the colour image into rgba8_out, row-major, top row first. Call after
 * sg_end_pass() + sg_commit(). Returns 0 on success. */
int  bt_gl_target_read(const BtGlTarget *t, void *rgba8_out);

#endif /* BTREND_GL_READBACK_H */
