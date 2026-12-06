/*
 * bt_smoke: headless GL smoke test for the bt-render scaffold (task T1).
 *
 * Native: opens a surfaceless EGL context on Mesa, sets up sokol_gfx on it,
 * renders into an offscreen RGBA8 image (cleared to (32,64,128), one coloured
 * triangle), reads it back and writes a 320x240 PNG.
 *
 * Web: the same shader and pipeline, drawn to the canvas every animation frame.
 * The page web/smoke.html provides a canvas with id "canvas".
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

/*
 * There are no GL or EGL headers in WSL, so we use the vendored Khronos ones.
 * sokol_gl_backend.h selects the sokol GL backend and includes them.
 */
#include "sokol_gl_backend.h"

#include "sokol_gfx.h"
#include "sokol_log.h"
#define SOKOL_SHDC_IMPL
#include "smoke_shader.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#include "gl_readback.h"

#define SMOKE_W 320
#define SMOKE_H 240

static const uint8_t CLEAR_RGBA[4] = { 32, 64, 128, 255 };

typedef struct {
    sg_pipeline pip;
    sg_buffer vbuf;
    BtGlTarget target;
    int ready;
} SmokeGfx;

static SmokeGfx g_gfx;

static int smoke_gfx_init(void) {
    sg_setup(&(sg_desc){
        .logger.func = slog_func,
    });
    if (!sg_isvalid()) {
        fprintf(stderr, "bt_smoke: sg_setup failed\n");
        return -1;
    }

    /* Interleaved: vec2 pos, vec3 col.
     * Red at bottom-left, green at bottom-right, blue at the top. */
    const float verts[] = {
        /*  x      y      r     g     b   */
        -0.6f, -0.5f,  1.0f, 0.0f, 0.0f,
         0.6f, -0.5f,  0.0f, 1.0f, 0.0f,
         0.0f,  0.6f,  0.0f, 0.0f, 1.0f,
    };
    g_gfx.vbuf = sg_make_buffer(&(sg_buffer_desc){
        .data = SG_RANGE(verts),
        .label = "smoke-triangle",
    });
    g_gfx.pip = sg_make_pipeline(&(sg_pipeline_desc){
        .shader = sg_make_shader(smoke_shader_desc(sg_query_backend())),
        .layout = {
            .attrs = {
                [ATTR_smoke_pos].format = SG_VERTEXFORMAT_FLOAT2,
                [ATTR_smoke_col].format = SG_VERTEXFORMAT_FLOAT3,
            },
        },
        .primitive_type = SG_PRIMITIVETYPE_TRIANGLES,
        .depth = { .pixel_format = SG_PIXELFORMAT_DEPTH },
        .label = "smoke-pipeline",
    });
    if (sg_query_pipeline_state(g_gfx.pip) != SG_RESOURCESTATE_VALID) {
        fprintf(stderr, "bt_smoke: pipeline creation failed\n");
        return -1;
    }
#ifndef __EMSCRIPTEN__
    if (bt_gl_target_create(&g_gfx.target, SMOKE_W, SMOKE_H) != 0) {
        fprintf(stderr, "bt_smoke: render target creation failed\n");
        return -1;
    }
#endif
    g_gfx.ready = 1;
    return 0;
}

static void smoke_gfx_shutdown(void) {
    if (g_gfx.ready) {
#ifndef __EMSCRIPTEN__
        bt_gl_target_destroy(&g_gfx.target);
#endif
        sg_destroy_pipeline(g_gfx.pip);
        sg_destroy_buffer(g_gfx.vbuf);
        g_gfx.ready = 0;
    }
    sg_shutdown();
}

static void smoke_bind_and_draw(void) {
    sg_apply_pipeline(g_gfx.pip);
    sg_apply_bindings(&(sg_bindings){ .vertex_buffers[0] = g_gfx.vbuf });
    /* Identity MVP: NDC coordinates straight through. */
    vs_params_t vs_params;
    memset(&vs_params, 0, sizeof(vs_params));
    vs_params.mvp[0] = 1.0f;
    vs_params.mvp[5] = 1.0f;
    vs_params.mvp[10] = 1.0f;
    vs_params.mvp[15] = 1.0f;
    sg_apply_uniforms(UB_vs_params, &SG_RANGE(vs_params));
    sg_draw(0, 3, 1);
}

