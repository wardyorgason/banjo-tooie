/* test_frame_fill: DEC-112 - a BT_REC_FILL marker queues the same fill as the
 * GBI SETFILLCOLOR + FILLRECT pair the game's func_800BC474/func_800BC5B0
 * wrote, and both paths count one fill.
 *
 * Two synthetic display lists draw the same rectangle into the same offscreen
 * target X:
 *
 *   A (phase A, GBI path):
 *     SETCIMG X, SETOTHERMODE cycle type FILL (as D_8011A730 does),
 *     SETFILLCOLOR 0x000007C1 (green, RGBA16 5551), FILLRECT (10,10)-(20,20),
 *     SETCIMG screen (reads X back), ENDDL;
 *   B (phase B marker path): the record ring holds one BT_REC_FILL with the
 *     GBI rectangle (10,10,20,20) and the same fill word; the list is
 *     SETCIMG X, one marker (0x00000042), SETCIMG screen, ENDDL.
 *
 * Checks:
 *   A: stats.fillrects == 1, stats.hostFills == 0;
 *   B: stats.fillrects == 0, stats.hostFills == 1, bt_record_errors() == 0;
 *   both: no decode errors, and the target X reads back byte-identical:
 *   green (0,255,0,255) at (15,15) and (20,20) (the FILL cycle draws the
 *   lower-right edge), not green at (9,9) and (21,21).
 *
 * Needs EGL like test_frame_scale (bt_target_read_rgba8 runs the backend).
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
#include "bt_record.h"
#include "frame_internal.h"

#define SCENE_W 320
#define SCENE_H 240
#define RAM_SIZE 0x40000
#define IMG_BASE 0x80000800u
#define IMG_OFF  0x800u
#define DL_ADDR  0x80000080u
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

/* List A: the phase A words, in the order the game wrote them. */
static void build_gbi(void)
{
    unsigned at = 128;

    memset(ram, 0xAB, sizeof ram);
    cmd(at, 0xFF10013Fu, IMG_BASE);          at += 8; /* SETCIMG X, RGBA16, 320 */
    cmd(at, 0xE3000A01u, 0x00300000u);       at += 8; /* SETOTHERMODE_H: cycle FILL */
    cmd(at, 0xF7000000u, GREEN_5551);        at += 8; /* SETFILLCOLOR green 5551 */
    cmd(at, 0xF6050050u, 0x00028028u);       at += 8; /* FILLRECT (10,10)-(20,20) */
    cmd(at, 0xFF10013Fu, 0x003DE240u);       at += 8; /* screen: reads X back */
    cmd(at, 0xDF000000u, 0x00000000u);       at += 8; /* ENDDL */
}

/* List B: the same fill through one marker; the record ring holds the rest. */
static void build_marker(void)
{
    unsigned at = 128;

    memset(ram, 0xAB, sizeof ram);
    cmd(at, 0xFF10013Fu, IMG_BASE);          at += 8; /* SETCIMG X, RGBA16, 320 */
    cmd(at, 0x00000042u, 0);                 at += 8; /* marker: w1 set by caller */
    cmd(at, 0xFF10013Fu, 0x003DE240u);       at += 8; /* screen: reads X back */
    cmd(at, 0xDF000000u, 0x00000000u);       at += 8; /* ENDDL */
}

/* DEC-130 list C: a depth clear through the z image.
 *   SETZIMG X, SETCIMG X, cycle FILL, SCISSOR (0,0)-(320,8),
 *   SETFILLCOLOR 0xFFFCFFFC, FILLRECT (0,0)-(319,7), SETCIMG screen, ENDDL.
 * GLideN64 writes 0xFFFC over the 8 scissored rows in RDRAM and nothing else;
 * bt used to read a whole 240-row colour target back over RDRAM, wiping
 * whatever followed the z buffer (the next task's display list). */
