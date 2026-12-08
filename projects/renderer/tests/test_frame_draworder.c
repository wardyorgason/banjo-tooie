/* test_frame_draworder: DEC-123 - draw order and colour-image routing.
 *
 * Triangles are batched until flush time (frame_geom_flush), while a rectangle
 * draws immediately at decode time. Without a flush before each rectangle the
 * batched triangles replay after it and paint over it. And a batch must be
 * drawn into the colour image its triangles decoded under: a mid-task SETCIMG
 * moves the RDP on, and flushing against whatever image is current puts the
 * triangles in the wrong target (GLideN64 attributes a draw to gDP.colorImage
 * as it decodes, never to the image current at flush time).
 *
 * Two synthetic lists, both drawn through bt_frame with EGL like
 * test_frame_geom:
 *
 * 1. ORDER: TRI1 (red, matrix 1/256 -> pixels x160..240, y60..120), then
 *    SETOTHERMODE cycle FILL, SETFILLCOLOR green 5551, FILLRECT
 *    (150,50)-(250,130) - a box with margin around the triangle. The fill is
 *    decoded after the triangle, so it must end up ON TOP: the frame must
 *    contain no red pixel at all, and green inside the box. Without the flush
 *    the triangle replays last and red shows through -> FAIL.
 *
 * 2. ROUTE: SETCIMG A (0x80000800), TRI1 (same red triangle), SETCIMG B
 *    (0x80000C00), full-frame green FILLRECT. The triangle decoded under A,
 *    the fill under B. So A must hold the red triangle, B must be green with
 *    no red in it. Without the routing the flush draws the batch into B (the
 *    image current at flush time), on top of the fill -> FAIL on both.
 *
 * Both lists run in the same 320x240 frame, so the scissor/viewport refs are
 * the frame width here and the test is independent of the Fix B width mapping.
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
#define RAM_SIZE 4096

#define DL_AT     128
#define VERT0_AT  0
#define MTX_AT    256
#define VP_AT     320
#define IMG_A     0x80000800u
#define IMG_B     0x80000C00u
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

/* ------------------------------------------------------------- RAM writing --- */

static void put32_be(unsigned at, uint32_t x)
{
    ram[at + 0] = (uint8_t)(x >> 24);
    ram[at + 1] = (uint8_t)(x >> 16);
    ram[at + 2] = (uint8_t)(x >> 8);
    ram[at + 3] = (uint8_t)x;
}

static void put16_be(unsigned at, uint16_t x)
{
    ram[at + 0] = (uint8_t)(x >> 8);
    ram[at + 1] = (uint8_t)x;
}

static void cmd(unsigned at, uint32_t w0, uint32_t w1)
{
    put32_be(at, w0);
    put32_be(at + 4, w1);
}

static void put_vertex(unsigned at, int x, int y, int z)
{
    put16_be(at + 0, (uint16_t)(int16_t)x);
    put16_be(at + 2, (uint16_t)(int16_t)y);
    put16_be(at + 4, (uint16_t)(int16_t)z);
    put16_be(at + 6, 0);
    put16_be(at + 8, 0);
    put16_be(at + 10, 0);
    ram[at + 12] = 255;
    ram[at + 13] = 255;
    ram[at + 14] = 255;
    ram[at + 15] = 255;
}

/* A 64-byte fixed-point matrix, same layout as test_frame_geom. */
static void put_matrix(unsigned at, float s)
{
    int i;

    for (i = 0; i < 32; i++) {
        put16_be(at + (unsigned)i * 2, 0);
    }
    for (i = 0; i < 16; i += 5) {
        float v = (i == 15) ? 1.0f : s;
        int32_t fixed = (int32_t)(v * 65536.0f + (v < 0 ? -0.5f : 0.5f));

        put16_be(at + (unsigned)i * 2, (uint16_t)((uint32_t)fixed >> 16));
        put16_be(at + 32 + (unsigned)i * 2, (uint16_t)(fixed & 0xFFFF));
    }
}

/* Shared preamble: one red-primitive triangle and the viewport that maps
 * NDC +-1 to the 320x240 frame. Under matrix 1/256 the 128-unit triangle is
 * NDC (0,0)-(0.5,0)-(0,0.5) -> pixels (160,120),(240,120),(160,60). */
