/*
 * gl_readback_web.c: the BtGlTarget API for the browser build.
 *
 * The page draws straight to the canvas through bt_present(), so nothing is
 * read back: the offscreen target still exists because bt_gfx's implicit
 * screen target is an offscreen image on every platform, and bt_present()
 * needs its colour view to blit. Readback returns -1.
 */
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "sokol_gl_backend.h"

#include "sokol_gfx.h"
#include "bt_frame.h"
#include "gl_readback.h"

int bt_gl_target_create(BtGlTarget *t, int w, int h) {
    if (!t || w <= 0 || h <= 0) {
        return -1;
    }
    memset(t, 0, sizeof(*t));
    t->w = w;
    t->h = h;

    t->color = sg_make_image(&(sg_image_desc){
        .usage.color_attachment = true,
        .width = w,
        .height = h,
        .pixel_format = SG_PIXELFORMAT_RGBA8,
        .sample_count = 1,
        .label = "bt_target_color",
    });
    t->depth = sg_make_image(&(sg_image_desc){
        .usage.depth_stencil_attachment = true,
        .width = w,
        .height = h,
        .pixel_format = SG_PIXELFORMAT_DEPTH,
        .sample_count = 1,
        .label = "bt_target_depth",
    });
    if (sg_query_image_state(t->color) != SG_RESOURCESTATE_VALID ||
        sg_query_image_state(t->depth) != SG_RESOURCESTATE_VALID) {
        fprintf(stderr, "bt_gl_target: image creation failed\n");
        bt_gl_target_destroy(t);
        return -1;
    }

    t->color_att = sg_make_view(&(sg_view_desc){ .color_attachment.image = t->color });
    t->color_tex = sg_make_view(&(sg_view_desc){ .texture.image = t->color });
    t->depth_att = sg_make_view(&(sg_view_desc){ .depth_stencil_attachment.image = t->depth });
    if (sg_query_view_state(t->color_att) != SG_RESOURCESTATE_VALID ||
        sg_query_view_state(t->color_tex) != SG_RESOURCESTATE_VALID ||
        sg_query_view_state(t->depth_att) != SG_RESOURCESTATE_VALID) {
        fprintf(stderr, "bt_gl_target: view creation failed\n");
        bt_gl_target_destroy(t);
        return -1;
    }

    t->ready = 1;
    return 0;
}

void bt_gl_target_destroy(BtGlTarget *t) {
    if (!t) {
        return;
    }
    if (t->ready) {
        sg_destroy_view(t->color_att);
        sg_destroy_view(t->color_tex);
        sg_destroy_view(t->depth_att);
        sg_destroy_image(t->color);
        sg_destroy_image(t->depth);
    }
    memset(t, 0, sizeof(*t));
}

void bt_gl_target_begin(const BtGlTarget *t, const uint8_t rgba[4]) {
    sg_begin_pass(&(sg_pass){
        .action = {
            .colors[0] = {
                .load_action = SG_LOADACTION_CLEAR,
                .clear_value = { rgba[0] / 255.0f, rgba[1] / 255.0f,
                                 rgba[2] / 255.0f, rgba[3] / 255.0f },
            },
            .depth = { .load_action = SG_LOADACTION_CLEAR, .clear_value = 1.0f },
        },
        .attachments = {
            .colors[0] = t->color_att,
            .depth_stencil = t->depth_att,
        },
    });
}

int bt_gl_target_read(const BtGlTarget *t, void *rgba8_out) {
    int rc;
    (void)t;
    (void)rgba8_out;
    /* DEC-117: named like every other readback call, so a stall inside the
     * (native) readback path shows up as GL_READ_BEGIN with no GL_READ_END. */
    bt_phase(BT_PHASE_GL_READ_BEGIN, 0);
    /* The browser shows the frame through bt_present(); there is no readback. */
    rc = -1;
    bt_phase(BT_PHASE_GL_READ_END, 0);
    return rc;
}
