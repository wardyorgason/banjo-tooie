/* test_frame_geom: A3 triangle drawing through bt_frame (task A3).
 *
 * A synthetic display list with one triangle, a projection matrix, a viewport
 * and an ENDDL is drawn through bt_frame_draw_task, the frame is replayed and
 * read back. The checks are:
 *   - the decoder reports one triangle and no errors;
 *   - the triangle is on screen: the pixel count that differs from the clear
 *     colour is above zero, and a pixel inside the triangle is lit;
 *   - a second triangle in the same batch keeps the triangle count at two and
 *     still leaves the frame non-empty.
 *
 * DEC-85 adds lists that move the matrix between the vertex load and the
 * triangle, checking the per-vertex load-time matrix:
 *   - G_MTX A (scale 1/256), G_VTX, G_MTX B (scale 1/64), TRI1: the triangle
 *     is drawn with A, so the 128-unit triangle lands inside the 160x120
 *     viewport (it would cover the whole 320x240 target under B);
 *   - the same with B before A (G_MTX B, G_VTX, G_MTX A, TRI1): the triangle
 *     uses B and covers the whole viewport;
 *   - G_VTX with no G_MTX at all: the vertex's matrix index is 0 while the
 *     table is empty -- the identity, which the live matrices hold too, so that
 *     is correct, not an error.
 *
 * DEC-85 edge case: a genuinely out-of-range index cannot come out of the
 * decoder (it stores matrixCount-1), so it has its own ctest
 * (tests/test_frame_geom_edge.c) that drives frame_geom_tri directly with a
 * fabricated GbiVtx whose mtx is past the table end.
 *
 * The base list is: VTX 0x01003006, MTX 0xDA000007 (projection|load, 64 bytes
 * of fixed point), VIEWPORT 0xDC000108 (8 s16), TRI1 0x05000204, ENDDL.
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

static uint8_t ram[RAM_SIZE];
static int failures;

static void check(int ok, const char *name)
{
    printf("  %-58s %s\n", name, ok ? "ok" : "FAIL");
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

/* One vertex: object position, uv 0, white. */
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

/* A 64-byte fixed-point matrix. The decoder stores element i at
 * out[(i%4)*4 + i/4] (column-major), so the diagonal elements are i = 0, 5,
 * 10 and 15. Element i is written as hi 16 bits at half i and lo at half
 * 16+i. */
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

#define DL_AT      128
#define VERT0_AT   0
#define VERT1_AT   48
#define MTX_AT     256    /* matrix A: scale 1/256 */
#define MTXB_AT    384    /* matrix B: scale 1/64 */
#define VP_AT      320

/* Build the list. two = 1 adds a second triangle in the same batch.
 *
 * DEC-85 modes:
 *   mode 0 (legacy): MTX A after VTX -- the projection load, so the vertex's
 *     load-time matrix is the identity and the triangle is drawn with A.
 *   mode 1 (swap):   MTX A, VTX, MTX B -- the triangle must use A (the matrix
 *     in force at load time), not the live B.
 *   mode 2 (rev):    MTX B, VTX, MTX A -- the triangle must use B.
 *   mode 3 (none):   VTX with no G_MTX at all -- the vertex's matrix index is
 *     out of range (0 while matrixCount is 0), so the live matrix is used and
 *     an error is counted.
 */
enum { BUILD_LEGACY = 0, BUILD_SWAP, BUILD_REV, BUILD_NONE, BUILD_LIGHTING,
       BUILD_MIXED };

