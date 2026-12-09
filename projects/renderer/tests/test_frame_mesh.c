/* Phase C (C3b): a BT_REC_MESH marker draws the converted mesh's submeshes for
 * the display list that follows it, then skips that G_DL.
 *
 * The list is:
 *
 *   G_MTX (projection load, scale 1/256)
 *   marker (0x00000042, w1 = bt_record_push's value)
 *   G_DL sub-list  (loads 3 vertices and draws one triangle, ENDDL)
 *   ENDDL
 *
 * Case A (BT_PHASEC=1, no cached mesh): the marker counts a miss and the
 *   sub-list's triangle decodes (stats.tris 1, meshDraws 0, meshMisses 1).
 * Case B (BT_PHASEC=1, asset 5 cached with DL 2 -> submesh 0): the marker draws
 *   the mesh (meshDraws 1, meshMisses 0) and the sub-list's triangle is NOT
 *   decoded (stats.tris 0).
 * Case C (BT_PHASEC unset, asset 5 cached): the marker draws nothing and the
 *   sub-list's triangle decodes (stats.tris 1, meshDraws 0).
 * Edge (BT_PHASEC=1, asset 5 cached, marker names DL 3): no table entry, so a
 *   miss and the triangle decodes (stats.tris 1, meshDraws 0, meshMisses 1).
 *
 * btmesh_cache_put is the test hook: it stores an in-memory BtMeshFile without
 * btmesh_cache_load_dir. The file's geoData is the smallest ModelBin header
 * mb_parse accepts (magic, offsets inside the buffer), which the resident build
 * only needs for the texture source (material texOn 0, so it decodes none).
 * Needs EGL like test_frame_geom (the resident build creates GPU objects).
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
#include "btmesh.h"
#include "btmesh_cache.h"
#include "frame_internal.h"

#define SCENE_W 320
#define SCENE_H 240
#define RAM_SIZE 4096
#define DL_ADDR  0x80000080u
#define ASSET_ID 5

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

/* A 64-byte fixed-point matrix; element i is at half i and half 16+i. */
static void put_matrix(unsigned at, float s)
{
    int i;

    for (i = 0; i < 32; i++) {
        put16_be(at + (unsigned)i * 2, 0);
    }
    for (i = 0; i < 16; i += 5) {
        float v = (i == 15) ? 1.0f : s;
        int32_t fixed = (int32_t)(v * 65536.0f + 0.5f);

        put16_be(at + (unsigned)i * 2, (uint16_t)((uint32_t)fixed >> 16));
        put16_be(at + 32 + (unsigned)i * 2, (uint16_t)(fixed & 0xFFFF));
    }
}

#define VERT_AT 0
#define MTX_AT  256
#define SUB_AT  512

/* Build the marker list. The marker's w1 is patched in afterwards. */
static void build_list(void)
{
    unsigned at = 128;

    memset(ram, 0, sizeof ram);
    put_vertex(VERT_AT + 0, 0, 0, 0);
    put_vertex(VERT_AT + 16, 128, 0, 0);
    put_vertex(VERT_AT + 32, 0, 128, 0);
    put_matrix(MTX_AT, 1.0f / 256.0f);

    /* The sub-display-list: 3 vertices, one triangle. */
    cmd(SUB_AT + 0, 0x01003006u, 0x80000000u + VERT_AT);
    cmd(SUB_AT + 8, 0x05000204u, 0x00000000u);
    cmd(SUB_AT + 16, 0xDF000000u, 0x00000000u);

    cmd(at, 0xDA000007u, 0x80000000u + MTX_AT); at += 8;  /* MTX proj load */
    cmd(at, 0x00000042u, 0);                   at += 8;  /* marker: w1 patched */
    cmd(at, 0xDE000000u, 0x80000000u + SUB_AT); at += 8; /* G_DL_PUSH sub-list */
    cmd(at, 0xDF000000u, 0x00000000u);         at += 8;  /* ENDDL */
}

/* The ModelBin header mb_parse accepts (0x48 bytes, as test_btmesh_resident
 * builds it): magic, geo at 0x20, dl block at 0x28, vtx at 0x30. The resident
 * build only uses it as the texture source, and the material has texOn 0. */
static void put_geo(uint8_t *asset, size_t size)
{
    memset(asset, 0, size);
    asset[3] = 0x0B;                     /* MB_MAGIC */
    asset[7] = 0x20;                     /* geo at 0x20 */
    asset[0x0F] = 0x28;                  /* dl block at 0x28 */
    asset[0x13] = 0x30;                  /* vtx at 0x30 */
}

