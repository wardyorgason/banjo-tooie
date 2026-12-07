/* test_frame_scale: DEC-100 internal resolution scale.
 *
 * The same synthetic display list runs twice, at scale 2 and at scale 1:
 *
 *   SETCIMG X (0x80000800, RGBA16, width 320)
 *   othermode COPY cycle
 *   fill colour green RGBA16 (0x07C1)
 *   FILLRECT (10,10)-(20,20)
 *   SETCIMG screen (0x003DE240)      -> reads X back into the RDRAM copy
 *   ENDDL
 *
 * Checks:
 *   scale 2: the offscreen target is physically 640x480 (a 640x480
 *            bt_target_read_rgba8 succeeds), and the N64 rectangle
 *            (10,10)-(20,20) covers physical (20,20)-(40,40): pixels
 *            (20,20)..(39,39) are green, (19,19) and (40,40) are not;
 *   scale 2: the frame-buffer readback still writes N64-size pixels: RDRAM
 *            holds 320x240 RGBA16 texels and the byte past the N64 region
 *            keeps its guard value;
 *   scale 2: presenting X and reading the screen back at 320x240
 *            (box-filtered down from 640x480) gives the same answer;
 *   scale 1: the target is 320x240 and the fill covers N64 (10,10)-(19,19),
 *            i.e. the behaviour before this change.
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
#define RAM_SIZE 0x40000
#define IMG_BASE 0x80000800u
#define IMG_OFF  0x800u
#define IMG_BYTES (SCENE_W * SCENE_H * 2)   /* RGBA16, N64 size */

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

/* The list, at 0x80. The whole RAM is a guard byte first, so a readback that
 * writes more (or fewer) bytes than the N64 image shows up immediately. */
