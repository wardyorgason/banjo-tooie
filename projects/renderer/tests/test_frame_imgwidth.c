/* test_frame_imgwidth: DEC-123 Fix B - the scissor maps 1:1 to the colour
 * image's width, so content reaches column 303 and the last row.
 *
 * The game's colour image is 304x228 inside the 320x240 frame, and gDP.scissor
 * (G_SETSCISSOR) is in colour-image pixels: GLideN64's updateScissor applies it
 * to the buffer 1:1 (buffer m_scale, GraphicsDrawer.cpp:195-214). The backend
 * scaled it against the FRAME width instead (refW = 320):
 *
 *     sw = 304 * t->w / 320 = 304 * 304 / 320 = 288
 *
 * so every draw was clipped at column 288 - the right-edge cut (and the same
 * 240-vs-height arithmetic is where the vertical side could go wrong). Fix B
 * passes the colour image's width as the reference everywhere (batch, fill,
 * texrect, scissor) and queues the reference the frame layer stored instead of
 * hardcoding G.frameW.
 *
 * The list: SETCIMG X width 304, SETSCISSOR (0,0)-(304,228) in 10.2, cycle
 * FILL, SETFILLCOLOR green, FILLRECT (0,0)-(303,227) - the whole colour image.
 * Checks, reading target X back at 304x240:
 *   - (303,227) green  -> content reaches column 303 AND the image's last row;
 *   - (288,100) green  -> past the old 288 clip;
 *   - (303,239) black  -> rows past the image's 228 stay outside the scissor.
 *
 * Needs EGL like test_frame_geom.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#include "sokol_gl_backend.h"

#define EGL_EGLEXT_PROTOTYPES
#include <EGL/egl.h>
#include <EGL/eglplatform.h>

#include "bt_gfx.h"
#include "bt_frame.h"
#include "frame_internal.h"

#define SCENE_W 320
#define SCENE_H 240
#define IMG_W   304
#define IMG_H   228
#define RAM_SIZE 4096

#define DL_AT     128
#define IMG_X     0x80000800u
#define GREEN_5551 0x000007C1u

static uint8_t ram[RAM_SIZE];
static int failures;

static void check(int ok, const char *name)
{
    printf("  %-64s %s\n", name, ok ? "ok" : "FAIL");
    if (!ok) {
        failures++;
    }
}

static void put32_be(unsigned at, uint32_t x)
{
    ram[at + 0] = (uint8_t)(x >> 24);
    ram[at + 1] = (uint8_t)(x >> 16);
    ram[at + 2] = (uint8_t)(x >> 8);
    ram[at + 3] = (uint8_t)x;
}

static void cmd(unsigned at, uint32_t w0, uint32_t w1)
{
    put32_be(at, w0);
    put32_be(at + 4, w1);
}

/* SETCIMG X, RGBA16, width 304 (w0 low 12 bits = 303); SETSCISSOR
 * (0,0)-(304,228) in 10.2 (x*4); cycle FILL; SETFILLCOLOR green; the
 * full-image FILLRECT (0,0)-(303,227). */
static void build(void)
{
    unsigned at = DL_AT;
    uint32_t lrx = (uint32_t)(IMG_W * 4), lry = (uint32_t)(IMG_H * 4);   /* 10.2 */
    uint32_t frLrx = (uint32_t)(IMG_W - 1), frLry = (uint32_t)(IMG_H - 1); /* pixels */

    memset(ram, 0, sizeof ram);
    cmd(at, 0xFF10012Fu, IMG_X);           at += 8;  /* SETCIMG X, RGBA16, 304 */
    cmd(at, 0xED000000u, (lrx << 12) | lry); at += 8; /* SETSCISSOR 10.2 */
    cmd(at, 0xE3000A01u, 0x00300000u);     at += 8;  /* SETOTHERMODE_H: cycle FILL */
    cmd(at, 0xF7000000u, GREEN_5551);      at += 8;  /* SETFILLCOLOR green */
    cmd(at, 0xF6000000u | (frLrx << 14) | (frLry << 2), 0);
    at += 8;                                       /* FILLRECT (0,0)-(303,227) */
    cmd(at, 0xDF000000u, 0u);               at += 8; /* ENDDL */
}