#ifdef __EMSCRIPTEN__

#include <emscripten.h>
#include <emscripten/html5.h>

/* Render one frame straight to the canvas each animation frame. */
static void smoke_frame(void) {
    if (!g_gfx.ready) {
        return;
    }
    int w = SMOKE_W, h = SMOKE_H;
    emscripten_get_canvas_element_size("#canvas", &w, &h);
    sg_begin_pass(&(sg_pass){
        .action = {
            .colors[0] = { .load_action = SG_LOADACTION_CLEAR,
                           .clear_value = { CLEAR_RGBA[0] / 255.0f,
                                            CLEAR_RGBA[1] / 255.0f,
                                            CLEAR_RGBA[2] / 255.0f, 1.0f } },
        },
        .swapchain = { .width = w, .height = h },
    });
    smoke_bind_and_draw();
    sg_end_pass();
    sg_commit();
}

EMSCRIPTEN_KEEPALIVE int bt_smoke_init(void) {
    EmscriptenWebGLContextAttributes attribs;
    EMSCRIPTEN_WEBGL_CONTEXT_HANDLE ctx;

    /* sokol_gfx does not make a WebGL context; without one GLctx is undefined
     * and the first GL call throws. Create and bind one on #canvas. */
    emscripten_webgl_init_context_attributes(&attribs);
    attribs.majorVersion = 2;
    attribs.minorVersion = 0;
    attribs.alpha = 0;
    attribs.antialias = 0;
    attribs.depth = 1;
    attribs.stencil = 1;
    ctx = emscripten_webgl_create_context("#canvas", &attribs);
    if (ctx <= 0) {
        fprintf(stderr, "bt_smoke: WebGL2 is not available\n");
        return -1;
    }
    if (emscripten_webgl_make_context_current(ctx) != EMSCRIPTEN_RESULT_SUCCESS) {
        fprintf(stderr, "bt_smoke: could not make the WebGL2 context current\n");
        return -1;
    }
    if (smoke_gfx_init() != 0) {
        return -1;
    }
    emscripten_set_main_loop(smoke_frame, 0, 1);
    return 0;
}

#else /* native */

#define EGL_EGLEXT_PROTOTYPES
#include <EGL/egl.h>
#include <EGL/eglplatform.h>

#define EGL_PLATFORM_SURFACELESS_MESA 0x31DD
#define EGL_PLATFORM_DEVICE_EXT       0x313F
#define EGL_PLATFORM_GBM_KHR          0x31D7

typedef EGLDisplay (*PFNEGLGETPLATFORMDISPLAYPROC_LOCAL)(EGLenum, void *, const EGLAttrib *);

/* Pick an EGL platform display. Honours $EGL_PLATFORM when set, and fails
 * loudly for an unknown value. Returns EGL_NO_DISPLAY on failure. */