static void build_zclear(void)
{
    unsigned at = 128;

    memset(ram, 0xAB, sizeof ram);
    cmd(at, 0xFE000000u, IMG_BASE);          at += 8; /* SETZIMG X */
    cmd(at, 0xFF10013Fu, IMG_BASE);          at += 8; /* SETCIMG X, RGBA16, 320 */
    cmd(at, 0xE3000A01u, 0x00300000u);       at += 8; /* SETOTHERMODE_H: cycle FILL */
    cmd(at, 0xED000000u, 0x00500020u);       at += 8; /* SCISSOR (0,0)-(320,8) */
    cmd(at, 0xF7000000u, 0xFFFCFFFCu);       at += 8; /* SETFILLCOLOR depth clear */
    cmd(at, 0xF64FC01Cu, 0x00000000u);       at += 8; /* FILLRECT (0,0)-(319,7) */
    cmd(at, 0xFF10013Fu, 0x003DE240u);       at += 8; /* screen */
    cmd(at, 0xDF000000u, 0x00000000u);       at += 8; /* ENDDL */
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
    EGLint pbuf_attribs[] = { EGL_WIDTH, SCENE_W, EGL_HEIGHT, SCENE_H, EGL_NONE };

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
        fprintf(stderr, "test_frame_fill: EGL display failed\n");
        return -1;
    }
    if (!eglChooseConfig(e->dpy, cfg_attribs, &cfg, 1, &n_cfg) || n_cfg < 1 ||
        !eglBindAPI(EGL_OPENGL_API)) {
        fprintf(stderr, "test_frame_fill: EGL config failed\n");
        return -1;
    }
    e->ctx = eglCreateContext(e->dpy, cfg, EGL_NO_CONTEXT, ctx_attribs);
    e->surf = eglCreatePbufferSurface(e->dpy, cfg, pbuf_attribs);
    if (e->ctx == EGL_NO_CONTEXT || e->surf == EGL_NO_SURFACE ||
        !eglMakeCurrent(e->dpy, e->surf, e->surf, e->ctx)) {
        fprintf(stderr, "test_frame_fill: EGL context failed\n");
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

/* ------------------------------------------------------------------ checks --- */

static int is_green(const uint8_t *px, int w, int x, int y)
{
    const uint8_t *p = px + ((size_t)y * w + (size_t)x) * 4u;
    return p[0] < 8 && p[1] > 240 && p[2] < 8;
}

/* Draw one list and read the offscreen target it drew into. Returns 0 on
 * success with *st filled and the target's pixels in out (320x240x4). */
static int run_phase(int marker, BtFrameStats *st, uint8_t *out)
{
    BtFrameDesc desc;
    BtInitDesc init;
    BtTarget target;

    if (marker == 2) {
        build_zclear();
    } else if (marker) {
        BtRecord r;
        uint32_t m;

        build_marker();
        memset(&r, 0, sizeof(r));
        r.kind = (uint8_t)BT_REC_FILL;
        r.a[0] = 10; r.a[1] = 10; r.a[2] = 20; r.a[3] = 20;
        r.rgba = GREEN_5551;
        m = bt_record_push(&r);
        if (m == 0) {
            fprintf(stderr, "test_frame_fill: record push failed\n");
            return -1;
        }
        /* Patch the marker's w1 (build_marker wrote 0). */
        ram[128 + 8 + 4] = (uint8_t)(m >> 24);
        ram[128 + 8 + 5] = (uint8_t)(m >> 16);
        ram[128 + 8 + 6] = (uint8_t)(m >> 8);
        ram[128 + 8 + 7] = (uint8_t)m;
    } else {
        build_gbi();
    }

    memset(&init, 0, sizeof init);
    init.width = SCENE_W;
    init.height = SCENE_H;
    init.scale = 1;
    if (bt_init(&init) != 0) {
        fprintf(stderr, "test_frame_fill: bt_init failed\n");
        return -1;
    }
    memset(&desc, 0, sizeof desc);
    desc.rdram = ram;
    desc.rdramSize = sizeof ram;
    desc.wordSwapped = 0;
    desc.width = SCENE_W;
    desc.height = SCENE_H;
    desc.scale = 1;
    if (bt_frame_init(&desc) != 0) {
        fprintf(stderr, "test_frame_fill: bt_frame_init failed\n");
        bt_shutdown();
        return -1;
    }

    bt_frame_begin(SCENE_W, SCENE_H, 0);
    bt_clear((const uint8_t[4]){ 0, 0, 0, 255 }, 1, 1);
    memset(st, 0, sizeof *st);
    if (bt_frame_draw_task(DL_ADDR, st) != 0) {
        fprintf(stderr, "test_frame_fill: display list failed\n");
        bt_frame_shutdown();
        bt_shutdown();
        return -1;
    }
    bt_frame_set_vi_origin(IMG_BASE);
    bt_frame_end_frame();
    bt_target_bind((BtTarget){ 0 });
    bt_frame_end();            /* flushes the queued fill into the target */
    /* DEC-130: the frame works on its own RDRAM copy; keep it for the checks. */
    memcpy(ram, frame_ctx()->rdramCopy, sizeof ram);
    if (marker == 2) {
        bt_frame_shutdown();
        bt_shutdown();
        return 0;
    }

    target = frame_ctx()->rdpTargets[0];
    if (target.id == 0 ||
        bt_target_read_rgba8(target, out, SCENE_W, SCENE_H) != 0) {
        fprintf(stderr, "test_frame_fill: target read failed\n");
        bt_frame_shutdown();
        bt_shutdown();
        return -1;
    }
    bt_frame_shutdown();
    bt_shutdown();
    return 0;
}

int main(void)
{
    EglCtx egl;
    BtFrameStats stA, stB;
    uint8_t *pixA, *pixB;
    int i, diffs;

    memset(&egl, 0, sizeof egl);
    egl.dpy = EGL_NO_DISPLAY;
    egl.ctx = EGL_NO_CONTEXT;
    egl.surf = EGL_NO_SURFACE;
    if (egl_open(&egl) != 0) {
        egl_close(&egl);
        return 1;
    }
    pixA = (uint8_t *)malloc((size_t)SCENE_W * SCENE_H * 4);
    pixB = (uint8_t *)malloc((size_t)SCENE_W * SCENE_H * 4);
    if (!pixA || !pixB) {
        free(pixA);
        free(pixB);
        egl_close(&egl);
        return 1;
    }
    bt_record_reset();

    printf("phase A (GBI SETFILLCOLOR + FILLRECT):\n");
    check(run_phase(0, &stA, pixA) == 0, "the GBI list draws");
    check(stA.fillrects == 1 && stA.hostFills == 0,
          "one GBI FILLRECT, no host fills");
    check(stA.errors == 0 && bt_record_errors() == 0,
          "no decode errors, no record errors");

    /* DEC-130: the readback writes only the rows drawn (0..20), not 240. */
    check(stA.fbReads == 1, "phase A reads target X back once");
    check(ram[IMG_OFF + (15u * 320u + 15u) * 2u] == 0x07 &&
          ram[IMG_OFF + (15u * 320u + 15u) * 2u + 1u] == 0xC1,
          "the readback wrote (15,15) green into RDRAM");
    check(ram[IMG_OFF + (30u * 320u + 15u) * 2u] == 0xAB &&
          ram[IMG_OFF + 240u * 320u * 2u - 1u] == 0xAB,
          "the readback left rows past the drawn ones untouched");

    printf("phase B (BT_REC_FILL marker):\n");
    check(run_phase(1, &stB, pixB) == 0, "the marker list draws");
    check(stB.fillrects == 0 && stB.hostFills == 1,
          "no GBI FILLRECT, one host fill");
    check(stB.errors == 0 && bt_record_errors() == 0,
          "no decode errors, no record errors");

    printf("equivalence:\n");
    diffs = 0;
    for (i = 0; i < SCENE_W * SCENE_H * 4; i++) {
        if (pixA[i] != pixB[i]) diffs++;
    }
    check(diffs == 0, "target X reads back byte-identical on both paths");
    if (diffs != 0) {
        printf("    %d differing bytes\n", diffs);
    }
    check(is_green(pixA, SCENE_W, 15, 15) && is_green(pixB, SCENE_W, 15, 15),
          "both paths fill (15,15) green");
    check(is_green(pixA, SCENE_W, 20, 20) && is_green(pixB, SCENE_W, 20, 20),
          "both paths include the lower-right edge (20,20) (FILL cycle)");
    check(!is_green(pixA, SCENE_W, 9, 9) && !is_green(pixB, SCENE_W, 9, 9),
          "both paths leave (9,9) outside the fill");
    check(!is_green(pixA, SCENE_W, 21, 21) && !is_green(pixB, SCENE_W, 21, 21),
          "both paths leave (21,21) outside the fill");

    printf("phase C (DEC-130 depth clear through the z image):\n");
    {
        BtFrameStats stC;
        int okRows = 1;
        unsigned k;

        check(run_phase(2, &stC, pixA) == 0, "the z-clear list draws");
        check(stC.fillrects == 1 && stC.fbReads == 0,
              "one FILLRECT, no colour readback of the z image");
        for (k = 0; k < 8u * 320u * 2u; k += 2)
            if (ram[IMG_OFF + k] != 0xFF || ram[IMG_OFF + k + 1] != 0xFC) okRows = 0;
        check(okRows, "rows 0-7 of the z image hold 0xFFFC in RDRAM");
        check(ram[IMG_OFF + 8u * 320u * 2u] == 0xAB &&
              ram[IMG_OFF + 239u * 320u * 2u] == 0xAB,
              "RDRAM past the scissored rows is untouched");
    }

    free(pixA);
    free(pixB);
    egl_close(&egl);
    printf("test_frame_fill: %d failure(s)\n", failures);
    return failures == 0 ? 0 : 1;
}