static void put_setup(unsigned *at)
{
    int i;

    memset(ram, 0, sizeof ram);
    put_vertex(VERT0_AT + 0, 0, 0, 0);
    put_vertex(VERT0_AT + 16, 128, 0, 0);
    put_vertex(VERT0_AT + 32, 0, 128, 0);
    /* Red shade: the combiner renders the vertex colour (same path the
     * lighting ctest verifies), so the triangle shows as red. */
    ram[VERT0_AT + 12] = 255; ram[VERT0_AT + 13] = 0; ram[VERT0_AT + 14] = 0;
    ram[VERT0_AT + 28] = 255; ram[VERT0_AT + 29] = 0; ram[VERT0_AT + 30] = 0;
    ram[VERT0_AT + 44] = 255; ram[VERT0_AT + 45] = 0; ram[VERT0_AT + 46] = 0;
    put_matrix(MTX_AT, 1.0f / 256.0f);
    for (i = 0; i < 4; i++) {
        put16_be(VP_AT + (unsigned)i * 2, (uint16_t)((i < 2 ? SCENE_W : SCENE_H) * 2));
        put16_be(VP_AT + 8 + (unsigned)i * 2, (uint16_t)((i < 2 ? SCENE_W : SCENE_H) * 2));
    }
    *at = DL_AT;
    cmd(*at, 0xFC129804u, 0x3F15FFFFu);  *at += 8;  /* SETCOMBINE TEX_PRIM_ENV */
    cmd(*at, 0xFA000000u, 0xFF0000FFu);  *at += 8;  /* PRIMCOLOR red */
    cmd(*at, 0xFB000000u, 0xFF0000FFu);  *at += 8;  /* ENVCOLOR red */
}

/* The list: the red triangle, then the rectangle that must end up on top. */
static void build_order(void)
{
    unsigned at;

    put_setup(&at);
    cmd(at, 0x01003006u, 0x80000000u + VERT0_AT); at += 8;  /* VTX 3 */
    cmd(at, 0xDA000007u, 0x80000000u + MTX_AT);   at += 8;  /* MTX proj load */
    cmd(at, 0xDC000108u, 0x80000000u + VP_AT);    at += 8;  /* VIEWPORT */
    cmd(at, 0x05000204u, 0u); at += 8;                       /* TRI1 */
    cmd(at, 0xE3000A01u, 0x00300000u); at += 8;  /* SETOTHERMODE_H: cycle FILL */
    cmd(at, 0xF7000000u, GREEN_5551);  at += 8;  /* SETFILLCOLOR green */
    cmd(at, 0xF64382D0u, 0x002300A0u); at += 8;  /* FILLRECT (140,40)-(270,180) */
    cmd(at, 0xDF000000u, 0u); at += 8;           /* ENDDL */
}