static EGLDisplay open_display(void) {
    PFNEGLGETPLATFORMDISPLAYPROC_LOCAL get_platform_display =
        (PFNEGLGETPLATFORMDISPLAYPROC_LOCAL)eglGetProcAddress("eglGetPlatformDisplayEXT");
    if (!get_platform_display) {
        get_platform_display = (PFNEGLGETPLATFORMDISPLAYPROC_LOCAL)eglGetProcAddress("eglGetPlatformDisplay");
    }

    const char *env = getenv("EGL_PLATFORM");
    if (env && env[0]) {
        EGLenum plat;
        if (strcmp(env, "surfaceless") == 0) {
            plat = EGL_PLATFORM_SURFACELESS_MESA;
        } else if (strcmp(env, "gbm") == 0) {
            plat = EGL_PLATFORM_GBM_KHR;
        } else if (strcmp(env, "device") == 0) {
            plat = EGL_PLATFORM_DEVICE_EXT;
        } else {
            fprintf(stderr, "bt_smoke: unknown EGL_PLATFORM '%s' "
                            "(use surfaceless, gbm or device)\n", env);
            return EGL_NO_DISPLAY;
        }
        return get_platform_display ? get_platform_display(plat, NULL, NULL)
                                    : eglGetDisplay(EGL_DEFAULT_DISPLAY);
    }

    /* Default order: surfaceless (no window system), then the plain display. */
    if (get_platform_display) {
        EGLDisplay dpy = get_platform_display(EGL_PLATFORM_SURFACELESS_MESA, NULL, NULL);
        if (dpy != EGL_NO_DISPLAY) {
            return dpy;
        }
    }
    return eglGetDisplay(EGL_DEFAULT_DISPLAY);
}