/* A 1-material, 3-vertex, 1-triangle mesh with one DL entry (index 2 -> submesh
 * 0, count 1), as BtMeshFile expects. Allocates what the resident build frees
 * through btmesh_free when the cache is cleared. */
static BtMeshFile make_mesh(void)
{
    BtMeshFile f;
    BtMeshFileVertex *verts;
    uint32_t *idx;
    BtMeshFileMaterial *mat;
    uint8_t *geo;
    BtMeshDlEntry *dls;

    memset(&f, 0, sizeof(f));
    verts = (BtMeshFileVertex *)calloc(3, sizeof(*verts));
    idx = (uint32_t *)calloc(3, sizeof(*idx));
    mat = (BtMeshFileMaterial *)calloc(1, sizeof(*mat));
    geo = (uint8_t *)calloc(1, 0x48);
    dls = (BtMeshDlEntry *)calloc(1, sizeof(*dls));
    if (!verts || !idx || !mat || !geo || !dls) {
        free(verts); free(idx); free(mat); free(geo); free(dls);
        return f;
    }
    verts[0].position[0] = 0;   verts[0].position[1] = 0;   verts[0].position[2] = 0;
    verts[1].position[0] = 128; verts[1].position[1] = 0;   verts[1].position[2] = 0;
    verts[2].position[0] = 0;   verts[2].position[1] = 128; verts[2].position[2] = 0;
    verts[0].rgbaOrNormal[3] = 255;
    verts[1].rgbaOrNormal[3] = 255;
    verts[2].rgbaOrNormal[3] = 255;
    idx[0] = 0; idx[1] = 1; idx[2] = 2;
    mat->firstIndex = 0;
    mat->indexCount = 3;
    mat->texOn = 0;
    put_geo(geo, 0x48);
    dls[0].dlIndex = 2;
    dls[0].firstSubmesh = 0;
    dls[0].submeshCount = 1;

    f.assetId = ASSET_ID;
    f.vertexCount = 3;
    f.indexCount = 3;
    f.materialCount = 1;
    f.geoDataSize = 0x48;
    f.geoOffset = 0;
    f.dlCount = 1;
    f.vertices = verts;
    f.indices = idx;
    f.materials = mat;
    f.geoData = geo;
    f.dls = dls;
    return f;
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
    EGLint pbuf_attribs[] = { EGL_WIDTH, SCENE_W, EGL_HEIGHT, SCENE_H, EGL_NONE };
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
        fprintf(stderr, "test_frame_mesh: EGL display failed\n");
        return -1;
    }
    if (!eglChooseConfig(e->dpy, cfg_attribs, &cfg, 1, &n_cfg) || n_cfg < 1 ||
        !eglBindAPI(EGL_OPENGL_API)) {
        fprintf(stderr, "test_frame_mesh: EGL config failed\n");
        return -1;
    }
    e->ctx = eglCreateContext(e->dpy, cfg, EGL_NO_CONTEXT, ctx_attribs);
    e->surf = eglCreatePbufferSurface(e->dpy, cfg, pbuf_attribs);
    if (e->ctx == EGL_NO_CONTEXT || e->surf == EGL_NO_SURFACE ||
        !eglMakeCurrent(e->dpy, e->surf, e->surf, e->ctx)) {
        fprintf(stderr, "test_frame_mesh: EGL context failed\n");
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

/* Draw the marker list once through bt_frame and return the stats. */
static int run_case(int dlIndex, BtFrameStats *st)
{
    BtFrameDesc desc;
    BtInitDesc init;
    BtRecord r;
    uint32_t marker;

    build_list();
    memset(&r, 0, sizeof(r));
    r.kind = (uint8_t)BT_REC_MESH;
    r.a[0] = ASSET_ID;
    r.a[1] = dlIndex;
    r.a[2] = 0x03;
    marker = bt_record_push(&r);
    if (marker == 0) {
        fprintf(stderr, "test_frame_mesh: record push failed\n");
        return -1;
    }
    /* Patch the marker's w1 (build_list wrote 0). */
    ram[128 + 8 + 4] = (uint8_t)(marker >> 24);
    ram[128 + 8 + 5] = (uint8_t)(marker >> 16);
    ram[128 + 8 + 6] = (uint8_t)(marker >> 8);
    ram[128 + 8 + 7] = (uint8_t)marker;

    memset(&init, 0, sizeof init);
    init.width = SCENE_W;
    init.height = SCENE_H;
    init.scale = 1;
    if (bt_init(&init) != 0) {
        fprintf(stderr, "test_frame_mesh: bt_init failed\n");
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
        fprintf(stderr, "test_frame_mesh: bt_frame_init failed\n");
        bt_shutdown();
        return -1;
    }
    bt_frame_begin(SCENE_W, SCENE_H, 0);
    bt_clear((const uint8_t[4]){ 0, 0, 0, 255 }, 1, 1);
    memset(st, 0, sizeof *st);
    if (bt_frame_draw_task(DL_ADDR, st) != 0) {
        fprintf(stderr, "test_frame_mesh: display list failed\n");
        bt_frame_shutdown();
        bt_shutdown();
        return -1;
    }
    bt_frame_end_frame();
    bt_target_bind((BtTarget){ 0 });
    bt_frame_end();
    bt_frame_shutdown();
    bt_shutdown();
    return 0;
}

/* Run one case: A/B/D keep BT_PHASEC=1 (frame_geom_mesh reads it once into a
 * static), and C runs the whole program again with BT_PHASEC unset, because
 * that static cannot be cleared in this process. */
int main(int argc, char **argv)
{
    EglCtx egl;
    BtFrameStats st;
    BtMeshFile mesh;
    int child = (argc > 1 && strcmp(argv[1], "no-phasec") == 0);

    memset(&egl, 0, sizeof egl);
    egl.dpy = EGL_NO_DISPLAY;
    egl.ctx = EGL_NO_CONTEXT;
    egl.surf = EGL_NO_SURFACE;
    if (egl_open(&egl) != 0) {
        egl_close(&egl);
        return 2;
    }
    bt_record_reset();

    if (child) {
        printf("case C (BT_PHASEC unset, asset 5 cached):\n");
        mesh = make_mesh();
        check(btmesh_cache_put(ASSET_ID, &mesh) == 1, "the mesh goes into the cache");
        check(run_case(2, &st) == 0, "the marker list draws");
        check(st.meshMarkers == 1, "one mesh marker");
        check(st.meshDraws == 0, "the marker draws nothing");
        check(st.tris == 1, "the G_DL's triangle decodes");
        btmesh_cache_clear();
        egl_close(&egl);
        printf("test_frame_mesh: %d failure(s)\n", failures);
        return failures == 0 ? 0 : 1;
    }

    printf("case A (BT_PHASEC=1, no cached mesh):\n");
    setenv("BT_PHASEC", "1", 1);
    btmesh_cache_clear();
    check(run_case(2, &st) == 0, "the marker list draws");
    check(st.meshMarkers == 1, "one mesh marker");
    check(st.meshMisses == 1, "one mesh miss (no cached mesh)");
    check(st.meshDraws == 0, "no mesh draw");
    check(st.tris == 1, "the G_DL's triangle decodes");

    printf("case B (BT_PHASEC=1, asset 5 cached, DL 2):\n");
    mesh = make_mesh();
    check(btmesh_cache_put(ASSET_ID, &mesh) == 1, "the mesh goes into the cache");
    check(btmesh_cache_get(ASSET_ID) != NULL, "the cache returns it");
    check(run_case(2, &st) == 0, "the marker list draws");
    check(st.meshMarkers == 1, "one mesh marker");
    check(st.meshDraws == 1, "the mesh draws once");
    check(st.meshMisses == 0, "no mesh miss");
    check(st.tris == 0, "the G_DL's triangle is not decoded");

    printf("edge (BT_PHASEC=1, asset 5 cached, marker names DL 3):\n");
    check(run_case(3, &st) == 0, "the marker list draws");
    check(st.meshMisses == 1, "one mesh miss (DL 3 is not in the table)");
    check(st.meshDraws == 0, "no mesh draw");
    check(st.tris == 1, "the G_DL's triangle decodes");

    /* Case C needs a process that never read BT_PHASEC. */
    btmesh_cache_clear();
    egl_close(&egl);
    {
        char cmd[1200];
        int rc;

        unsetenv("BT_PHASEC");
        snprintf(cmd, sizeof(cmd), "\"%s\" no-phasec", argv[0]);
        rc = system(cmd);
        if (rc != 0) {
            return 1;
        }
    }
    return failures == 0 ? 0 : 1;
}