/* ------------------------------------------------------------- EGL setup --- */

#define EGL_PLATFORM_SURFACELESS_MESA 0x31DD

typedef EGLDisplay (*PFNEGLGETPLATFORMDISPLAYPROC_LOCAL)(EGLenum, void *, const EGLAttrib *);

typedef struct { EGLDisplay dpy; EGLContext ctx; EGLSurface surf; } EglCtx;

static int egl_open(EglCtx *e)
{
    PFNEGLGETPLATFORMDISPLAYPROC_LOCAL getpd =
        (PFNEGLGETPLATFORMDISPLAYPROC_LOCAL)eglGetProcAddress("eglGetPlatformDisplayEXT");
    EGLint major = 0, minor = 0, n_cfg = 0;
    EGLint cfg_attribs[] = {
        EGL_SURFACE_TYPE, EGL_PBUFFER_BIT,
        EGL_RENDERABLE_TYPE, EGL_OPENGL_BIT,
        EGL_RED_SIZE, 8, EGL_GREEN_SIZE, 8, EGL_BLUE_SIZE, 8, EGL_ALPHA_SIZE, 8,
        EGL_DEPTH_SIZE, 24, EGL_NONE
    };
    EGLConfig cfg = NULL;
    EGLint ctx_attribs[] = {
        EGL_CONTEXT_MAJOR_VERSION, 3, EGL_CONTEXT_MINOR_VERSION, 3,
        EGL_CONTEXT_OPENGL_PROFILE_MASK, EGL_CONTEXT_OPENGL_CORE_PROFILE_BIT, EGL_NONE
    };
    EGLint pb_attribs[] = { EGL_WIDTH, SCENE_W, EGL_HEIGHT, SCENE_H, EGL_NONE };

    e->dpy = EGL_NO_DISPLAY;
    e->ctx = EGL_NO_CONTEXT;
    e->surf = EGL_NO_SURFACE;
    if (!getpd) {
        getpd = (PFNEGLGETPLATFORMDISPLAYPROC_LOCAL)eglGetProcAddress("eglGetPlatformDisplay");
    }
    if (getpd) {
        e->dpy = getpd(EGL_PLATFORM_SURFACELESS_MESA, NULL, NULL);
    }
    if (e->dpy == EGL_NO_DISPLAY) {
        e->dpy = eglGetDisplay(EGL_DEFAULT_DISPLAY);
    }
    if (e->dpy == EGL_NO_DISPLAY || !eglInitialize(e->dpy, &major, &minor)) {
        fprintf(stderr, "test_frame_imgwidth: EGL display failed\n");
        return -1;
    }
    if (!eglChooseConfig(e->dpy, cfg_attribs, &cfg, 1, &n_cfg) || n_cfg < 1 ||
        !eglBindAPI(EGL_OPENGL_API)) {
        fprintf(stderr, "test_frame_imgwidth: EGL config failed\n");
        return -1;
    }
    e->ctx = eglCreateContext(e->dpy, cfg, EGL_NO_CONTEXT, ctx_attribs);
    e->surf = eglCreatePbufferSurface(e->dpy, cfg, pb_attribs);
    if (e->ctx == EGL_NO_CONTEXT || e->surf == EGL_NO_SURFACE ||
        !eglMakeCurrent(e->dpy, e->surf, e->surf, e->ctx)) {
        fprintf(stderr, "test_frame_imgwidth: EGL context failed\n");
        return -1;
    }
    return 0;
}