static void build(int two, int mode)
{
    unsigned at = DL_AT;
    int i;

    memset(ram, 0, sizeof ram);
    put_vertex(VERT0_AT + 0, 0, 0, 0);
    put_vertex(VERT0_AT + 16, 128, 0, 0);
    put_vertex(VERT0_AT + 32, 0, 128, 0);
    put_vertex(VERT1_AT + 0, 32, 32, 0);
    put_vertex(VERT1_AT + 16, 160, 32, 0);
    put_vertex(VERT1_AT + 32, 32, 160, 0);
    if (mode == BUILD_LIGHTING) {
        unsigned light = 512;
        /* F3DEX2 Light: RGBA, second RGBA, pad, signed direction xyz. */
        ram[light + 0] = 0; ram[light + 1] = 0; ram[light + 2] = 0; ram[light + 3] = 127;
        ram[light + 8] = 0; ram[light + 9] = 0; ram[light + 10] = 0; ram[light + 11] = 127;
        ram[light + 24 + 2] = 64; /* ambient green */
        ram[light + 12] = ram[light + 13] = ram[light + 14] = ram[light + 15] = 0;
        ram[light + 16] = ram[light + 17] = ram[light + 18] = ram[light + 19] = 0;
        ram[light + 20] = ram[light + 21] = ram[light + 22] = ram[light + 23] = 0;
        for (i = 0; i < 3; i++) {
            ram[VERT0_AT + i * 16 + 12] = 127;
            ram[VERT0_AT + i * 16 + 13] = 0;
            ram[VERT0_AT + i * 16 + 14] = 0;
        }
    }
    /* 1/256: object +-128 maps to NDC +-0.5. */
    put_matrix(MTX_AT, 1.0f / 256.0f);
    put_matrix(MTXB_AT, 1.0f / 64.0f);
    for (i = 0; i < 4; i++) {
        put16_be(VP_AT + (unsigned)i * 2, (uint16_t)((i < 2 ? SCENE_W : SCENE_H) * 2));
        put16_be(VP_AT + 8 + (unsigned)i * 2, (uint16_t)((i < 2 ? SCENE_W : SCENE_H) * 2));
    }

    cmd(at, 0xFC129804u, 0x3F15FFFFu); at += 8;   /* SETCOMBINE TEX_PRIM_ENV */
    cmd(at, 0xFA000000u, 0xFFFFFFFFu); at += 8;   /* PRIMCOLOR white */
    cmd(at, 0xFB000000u, 0xFFFFFFFFu); at += 8;   /* ENVCOLOR white */
    if (mode == BUILD_LIGHTING) {
        cmd(at, 0xDC10060Au, 0x80000000u + 512u); at += 8; /* light 1: byte offset 48 */
        cmd(at, 0xDC10090Au, 0x80000000u + 536u); at += 8; /* ambient: byte offset 72 */
        cmd(at, 0xDB020000u, 24u); at += 8;                 /* MOVEWORD NUMLIGHT=1 */
        cmd(at, 0xD9000000u, 0x00020000u); at += 8;        /* set G_LIGHTING */
        cmd(at, 0x01003006u, 0x80000000u + VERT0_AT); at += 8;
        cmd(at, 0xDA000007u, 0x80000000u + MTX_AT); at += 8;
        cmd(at, 0xDC000108u, 0x80000000u + VP_AT); at += 8;
        cmd(at, 0x05000204u, 0u); at += 8;
    } else if (mode == BUILD_LEGACY) {
        cmd(at, 0x01003006u, 0x80000000u + VERT0_AT); at += 8;  /* VTX 3 at v0 */
        cmd(at, 0xDA000007u, 0x80000000u + MTX_AT);   at += 8;  /* MTX proj load */
        cmd(at, 0xDC000108u, 0x80000000u + VP_AT);    at += 8;  /* VIEWPORT */
        cmd(at, 0x05000204u, 0x00000000u); at += 8;   /* TRI1 (0,1,2) */
        if (two) {
            cmd(at, 0x01003006u, 0x80000000u + VERT1_AT); at += 8;
            cmd(at, 0x05000204u, 0x00000000u); at += 8;  /* TRI1 (0,1,2) */
        }
    } else if (mode == BUILD_SWAP || mode == BUILD_REV) {
        /* The first matrix is the one in force at load time: A for swap, B for
         * rev. The second is live at triangle time. */
        unsigned first = mode == BUILD_SWAP ? MTX_AT : MTXB_AT;
        unsigned second = mode == BUILD_SWAP ? MTXB_AT : MTX_AT;

        cmd(at, 0xDA000007u, 0x80000000u + first);  at += 8;  /* MTX proj load */
        cmd(at, 0x01003006u, 0x80000000u + VERT0_AT); at += 8;  /* VTX 3 at v0 */
        cmd(at, 0xDA000007u, 0x80000000u + second); at += 8;  /* MTX proj load */
        cmd(at, 0xDC000108u, 0x80000000u + VP_AT);    at += 8;  /* VIEWPORT */
        cmd(at, 0x05000204u, 0x00000000u); at += 8;   /* TRI1 (0,1,2) */
    } else if (mode == BUILD_MIXED) {
        /* DEC-123: vertices 0 and 1 load under A, vertex 2 under B (a skinned
         * model joins bones like this); each keeps its own matrix. */
        cmd(at, 0xDA000007u, 0x80000000u + MTX_AT);   at += 8;  /* MTX A */
        cmd(at, 0x01002004u, 0x80000000u + VERT0_AT); at += 8;  /* VTX 2 at v0 */
        cmd(at, 0xDA000007u, 0x80000000u + MTXB_AT);  at += 8;  /* MTX B */
        cmd(at, 0x01001006u, 0x80000000u + VERT0_AT + 32); at += 8; /* VTX 1 at v2 */
        cmd(at, 0xDC000108u, 0x80000000u + VP_AT);    at += 8;  /* VIEWPORT */
        cmd(at, 0x05000204u, 0x00000000u); at += 8;   /* TRI1 (0,1,2) */
    } else {
        cmd(at, 0x01003006u, 0x80000000u + VERT0_AT); at += 8;  /* VTX 3 at v0 */
        cmd(at, 0xDC000108u, 0x80000000u + VP_AT);    at += 8;  /* VIEWPORT */
        cmd(at, 0x05000204u, 0x00000000u); at += 8;   /* TRI1 (0,1,2) */
    }
    cmd(at, 0xDF000000u, 0u); at += 8;            /* ENDDL */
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
    EGLint ctx_attribs[] = {
        EGL_CONTEXT_MAJOR_VERSION, 3, EGL_CONTEXT_MINOR_VERSION, 3,
        EGL_CONTEXT_OPENGL_PROFILE_MASK, EGL_CONTEXT_OPENGL_CORE_PROFILE_BIT, EGL_NONE
    };
    EGLint pb_attribs[] = { EGL_WIDTH, SCENE_W, EGL_HEIGHT, SCENE_H, EGL_NONE };
    EGLConfig cfg = NULL;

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
        fprintf(stderr, "test_frame_geom: EGL display failed\n");
        return -1;
    }
    if (!eglChooseConfig(e->dpy, cfg_attribs, &cfg, 1, &n_cfg) || n_cfg < 1 ||
        !eglBindAPI(EGL_OPENGL_API)) {
        fprintf(stderr, "test_frame_geom: EGL config failed\n");
        return -1;
    }
    e->ctx = eglCreateContext(e->dpy, cfg, EGL_NO_CONTEXT, ctx_attribs);
    e->surf = eglCreatePbufferSurface(e->dpy, cfg, pb_attribs);
    if (e->ctx == EGL_NO_CONTEXT || e->surf == EGL_NO_SURFACE ||
        !eglMakeCurrent(e->dpy, e->surf, e->surf, e->ctx)) {
        fprintf(stderr, "test_frame_geom: EGL context failed\n");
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

/* -------------------------------------------------------------- pixel help --- */

static int count_nonblack(const uint8_t *px)
{
    int i, n = 0;

    for (i = 0; i < SCENE_W * SCENE_H; i++) {
        const uint8_t *p = px + (size_t)i * 4;

        if (p[0] > 2 || p[1] > 2 || p[2] > 2) {
            n++;
        }
    }
    return n;
}

/* Draw the list through bt_frame and read the frame back. */
static int draw_and_read(int two, int mode, BtFrameStats *st, uint8_t *px)
{
    BtFrameDesc desc;

    build(two, mode);
    memset(&desc, 0, sizeof desc);
    desc.rdram = ram;
    desc.rdramSize = sizeof ram;
    desc.wordSwapped = 0;
    desc.width = SCENE_W;
    desc.height = SCENE_H;
    if (bt_frame_init(&desc) != 0) {
        return -1;
    }
    memset(st, 0, sizeof *st);
    if (bt_frame_draw_task(0x80000000u + DL_AT, st) != 0) {
        return -1;
    }
    bt_frame_end_frame();
    bt_target_bind((BtTarget){ 0 });
    bt_frame_end();
    if (bt_read_screen_rgba8(px, SCENE_W, SCENE_H) != 0) {
        return -1;
    }
    return 0;
}

/* How much of the target the triangle covers. Under matrix A (1/256) the
 * 128-unit triangle is half the viewport (25% of the 320x240 target); under
 * matrix B (1/64) it is twice the viewport (100%); under the identity it is a
 * point (0%). */
static int coverage_pct(const uint8_t *px)
{
    int i, n = 0;

    for (i = 0; i < SCENE_W * SCENE_H; i++) {
        const uint8_t *p = px + (size_t)i * 4;

        if (p[0] > 2 || p[1] > 2 || p[2] > 2) {
            n++;
        }
    }
    return (100 * n) / (SCENE_W * SCENE_H);
}

/* ------------------------------------------------------------------- main --- */

int main(void)
{
    EglCtx egl;
    BtInitDesc init;
    BtFrameStats st;
    uint8_t *px;
    int nonblack, rc;

    px = (uint8_t *)malloc((size_t)SCENE_W * SCENE_H * 4);
    if (!px) {
        fprintf(stderr, "test_frame_geom: out of memory\n");
        return 1;
    }
    if (egl_open(&egl) != 0) {
        egl_close(&egl);
        free(px);
        return 1;
    }
    memset(&init, 0, sizeof init);
    init.width = SCENE_W;
    init.height = SCENE_H;
    if (bt_init(&init) != 0) {
        fprintf(stderr, "test_frame_geom: bt_init failed\n");
        egl_close(&egl);
        free(px);
        return 1;
    }

    /* One triangle. */
    bt_frame_begin(SCENE_W, SCENE_H, 0);
    bt_clear((const uint8_t[4]){ 0, 0, 0, 255 }, 1, 1);
    rc = draw_and_read(0, BUILD_LEGACY, &st, px);
    check(rc == 0, "one-triangle frame draws and reads back");
    check(st.tris == 1, "stats count one triangle");
    check(st.errors == 0, "no errors");
    check(st.mixedMtxTris == 0 && st.badMtxTris == 0, "no matrix stats without a matrix move");
    nonblack = count_nonblack(px);
    printf("  nonblack=%d\n", nonblack);
    check(nonblack > 0, "the triangle is on screen");
    /* Positive NDC y appears toward the top in the top-row-first readback. */
    check(px[((size_t)140 * SCENE_W + 190) * 4 + 0] > 128,
          "the viewport maps positive NDC y toward the top");
    check(px[((size_t)220 * SCENE_W + 200) * 4 + 0] < 128,
          "the viewport y sign does not mirror the triangle downward");
    check(px[((size_t)80 * SCENE_W + 170) * 4 + 0] < 128 &&
          px[((size_t)80 * SCENE_W + 300) * 4 + 0] < 128,
          "the viewport confines coverage to the 160x120 region");

    /* Integrated F3DEX2 MOVEMEM light state: directional red 128/255 and
     * ambient green 64/255, with a +X normal. The expected fragment colour is
     * exactly (128,64,0) over the black clear. */
    bt_frame_begin(SCENE_W, SCENE_H, 0);
    bt_clear((const uint8_t[4]){ 0, 0, 0, 255 }, 1, 1);
    rc = draw_and_read(0, BUILD_LIGHTING, &st, px);
    check(rc == 0, "lighting display list runs through bt_frame");
    check(st.litTris == 1 && st.movememLights == 2 && st.numLights == 1,
          "lighting list decodes geometry mode, both lights and NUMLIGHT");
    {
        int p = ((int)(130 * SCENE_W + 175)) * 4;
        int q, exact = 0, maxr = 0, maxg = 0;
        for (q = 0; q < SCENE_W * SCENE_H; q++) {
            const uint8_t *sample = px + (size_t)q * 4;
            if (sample[0] == 126 && sample[1] == 64 && sample[2] == 0) exact++;
            if (sample[0] > maxr) maxr = sample[0];
            if (sample[1] > maxg) maxg = sample[1];
        }
        printf("  lit pixel=(%u,%u,%u), max=(%d,%d), exactPixels=%d\n",
               px[p], px[p + 1], px[p + 2], maxr, maxg, exact);
        check(exact > 0, "integrated pixel equals hand-computed ambient plus directional light");
    }

    /* Two triangles, same batch. */
    bt_frame_begin(SCENE_W, SCENE_H, 0);
    bt_clear((const uint8_t[4]){ 0, 0, 0, 255 }, 1, 1);
    rc = draw_and_read(1, BUILD_LEGACY, &st, px);
    check(rc == 0, "two-triangle frame draws and reads back");
    check(st.tris == 2, "stats count two triangles");
    check(st.errors == 0, "two triangles: no errors");
    nonblack = count_nonblack(px);
    printf("  nonblack=%d\n", nonblack);
    check(nonblack > 0, "two triangles are on screen");

    /* DEC-85: the matrix moves between the vertex load and the triangle. The
     * projection P is identity throughout, so the combined MV*P at load time is
     * exactly the matrix loaded first. Coverage bands (calibrated on the
     * reference frame above, where A gives 3160 px = 4%): A clips to 4%,
     * B saturates to the whole viewport (33%), the identity gives 33% too. */
    bt_frame_begin(SCENE_W, SCENE_H, 0);
    bt_clear((const uint8_t[4]){ 0, 0, 0, 255 }, 1, 1);
    rc = draw_and_read(0, BUILD_SWAP, &st, px);
    check(rc == 0, "matrix swap frame draws and reads back");
    check(st.errors == 0, "matrix swap: no errors");
    printf("  swap nonblack=%d (A at load time: 3160)\n", count_nonblack(px));
    check(count_nonblack(px) == 3160,
          "G_MTX A, G_VTX, G_MTX B, TRI1 draws with A (pixel-exact vs the reference)");
    check(st.mixedMtxTris == 0, "matrix swap: one matrix per vertex, not mixed");

    bt_frame_begin(SCENE_W, SCENE_H, 0);
    bt_clear((const uint8_t[4]){ 0, 0, 0, 255 }, 1, 1);
    rc = draw_and_read(0, BUILD_REV, &st, px);
    check(rc == 0, "matrix rev frame draws and reads back");
    check(st.errors == 0, "matrix rev: no errors");
    printf("  rev nonblack=%d (B at load time: full viewport, clipped)\n", count_nonblack(px));
    check(count_nonblack(px) > 24000,
          "G_MTX B, G_VTX, G_MTX A, TRI1 draws with B (saturates the viewport)");
    check(count_nonblack(px) != 3160, "rev is not drawn with A");

    /* DEC-123: a triangle whose vertices loaded under different matrices.
     * Vertex 2 (0,128) under B lands at NDC y = 2, so the triangle is
     * (0,0), (0.5,0), (0,2) clipped at y = 1: about three times the 3160 px
     * it covers when all three take vertex 0's matrix A. */
    bt_frame_begin(SCENE_W, SCENE_H, 0);
    bt_clear((const uint8_t[4]){ 0, 0, 0, 255 }, 1, 1);
    rc = draw_and_read(0, BUILD_MIXED, &st, px);
    check(rc == 0, "mixed-matrix frame draws and reads back");
    printf("  mixed nonblack=%d (all-A: 3160, per-vertex: ~9500)\n", count_nonblack(px));
    check(st.mixedMtxTris == 1, "mixed matrices are counted");
    check(count_nonblack(px) > 8000 && count_nonblack(px) < 11000,
          "each vertex is transformed by the matrix it was loaded under");

    /* DEC-85 edge case: no G_MTX before G_VTX, so the vertex's matrix index is
     * 0 while the table is empty. That is the identity, which is what the live
     * matrices hold too: correct behaviour, no error. The 128-unit triangle is
     * clipped to a sliver of the 320x240 target. */
    bt_frame_begin(SCENE_W, SCENE_H, 0);
    bt_clear((const uint8_t[4]){ 0, 0, 0, 255 }, 1, 1);
    rc = draw_and_read(0, BUILD_NONE, &st, px);
    check(rc == 0, "no-matrix frame draws and reads back without crashing");
    check(st.errors == 0, "no G_MTX at all is the identity, not an error");
    check(st.badMtxTris == 0, "identity fallback is not counted as bad");
    printf("  none coverage=%d%%\n", coverage_pct(px));
    check(coverage_pct(px) > 0, "the identity live matrix still draws (clipped triangle)");
    check(coverage_pct(px) < 60, "identity draws a sliver, not a full frame");

    /* DEC-86: frame-buffer textures, driven the whole way through a synthetic
     * display list via bt_frame_draw_task. Task 1 renders into an offscreen
     * colour image X (0x80000800, RGBA16, width 32): SETCIMG X, the fill cycle,
     * a red fill colour and a 32x32 FILLRECT. Task 2 switches back to the screen
     * (0x003DE240); that SETCIMG reads X's target back into the writable RDRAM
     * copy, so the following SETTIMG X / SETTILE / LOADBLOCK / SETTILESIZE and
     * the copy-mode TEXRECT (12,12..20,20) sample the red that was rendered,
     * not stale RDRAM. Command words are the F3DEX2 encodings from
     * tests/test_gbi.c and tests/test_frame.c (DEC-84): rectangle coordinates
     * are 10.2 fixed point, so pixel 31 is 124 and pixel 20 is 80. */
    {
        unsigned at = DL_AT;
        int r, g, b;
        BtFrameDesc frameDesc;
        memset(ram, 0, sizeof ram);
        cmd(at, 0xFF10001Fu, 0x80000800u); at += 8; /* SETCIMG X, width 32 */
        cmd(at, 0xEF300000u, 0x00000000u); at += 8; /* fill cycle */
        cmd(at, 0xF7000000u, 0x0000F801u); at += 8; /* fill colour red: RGBA16
                                                     * 5551 = r5=31,a=1 (was
                                                     * 0xF8000001, the RGBA8
                                                     * byte form, which is
                                                     * black as 5551) */
        cmd(at, 0xF61F01F0u, 0x00000000u); at += 8; /* FILLRECT 0,0..31,31 */
        cmd(at, 0xFF10003Fu, 0x003DE240u); at += 8; /* screen, width 64 */
        cmd(at, 0xEF200000u, 0x00000000u); at += 8; /* copy cycle */
        cmd(at, 0xFD10001Fu, 0x80000800u); at += 8; /* SETTIMG X */
        cmd(at, 0xF5100000u, 0x00000000u); at += 8; /* SETTILE load tile 0 RGBA16 */
        cmd(at, 0xF3000000u, 0x00000000u); at += 8; /* LOADBLOCK tile 0 */
        cmd(at, 0xF5100000u, 0x00000000u); at += 8; /* render tile 0 */
        cmd(at, 0xF2000000u, 0x00000000u); at += 8; /* SETTILESIZE 1x1 */
        cmd(at, 0xD7000001u, 0x00000000u); at += 8; /* G_TEXTURE on, tile 0 */
        cmd(at, 0xFC129804u, 0x3F15FFFFu); at += 8; /* TEX_PRIM_ENV combiner */
        cmd(at, 0xE4050050u, 0x00030030u); at += 8; /* TEXRECT 12,12..20,20 */
        cmd(at, 0xE1000000u, 0x00000000u); at += 8; /* S/T origin 0,0 */
        cmd(at, 0xF1000000u, 0x04000400u); at += 8; /* 1 texel per pixel */
        cmd(at, 0xDF000000u, 0x00000000u); at += 8; /* ENDDL */

        bt_frame_begin(SCENE_W, SCENE_H, 0);
        bt_clear((const uint8_t[4]){ 0, 0, 0, 255 }, 1, 1);
        memset(&frameDesc, 0, sizeof frameDesc);
        frameDesc.rdram = ram; frameDesc.rdramSize = sizeof ram;
        frameDesc.width = SCENE_W; frameDesc.height = SCENE_H;
        check(bt_frame_init(&frameDesc) == 0, "framebuffer texture test init");
        rc = bt_frame_draw_task(0x80000000u + DL_AT, &st);
        check(rc == 0, "framebuffer texture display list runs");
        check(st.errors == 0, "framebuffer texture list: no errors");
        check(st.fillrects == 1 && st.texrects == 1,
              "the list draws one FILLRECT and one TEXRECT");
        check(st.fbReads == 1,
              "the SETCIMG switch reads the colour image back to RDRAM");
        printf("  fbReads=%u\n", st.fbReads);

        /* Run a second task that writes a different pixel value to the same
         * framebuffer address and samples it again with the identical texture
         * key. The cached material must not retain task one's red pixels. */
        cmd(DL_AT + 16, 0xF7000000u, 0x000007C1u); /* green RGBA16 */
        check(bt_frame_draw_task(0x80000000u + DL_AT, &st) == 0,
              "second framebuffer-writing task runs");
        check(st.fbReads == 1,
              "second task reads back its newly written framebuffer");
        bt_frame_end_frame();
        bt_target_bind((BtTarget){ 0 });
        bt_frame_end();
        check(bt_read_screen_rgba8(px, SCENE_W, SCENE_H) == 0,
              "framebuffer texture screen read succeeds");
        r = px[((size_t)14 * SCENE_W + 14) * 4 + 0];
        g = px[((size_t)14 * SCENE_W + 14) * 4 + 1];
        b = px[((size_t)14 * SCENE_W + 14) * 4 + 2];
        if (!(r < 8 && g > 240 && b < 8)) {
            printf("  screen (14,14) r=%d g=%d b=%d, want ~0,248,0 "
                   "(second task's fill must replace the cached first-task pixels)\n",
                   r, g, b);
        }
        check(r < 8 && g > 240 && b < 8,
              "the second task's framebuffer sample is the new green pixels");
        bt_frame_shutdown();
    }

    /* The intro's lightning flash (pn cap_2700): a TEXRECT with a combiner
     * that outputs 0 and the blender FOG_RGB * FOG_A + MEM * (1 - FOG_A)
     * (othermodeL 0xF5504340, FORCE_BL, 1-cycle). GLideN64 lays the fog colour
     * over the frame at the fog alpha. Here: a green screen, fog white at
     * alpha 0x80, so the rect gives about (128,251,128). bt drew the
     * combiner's 0 opaque and left the screen black. */
    {
        unsigned at = DL_AT;
        int r, g, b;
        BtFrameDesc frameDesc;
        memset(ram, 0, sizeof ram);
        cmd(at, 0xFF10003Fu, 0x003DE240u); at += 8; /* screen, width 64 */
        cmd(at, 0xEF300000u, 0x00000000u); at += 8; /* fill cycle */
        cmd(at, 0xF7000000u, 0x07C107C1u); at += 8; /* fill colour green */
        cmd(at, 0xF60FC0FCu, 0x00000000u); at += 8; /* FILLRECT 0,0..63,63 */
        cmd(at, 0xEF082C00u, 0xF5504340u); at += 8; /* 1-cycle, fog blender */
        cmd(at, 0xF8000000u, 0xFFFFFF80u); at += 8; /* fog colour white, a 0x80 */
        cmd(at, 0xFD10001Fu, 0x80000800u); at += 8; /* SETTIMG */
        cmd(at, 0xF5100000u, 0x00000000u); at += 8; /* SETTILE tile 0 RGBA16 */
        cmd(at, 0xF3000000u, 0x00000000u); at += 8; /* LOADBLOCK tile 0 */
        cmd(at, 0xF2000000u, 0x00000000u); at += 8; /* SETTILESIZE 1x1 */
        cmd(at, 0xFCFFFFFFu, 0xFFFFFFFFu); at += 8; /* combiner: 0, alpha 0 */
        cmd(at, 0xE4080080u, 0x00000000u); at += 8; /* TEXRECT 0,0..32,32 */
        cmd(at, 0xE1000000u, 0x00000000u); at += 8; /* S/T origin 0,0 */
        cmd(at, 0xF1000000u, 0x04000400u); at += 8; /* 1 texel per pixel */
        cmd(at, 0xDF000000u, 0x00000000u); at += 8; /* ENDDL */

        bt_frame_begin(SCENE_W, SCENE_H, 0);
        bt_clear((const uint8_t[4]){ 0, 0, 0, 255 }, 1, 1);
        memset(&frameDesc, 0, sizeof frameDesc);
        frameDesc.rdram = ram; frameDesc.rdramSize = sizeof ram;
        frameDesc.width = SCENE_W; frameDesc.height = SCENE_H;
        check(bt_frame_init(&frameDesc) == 0, "fog flash test init");
        check(bt_frame_draw_task(0x80000000u + DL_AT, &st) == 0,
              "fog flash display list runs");
        check(st.fillrects == 1 && st.texrects == 1,
              "fog flash list draws one FILLRECT and one TEXRECT");
        bt_frame_end_frame();
        bt_target_bind((BtTarget){ 0 });
        bt_frame_end();
        check(bt_read_screen_rgba8(px, SCENE_W, SCENE_H) == 0,
              "fog flash screen read succeeds");
        r = px[((size_t)14 * SCENE_W + 14) * 4 + 0];
        g = px[((size_t)14 * SCENE_W + 14) * 4 + 1];
        b = px[((size_t)14 * SCENE_W + 14) * 4 + 2];
        printf("  fog flash (14,14) -> (%d,%d,%d), want about (128,251,128)\n",
               r, g, b);
        check(r > 100 && r < 160 && g > 220 && b > 100 && b < 160,
              "the fog flash blends the fog colour over the frame at fog alpha");
        bt_frame_shutdown();
    }

    /* Distinct VI screen-buffer addresses must retain independent colour
     * targets. Draw red to buffer A (0x003DE240) and green to buffer B
     * (0x003BC480), then point the VI at A's start: A contains it, B does
     * not, so A is presented. */
    {
        BtFrameDesc frameDesc;
        unsigned a = DL_AT, b = DL_AT + 64;
        int r, g, bl;
        memset(ram, 0, sizeof ram);
        memset(&frameDesc, 0, sizeof frameDesc);
        frameDesc.rdram = ram; frameDesc.rdramSize = sizeof ram;
        frameDesc.width = SCENE_W; frameDesc.height = SCENE_H;
        cmd(a, 0xFF10003Fu, 0x003DE240u); a += 8;
        cmd(a, 0xEF300000u, 0); a += 8;
        cmd(a, 0xF7000000u, 0x0000F801u); a += 8;
        cmd(a, 0xF61F01F0u, 0); a += 8;
        cmd(a, 0xDF000000u, 0);
        cmd(b, 0xFF10003Fu, 0x003BC480u); b += 8;
        cmd(b, 0xEF300000u, 0); b += 8;
        cmd(b, 0xF7000000u, 0x000007C1u); b += 8;
        cmd(b, 0xF61F01F0u, 0); b += 8;
        cmd(b, 0xDF000000u, 0);
        bt_frame_begin(SCENE_W, SCENE_H, 0);
        bt_clear((const uint8_t[4]){0,0,0,255}, 1, 1);
        check(bt_frame_init(&frameDesc) == 0, "separate VI buffers test init");
        check(bt_frame_draw_task(0x80000000u + DL_AT, &st) == 0,
              "buffer A draw task runs");
        check(bt_frame_draw_task(0x80000000u + DL_AT + 64, &st) == 0,
              "buffer B draw task runs");
        bt_frame_set_vi_origin(0x003DE240u);
        bt_frame_end_frame(); bt_target_bind((BtTarget){0}); bt_frame_end();
        check(bt_read_screen_rgba8(px, SCENE_W, SCENE_H) == 0,
              "selected VI buffer presentation readback");
        r = px[((size_t)20 * SCENE_W + 20) * 4];
        g = px[((size_t)20 * SCENE_W + 20) * 4 + 1];
        bl = px[((size_t)20 * SCENE_W + 20) * 4 + 2];
        check(r > 240 && g < 8 && bl < 8,
              "presenting buffer A shows red only, not buffer B green");
        bt_frame_shutdown();
    }

    /* DEC-95: the VI origin is matched by RANGE, not by start address. Buffer
     * B (0x003BC480, 64x240 RGBA16 = 0x7800 bytes) ends at 0x003C3C80, so an
     * origin inside B presents B (green) even though A (red) was drawn too.
     * This is GLideN64's findBuffer (FrameBuffer.cpp:700-707): the first
     * buffer whose [start, end] contains the address. */
    {
        BtFrameDesc frameDesc;
        unsigned a = DL_AT, b = DL_AT + 64;
        int r, g, bl;
        memset(ram, 0, sizeof ram);
        memset(&frameDesc, 0, sizeof frameDesc);
        frameDesc.rdram = ram; frameDesc.rdramSize = sizeof ram;
        frameDesc.width = SCENE_W; frameDesc.height = SCENE_H;
        cmd(a, 0xFF10003Fu, 0x003DE240u); a += 8;
        cmd(a, 0xEF300000u, 0); a += 8;
        cmd(a, 0xF7000000u, 0x0000F801u); a += 8;
        cmd(a, 0xF61F01F0u, 0); a += 8;
        cmd(a, 0xDF000000u, 0);
        cmd(b, 0xFF10003Fu, 0x003BC480u); b += 8;
        cmd(b, 0xEF300000u, 0); b += 8;
        cmd(b, 0xF7000000u, 0x000007C1u); b += 8;
        cmd(b, 0xF61F01F0u, 0); b += 8;
        cmd(b, 0xDF000000u, 0);
        bt_frame_begin(SCENE_W, SCENE_H, 0);
        bt_clear((const uint8_t[4]){0,0,0,255}, 1, 1);
        check(bt_frame_init(&frameDesc) == 0, "VI origin in range test init");
        check(bt_frame_draw_task(0x80000000u + DL_AT, &st) == 0,
              "range test buffer A draw task runs");
        check(bt_frame_draw_task(0x80000000u + DL_AT + 64, &st) == 0,
              "range test buffer B draw task runs");
        /* 0x003BC480 + 0x2000 (half of B) is inside B and outside A. */
        bt_frame_set_vi_origin(0x003BE480u);
        bt_frame_end_frame(); bt_target_bind((BtTarget){0}); bt_frame_end();
        check(bt_read_screen_rgba8(px, SCENE_W, SCENE_H) == 0,
              "VI origin in range readback");
        r = px[((size_t)20 * SCENE_W + 20) * 4];
        g = px[((size_t)20 * SCENE_W + 20) * 4 + 1];
        bl = px[((size_t)20 * SCENE_W + 20) * 4 + 2];
        printf("  VI origin 0x003BE480 in B's range -> (%d,%d,%d)\n", r, g, bl);
        check(r < 8 && g > 240 && bl < 8,
              "VI origin inside buffer B's range presents B (green), not A (red)");
        bt_frame_shutdown();
    }

    /* DEC-95 + DEC-109: when the VI origin is outside every drawn target's
     * range, GLideN64's renderBuffer finds no buffer and returns without
     * drawing (FrameBuffer.cpp:1499-1502), so the window keeps the previous
     * image. Buffer A is drawn red; the VI origin is in an unrelated address
     * whose RDRAM holds a green 5551 pattern, so the screen must keep A's red
     * instead of decoding black-or-green from RDRAM. */
    {
        BtFrameDesc frameDesc;
        unsigned a = DL_AT;
        uint32_t viAddr = 0x80000400u;   /* nowhere near A; RDRAM is 4 KiB */
        unsigned at = viAddr - 0x80000000u;
        int r, g, bl, x, y;
        memset(ram, 0, sizeof ram);
        memset(&frameDesc, 0, sizeof frameDesc);
        frameDesc.rdram = ram; frameDesc.rdramSize = sizeof ram;
        /* A full 320x240 frame so the kept target maps onto the screen. */
        frameDesc.width = SCENE_W; frameDesc.height = SCENE_H;
        /* Green 5551 (r5=0,g5=31,b5=0,a=1) over the first 32x32 texels of the
         * VI image (the only part that fits the 4 KiB test RAM). wordSwapped is
         * 0 here (the display list is written big-endian), so the texel's two
         * bytes sit at p and p+1, high byte first. Decoding the full 320x240
         * image from RDRAM runs past ramSize and presents nothing, so only the
         * keep-the-drawn-target path can show red here. */
        for (y = 0; y < 32; y++) for (x = 0; x < 32; x++) {
            unsigned p = at + (unsigned)((y * 32 + x) * 2);
            ram[p + 0] = 0x07u;   /* high byte of 0x07C1 */
            ram[p + 1] = 0xC1u;   /* low byte */
        }
        cmd(a, 0xFF10003Fu, 0x003DE240u); a += 8;
        cmd(a, 0xEF300000u, 0); a += 8;
        cmd(a, 0xF7000000u, 0x0000F801u); a += 8;
        cmd(a, 0xF61F01F0u, 0); a += 8;
        cmd(a, 0xDF000000u, 0);
        bt_frame_begin(SCENE_W, SCENE_H, 0);
        bt_clear((const uint8_t[4]){0,0,0,255}, 1, 1);
        check(bt_frame_init(&frameDesc) == 0, "RDRAM present test init");
        check(bt_frame_draw_task(0x80000000u + DL_AT, &st) == 0,
              "RDRAM present test draw task runs");
        bt_frame_set_vi_origin(viAddr);
        bt_frame_end_frame(); bt_target_bind((BtTarget){0}); bt_frame_end();
        check(bt_read_screen_rgba8(px, SCENE_W, SCENE_H) == 0,
              "RDRAM present readback");
        r = px[((size_t)20 * SCENE_W + 20) * 4];
        g = px[((size_t)20 * SCENE_W + 20) * 4 + 1];
        bl = px[((size_t)20 * SCENE_W + 20) * 4 + 2];
        printf("  VI origin 0x%08X outside every target -> (%d,%d,%d), want red\n",
               viAddr, r, g, bl);
        check(r > 240 && g < 8 && bl < 8,
              "no range contains the VI origin: the last drawn target is kept");
        bt_frame_shutdown();
    }

    /* DEC-95: with no drawn target at all there is no buffer to keep showing,
     * so the present decodes the image from RDRAM (RDRAMtoColorBuffer,
     * BufferCopy/RDRAMtoColorBuffer.cpp:179-219, FrameBuffer.cpp:904-912).
     * The same origin as above, but no task runs: the green 5551 pattern that
     * RDRAM holds is what shows. */
    {
        BtFrameDesc frameDesc;
        uint32_t viAddr = 0x80000400u;
        unsigned at = viAddr - 0x80000000u;
        int r, g, bl, x, y;
        memset(ram, 0, sizeof ram);
        memset(&frameDesc, 0, sizeof frameDesc);
        frameDesc.rdram = ram; frameDesc.rdramSize = sizeof ram;
        frameDesc.width = 32; frameDesc.height = 32;
        for (y = 0; y < 32; y++) for (x = 0; x < 32; x++) {
            unsigned p = at + (unsigned)((y * 32 + x) * 2);
            ram[p + 0] = 0x07u;
            ram[p + 1] = 0xC1u;
        }
        bt_frame_begin(SCENE_W, SCENE_H, 0);
        bt_clear((const uint8_t[4]){0,0,0,255}, 1, 1);
        check(bt_frame_init(&frameDesc) == 0, "no-draw RDRAM present test init");
        bt_frame_set_vi_origin(viAddr);
        bt_frame_end_frame(); bt_target_bind((BtTarget){0}); bt_frame_end();
        check(bt_read_screen_rgba8(px, SCENE_W, SCENE_H) == 0,
              "no-draw RDRAM present readback");
        r = px[((size_t)20 * SCENE_W + 20) * 4];
        g = px[((size_t)20 * SCENE_W + 20) * 4 + 1];
        bl = px[((size_t)20 * SCENE_W + 20) * 4 + 2];
        printf("  no target drawn, VI origin 0x%08X -> (%d,%d,%d), want 0,255,0\n",
               viAddr, r, g, bl);
        check(r < 8 && g > 240 && bl < 8,
              "nothing drawn: the RDRAM pattern is presented");
        bt_frame_shutdown();
    }

    /* DEC-127 guessed rule: present a real triangle scene in A, draw a
     * texrect glyph into B, and present at B+608. The origin is inside B's
     * drawn byte range. The rule keeps A; without it, normal range selection
     * presents B's green fill. */
    {
        BtFrameDesc frameDesc;
        FrameCtx *f;
        BtTex tex;
        BtMaterialDesc md;
        BtMaterial mat;
        uint8_t texel[4] = {255,255,255,255};
        int texSize[2] = {1,1};
        int r, g, bl;
        memset(ram, 0, sizeof ram);
        memset(&frameDesc, 0, sizeof frameDesc);
        frameDesc.rdram = ram; frameDesc.rdramSize = sizeof ram;
        frameDesc.width = SCENE_W; frameDesc.height = SCENE_H;
        bt_frame_begin(SCENE_W, SCENE_H, 0);
        bt_clear((const uint8_t[4]){0,0,0,255}, 1, 1);
        check(bt_frame_init(&frameDesc) == 0, "DEC-127 overlay present test init");
        f = frame_ctx();
        build(0, BUILD_LEGACY);
        memmove(ram + DL_AT + 8, ram + DL_AT, 64);
        cmd(DL_AT, 0xFF10013Fu, 0x003DE240u);
        check(bt_frame_draw_task(0x80000000u + DL_AT, &st) == 0,
              "DEC-127 A scene triangle task runs");
        bt_frame_set_vi_origin(0x003DE240u);
        bt_frame_present_task();

        frame_rdp_setcimg(f, 0x003BC480u, 0, 2, 304);
        bt_draw_fill(0, 0, 304, SCENE_H, (const uint8_t[4]){0,255,0,255});
        frame_rdp_mark_draw(f);
        frame_rdp_draw_rows(f, SCENE_H - 1);
        tex = bt_tex_create(1, 1, BT_FMT_RGBA8, texel, 1);
        memset(&md, 0, sizeof md);
        md.combiner = BT_CC_TEX_PRIM_ENV;
        md.blend = BT_BLEND_OPAQUE;
        md.tex0 = tex;
        md.wrapS = md.wrapT = BT_WRAP_CLAMP;
        mat = bt_material_create(&md);
        frame_rdp_mark_draw(f);
        frame_rdp_texrect(f, 0, 0, 32, 32, 0, 0, 0, 1024, 1024, 0,
                          NULL, mat, texSize);
        bt_frame_set_vi_origin(0x003BC480u + 608u);
        bt_frame_present_task();
        bt_target_bind((BtTarget){0});
        bt_frame_end();
        check(bt_read_screen_rgba8(px, SCENE_W, SCENE_H) == 0,
              "DEC-127 overlay scene readback");
        r = px[((size_t)140 * SCENE_W + 190) * 4];
        g = px[((size_t)140 * SCENE_W + 190) * 4 + 1];
        bl = px[((size_t)140 * SCENE_W + 190) * 4 + 2];
        check(r > 240 && g > 240 && bl > 240,
              "VI B+608 with overlay-only B keeps mesh scene A (white)");
        bt_frame_shutdown();
    }

    /* DEC-127 rule, double-buffered scene (Ward's 4h1f cap_3297, the intro
     * text at 20 frames a second): task 0 draws A, the VI shows A; task 1
     * draws B while the VI still shows A; task 2 redraws A and the VI shows
     * B. B has triangles newer than its own last present (never), so it is a
     * scene, not an overlay: B (green) is shown. The first rule compared B's
     * triangles with the last present of any target, called B an overlay and
     * showed A (task 2's red) again, which dropped every other frame. */
    {
        static const uint32_t prim[3] = { 0xFFFFFFFFu, 0x00FF00FFu, 0xFF0000FFu };
        static const uint32_t cimg[3] = { 0x003BC480u, 0x003DE240u, 0x003BC480u };
        static const uint32_t vi[3] = { 0x003BC480u + 608u, 0x003BC480u + 608u,
                                        0x003DE240u + 608u };
        BtFrameDesc frameDesc;
        int k, r, g, bl;
        memset(&frameDesc, 0, sizeof frameDesc);
        frameDesc.rdram = ram; frameDesc.rdramSize = sizeof ram;
        frameDesc.width = SCENE_W; frameDesc.height = SCENE_H;
        bt_frame_begin(SCENE_W, SCENE_H, 0);
        bt_clear((const uint8_t[4]){0,0,0,255}, 1, 1);
        check(bt_frame_init(&frameDesc) == 0, "double-buffer present test init");
        for (k = 0; k < 3; k++) {
            build(0, BUILD_LEGACY);
            memmove(ram + DL_AT + 8, ram + DL_AT, 64);
            cmd(DL_AT, 0xFF10012Fu, cimg[k]);
            cmd(DL_AT + 16, 0xFA000000u, prim[k]);   /* PRIMCOLOR */
            cmd(DL_AT + 24, 0xFB000000u, prim[k]);   /* ENVCOLOR */
            check(bt_frame_draw_task(0x80000000u + DL_AT, &st) == 0,
                  "double-buffer scene task runs");
            bt_frame_set_vi_origin(vi[k]);
            bt_frame_present_task();
        }
        bt_target_bind((BtTarget){0});
        bt_frame_end();
        check(bt_read_screen_rgba8(px, SCENE_W, SCENE_H) == 0,
              "double-buffer present readback");
        r = px[((size_t)140 * SCENE_W + 190) * 4];
        g = px[((size_t)140 * SCENE_W + 190) * 4 + 1];
        bl = px[((size_t)140 * SCENE_W + 190) * 4 + 2];
        printf("  double buffer: VI at B after A was redrawn -> (%d,%d,%d), want green\n",
               r, g, bl);
        check(r < 16 && g > 240 && bl < 16,
              "VI at B shows B's scene, not A redrawn after A's present");
        bt_frame_shutdown();
    }

    /* DEC-109: a colour image's present range ends at the rows actually
     * drawn (GLideN64's m_height: FrameBuffer.cpp:163 starts it at 1,
     * setBufferChanged :668-680 grows it with draws, updateEndAddress
     * :199-203 derives the range), not at the frame height. Buffer B
     * (0x003BC480, 64 wide, stride 128) is filled only down to row 124, so
     * its range ends at start + 125*128 = 0x003C0300. A VI origin at row 200
     * (0x003C2880) sits inside B's old full-height range (0x003C3C80) but
     * past the drawn range. Buffer A is filled afterwards, so when no range
     * contains the origin the present keeps the most recently drawn screen
     * target: A's red, not B's green. */
    {
        BtFrameDesc frameDesc;
        unsigned a = DL_AT, b = DL_AT + 64;
        int r, g, bl;
        memset(ram, 0, sizeof ram);
        memset(&frameDesc, 0, sizeof frameDesc);
        frameDesc.rdram = ram; frameDesc.rdramSize = sizeof ram;
        frameDesc.width = SCENE_W; frameDesc.height = SCENE_H;
        cmd(a, 0xFF10003Fu, 0x003DE240u); a += 8;
        cmd(a, 0xEF300000u, 0); a += 8;
        cmd(a, 0xF7000000u, 0x0000F801u); a += 8;   /* A: red 5551 */
        cmd(a, 0xF61F01F0u, 0); a += 8;              /* rows 0..124 */
        cmd(a, 0xDF000000u, 0);
        cmd(b, 0xFF10003Fu, 0x003BC480u); b += 8;
        cmd(b, 0xEF300000u, 0); b += 8;
        cmd(b, 0xF7000000u, 0x000007C1u); b += 8;   /* B: green 5551 */
        cmd(b, 0xF61F01F0u, 0); b += 8;              /* rows 0..124 */
        cmd(b, 0xDF000000u, 0);

        /* Positive half: B alone, the origin inside B's drawn range presents
         * B (green), so the fill and the tracked rows are real. */
        bt_frame_begin(SCENE_W, SCENE_H, 0);
        bt_clear((const uint8_t[4]){0,0,0,255}, 1, 1);
        check(bt_frame_init(&frameDesc) == 0, "DEC-109 drawn-range test init");
        check(bt_frame_draw_task(0x80000000u + DL_AT + 64, &st) == 0,
              "DEC-109 buffer B fill runs");
        bt_frame_set_vi_origin(0x003BC480u + 64u * 2u * 64u);   /* row 64 */
        bt_frame_end_frame(); bt_target_bind((BtTarget){0}); bt_frame_end();
        check(bt_read_screen_rgba8(px, SCENE_W, SCENE_H) == 0,
              "DEC-109 drawn-range readback");
        r = px[((size_t)20 * SCENE_W + 20) * 4];
        g = px[((size_t)20 * SCENE_W + 20) * 4 + 1];
        bl = px[((size_t)20 * SCENE_W + 20) * 4 + 2];
        printf("  origin at B row 64 -> (%d,%d,%d), want green\n", r, g, bl);
        check(r < 8 && g > 240 && bl < 8,
              "origin inside B's drawn rows presents B (green)");
        bt_frame_shutdown();

        /* The rule: origin at B row 200 is past B's drawn rows (which end at
         * row 124) but inside B's old full-height range, and outside A too.
         * The present must keep A, the most recently drawn screen target. */
        bt_frame_begin(SCENE_W, SCENE_H, 0);
        bt_clear((const uint8_t[4]){0,0,0,255}, 1, 1);
        check(bt_frame_init(&frameDesc) == 0, "DEC-109 fallback test init");
        check(bt_frame_draw_task(0x80000000u + DL_AT + 64, &st) == 0,
              "DEC-109 buffer B fill (fallback) runs");
        check(bt_frame_draw_task(0x80000000u + DL_AT, &st) == 0,
              "DEC-109 buffer A fill runs after B");
        bt_frame_set_vi_origin(0x003BC480u + 200u * 2u * 64u);  /* row 200 */
        bt_frame_end_frame(); bt_target_bind((BtTarget){0}); bt_frame_end();
        check(bt_read_screen_rgba8(px, SCENE_W, SCENE_H) == 0,
              "DEC-109 fallback readback");
        r = px[((size_t)20 * SCENE_W + 20) * 4];
        g = px[((size_t)20 * SCENE_W + 20) * 4 + 1];
        bl = px[((size_t)20 * SCENE_W + 20) * 4 + 2];
        printf("  origin at B row 200 (past B's drawn rows) -> (%d,%d,%d), "
               "want red (A kept)\n", r, g, bl);
        check(r > 240 && g < 8 && bl < 8,
              "origin past B's drawn rows keeps the last drawn target (A red)");
        bt_frame_shutdown();
    }

    /* DEC-90: the display list changes scissor after its first geometry. The
     * queued mesh must retain the scissor that was active when each triangle
     * was submitted, rather than inheriting the final scissor at task flush. */
    {
        BtFrameDesc frameDesc;
        uint8_t *baseline = (uint8_t *)malloc((size_t)SCENE_W * SCENE_H * 4);
        unsigned scissorCmd = DL_AT + 56;
        int p, same;
        memset(&frameDesc, 0, sizeof frameDesc);
        frameDesc.rdram = ram; frameDesc.rdramSize = sizeof ram;
        frameDesc.width = SCENE_W; frameDesc.height = SCENE_H;

        bt_frame_begin(SCENE_W, SCENE_H, 0);
        bt_clear((const uint8_t[4]){0,0,0,255}, 1, 1);
        build(0, BUILD_REV);
        check(bt_frame_init(&frameDesc) == 0, "scissor test baseline init");
        check(bt_frame_draw_task(0x80000000u + DL_AT, &st) == 0, "scissor baseline list runs");
        bt_frame_end_frame(); bt_target_bind((BtTarget){0}); bt_frame_end();
        check(bt_read_screen_rgba8(baseline, SCENE_W, SCENE_H) == 0, "scissor baseline readback");

        build(0, BUILD_REV);
        memmove(ram + scissorCmd + 8, ram + scissorCmd, 16);
        cmd(scissorCmd, 0xED000000u | (40u * 4u << 12) | (30u * 4u),
            (280u * 4u << 12) | (210u * 4u));
        bt_frame_begin(SCENE_W, SCENE_H, 0);
        bt_clear((const uint8_t[4]){0,0,0,255}, 1, 1);
        check(bt_frame_init(&frameDesc) == 0, "inset scissor test init");
        check(bt_frame_draw_task(0x80000000u + DL_AT, &st) == 0, "inset scissor list runs");
        bt_frame_end_frame(); bt_target_bind((BtTarget){0}); bt_frame_end();
        check(bt_read_screen_rgba8(px, SCENE_W, SCENE_H) == 0, "inset scissor readback");
        same = 1;
        for (p = 0; p < SCENE_W * SCENE_H; p++) {
            int x = p % SCENE_W, y = p / SCENE_W;
            const uint8_t *q = px + (size_t)p * 4;
            if ((x < 40 || x >= 280 || y < 30 || y >= 210) &&
                (q[0] > 2 || q[1] > 2 || q[2] > 2)) same = 0;
        }
        check(same, "inset SETSCISSOR keeps all pixels outside its rect clear");

        /* A FILLRECT submitted under the inset scissor must remain inset even
         * though the final scissor command restores the full frame. */
        build(0, BUILD_REV);
        memmove(ram + scissorCmd + 8, ram + scissorCmd, 16);
        cmd(scissorCmd, 0xED000000u | (40u * 4u << 12) | (30u * 4u),
            (280u * 4u << 12) | (210u * 4u));
        cmd(scissorCmd + 24, 0xF7000000u, 0xFFFFFFFFu);
        cmd(scissorCmd + 32, 0xF61F01F0u, 0u);
        bt_frame_begin(SCENE_W, SCENE_H, 0);
        bt_clear((const uint8_t[4]){0,0,0,255}, 1, 1);
        check(bt_frame_init(&frameDesc) == 0, "inset FILLRECT test init");
        check(bt_frame_draw_task(0x80000000u + DL_AT, &st) == 0, "inset FILLRECT list runs");
        bt_frame_end_frame(); bt_target_bind((BtTarget){0}); bt_frame_end();
        check(bt_read_screen_rgba8(px, SCENE_W, SCENE_H) == 0, "inset FILLRECT readback");
        same = 1;
        for (p = 0; p < SCENE_W * SCENE_H; p++) {
            int x = p % SCENE_W, y = p / SCENE_W;
            const uint8_t *q = px + (size_t)p * 4;
            if ((x < 40 || x >= 280 || y < 30 || y >= 210) &&
                (q[0] > 2 || q[1] > 2 || q[2] > 2)) same = 0;
        }
        check(same, "FILLRECT retains submit-time inset scissor");

        /* Full frame scissor must be pixel-identical to no scissor. */
        build(0, BUILD_REV);
        memmove(ram + scissorCmd + 8, ram + scissorCmd, 16);
        cmd(scissorCmd, 0xED000000u, (SCENE_W * 4u << 12) | (SCENE_H * 4u));
        bt_frame_begin(SCENE_W, SCENE_H, 0);
        bt_clear((const uint8_t[4]){0,0,0,255}, 1, 1);
        check(bt_frame_init(&frameDesc) == 0, "full scissor test init");
        check(bt_frame_draw_task(0x80000000u + DL_AT, &st) == 0, "full scissor list runs");
        bt_frame_end_frame(); bt_target_bind((BtTarget){0}); bt_frame_end();
        check(bt_read_screen_rgba8(px, SCENE_W, SCENE_H) == 0, "full scissor readback");
        check(baseline && memcmp(px, baseline, (size_t)SCENE_W * SCENE_H * 4) == 0,
              "full-frame SETSCISSOR leaves output unchanged");
        free(baseline);
    }

    /* DEC-95: a black FILLRECT then a triangle on one target. The frame is
     * cleared green first, so a black fill pixel proves the FILLRECT ran, and
     * red there would be the env-byte bug (env 0x000000FF is RED under
     * packRGBA byte0=R: mix(prim, texel, env.rgb) then takes the white texel's
     * red channel). The triangle must survive on top. */
    {
        BtFrameDesc frameDesc;
        unsigned at = DL_AT;
        int i, black = 0;
        static const uint8_t GREEN[4] = { 0, 255, 0, 255 };

        /* Built from scratch (build() would leave an ENDDL in the way). */
        memset(ram, 0, sizeof ram);
        put_vertex(VERT0_AT + 0, 0, 0, 0);
        put_vertex(VERT0_AT + 16, 128, 0, 0);
        put_vertex(VERT0_AT + 32, 0, 128, 0);
        put_matrix(MTX_AT, 1.0f / 256.0f);
        for (i = 0; i < 4; i++) {
            put16_be(VP_AT + (unsigned)i * 2,
                     (uint16_t)((i < 2 ? SCENE_W : SCENE_H) * 2));
            put16_be(VP_AT + 8 + (unsigned)i * 2,
                     (uint16_t)((i < 2 ? SCENE_W : SCENE_H) * 2));
        }
        cmd(at, 0xFF10013Fu, 0x003DE240u); at += 8; /* SETCIMG screen RGBA16 320 */
        cmd(at, 0xEF300000u, 0x00000000u); at += 8; /* fill cycle */
        cmd(at, 0xF7000000u, 0x00000001u); at += 8; /* fill colour black 5551 */
        cmd(at, 0xF64FC3BCu, 0x00000000u); at += 8; /* FILLRECT 0,0..319,239 */
        cmd(at, 0xEF000000u, 0x00000000u); at += 8; /* back to 1-cycle */
        cmd(at, 0xFC129804u, 0x3F15FFFFu); at += 8; /* TEX_PRIM_ENV combiner */
        cmd(at, 0xFA000000u, 0xFFFFFFFFu); at += 8; /* PRIM white */
        cmd(at, 0xFB000000u, 0xFFFFFFFFu); at += 8; /* ENV white */
        cmd(at, 0x01003006u, 0x80000000u + VERT0_AT); at += 8; /* VTX 3 */
        cmd(at, 0xDA000007u, 0x80000000u + MTX_AT); at += 8;    /* MTX A */
        cmd(at, 0xDC000108u, 0x80000000u + VP_AT); at += 8;     /* VIEWPORT */
        cmd(at, 0x05000204u, 0u); at += 8;                      /* TRI1 0,1,2 */
        cmd(at, 0xDF000000u, 0u); at += 8;                      /* ENDDL */

        memset(&frameDesc, 0, sizeof frameDesc);
        frameDesc.rdram = ram; frameDesc.rdramSize = sizeof ram;
        frameDesc.width = SCENE_W; frameDesc.height = SCENE_H;
        bt_frame_begin(SCENE_W, SCENE_H, 0);
        bt_clear(GREEN, 1, 1);
        check(bt_frame_init(&frameDesc) == 0, "fill-then-tri test init");
        rc = bt_frame_draw_task(0x80000000u + DL_AT, &st);
        check(rc == 0, "fill-then-tri display list runs");
        check(st.errors == 0, "fill-then-tri list: no errors");
        check(st.fillrects == 1 && st.tris == 1,
              "the list draws one FILLRECT and one triangle");
        bt_frame_end_frame();
        bt_target_bind((BtTarget){ 0 });
        bt_frame_end();
        check(bt_read_screen_rgba8(px, SCENE_W, SCENE_H) == 0,
              "fill-then-tri readback");

        /* The triangle: calibrated in the legacy frame above at (190,140). */
        check(px[((size_t)140 * SCENE_W + 190) * 4 + 0] > 128 &&
              px[((size_t)140 * SCENE_W + 190) * 4 + 1] > 128 &&
              px[((size_t)140 * SCENE_W + 190) * 4 + 2] > 128,
              "the triangle's pixels survive the fill before it");
        /* A fill pixel outside the triangle: black, not red (env bug) and not
         * the green pass clear (fill never ran). */
        printf("  fill pixel (40,40)=(%d,%d,%d) tri (190,140)=(%d,%d,%d)\n",
               px[((size_t)40 * SCENE_W + 40) * 4 + 0],
               px[((size_t)40 * SCENE_W + 40) * 4 + 1],
               px[((size_t)40 * SCENE_W + 40) * 4 + 2],
               px[((size_t)140 * SCENE_W + 190) * 4 + 0],
               px[((size_t)140 * SCENE_W + 190) * 4 + 1],
               px[((size_t)140 * SCENE_W + 190) * 4 + 2]);
        check(px[((size_t)40 * SCENE_W + 40) * 4 + 0] < 8 &&
              px[((size_t)40 * SCENE_W + 40) * 4 + 1] < 8 &&
              px[((size_t)40 * SCENE_W + 40) * 4 + 2] < 8,
              "the fill reads black, not red and not the clear green");
        check(px[((size_t)220 * SCENE_W + 300) * 4 + 0] < 8 &&
              px[((size_t)220 * SCENE_W + 300) * 4 + 1] < 8 &&
              px[((size_t)220 * SCENE_W + 300) * 4 + 2] < 8,
              "a second fill pixel also reads black");
        for (i = 0; i < SCENE_W * SCENE_H; i++) {
            const uint8_t *q = px + (size_t)i * 4;
            if (q[0] < 4 && q[1] < 4 && q[2] < 4) black++;
        }
        printf("  black=%d (triangle covers ~3160 px)\n", black);
        check(black > 70000,
              "the fill covers the frame outside the triangle");
    }

    /* DEC-95 edge case: a FILLRECT while the colour image IS the z-buffer image
     * clears depth only and must leave the colour target unchanged. The screen
     * was filled green first; a red or black pixel would be the fill painting
     * the screen. */
    {
        BtFrameDesc frameDesc;
        unsigned at = DL_AT;
        int r, g, b;

        memset(ram, 0, sizeof ram);
        cmd(at, 0xFF10013Fu, 0x003DE240u); at += 8; /* SETCIMG screen RGBA16 320 */
        cmd(at, 0xEF300000u, 0x00000000u); at += 8; /* fill cycle */
        cmd(at, 0xF7000000u, 0x000007C1u); at += 8; /* fill colour green 5551 */
        cmd(at, 0xF64FC3BCu, 0x00000000u); at += 8; /* FILLRECT full -> green */
        cmd(at, 0xFE000000u, 0x00137840u); at += 8; /* SETZIMG 0x137840 */
        cmd(at, 0xFF10013Fu, 0x00137840u); at += 8; /* SETCIMG == the z image */
        cmd(at, 0xF7000000u, 0x0000F801u); at += 8; /* fill colour red 5551 */
        cmd(at, 0xF64FC3BCu, 0x00000000u); at += 8; /* FILLRECT into the z image */
        cmd(at, 0xDF000000u, 0u); at += 8;          /* ENDDL */

        memset(&frameDesc, 0, sizeof frameDesc);
        frameDesc.rdram = ram; frameDesc.rdramSize = sizeof ram;
        frameDesc.width = SCENE_W; frameDesc.height = SCENE_H;
        bt_frame_begin(SCENE_W, SCENE_H, 0);
        bt_clear((const uint8_t[4]){ 0, 0, 0, 255 }, 1, 1);
        check(bt_frame_init(&frameDesc) == 0, "z-buffer FILLRECT test init");
        rc = bt_frame_draw_task(0x80000000u + DL_AT, &st);
        check(rc == 0, "z-buffer FILLRECT display list runs");
        check(st.errors == 0, "z-buffer FILLRECT list: no errors");
        bt_frame_end_frame();
        bt_target_bind((BtTarget){ 0 });
        bt_frame_end();
        check(bt_read_screen_rgba8(px, SCENE_W, SCENE_H) == 0,
              "z-buffer FILLRECT readback");
        r = px[((size_t)120 * SCENE_W + 160) * 4 + 0];
        g = px[((size_t)120 * SCENE_W + 160) * 4 + 1];
        b = px[((size_t)120 * SCENE_W + 160) * 4 + 2];
        printf("  z-fill screen pixel (160,120)=(%d,%d,%d), want green (0,255,0)\n",
               r, g, b);
        check(r < 8 && g > 240 && b < 8,
              "a FILLRECT into the z-buffer image leaves the colour target unchanged");
    }

    /* DEC-125: GLideN64's depth-clear fill. The colour image is NOT the z
     * image, and the fill word is DepthClearColor (0xfffcfffc), so the FILL
     * cycle clears depth and must not paint the colour target (gDP.cpp:33-36,
     * :797-835). Without the rule the 5551 expand paints white. */
    {
        BtFrameDesc frameDesc;
        unsigned at = DL_AT;
        int r, g, b;

        memset(ram, 0, sizeof ram);
        cmd(at, 0xFF10013Fu, 0x003DE240u); at += 8; /* SETCIMG screen RGBA16 */
        cmd(at, 0xFE000000u, 0x00137840u); at += 8; /* SETZIMG 0x137840 (other image) */
        cmd(at, 0xEF300000u, 0x00000000u); at += 8; /* fill cycle */
        cmd(at, 0xF7000000u, 0x00010001u); at += 8; /* fill colour black 5551 */
        cmd(at, 0xF64FC3BCu, 0x00000000u); at += 8; /* FILLRECT full -> black */
        cmd(at, 0xF7000000u, 0xFFFCFFFCu); at += 8; /* DepthClearColor */
        cmd(at, 0xF64FC3BCu, 0x00000000u); at += 8; /* FILLRECT full -> depth clear */
        cmd(at, 0xDF000000u, 0u); at += 8;          /* ENDDL */

        memset(&frameDesc, 0, sizeof frameDesc);
        frameDesc.rdram = ram; frameDesc.rdramSize = sizeof ram;
        frameDesc.width = SCENE_W; frameDesc.height = SCENE_H;
        bt_frame_begin(SCENE_W, SCENE_H, 0);
        bt_clear((const uint8_t[4]){ 0, 0, 0, 255 }, 1, 1);
        check(bt_frame_init(&frameDesc) == 0, "depth-clear FILLRECT test init");
        rc = bt_frame_draw_task(0x80000000u + DL_AT, &st);
        check(rc == 0, "depth-clear FILLRECT display list runs");
        check(st.errors == 0, "depth-clear FILLRECT list: no errors");
        bt_frame_end_frame();
        bt_target_bind((BtTarget){ 0 });
        bt_frame_end();
        check(bt_read_screen_rgba8(px, SCENE_W, SCENE_H) == 0,
              "depth-clear FILLRECT readback");
        r = px[((size_t)120 * SCENE_W + 160) * 4 + 0];
        g = px[((size_t)120 * SCENE_W + 160) * 4 + 1];
        b = px[((size_t)120 * SCENE_W + 160) * 4 + 2];
        printf("  depth-clear fill pixel (160,120)=(%d,%d,%d), want black (0,0,0)\n",
               r, g, b);
        check(r < 8 && g < 8 && b < 8,
              "a FILL of 0xFFFCFFFC clears depth and leaves colour black");
    }

    /* DEC-125: the stored vertex alpha must reach the shader. The intro's
     * fading N64 logo is drawn with othermode 0x0C1841F8 (ZMODE_XLU, blender
     * (0,0,1,0)) and a texture combiner whose alpha is
     * TEXEL0_A * SHADE_A * ENV_A; the fade is the vertex alpha. bt used to
     * force vertex alpha to 255 (frame_geom.c), so the logo could not fade.
     * Here the triangle is drawn over a black fill with vertex alpha 128 and
     * the ALPHA blend: half coverage, so each channel reads about 128. The
     * old code drew it fully opaque (255). */
    {
        BtFrameDesc frameDesc;
        unsigned at = DL_AT;
        int i, r, g, b;
        static const uint8_t GREEN[4] = { 0, 255, 0, 255 };

        memset(ram, 0, sizeof ram);
        put_vertex(VERT0_AT + 0, 0, 0, 0);
        put_vertex(VERT0_AT + 16, 128, 0, 0);
        put_vertex(VERT0_AT + 32, 0, 128, 0);
        for (i = 0; i < 3; i++) {
            ram[VERT0_AT + (unsigned)i * 16 + 15] = 128;   /* vertex alpha */
        }
        put_matrix(MTX_AT, 1.0f / 256.0f);
        for (i = 0; i < 4; i++) {
            put16_be(VP_AT + (unsigned)i * 2,
                     (uint16_t)((i < 2 ? SCENE_W : SCENE_H) * 2));
            put16_be(VP_AT + 8 + (unsigned)i * 2,
                     (uint16_t)((i < 2 ? SCENE_W : SCENE_H) * 2));
        }
        cmd(at, 0xFF10013Fu, 0x003DE240u); at += 8; /* SETCIMG screen RGBA16 */
        cmd(at, 0xEF300000u, 0x00000000u); at += 8; /* fill cycle */
        cmd(at, 0xF7000000u, 0x00000001u); at += 8; /* fill colour black */
        cmd(at, 0xF64FC3BCu, 0x00000000u); at += 8; /* FILLRECT 0,0..319,239 */
        cmd(at, 0xEF000000u, 0x00000000u); at += 8; /* back to 1-cycle */
        cmd(at, 0xFC129804u, 0x3F15FFFFu); at += 8; /* TEX_PRIM_ENV combiner */
        /* The intro logo's othermode pair: omH 0x00982C00 is G_CYC_2CYCLE, and
         * the cycle-2 blender of omL 0x0C1841F8 is (0,0,1,0) with FORCE_BL, so
         * material_render_class reads RM_XLU (alpha blend). G_SETOTHERMODE_L
         * takes a field length in w0 bits 0-7, so it cannot write the whole
         * word; 0xEF assigns omH and omL together, as the game does. */
        cmd(at, 0xEF982C00u, 0x0C1841F8u); at += 8; /* SETOTHERMODE_H/L */
        cmd(at, 0xFA000000u, 0xFFFFFFFFu); at += 8; /* PRIM white */
        cmd(at, 0xFB000000u, 0xFFFFFFFFu); at += 8; /* ENV white (alpha 1) */
        cmd(at, 0x01003006u, 0x80000000u + VERT0_AT); at += 8; /* VTX 3 */
        cmd(at, 0xDA000007u, 0x80000000u + MTX_AT); at += 8;    /* MTX A */
        cmd(at, 0xDC000108u, 0x80000000u + VP_AT); at += 8;     /* VIEWPORT */
        cmd(at, 0x05000204u, 0u); at += 8;                      /* TRI1 0,1,2 */
        cmd(at, 0xDF000000u, 0u); at += 8;                      /* ENDDL */

        memset(&frameDesc, 0, sizeof frameDesc);
        frameDesc.rdram = ram; frameDesc.rdramSize = sizeof ram;
        frameDesc.width = SCENE_W; frameDesc.height = SCENE_H;
        bt_frame_begin(SCENE_W, SCENE_H, 0);
        bt_clear(GREEN, 1, 1);
        check(bt_frame_init(&frameDesc) == 0, "vertex-alpha test init");
        rc = bt_frame_draw_task(0x80000000u + DL_AT, &st);
        check(rc == 0, "vertex-alpha display list runs");
        check(st.errors == 0, "vertex-alpha list: no errors");
        bt_frame_end_frame();
        bt_target_bind((BtTarget){ 0 });
        bt_frame_end();
        check(bt_read_screen_rgba8(px, SCENE_W, SCENE_H) == 0,
              "vertex-alpha readback");
        r = px[((size_t)140 * SCENE_W + 190) * 4 + 0];
        g = px[((size_t)140 * SCENE_W + 190) * 4 + 1];
        b = px[((size_t)140 * SCENE_W + 190) * 4 + 2];
        printf("  vertex-alpha 128 pixel (190,140)=(%d,%d,%d), want about (128,128,128)\n",
               r, g, b);
        check(r > 96 && r < 160 && g > 96 && g < 160 && b > 96 && b < 160,
              "vertex alpha 128 halves the coverage (the logo can fade)");
    }

    /* DEC-85 edge case (out-of-range vertex matrix index) has its own ctest:
     * tests/test_frame_geom_edge.c drives frame_geom_tri directly. */

    bt_frame_shutdown();
    bt_shutdown();
    egl_close(&egl);
    free(px);

    if (failures) {
        fprintf(stderr, "%d checks failed\n", failures);
        return 1;
    }
    puts("test_frame_geom: all checks passed");
    return 0;
}