int main(int argc, char **argv) {
    const char *out_path = (argc > 1) ? argv[1] : "smoke.png";
    const char *plat_name = getenv("EGL_PLATFORM") ? getenv("EGL_PLATFORM") : "default";

    EGLDisplay dpy = open_display();
    if (dpy == EGL_NO_DISPLAY) {
        fprintf(stderr, "bt_smoke: EGL could not open a display (EGL_PLATFORM=%s); "
                        "set EGL_PLATFORM to surfaceless, gbm or device\n", plat_name);
        return 2;
    }
    EGLint major = 0, minor = 0;
    if (!eglInitialize(dpy, &major, &minor)) {
        fprintf(stderr, "bt_smoke: eglInitialize failed (EGL error 0x%04x); EGL_PLATFORM=%s\n",
                (unsigned)eglGetError(), plat_name);
        return 3;
    }

    EGLint cfg_attribs[] = {
        EGL_SURFACE_TYPE, EGL_PBUFFER_BIT,
        EGL_RENDERABLE_TYPE, EGL_OPENGL_BIT,
        EGL_RED_SIZE, 8,
        EGL_GREEN_SIZE, 8,
        EGL_BLUE_SIZE, 8,
        EGL_ALPHA_SIZE, 8,
        EGL_DEPTH_SIZE, 24,
        EGL_NONE
    };
    EGLConfig cfg = NULL;
    EGLint n_cfg = 0;
    if (!eglChooseConfig(dpy, cfg_attribs, &cfg, 1, &n_cfg) || n_cfg < 1) {
        fprintf(stderr, "bt_smoke: eglChooseConfig found no OpenGL config (EGL error 0x%04x)\n",
                (unsigned)eglGetError());
        eglTerminate(dpy);
        return 4;
    }

    if (!eglBindAPI(EGL_OPENGL_API)) {
        fprintf(stderr, "bt_smoke: eglBindAPI(EGL_OPENGL_API) failed (EGL error 0x%04x)\n",
                (unsigned)eglGetError());
        eglTerminate(dpy);
        return 5;
    }

    EGLint ctx_attribs[] = {
        EGL_CONTEXT_MAJOR_VERSION, 3,
        EGL_CONTEXT_MINOR_VERSION, 3,
        EGL_CONTEXT_OPENGL_PROFILE_MASK, EGL_CONTEXT_OPENGL_CORE_PROFILE_BIT,
        EGL_NONE
    };
    EGLContext ctx = eglCreateContext(dpy, cfg, EGL_NO_CONTEXT, ctx_attribs);
    if (ctx == EGL_NO_CONTEXT) {
        fprintf(stderr, "bt_smoke: eglCreateContext failed (EGL error 0x%04x)\n",
                (unsigned)eglGetError());
        eglTerminate(dpy);
        return 6;
    }

    EGLint pb_attribs[] = {
        EGL_WIDTH, SMOKE_W,
        EGL_HEIGHT, SMOKE_H,
        EGL_NONE
    };
    EGLSurface surf = eglCreatePbufferSurface(dpy, cfg, pb_attribs);
    if (surf == EGL_NO_SURFACE) {
        fprintf(stderr, "bt_smoke: eglCreatePbufferSurface failed (EGL error 0x%04x)\n",
                (unsigned)eglGetError());
        eglDestroyContext(dpy, ctx);
        eglTerminate(dpy);
        return 7;
    }
    if (!eglMakeCurrent(dpy, surf, surf, ctx)) {
        fprintf(stderr, "bt_smoke: eglMakeCurrent failed (EGL error 0x%04x)\n",
                (unsigned)eglGetError());
        eglDestroySurface(dpy, surf);
        eglDestroyContext(dpy, ctx);
        eglTerminate(dpy);
        return 8;
    }

    printf("bt_smoke: EGL %d.%d on %s, GL %s\n", major, minor, plat_name,
           (const char *)glGetString(GL_VERSION));

    if (smoke_gfx_init() != 0) {
        fprintf(stderr, "bt_smoke: gfx init failed\n");
        eglMakeCurrent(dpy, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
        eglDestroySurface(dpy, surf);
        eglDestroyContext(dpy, ctx);
        eglTerminate(dpy);
        return 9;
    }

    bt_gl_target_begin(&g_gfx.target, CLEAR_RGBA);
    smoke_bind_and_draw();
    sg_end_pass();
    sg_commit();

    uint8_t *pixels = (uint8_t *)malloc((size_t)SMOKE_W * SMOKE_H * 4);
    if (!pixels) {
        fprintf(stderr, "bt_smoke: out of memory\n");
        return 11;
    }
    /* bt_gl_target_read returns top row first. */
    if (bt_gl_target_read(&g_gfx.target, pixels) != 0) {
        fprintf(stderr, "bt_smoke: readback failed\n");
        free(pixels);
        return 12;
    }

    const uint8_t *corner = pixels;
    const uint8_t *centre = pixels + ((size_t)(SMOKE_H / 2) * SMOKE_W + SMOKE_W / 2) * 4;
    printf("bt_smoke: corner (0,0) = (%d,%d,%d,%d)\n",
           corner[0], corner[1], corner[2], corner[3]);
    printf("bt_smoke: centre (%d,%d) = (%d,%d,%d,%d)\n",
           SMOKE_W / 2, SMOKE_H / 2, centre[0], centre[1], centre[2], centre[3]);

    if (!stbi_write_png(out_path, SMOKE_W, SMOKE_H, 4, pixels, SMOKE_W * 4)) {
        fprintf(stderr, "bt_smoke: stbi_write_png failed for %s\n", out_path);
        free(pixels);
        return 13;
    }
    printf("bt_smoke: wrote %s (%dx%d)\n", out_path, SMOKE_W, SMOKE_H);

    int corner_ok = abs(corner[0] - CLEAR_RGBA[0]) <= 2 &&
                    abs(corner[1] - CLEAR_RGBA[1]) <= 2 &&
                    abs(corner[2] - CLEAR_RGBA[2]) <= 2;
    int centre_ok = abs(centre[0] - CLEAR_RGBA[0]) > 2 ||
                    abs(centre[1] - CLEAR_RGBA[1]) > 2 ||
                    abs(centre[2] - CLEAR_RGBA[2]) > 2;

    if (!corner_ok) {
        fprintf(stderr, "bt_smoke: corner is not the clear colour (%d,%d,%d)\n",
                CLEAR_RGBA[0], CLEAR_RGBA[1], CLEAR_RGBA[2]);
    }
    if (!centre_ok) {
        fprintf(stderr, "bt_smoke: centre is still the clear colour (triangle not drawn)\n");
    }

    free(pixels);
    smoke_gfx_shutdown();

    eglMakeCurrent(dpy, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
    eglDestroySurface(dpy, surf);
    eglDestroyContext(dpy, ctx);
    eglTerminate(dpy);

    return (corner_ok && centre_ok) ? 0 : 1;
}

#endif /* __EMSCRIPTEN__ */