static void build(void)
{
    unsigned at = 128;

    memset(ram, 0xAB, sizeof ram);
    cmd(at, 0xFF10013Fu, IMG_BASE);   at += 8; /* SETCIMG X, RGBA16, width 320 */
    cmd(at, 0xEF200000u, 0x00000000u); at += 8; /* COPY cycle: no +1 edge -> 10x10 */
    cmd(at, 0xF7000000u, 0x000007C1u); at += 8; /* fill green RGBA16 5551 */
    cmd(at, 0xF6050050u, 0x00028028u); at += 8; /* FILLRECT 10,10..20,20 */
    cmd(at, 0xFF10013Fu, 0x003DE240u); at += 8; /* screen: reads X back */
    cmd(at, 0xDF000000u, 0x00000000u); at += 8; /* ENDDL */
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
        fprintf(stderr, "test_frame_scale: EGL display failed\n");
        return -1;
    }
    if (!eglChooseConfig(e->dpy, cfg_attribs, &cfg, 1, &n_cfg) || n_cfg < 1 ||
        !eglBindAPI(EGL_OPENGL_API)) {
        fprintf(stderr, "test_frame_scale: EGL config failed\n");
        return -1;
    }
    e->ctx = eglCreateContext(e->dpy, cfg, EGL_NO_CONTEXT, ctx_attribs);
    e->surf = eglCreatePbufferSurface(e->dpy, cfg, pb_attribs);
    if (e->ctx == EGL_NO_CONTEXT || e->surf == EGL_NO_SURFACE ||
        !eglMakeCurrent(e->dpy, e->surf, e->surf, e->ctx)) {
        fprintf(stderr, "test_frame_scale: EGL context failed\n");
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

/* ----------------------------------------------------------------- checks --- */

static int is_green(const uint8_t *px, int w, int x, int y)
{
    const uint8_t *p = px + ((size_t)y * w + (size_t)x) * 4u;
    return p[0] < 8 && p[1] > 240 && p[2] < 8;
}

/* Draw one phase (init with the scale, draw, present X, read the screen). */
static int run_phase(int scale, BtFrameStats *st, uint8_t *screen)
{
    BtFrameDesc desc;
    BtInitDesc init;

    build();
    memset(&init, 0, sizeof init);
    init.width = SCENE_W;
    init.height = SCENE_H;
    init.scale = scale;
    if (bt_init(&init) != 0) {
        fprintf(stderr, "test_frame_scale: bt_init failed\n");
        return -1;
    }
    memset(&desc, 0, sizeof desc);
    desc.rdram = ram;
    desc.rdramSize = sizeof ram;
    desc.wordSwapped = 0;
    desc.width = SCENE_W;
    desc.height = SCENE_H;
    desc.scale = scale;
    if (bt_frame_init(&desc) != 0) {
        fprintf(stderr, "test_frame_scale: bt_frame_init failed\n");
        bt_shutdown();
        return -1;
    }
    check(bt_gfx_scale() == scale, "bt_gfx_scale reports the scale");

    bt_frame_begin(SCENE_W, SCENE_H, 0);
    bt_clear((const uint8_t[4]){ 0, 0, 0, 255 }, 1, 1);
    memset(st, 0, sizeof *st);
    if (bt_frame_draw_task(0x80000000u + 128, st) != 0) {
        fprintf(stderr, "test_frame_scale: display list failed\n");
        bt_frame_shutdown();
        bt_shutdown();
        return -1;
    }
    bt_frame_set_vi_origin(IMG_BASE);   /* present X, the target the list drew */
    bt_frame_end_frame();
    bt_target_bind((BtTarget){ 0 });
    bt_frame_end();
    if (bt_read_screen_rgba8(screen, SCENE_W, SCENE_H) != 0) {
        fprintf(stderr, "test_frame_scale: screen read failed at scale %d\n", scale);
        bt_frame_shutdown();
        bt_shutdown();
        return -1;
    }
    return 0;
}

int main(void)
{
    EglCtx egl;
    BtFrameStats st;
    uint8_t *screen;
    int s;

    memset(&egl, 0, sizeof egl);
    egl.dpy = EGL_NO_DISPLAY;
    egl.ctx = EGL_NO_CONTEXT;
    egl.surf = EGL_NO_SURFACE;
    if (egl_open(&egl) != 0) {
        egl_close(&egl);
        return 1;
    }
    screen = (uint8_t *)malloc((size_t)SCENE_W * SCENE_H * 4);
    if (!screen) {
        egl_close(&egl);
        return 1;
    }

    /* ---- scale 2 ---- */
    printf("scale 2:\n");
    if (run_phase(2, &st, screen) != 0) {
        free(screen);
        egl_close(&egl);
        return 1;
    }
    check(st.fillrects == 1 && st.fbReads == 1 && st.errors == 0,
          "one FILLRECT, one readback, no errors");
    {
        BtTarget target = frame_ctx()->rdpTargets[0];
        uint8_t *phys = (uint8_t *)malloc((size_t)SCENE_W * 2 * SCENE_H * 2 * 4);
        uint8_t *copy = frame_ctx()->rdramCopy;
        int guard = 0, i;

        check(target.id != 0, "the list created an offscreen target");
        /* A 640x480 read only succeeds when the target really is 640x480. */
        check(phys != NULL &&
                  bt_target_read_rgba8(target, phys, SCENE_W * 2, SCENE_H * 2) == 0,
              "the target is physically 640x480");
        if (phys) {
            check(is_green(phys, SCENE_W * 2, 20, 20) &&
                      is_green(phys, SCENE_W * 2, 39, 39),
                  "FILLRECT (10,10)-(20,20) covers (20,20)-(40,40): inside green");
            check(!is_green(phys, SCENE_W * 2, 19, 19) &&
                      !is_green(phys, SCENE_W * 2, 40, 40),
                  "FILLRECT (10,10)-(20,20): (19,19) and (40,40) outside");
            free(phys);
        }
        /* RDRAM got N64-size pixels: green at N64 (15,15), guard intact past
         * the N64 image and before it. */
        check(copy[IMG_OFF + ((size_t)15 * SCENE_W + 15) * 2u] == 0x07 &&
                  copy[IMG_OFF + ((size_t)15 * SCENE_W + 15) * 2u + 1u] == 0xC1,
              "readback writes N64 pixels: (15,15) is green RGBA16");
        for (i = (int)(IMG_OFF + IMG_BYTES); i < (int)sizeof ram; i++) {
            if (copy[i] != 0xAB) guard++;
        }
        for (i = 0; i < (int)IMG_OFF; i++) {
            if (copy[i] != 0xAB && (i < 128 || i >= 128 + 48)) guard++;
        }
        check(guard == 0,
              "readback writes exactly the N64-size region (guards intact)");
        check(is_green(screen, SCENE_W, 15, 15) &&
                  is_green(screen, SCENE_W, 19, 19) &&
                  !is_green(screen, SCENE_W, 20, 20) &&
                  !is_green(screen, SCENE_W, 9, 9),
              "present + N64 readback agrees (box filter by 2)");
    }
    bt_frame_shutdown();
    bt_shutdown();

    /* ---- scale 1: the behaviour before this change ---- */
    printf("scale 1:\n");
    if (run_phase(1, &st, screen) != 0) {
        free(screen);
        egl_close(&egl);
        return 1;
    }
    check(st.fillrects == 1 && st.fbReads == 1 && st.errors == 0,
          "one FILLRECT, one readback, no errors");
    {
        BtTarget target = frame_ctx()->rdpTargets[0];
        uint8_t *n64 = (uint8_t *)malloc((size_t)SCENE_W * SCENE_H * 4);
        uint8_t *copy = frame_ctx()->rdramCopy;
        int guard = 0, i;

        check(target.id != 0, "the list created an offscreen target");
        check(n64 != NULL &&
                  bt_target_read_rgba8(target, n64, SCENE_W, SCENE_H) == 0,
              "the target is physically 320x240");
        if (n64) {
            check(is_green(n64, SCENE_W, 10, 10) && is_green(n64, SCENE_W, 19, 19),
                  "scale 1: the fill starts at (10,10) and reaches (19,19)");
            check(!is_green(n64, SCENE_W, 9, 9) && !is_green(n64, SCENE_W, 20, 20),
                  "scale 1: (9,9) and (20,20) are outside the fill");
            free(n64);
        }
        check(copy[IMG_OFF + ((size_t)15 * SCENE_W + 15) * 2u] == 0x07 &&
                  copy[IMG_OFF + ((size_t)15 * SCENE_W + 15) * 2u + 1u] == 0xC1,
              "scale 1: readback writes N64 pixels: (15,15) is green RGBA16");
        for (i = (int)(IMG_OFF + IMG_BYTES); i < (int)sizeof ram; i++) {
            if (copy[i] != 0xAB) guard++;
        }
        check(guard == 0, "scale 1: readback still writes exactly the N64 region");
        check(is_green(screen, SCENE_W, 15, 15) && is_green(screen, SCENE_W, 19, 19) &&
                  !is_green(screen, SCENE_W, 20, 20),
              "scale 1: present + readback is unchanged");
    }
    bt_frame_shutdown();
    bt_shutdown();

    /* The scale must clamp: 0 selects 1, 9 selects 3. */
    s = bt_gfx_set_scale(0);
    check(s == 1, "bt_gfx_set_scale(0) selects the default of 1");
    s = bt_gfx_set_scale(9);
    check(s == 3, "bt_gfx_set_scale(9) clamps to 3");

    free(screen);
    egl_close(&egl);
    printf("test_frame_scale: %d failure(s)\n", failures);
    return failures == 0 ? 0 : 1;
}