static void egl_close(EglCtx *e)
{
    if (e->dpy != EGL_NO_DISPLAY) {
        eglMakeCurrent(e->dpy, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
        if (e->surf != EGL_NO_SURFACE) eglDestroySurface(e->dpy, e->surf);
        if (e->ctx != EGL_NO_CONTEXT) eglDestroyContext(e->dpy, e->ctx);
        eglTerminate(e->dpy);
    }
}

/* ------------------------------------------------------------------ main --- */

int main(void)
{
    EglCtx egl;
    BtInitDesc init;
    BtFrameDesc desc;
    BtFrameStats st;
    uint8_t *px = NULL;
    const uint8_t *p;
    BtTarget target;
    int rc = 1;

    px = (uint8_t *)malloc((size_t)IMG_W * SCENE_H * 4);
    if (!px) {
        return 1;
    }
    memset(&egl, 0, sizeof egl);
    egl.dpy = EGL_NO_DISPLAY;
    egl.ctx = EGL_NO_CONTEXT;
    egl.surf = EGL_NO_SURFACE;
    if (egl_open(&egl) != 0) {
        egl_close(&egl);
        free(px);
        return 1;
    }
    memset(&init, 0, sizeof init);
    init.width = SCENE_W;
    init.height = SCENE_H;
    if (bt_init(&init) != 0) {
        fprintf(stderr, "test_frame_imgwidth: bt_init failed\n");
        egl_close(&egl);
        free(px);
        return 1;
    }

    build();
    memset(&desc, 0, sizeof desc);
    desc.rdram = ram;
    desc.rdramSize = sizeof ram;
    desc.wordSwapped = 0;
    desc.width = SCENE_W;
    desc.height = SCENE_H;
    if (bt_frame_init(&desc) != 0) {
        fprintf(stderr, "test_frame_imgwidth: bt_frame_init failed\n");
        goto out;
    }
    bt_frame_begin(SCENE_W, SCENE_H, 0);
    bt_clear((const uint8_t[4]){ 0, 0, 0, 255 }, 1, 1);
    memset(&st, 0, sizeof st);
    if (bt_frame_draw_task(0x80000000u + DL_AT, &st) != 0) {
        fprintf(stderr, "test_frame_imgwidth: display list failed\n");
        goto out;
    }
    bt_frame_end_frame();
    bt_target_bind((BtTarget){ 0 });
    bt_frame_end();

    target = frame_ctx()->rdpTargets[0];
    if (target.id == 0 ||
        bt_target_read_rgba8(target, px, IMG_W, SCENE_H) != 0) {
        fprintf(stderr, "test_frame_imgwidth: target read failed\n");
        goto out;
    }
    rc = 0;

    printf("DEC-123 Fix B: the scissor maps 1:1 to the colour image\n");
    check(st.fillrects == 1 && st.errors == 0, "one fillrect, no decode errors");

    p = px + ((size_t)(IMG_H - 1) * IMG_W + (IMG_W - 1)) * 4;
    printf("  pixel(303,227)=(%u,%u,%u)\n", p[0], p[1], p[2]);
    check(p[1] > 200 && p[0] < 60,
          "content reaches column 303 and the last row (303,227) green");

    p = px + ((size_t)100 * IMG_W + 288) * 4;
    printf("  pixel(288,100)=(%u,%u,%u)\n", p[0], p[1], p[2]);
    check(p[1] > 200 && p[0] < 60,
          "content past the old 288 clip (288,100) green");

    p = px + ((size_t)(SCENE_H - 1) * IMG_W + (IMG_W - 1)) * 4;
    printf("  pixel(303,239)=(%u,%u,%u)\n", p[0], p[1], p[2]);
    check(p[0] < 8 && p[1] < 8 && p[2] < 8,
          "rows past the image's 228 stay outside the scissor (303,239) black");

out:
    free(px);
    egl_close(&egl);
    printf("test_frame_imgwidth: %d failure(s)\n", failures + rc);
    return (failures == 0 && rc == 0) ? 0 : 1;
}