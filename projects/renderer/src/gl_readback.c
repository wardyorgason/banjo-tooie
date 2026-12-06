/*
 * gl_readback.c: offscreen sokol_gfx render target with RGBA8 readback.
 *
 * See gl_readback.h for why this exists.
 */
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

/*
 * Same GL include recipe as tools/bt_smoke.c: there are no GL headers in WSL,
 * so pull in the vendored glcorearb.h and tell sokol not to include <GL/gl.h>.
 */
#include "sokol_gl_backend.h"

#include "sokol_gfx.h"
#include "gl_readback.h"

#if !defined(SOKOL_GLCORE) && !defined(SOKOL_GLES3)
#error "gl_readback requires the sokol GL backend (SOKOL_GLCORE or SOKOL_GLES3)"
#endif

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
    if (!t || !t->ready || !rgba8_out) {
        return -1;
    }

    /* Ask sokol for the backing GL texture of the colour image. A render-target
     * image has one slot. */
    sg_gl_image_info info = sg_gl_query_image_info(t->color);
    GLuint tex = info.tex[0];
    if (tex == 0) {
        fprintf(stderr, "bt_gl_target_read: sokol returned no GL texture\n");
        return -1;
    }

    GLint prev_read_fbo = 0;
    GLint prev_draw_fbo = 0;
    glGetIntegerv(GL_READ_FRAMEBUFFER_BINDING, &prev_read_fbo);
    glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING, &prev_draw_fbo);

    GLuint fbo = 0;
    glGenFramebuffers(1, &fbo);
    glBindFramebuffer(GL_READ_FRAMEBUFFER, fbo);
    glFramebufferTexture2D(GL_READ_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, tex, 0);
    GLenum status = glCheckFramebufferStatus(GL_READ_FRAMEBUFFER);
    if (status != GL_FRAMEBUFFER_COMPLETE) {
        fprintf(stderr, "bt_gl_target_read: read framebuffer incomplete (0x%04x)\n", (unsigned)status);
        glBindFramebuffer(GL_READ_FRAMEBUFFER, (GLuint)prev_read_fbo);
        glDeleteFramebuffers(1, &fbo);
        return -1;
    }

    /* Flip while reading: read bottom-up into a scratch buffer, then copy rows
     * top-down, so the output is top row first. */
    size_t row_bytes = (size_t)t->w * 4;
    uint8_t *scratch = (uint8_t *)malloc(row_bytes * (size_t)t->h);
    if (!scratch) {
        glBindFramebuffer(GL_READ_FRAMEBUFFER, (GLuint)prev_read_fbo);
        glDeleteFramebuffers(1, &fbo);
        return -1;
    }
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    glReadPixels(0, 0, t->w, t->h, GL_RGBA, GL_UNSIGNED_BYTE, scratch);
    GLenum err = glGetError();
    if (err != GL_NO_ERROR) {
        fprintf(stderr, "bt_gl_target_read: glReadPixels error 0x%04x\n", (unsigned)err);
        free(scratch);
        glBindFramebuffer(GL_READ_FRAMEBUFFER, (GLuint)prev_read_fbo);
        glDeleteFramebuffers(1, &fbo);
        return -1;
    }

    uint8_t *out = (uint8_t *)rgba8_out;
    for (int y = 0; y < t->h; y++) {
        memcpy(out + (size_t)y * row_bytes,
               scratch + (size_t)(t->h - 1 - y) * row_bytes,
               row_bytes);
    }
    free(scratch);

    glBindFramebuffer(GL_READ_FRAMEBUFFER, (GLuint)prev_read_fbo);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, (GLuint)prev_draw_fbo);
    glDeleteFramebuffers(1, &fbo);

    /* We touched GL state behind sokol's back; tell it its cache is stale. */
    sg_reset_state_cache();
    return 0;
}