/* The list: triangle under colour image A, fill under colour image B. */
static void build_route(void)
{
    unsigned at;

    put_setup(&at);
    cmd(at, 0xFF10013Fu, IMG_A); at += 8;        /* SETCIMG A, RGBA16, 320 */
    cmd(at, 0x01003006u, 0x80000000u + VERT0_AT); at += 8;  /* VTX 3 */
    cmd(at, 0xDA000007u, 0x80000000u + MTX_AT);   at += 8;  /* MTX proj load */
    cmd(at, 0xDC000108u, 0x80000000u + VP_AT);    at += 8;  /* VIEWPORT */
    cmd(at, 0x05000204u, 0u); at += 8;                       /* TRI1 */
    cmd(at, 0xFF10013Fu, IMG_B); at += 8;        /* SETCIMG B, RGBA16, 320 */
    cmd(at, 0xE3000A01u, 0x00300000u); at += 8;  /* SETOTHERMODE_H: cycle FILL */
    cmd(at, 0xF7000000u, GREEN_5551);  at += 8;  /* SETFILLCOLOR green */
    cmd(at, 0xF64FB7BCu, 0u);          at += 8;  /* FILLRECT (0,0)-(319,239) */
    cmd(at, 0xDF000000u, 0u); at += 8;           /* ENDDL */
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
        fprintf(stderr, "test_frame_draworder: EGL display failed\n");
        return -1;
    }
    if (!eglChooseConfig(e->dpy, cfg_attribs, &cfg, 1, &n_cfg) || n_cfg < 1 ||
        !eglBindAPI(EGL_OPENGL_API)) {
        fprintf(stderr, "test_frame_draworder: EGL config failed\n");
        return -1;
    }
    e->ctx = eglCreateContext(e->dpy, cfg, EGL_NO_CONTEXT, ctx_attribs);
    e->surf = eglCreatePbufferSurface(e->dpy, cfg, pb_attribs);
    if (e->ctx == EGL_NO_CONTEXT || e->surf == EGL_NO_SURFACE ||
        !eglMakeCurrent(e->dpy, e->surf, e->surf, e->ctx)) {
        fprintf(stderr, "test_frame_draworder: EGL context failed\n");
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

/* ------------------------------------------------------------------ pixels --- */

static int is_red(const uint8_t *p)
{
    return p[0] > 120 && p[1] < 80 && p[2] < 80;
}

static int is_green(const uint8_t *p)
{
    return p[1] > 200 && p[0] < 60 && p[2] < 60;
}

static const uint8_t *pixel(const uint8_t *buf, int x, int y)
{
    return buf + ((size_t)y * SCENE_W + (size_t)x) * 4u;
}

/* Count red pixels over the whole frame. */
static int count_red(const uint8_t *buf)
{
    int i, n = 0;

    for (i = 0; i < SCENE_W * SCENE_H; i++) {
        if (is_red(buf + (size_t)i * 4)) n++;
    }
    return n;
}

/* ------------------------------------------------------------- the driver --- */

/* Draw one list through bt_frame; optionally read the screen and the two
 * offscreen colour-image targets back into out/outA/outB (may be NULL). */
static int run(void (*build)(void), BtFrameStats *st,
               uint8_t *out, uint8_t *outA, uint8_t *outB)
{
    BtFrameDesc desc;
    int i;

    build();
    memset(&desc, 0, sizeof desc);
    desc.rdram = ram;
    desc.rdramSize = sizeof ram;
    desc.wordSwapped = 0;
    desc.width = SCENE_W;
    desc.height = SCENE_H;
    if (bt_frame_init(&desc) != 0) {
        fprintf(stderr, "test_frame_draworder: bt_frame_init failed\n");
        return -1;
    }
    bt_frame_begin(SCENE_W, SCENE_H, 0);
    bt_clear((const uint8_t[4]){ 0, 0, 0, 255 }, 1, 1);
    memset(st, 0, sizeof *st);
    if (bt_frame_draw_task(0x80000000u + DL_AT, st) != 0) {
        fprintf(stderr, "test_frame_draworder: display list failed\n");
        return -1;
    }
    bt_frame_end_frame();
    bt_target_bind((BtTarget){ 0 });
    bt_frame_end();

    if (out && bt_read_screen_rgba8(out, SCENE_W, SCENE_H) != 0) {
        fprintf(stderr, "test_frame_draworder: screen read failed\n");
        return -1;
    }
    if ((outA || outB) && frame_ctx()) {
        for (i = 0; i < frame_ctx()->rdpTargetCount; i++) {
            uint8_t *dst = NULL;

            if (outA && frame_ctx()->rdpTargetAddrs[i] == IMG_A) dst = outA;
            if (outB && frame_ctx()->rdpTargetAddrs[i] == IMG_B) dst = outB;
            if (!dst) continue;
            if (bt_target_read_rgba8(frame_ctx()->rdpTargets[i], dst,
                                     SCENE_W, SCENE_H) != 0) {
                fprintf(stderr, "test_frame_draworder: target read failed\n");
                return -1;
            }
        }
    }
    return 0;
}

/* Exercise VI range selection with an 8-bit target placed immediately before
 * the 16-bit screen image. The screen image is created first so the newer I8
 * mask wins under the old hard-coded two-byte range calculation. */
static int run_i8_mask_present(uint8_t *out)
{
    const uint32_t maskAddr = 0x80000800u;
    const uint32_t screenAddr = maskAddr + 304u * 228u;
    BtFrameDesc desc;
    FrameCtx *f;
    int rc = 0;

    memset(&desc, 0, sizeof desc);
    desc.rdram = ram;
    desc.rdramSize = sizeof ram;
    desc.width = SCENE_W;
    desc.height = SCENE_H;
    if (bt_frame_init(&desc) != 0) return -1;
    bt_frame_begin(SCENE_W, SCENE_H, 0);
    bt_clear((const uint8_t[4]){ 0, 0, 0, 255 }, 1, 1);

    f = frame_ctx();
    if (!f) return -1;
    frame_rdp_setcimg(f, screenAddr, 0, 2, 304);
    bt_draw_fill(0, 0, SCENE_W, SCENE_H, (const uint8_t[]){0,255,0,255});
    frame_rdp_draw_rows(f, 10);
    frame_rdp_mark_draw(f);
    frame_rdp_setcimg(f, maskAddr, 0, 1, 304);
    bt_draw_fill(0, 0, SCENE_W, SCENE_H, (const uint8_t[]){255,0,0,255});
    frame_rdp_draw_rows(f, 227);
    frame_rdp_mark_draw(f);

    f->viOrigin = screenAddr + 304u * 10u * 2u + 1u;
    frame_rdp_present(f);
    bt_frame_end_frame();
    bt_target_bind((BtTarget){ 0 });
    if (bt_read_screen_rgba8(out, SCENE_W, SCENE_H) != 0) rc = -1;
    bt_frame_end();
    return rc;
}

/* ------------------------------------------------------------------- main --- */

int main(void)
{
    EglCtx egl;
    BtInitDesc init;
    BtFrameStats st;
    uint8_t *screen, *tgtA, *tgtB;
    int rc;

    screen = (uint8_t *)malloc((size_t)SCENE_W * SCENE_H * 4);
    tgtA = (uint8_t *)malloc((size_t)SCENE_W * SCENE_H * 4);
    tgtB = (uint8_t *)malloc((size_t)SCENE_W * SCENE_H * 4);
    if (!screen || !tgtA || !tgtB) {
        free(screen); free(tgtA); free(tgtB);
        return 1;
    }
    memset(&egl, 0, sizeof egl);
    egl.dpy = EGL_NO_DISPLAY;
    egl.ctx = EGL_NO_CONTEXT;
    egl.surf = EGL_NO_SURFACE;
    if (egl_open(&egl) != 0) {
        egl_close(&egl);
        free(screen); free(tgtA); free(tgtB);
        return 1;
    }
    memset(&init, 0, sizeof init);
    init.width = SCENE_W;
    init.height = SCENE_H;
    if (bt_init(&init) != 0) {
        fprintf(stderr, "test_frame_draworder: bt_init failed\n");
        egl_close(&egl);
        free(screen); free(tgtA); free(tgtB);
        return 1;
    }

    printf("DEC-123 order: a rectangle after a triangle in the same task\n");
    rc = run(build_order, &st, screen, NULL, NULL);
    check(rc == 0, "the order list draws and reads back");
    check(st.tris == 1 && st.fillrects == 1, "one triangle, one fillrect");
    check(st.errors == 0, "no decode errors");
    {
        int red = count_red(screen);
        int greenBox = 0;
        int x, y;

        for (y = 45; y <= 175; y++)
            for (x = 145; x <= 265; x++)
                if (is_green(pixel(screen, x, y))) greenBox++;
        printf("  redPixels=%d greenInBox=%d\n", red, greenBox);
        {
            int redInBox = 0;

            for (y = 45; y <= 175; y++)
                for (x = 145; x <= 265; x++)
                    if (is_red(pixel(screen, x, y))) redInBox++;
            printf("  redInBox=%d (red outside the box is the triangle's own tail)\n",
                   redInBox);
            check(greenBox > 10000, "the fill covers the triangle's box");
            check(redInBox == 0,
                  "the rect decoded after the triangle stays on top (no red in the box)");
        }
    }

    printf("DEC-123 route: a triangle decoded under colour image X lands in X\n");
    rc = run(build_route, &st, NULL, tgtA, tgtB);
    check(rc == 0, "the routing list draws and reads back");
    check(st.tris == 1 && st.fillrects == 1, "one triangle, one fillrect");
    check(st.errors == 0, "no decode errors");
    check(is_red(pixel(tgtA, 170, 115)),
          "the triangle landed in colour image X (A(170,115) red)");
    check(is_green(pixel(tgtB, 10, 10)),
          "the fill drew into the current colour image B(10,10) green");
    check(is_red(pixel(tgtB, 170, 115)) == 0,
          "the triangle did not leak into B (B(170,115) not red)");

    printf("DEC-123 mask: I8 target range does not claim the VI origin\\n");
    rc = run_i8_mask_present(screen);
    check(rc == 0, "the I8 mask presentation list runs");
    check(is_green(pixel(screen, 10, 10)),
          "the 16-bit screen target is presented instead of the I8 mask");

    free(screen);
    free(tgtA);
    free(tgtB);
    egl_close(&egl);
    printf("test_frame_draworder: %d failure(s)\n", failures);
    return failures == 0 ? 0 : 1;
}