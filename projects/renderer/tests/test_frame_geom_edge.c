/* test_frame_geom_edge: DEC-85 edge case -- a vertex whose load-time matrix
 * index is out of range.
 *
 * The decoder clamps GbiVtx.mtx to matrixCount-1, so no display list can
 * produce this; the vertex is fabricated and pushed through frame_geom_tri
 * directly (as test_frame does for the frame_rdp_* bounds helpers), inside a
 * real bt_frame bracket with the backend up. The checks are:
 *   - the live matrix (the modelview*projection in force at draw time) is
 *     used: the triangle renders where the legacy path would draw it, so the
 *     frame is pixel-identical to the reference frame drawn through
 *     bt_frame_draw_task with the same list (same viewport, same matrices);
 *   - badMtxTris == 1 and the task's errors == 1;
 *   - nothing crashes and the frame reads back.
 *
 * The reference list is MTX A (projection|load, scale 1/256), VTX, VIEWPORT,
 * TRI1, ENDDL; the edge list is the same but the fabricated vertices carry
 * mtx = 5000 (the table holds one entry).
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
#include "gbi_decode.h"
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

/* A 64-byte fixed-point matrix; element i at out[(i%4)*4 + i/4]. */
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
#define MTX_AT     256
#define VP_AT      320

/* The reference list: MTX A (projection|load), VTX, VIEWPORT, TRI1, ENDDL. */
static void build(void)
{
    int i;

    memset(ram, 0, sizeof ram);
    put_vertex(VERT0_AT + 0, 0, 0, 0);
    put_vertex(VERT0_AT + 16, 128, 0, 0);
    put_vertex(VERT0_AT + 32, 0, 128, 0);
    put_matrix(MTX_AT, 1.0f / 256.0f);
    for (i = 0; i < 4; i++) {
        put16_be(VP_AT + (unsigned)i * 2, (uint16_t)((i < 2 ? SCENE_W : SCENE_H) * 2));
        put16_be(VP_AT + 8 + (unsigned)i * 2, (uint16_t)((i < 2 ? SCENE_W : SCENE_H) * 2));
    }
    cmd(DL_AT, 0xFC129804u, 0x3F15FFFFu);                 /* SETCOMBINE */
    cmd(DL_AT + 8, 0xFA000000u, 0xFFFFFFFFu);             /* PRIMCOLOR white */
    cmd(DL_AT + 16, 0xFB000000u, 0xFFFFFFFFu);            /* ENVCOLOR white */
    cmd(DL_AT + 24, 0xDA000007u, 0x80000000u + MTX_AT);   /* MTX proj load */
    cmd(DL_AT + 32, 0x01003006u, 0x80000000u + VERT0_AT); /* VTX 3 at v0 */
    cmd(DL_AT + 40, 0xDC000108u, 0x80000000u + VP_AT);    /* VIEWPORT */
    cmd(DL_AT + 48, 0x05000204u, 0u);                     /* TRI1 (0,1,2) */
    cmd(DL_AT + 56, 0xDF000000u, 0u);                     /* ENDDL */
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
        fprintf(stderr, "test_frame_geom_edge: EGL display failed\n");
        return -1;
    }
    if (!eglChooseConfig(e->dpy, cfg_attribs, &cfg, 1, &n_cfg) || n_cfg < 1 ||
        !eglBindAPI(EGL_OPENGL_API)) {
        fprintf(stderr, "test_frame_geom_edge: EGL config failed\n");
        return -1;
    }
    e->ctx = eglCreateContext(e->dpy, cfg, EGL_NO_CONTEXT, ctx_attribs);
    e->surf = eglCreatePbufferSurface(e->dpy, cfg, pb_attribs);
    if (e->ctx == EGL_NO_CONTEXT || e->surf == EGL_NO_SURFACE ||
        !eglMakeCurrent(e->dpy, e->surf, e->surf, e->ctx)) {
        fprintf(stderr, "test_frame_geom_edge: EGL context failed\n");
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

/* ------------------------------------------------------------------- main --- */

int main(void)
{
    uint8_t rgb[3];
    GbiState lightState;
    GbiVtx lightVertex;
    EglCtx egl;
    BtInitDesc init;
    BtFrameStats ref, edge;
    FrameCtx *f = frame_ctx();
    GbiDecoder *dec;
    GbiVtx v[3];
    GbiState st;
    BtMaterial m;
    uint8_t *refpx, *edgepx;
    int16_t vscale[4], vtrans[4];
    int refNonblack, edgeNonblack, i;

    refpx = (uint8_t *)malloc((size_t)SCENE_W * SCENE_H * 4);
    edgepx = (uint8_t *)malloc((size_t)SCENE_W * SCENE_H * 4);
    if (!refpx || !edgepx) {
        fprintf(stderr, "test_frame_geom_edge: out of memory\n");
        return 1;
    }
    if (egl_open(&egl) != 0) {
        egl_close(&egl);
        free(refpx);
        free(edgepx);
        return 1;
    }
    memset(&lightState, 0, sizeof(lightState));
    memset(&lightVertex, 0, sizeof(lightVertex));
    lightState.numLights = 1;
    lightState.lights[0].valid = 1;
    lightState.lights[0].dir[2] = 1.0f;
    lightState.lights[0].color[0] = 128.0f / 255.0f;
    lightState.lights[1].valid = 1;
    lightState.lights[1].color[1] = 64.0f / 255.0f;
    lightVertex.rgba[2] = 127;
    frame_geom_light_rgb(&lightState, &lightVertex, 0, NULL, rgb);
    check(rgb[0] == 128 && rgb[1] == 64 && rgb[2] == 0,
          "one directional light plus ambient matches hand-computed RGB");
    check(frame_geom_fog_alpha(0.5f, 1.0f, 128, 64) == 0.5f &&
          frame_geom_fog_alpha(1.0f, 1.0f, 128, 64) == 0.75f,
          "fog alpha at two depths matches hand-computed 8.8 values");

    memset(&init, 0, sizeof init);
    init.width = SCENE_W;
    init.height = SCENE_H;
    if (bt_init(&init) != 0) {
        fprintf(stderr, "test_frame_geom_edge: bt_init failed\n");
        egl_close(&egl);
        free(refpx);
        free(edgepx);
        return 1;
    }

    build();

    /* Reference: the same list through the frame path (VTX follows the MTX, so
     * the load-time index is in range and no error is counted). */
    bt_frame_begin(SCENE_W, SCENE_H, 0);
    bt_clear((const uint8_t[4]){ 0, 0, 0, 255 }, 1, 1);
    {
        BtFrameDesc desc;

        memset(&desc, 0, sizeof desc);
        desc.rdram = ram;
        desc.rdramSize = sizeof ram;
        desc.wordSwapped = 0;
        desc.width = SCENE_W;
        desc.height = SCENE_H;
        if (bt_frame_init(&desc) != 0) {
            fprintf(stderr, "test_frame_geom_edge: bt_frame_init failed\n");
            return 1;
        }
        memset(&ref, 0, sizeof ref);
        if (bt_frame_draw_task(0x80000000u + DL_AT, &ref) != 0) {
            fprintf(stderr, "test_frame_geom_edge: reference draw failed\n");
            return 1;
        }
        bt_frame_end_frame();
        bt_target_bind((BtTarget){ 0 });
        bt_frame_end();
        if (bt_read_screen_rgba8(refpx, SCENE_W, SCENE_H) != 0) {
            fprintf(stderr, "test_frame_geom_edge: reference readback failed\n");
            return 1;
        }
    }
    refNonblack = count_nonblack(refpx);
    printf("  reference nonblack=%d (errors=%u badMtx=%u mixed=%u)\n",
           refNonblack, ref.errors, ref.badMtxTris, ref.mixedMtxTris);
    check(ref.errors == 0 && ref.badMtxTris == 0 && ref.mixedMtxTris == 0,
          "reference: no errors, no matrix stats");
    check(refNonblack > 0, "reference: the triangle is on screen");
    check(ref.tris == 1, "reference: one triangle");

    /* Edge: the fabricated vertices carry an out-of-range matrix index. The
     * decoder state (one G_MTX loaded, live modelview/projection) comes from a
     * real decoder run over the same list, so the fallback has real matrices. */
    dec = gbi_create();
    if (!dec) {
        fprintf(stderr, "test_frame_geom_edge: gbi_create failed\n");
        return 1;
    }
    memset(&st, 0, sizeof st);
    gbi_run(dec, &(GbiMemory){ ram, 0x80000000u, sizeof ram, {0}, 0 },
            0x80000000u + DL_AT, NULL);
    check(gbi_matrix_count(dec) == 1, "edge: the decoder table holds one matrix");

    /* Swap the frame's decoder for this one, draw one fabricated triangle,
     * then restore. The batch is flushed at frame_geom_end, inside the same
     * bt_frame bracket the reference used. */
    bt_frame_begin(SCENE_W, SCENE_H, 0);
    bt_clear((const uint8_t[4]){ 0, 0, 0, 255 }, 1, 1);
    {
        GbiDecoder *saved = f->decoder;

        f->decoder = dec;
        memset(&edge, 0, sizeof edge);
        memset(&st, 0, sizeof st);
        memset(&m, 0, sizeof m);
        memset(v, 0, sizeof v);
        /* White prim/env, as the reference list's PRIMCOLOR/ENVCOLOR commands
         * set: without them the triangle draws black and reads back as
         * background, hiding whether the fallback matrix drew at all. */
        st.prim[0] = st.prim[1] = st.prim[2] = st.prim[3] = 255;
        st.env[0] = st.env[1] = st.env[2] = st.env[3] = 255;
        for (i = 0; i < 3; i++) {
            v[i].pos[0] = (int16_t)(i == 1 ? 128 : 0);
            v[i].pos[1] = (int16_t)(i == 2 ? 128 : 0);
            v[i].rgba[0] = v[i].rgba[1] = v[i].rgba[2] = v[i].rgba[3] = 255;
            v[i].mtx = 5000;   /* out of range: the table holds one entry */
        }
        f->stats.errors = 0;
        f->stats.tris = 1;
        /* The reference list's VIEWPORT, so the fallback path folds the same
         * viewport into the live matrix as the load-time path does. */
        for (i = 0; i < 4; i++) {
            vscale[i] = (int16_t)((i < 2 ? SCENE_W : SCENE_H) * 2);
            vtrans[i] = (int16_t)((i < 2 ? SCENE_W : SCENE_H) * 2);
        }
        frame_geom_begin(f);
        frame_geom_viewport(f, vscale, vtrans);
        frame_geom_tri(f, v, &st, m, NULL);
        frame_geom_end(f);
        edge = f->stats;
        f->decoder = saved;
    }
    bt_frame_end_frame();
    bt_target_bind((BtTarget){ 0 });
    bt_frame_end();
    if (bt_read_screen_rgba8(edgepx, SCENE_W, SCENE_H) != 0) {
        fprintf(stderr, "test_frame_geom_edge: edge readback failed\n");
        return 1;
    }
    edgeNonblack = count_nonblack(edgepx);
    printf("  edge nonblack=%d (errors=%u badMtx=%u mixed=%u)\n",
           edgeNonblack, edge.errors, edge.badMtxTris, edge.mixedMtxTris);
    check(edge.badMtxTris == 1, "edge: out-of-range vertex matrix counted in badMtxTris");
    check(edge.errors == 1, "edge: out-of-range vertex matrix counts one error");
    check(edgeNonblack > 0, "edge: the live matrix drew the triangle, no crash");
    check(edgeNonblack == refNonblack,
          "edge: the live matrix (A) draws where the load-time matrix (A) would");
    check(memcmp(refpx, edgepx, (size_t)SCENE_W * SCENE_H * 4) == 0,
          "edge: the fallback frame is pixel-identical to the load-time frame");

    gbi_destroy(dec);
    bt_frame_shutdown();
    bt_shutdown();
    egl_close(&egl);
    free(refpx);
    free(edgepx);

    if (failures) {
        fprintf(stderr, "%d checks failed\n", failures);
        return 1;
    }
    puts("test_frame_geom_edge: all checks passed");
    return 0;
}
