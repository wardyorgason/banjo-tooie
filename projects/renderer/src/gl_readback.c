/*
 * gl_readback.c: offscreen sokol_gfx render target with RGBA8 readback.
 *
 * See gl_readback.h for why this exists. The same code serves the native
 * builds (GL core or, with BT_NATIVE_GLES3, GLES3 in EGL) and the browser
 * build (WebGL2, sokol GLES3): a colour image the RDP drew into is read back
 * with glReadPixels from our own framebuffer, so effects that sample a colour
 * image as a texture (DEC-130: the intro's I8 silhouette mask) work on the
 * page as they do in bt_replay.
 */
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

/*
 * Same GL include recipe as tools/bt_smoke.c: there are no GL headers in WSL,
 * so pull in the vendored glcorearb.h and tell sokol not to include <GL/gl.h>.
 * Emscripten ships the GLES3 headers (WebGL2) and sokol_impl.c uses them.
 */
#include "sokol_gl_backend.h"
#ifdef __EMSCRIPTEN__
#include <GLES3/gl3.h>
#include "bt_frame.h"
#endif

#include "sokol_gfx.h"
#include "gl_readback.h"

#if !defined(SOKOL_GLCORE) && !defined(SOKOL_GLES3)
#error "gl_readback requires the sokol GL backend (SOKOL_GLCORE or SOKOL_GLES3)"
#endif

/* DEC-117: on the page a stall inside the readback shows up as GL_READ_BEGIN
 * with no GL_READ_END. bt_phase lives in gfx_sokol.c, which bt_smoke (a native
 * user of this file) does not link, so the markers are web-only. */
#ifdef __EMSCRIPTEN__
#define BT_READ_PHASE(code) bt_phase((code), 0)
#else
#define BT_READ_PHASE(code) ((void)0)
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
        if (t->read_fbo != 0) {
            GLuint fbo = (GLuint)t->read_fbo;
            glDeleteFramebuffers(1, &fbo);
            sg_reset_state_cache();
        }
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

/* The target's read framebuffer, made on its first read and kept until
 * bt_gl_target_destroy: the colour image never changes for a target, so the
 * completeness check (a synchronous round trip in WebGL) runs once, not on
 * every read. Leaves it bound to GL_READ_FRAMEBUFFER. Returns 0 on success. */
static int bt_gl_target_read_fbo(BtGlTarget *t) {
    GLuint fbo = (GLuint)t->read_fbo;
    if (fbo != 0) {
        glBindFramebuffer(GL_READ_FRAMEBUFFER, fbo);
        return 0;
    }

    /* Ask sokol for the backing GL texture of the colour image. A render-target
     * image has one slot. */
    sg_gl_image_info info = sg_gl_query_image_info(t->color);
    GLuint tex = info.tex[0];
    if (tex == 0) {
        fprintf(stderr, "bt_gl_target_read: sokol returned no GL texture\n");
        return -1;
    }
    glGenFramebuffers(1, &fbo);
    glBindFramebuffer(GL_READ_FRAMEBUFFER, fbo);
    glFramebufferTexture2D(GL_READ_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, tex, 0);
    GLenum status = glCheckFramebufferStatus(GL_READ_FRAMEBUFFER);
    if (status != GL_FRAMEBUFFER_COMPLETE) {
        fprintf(stderr, "bt_gl_target_read: read framebuffer incomplete (0x%04x)\n", (unsigned)status);
        glDeleteFramebuffers(1, &fbo);
        return -1;
    }
    t->read_fbo = (unsigned)fbo;
    return 0;
}

int bt_gl_target_read(const BtGlTarget *ct, void *rgba8_out) {
    BtGlTarget *t = (BtGlTarget *)ct;   /* only read_fbo is cached on it */
    int rc = -1;
    if (!t || !t->ready || !rgba8_out) {
        return -1;
    }
    BT_READ_PHASE(BT_PHASE_GL_READ_BEGIN);

    GLint prev_read_fbo = 0;
    glGetIntegerv(GL_READ_FRAMEBUFFER_BINDING, &prev_read_fbo);

    if (bt_gl_target_read_fbo(t) == 0) {
        /* Read bottom-up straight into the output (WebGL2 and GLES3 always
         * accept RGBA/UNSIGNED_BYTE from an RGBA8 attachment), then flip the
         * rows in place so the output is top row first. */
        size_t row_bytes = (size_t)t->w * 4;
        uint8_t *out = (uint8_t *)rgba8_out;
        glPixelStorei(GL_PACK_ALIGNMENT, 1);
        glReadPixels(0, 0, t->w, t->h, GL_RGBA, GL_UNSIGNED_BYTE, out);
        GLenum err = glGetError();
        if (err != GL_NO_ERROR) {
            fprintf(stderr, "bt_gl_target_read: glReadPixels error 0x%04x\n", (unsigned)err);
        } else {
            uint8_t *tmp = (uint8_t *)malloc(row_bytes);
            if (tmp) {
                for (int y = 0; y < t->h / 2; y++) {
                    uint8_t *a = out + (size_t)y * row_bytes;
                    uint8_t *b = out + (size_t)(t->h - 1 - y) * row_bytes;
                    memcpy(tmp, a, row_bytes);
                    memcpy(a, b, row_bytes);
                    memcpy(b, tmp, row_bytes);
                }
                free(tmp);
                rc = 0;
            }
        }
    }

    glBindFramebuffer(GL_READ_FRAMEBUFFER, (GLuint)prev_read_fbo);
    /* We touched GL state behind sokol's back; tell it its cache is stale. */
    sg_reset_state_cache();
    BT_READ_PHASE(BT_PHASE_GL_READ_END);
    return rc;
}
