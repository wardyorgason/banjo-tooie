/*
 * bt_view: the T7 model viewer. C99, native only.
 *
 *   bt_view <rom> <assetId|all> <outdir>
 *
 * One asset id: walk its geo layout, decode every display list the walk
 * reaches, build one mesh with one submesh per material group, draw it with
 * bt_gfx through an orthographic 3/4 camera framed on the drawn vertices,
 * read the 320x240 target back and write <id>.png. It prints the triangle
 * count the decoder reported and the triangle count that reached the mesh.
 *
 * "all": the same for every type-0 asset with magic 0xB. It also writes
 * contact_sheet.png (the first 64 models drawn, 8x8 tiles of 160x120) and
 * summary.txt.
 *
 * Output goes only under /home/ward/source/bt-bench/tmp/render/t7.
 *
 * Guesses (listed again in the T7 report):
 *   - 0x0D/0x0E/0x0F/0x08 always draw their children; 0x0C draws entry 0;
 *     0x01 draws both children; 0x02 uses the identity matrix; 0x10 is
 *     skipped; 0x05 draws its DLs with the current matrix.
 *   - The camera is orthographic, a fixed 3/4 view, framed on the bounding
 *     box of the drawn vertices.
 *   - Cull comes from the geometry mode (G_CULL_BACK 0x400, G_CULL_FRONT
 *     0x200). The blend mode comes from the othermode bits; alpha compare
 *     from the G_AC bits, with the env alpha as the reference.
 *   - Vertex colour comes from the asset. With G_LIGHTING the asset stores
 *     normals there, so white is used instead. Vertex alpha is forced to 255:
 *     the game writes the lit colours and alpha at run time, and the stored
 *     alpha is not the drawn alpha.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <errno.h>
#include <math.h>
#ifndef __EMSCRIPTEN__
#include <sys/stat.h>
#endif

#include "sokol_gl_backend.h"

#ifndef __EMSCRIPTEN__
#define EGL_EGLEXT_PROTOTYPES
#include <EGL/egl.h>
#include <EGL/eglplatform.h>
#endif

#include "bt_gfx.h"
#include "btasset.h"
#include "btmesh.h"
#include "gbi_decode.h"
#include "material.h"
#include "modelbin.h"
#include "texdec.h"
#include "texpack.h"
#include "view_state.h"

#ifndef __EMSCRIPTEN__
#include "cap_matrix.h"
#endif

/* DEC-129: the orbit angles a model is first drawn at (--angle az,el; the web
 * page then orbits). 45/30 is the native contact sheet's 3/4 view. */
static float g_viewAz = 45.0f, g_viewEl = 30.0f;

#ifndef __EMSCRIPTEN__
static int g_fromBtm;
static const char *g_btmDir;
static int g_dumpMats;   /* BT_DUMP_MATS=1: per-material numeric trace */
static int g_dumpId;     /* the model id the trace is for */
static int g_dumpVerts;  /* BT_DUMP_VERTS=1: per-vertex trace in draw order */
static const char *g_captureDir;   /* DEC-113: --capture <dir> writes a capture */

static void dump_vert(const char *path, int id, int g, int k, const BtVertex *v)
{
    printf("VTX %s %d %d %d pos=%d,%d,%d uv=%d,%d rgba=%02x%02x%02x%02x bone=%d\n",
           path, id, g, k, v->pos[0], v->pos[1], v->pos[2], v->uv[0], v->uv[1],
           v->rgbaOrNormal[0], v->rgbaOrNormal[1], v->rgbaOrNormal[2],
           v->rgbaOrNormal[3], v->bone);
}

/* One line per material, identical fields from both render paths so the two
 * traces can be diffed. Used to diagnose geometry/material differences by
 * numbers only. */
static void dump_key(const char *path, int id, int g, const BtMatKey *k, int triCount)
{
    printf("MAT %s %d %d tri=%d comb=%08x,%08x om=%08x,%08x geo=%08x "
           "fmt=%d siz=%d pal=%d tlutMode=%d texAddr=%08x tlutAddr=%08x tlutCnt=%d "
           "tile=%d,%d,%d,%d cms=%d cmt=%d sS=%d sT=%d fb=%d texOn=%d "
           "prim=%02x%02x%02x%02x env=%02x%02x%02x%02x blend=%02x%02x%02x%02x\n",
           path, id, g, triCount, k->combine[0], k->combine[1], k->omH, k->omL,
           k->geomode, k->fmt, k->siz, k->palette, k->tlutMode, k->texAddr,
           k->tlutAddr, k->tlutCount, k->uls, k->ult, k->lrs, k->lrt, k->cms,
           k->cmt, k->texScaleS, k->texScaleT, k->fallbackTile, k->texOn,
           k->prim[0], k->prim[1], k->prim[2], k->prim[3],
           k->env[0], k->env[1], k->env[2], k->env[3],
           k->blend[0], k->blend[1], k->blend[2], k->blend[3]);
}
#endif

#ifndef __EMSCRIPTEN__
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"
#endif

#define VIEW_W g_viewW
#define VIEW_H g_viewH
#define OUT_BASE "/home/ward/source/bt-bench/tmp/render"
#define SYNTHETIC_RAM (1024u * 1024u)
#define MAX_TRIANGLES 300000
#define MAX_GROUPS 8192           /* one draw per group; bt_gfx holds 8192 cmds */
#define MAX_TEXTURES 256          /* bt_gfx keeps at most 512 alive (CI uses 2) */
#define MAX_DLS 4096
#define MAX_VERTICES 65000        /* 16-bit indices */
#define TILE_W 160
#define TILE_H 120

#define G_LIGHTING  0x00020000u
#define G_CULL_BACK 0x00000400u
#define G_CULL_FRONT 0x00000200u
#define G_TEXTURE_GEN 0x00040000u          /* GLideN64 GBI.h:83 */
#define G_TEXTURE_GEN_LINEAR 0x00080000u   /* GLideN64 GBI.h:84 */

/* othermode_L bits (gbi.h: G_MDSFT_RENDERMODE = 3, so these are absolute). */
#define OM_AA_EN         0x00000008u
#define OM_Z_CMP         0x00000010u
#define OM_Z_UPD         0x00000020u
#define OM_ZMODE_MASK    0x00000C00u
#define OM_ZMODE_INTER   0x00000400u
#define OM_ZMODE_XLU     0x00000800u
#define OM_ZMODE_DEC     0x00000C00u
#define OM_CVG_X_ALPHA   0x00001000u
#define OM_ALPHA_CVG_SEL 0x00002000u
#define OM_FORCE_BL      0x00004000u

/* Render-mode classes (RM_*) come from material.h; the viewer only names them. */
static const char *const RM_NAME[RM_CLASSES] = {
    "opaque", "cut-out", "decal", "translucent"
};

static const uint8_t BG[4] = { 24, 24, 32, 255 };
static const uint8_t WHITE[4] = { 255, 255, 255, 255 };

/* Target size. 320x240 is the default; the optional 4th argument is WxH. */
static int g_viewW = 320;
static int g_viewH = 240;


/* ------------------------------------------------------------- utilities --- */

#ifndef __EMSCRIPTEN__
static void ensure_dir(const char *path)
{
    char tmp[512];
    size_t i;

    snprintf(tmp, sizeof(tmp), "%s", path);
    for (i = 1; tmp[i] != '\0'; i++) {
        if (tmp[i] == '/') {
            tmp[i] = '\0';
            mkdir(tmp, 0755);
            tmp[i] = '/';
        }
    }
    mkdir(tmp, 0755);
}
#endif

#ifndef __EMSCRIPTEN__
/* ------------------------------------------------------------- EGL setup --- */

#define EGL_PLATFORM_SURFACELESS_MESA 0x31DD

typedef EGLDisplay (*PFNEGLGETPLATFORMDISPLAYPROC_LOCAL)(EGLenum, void *, const EGLAttrib *);

typedef struct {
    EGLDisplay dpy;
    EGLContext ctx;
    EGLSurface surf;
} EglCtx;

static EGLDisplay open_display(void)
{
    PFNEGLGETPLATFORMDISPLAYPROC_LOCAL get_platform_display =
        (PFNEGLGETPLATFORMDISPLAYPROC_LOCAL)eglGetProcAddress("eglGetPlatformDisplayEXT");
    if (!get_platform_display) {
        get_platform_display =
            (PFNEGLGETPLATFORMDISPLAYPROC_LOCAL)eglGetProcAddress("eglGetPlatformDisplay");
    }
    if (get_platform_display) {
        EGLDisplay dpy = get_platform_display(EGL_PLATFORM_SURFACELESS_MESA, NULL, NULL);
        if (dpy != EGL_NO_DISPLAY) {
            return dpy;
        }
    }
    return eglGetDisplay(EGL_DEFAULT_DISPLAY);
}

static int egl_open(EglCtx *e)
{
    EGLint major = 0, minor = 0;
    EGLint cfg_attribs[] = {
        EGL_SURFACE_TYPE, EGL_PBUFFER_BIT,
        EGL_RENDERABLE_TYPE, EGL_OPENGL_BIT,
        EGL_RED_SIZE, 8, EGL_GREEN_SIZE, 8, EGL_BLUE_SIZE, 8, EGL_ALPHA_SIZE, 8,
        EGL_DEPTH_SIZE, 24,
        EGL_NONE
    };
    EGLConfig cfg = NULL;
    EGLint n_cfg = 0;
    EGLint ctx_attribs[] = {
        EGL_CONTEXT_MAJOR_VERSION, 3,
        EGL_CONTEXT_MINOR_VERSION, 3,
        EGL_CONTEXT_OPENGL_PROFILE_MASK, EGL_CONTEXT_OPENGL_CORE_PROFILE_BIT,
        EGL_NONE
    };
    EGLint pb_attribs[] = { EGL_WIDTH, VIEW_W, EGL_HEIGHT, VIEW_H, EGL_NONE };

    memset(e, 0, sizeof(*e));
    e->dpy = open_display();
    if (e->dpy == EGL_NO_DISPLAY) {
        fprintf(stderr, "bt_view: EGL could not open a display\n");
        return -1;
    }
    if (!eglInitialize(e->dpy, &major, &minor)) {
        fprintf(stderr, "bt_view: eglInitialize failed (0x%04x)\n", (unsigned)eglGetError());
        return -1;
    }
    if (!eglChooseConfig(e->dpy, cfg_attribs, &cfg, 1, &n_cfg) || n_cfg < 1) {
        fprintf(stderr, "bt_view: eglChooseConfig failed (0x%04x)\n", (unsigned)eglGetError());
        return -1;
    }
    if (!eglBindAPI(EGL_OPENGL_API)) {
        fprintf(stderr, "bt_view: eglBindAPI failed (0x%04x)\n", (unsigned)eglGetError());
        return -1;
    }
    e->ctx = eglCreateContext(e->dpy, cfg, EGL_NO_CONTEXT, ctx_attribs);
    if (e->ctx == EGL_NO_CONTEXT) {
        fprintf(stderr, "bt_view: eglCreateContext failed (0x%04x)\n", (unsigned)eglGetError());
        return -1;
    }
    e->surf = eglCreatePbufferSurface(e->dpy, cfg, pb_attribs);
    if (e->surf == EGL_NO_SURFACE) {
        fprintf(stderr, "bt_view: eglCreatePbufferSurface failed (0x%04x)\n", (unsigned)eglGetError());
        return -1;
    }
    if (!eglMakeCurrent(e->dpy, e->surf, e->surf, e->ctx)) {
        fprintf(stderr, "bt_view: eglMakeCurrent failed (0x%04x)\n", (unsigned)eglGetError());
        return -1;
    }
    printf("bt_view: EGL %d.%d, GL %s\n", major, minor,
           (const char *)glGetString(GL_VERSION));
    return 0;
}

static void egl_close(EglCtx *e)
{
    if (e->dpy != EGL_NO_DISPLAY) {
        eglMakeCurrent(e->dpy, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
        if (e->surf != EGL_NO_SURFACE) {
            eglDestroySurface(e->dpy, e->surf);
        }
        if (e->ctx != EGL_NO_CONTEXT) {
            eglDestroyContext(e->dpy, e->ctx);
        }
        eglTerminate(e->dpy);
    }
}
#endif

/* ---------------------------------------------------------------- camera --- */

/* Column-major, matching bt_gfx and the shaders: out = a * b. */
static void mat4_mul(float *out, const float *a, const float *b)
{
    float t[16];
    int r, c, k;

    for (c = 0; c < 4; c++) {
        for (r = 0; r < 4; r++) {
            t[c * 4 + r] = 0.0f;
            for (k = 0; k < 4; k++) {
                t[c * 4 + r] += a[k * 4 + r] * b[c * 4 + k];
            }
        }
    }
    memcpy(out, t, sizeof(t));
}

static void vec3_sub(const float a[3], const float b[3], float o[3])
{
    o[0] = a[0] - b[0];
    o[1] = a[1] - b[1];
    o[2] = a[2] - b[2];
}

static float vec3_dot(const float a[3], const float b[3])
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

static void vec3_cross(const float a[3], const float b[3], float o[3])
{
    o[0] = a[1] * b[2] - a[2] * b[1];
    o[1] = a[2] * b[0] - a[0] * b[2];
    o[2] = a[0] * b[1] - a[1] * b[0];
}

static void vec3_normalise(float a[3])
{
    float n = sqrtf(vec3_dot(a, a));

    if (n > 1e-8f) {
        a[0] /= n;
        a[1] /= n;
        a[2] /= n;
    }
}

/* Right-handed look-at view matrix. */
static void view_look_at(float v[16], const float eye[3], const float centre[3],
                         const float up[3])
{
    float f[3], s[3], u[3];

    vec3_sub(centre, eye, f);
    vec3_normalise(f);
    vec3_cross(f, up, s);
    vec3_normalise(s);
    vec3_cross(s, f, u);
    memset(v, 0, 16 * sizeof(float));
    v[0] = s[0];  v[4] = s[1];  v[8]  = s[2];  v[12] = -vec3_dot(s, eye);
    v[1] = u[0];  v[5] = u[1];  v[9]  = u[2];  v[13] = -vec3_dot(u, eye);
    v[2] = -f[0]; v[6] = -f[1]; v[10] = -f[2]; v[14] = vec3_dot(f, eye);
    v[15] = 1.0f;
}

static void ortho(float p[16], float l, float r, float b, float t,
                  float zn, float zf)
{
    memset(p, 0, 16 * sizeof(float));
    p[0] = 2.0f / (r - l);
    p[5] = 2.0f / (t - b);
    p[10] = -2.0f / (zf - zn);
    p[12] = -(r + l) / (r - l);
    p[13] = -(t + b) / (t - b);
    p[14] = -(zf + zn) / (zf - zn);
    p[15] = 1.0f;
}

/* Fit an ortho view of the box. azDeg/elDeg pick the direction: 45/30 is the
 * fixed 3/4 view the native contact sheet uses; the web page orbits it. */
static void build_camera(const float bbMin[3], const float bbMax[3],
                         float azDeg, float elDeg, float outVP[16],
                         float outView[16])
{
    const float up[3] = { 0.0f, 1.0f, 0.0f };
    float dir[3];
    float az = azDeg * 3.14159265f / 180.0f;
    float el = elDeg * 3.14159265f / 180.0f;
    float centre[3], eye[3], radius;
    float v[16], p[16];
    float l, r, b, t, zn, zf;
    int i, j, k;

    dir[0] = cosf(el) * cosf(az);
    dir[1] = sinf(el);
    dir[2] = cosf(el) * sinf(az);
    centre[0] = (bbMin[0] + bbMax[0]) * 0.5f;
    centre[1] = (bbMin[1] + bbMax[1]) * 0.5f;
    centre[2] = (bbMin[2] + bbMax[2]) * 0.5f;
    radius = 0.5f * sqrtf((bbMax[0] - bbMin[0]) * (bbMax[0] - bbMin[0]) +
                          (bbMax[1] - bbMin[1]) * (bbMax[1] - bbMin[1]) +
                          (bbMax[2] - bbMin[2]) * (bbMax[2] - bbMin[2]));
    if (radius < 0.001f) {
        radius = 1.0f;
    }
    eye[0] = centre[0] + dir[0] * radius * 4.0f;
    eye[1] = centre[1] + dir[1] * radius * 4.0f;
    eye[2] = centre[2] + dir[2] * radius * 4.0f;
    view_look_at(v, eye, centre, up);
    if (outView != NULL) {
        memcpy(outView, v, sizeof(v));
    }

    l = 1e30f; r = -1e30f; b = 1e30f; t = -1e30f;
    zn = 1e30f; zf = -1e30f;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            for (k = 0; k < 2; k++) {
                float q[3], w[3];
                q[0] = (i ? bbMax[0] : bbMin[0]);
                q[1] = (j ? bbMax[1] : bbMin[1]);
                q[2] = (k ? bbMax[2] : bbMin[2]);
                w[0] = v[0] * q[0] + v[4] * q[1] + v[8] * q[2] + v[12];
                w[1] = v[1] * q[0] + v[5] * q[1] + v[9] * q[2] + v[13];
                w[2] = v[2] * q[0] + v[6] * q[1] + v[10] * q[2] + v[14];
                if (w[0] < l) l = w[0];
                if (w[0] > r) r = w[0];
                if (w[1] < b) b = w[1];
                if (w[1] > t) t = w[1];
                if (-w[2] < zn) zn = -w[2];
                if (-w[2] > zf) zf = -w[2];
            }
        }
    }
    if (r - l < 1e-4f) { l -= 0.5f; r += 0.5f; }
    if (t - b < 1e-4f) { b -= 0.5f; t += 0.5f; }
    {
        float mx = (r - l) * 0.08f, my = (t - b) * 0.08f;
        l -= mx; r += mx; b -= my; t += my;
    }
    /* Keep the 320:240 aspect: expand the narrow axis. */
    {
        float w = r - l, h = t - b;
        float want = (float)VIEW_W / (float)VIEW_H;
        if (w / h < want) {
            float mid = (l + r) * 0.5f, half = h * want * 0.5f;
            l = mid - half;
            r = mid + half;
        } else {
            float mid = (b + t) * 0.5f, half = w / want * 0.5f;
            b = mid - half;
            t = mid + half;
        }
    }
    zn -= 1.0f;
    zf += 1.0f;
    ortho(p, l, r, b, t, zn, zf);
    mat4_mul(outVP, p, v);
}

/* --------------------------------------------------------------- materials --- */

/* DEC-87: the decoder state a group was built from, kept for the material
 * trace (the key keeps only what group_equal compares). */
typedef struct {
    int srcTile;               /* tile the format and image address came from */
    int loadKind;              /* 1 G_LOADBLOCK, 2 G_LOADTILE, 0 none */
    int imageWidth;            /* G_SETTIMG width in texels */
    uint32_t texImagePhys;     /* the address resolved through the segment table */
    int line, tmem, maskS, maskT;
} GroupMat;

/* The material model (BtMatGroup, BtTexEntry, BtTexCache) and the code that
 * builds materials live in include/material.h and src/material.c, shared with
 * the frame path (A2). The viewer keeps the groups and the texture cache in
 * its Scene. */
/* DEC-129: the decoder state G_TEXTURE_GEN reads for a vertex (the vertex's
 * modelview, the LookAt, the geometry mode), kept so the viewer can generate
 * st again for its own camera (vs_texgen_view) each time the view changes. */
#define MAX_TEXGEN 256
typedef struct {
    float mv[16];
    int hasMv;                   /* 0: no modelview (identity) */
    float lookat[2][3];
    uint8_t lookatEnable;
    uint32_t geometryMode;
} TexgenRec;

typedef struct {
    BtMatGroup groups[MAX_GROUPS];
    int groupCount;
    BtTexCache textures;
    int droppedGroups;
    GroupMat gmat[MAX_GROUPS];   /* DEC-87: trace state per group */
    MbModel model;               /* DEC-87: the asset the keys were built from */
    int blockHasSettimg;         /* DEC-87: the DL block holds a real G_SETTIMG */
    int reachedSettimg;          /* DEC-87: a decoded DL ran a real G_SETTIMG */
    TexgenRec texgen[MAX_TEXGEN]; /* DEC-129: distinct texgen states */
    int texgenCount;
} Scene;

/* ------------------------------------------------------------- decode pass --- */

typedef struct {
    GbiVtx v[3];
    int group;
    int16_t tg[3];               /* DEC-129: Scene.texgen index per corner, -1 none */
} TriRec;

typedef struct {
    Scene *scene;
    TriRec *tris;
    int triCount;
    int decoderTriangles;
    int overflow;
    int hasSt;                 /* DEC-87: some drawn triangle has a non-zero st */
    int firstVertexCount;      /* T7 diagnostics: up to 4 vertices, as decoded */
    GbiVtx firstVertex[4];
    GbiDecoder *decoder;       /* DEC-96: for the per-vertex modelview (texgen) */
} Collect;

/* group_equal/fill_group compare and fill a BtMatGroup's key against the
 * decoder state; the key type and the tile/material helpers are in
 * material.h (A2 moved them to src/material.c). resolve_tile also lives
 * there (adb2459): it takes the format and image address from the load tile
 * that writes the render tile's tmem, so a tile the mip template configured
 * but never loaded samples the data that is actually there. */
static int group_equal(const BtMatGroup *g, const GbiState *st)
{
    int tile, src, fb;

    if (!material_resolve_tile(st, &tile, &src, &fb)) {
        return g->key.texOn == 0;
    }
    return g->key.combine[0] == st->combine[0] &&
           g->key.combine[1] == st->combine[1] &&
           g->key.omH == st->othermodeH &&
           g->key.omL == st->othermodeL &&
           g->key.geomode == st->geometryMode &&
           g->key.texOn == st->texOn &&
           g->key.tile == tile &&
           g->key.fallbackTile == fb &&
           g->key.fmt == st->tile[tile].fmt &&
           g->key.siz == st->tile[tile].siz &&
           g->key.palette == st->tile[tile].palette &&
           g->key.texAddr == st->texImageAddr[src] &&
           g->key.tlutAddr == st->tlutAddr &&
           g->key.tlutCount == st->tlutCount &&
           g->key.tlutMode == (int)((st->othermodeH >> 14) & 3) &&
           g->key.uls == st->tile[tile].uls &&
           g->key.ult == st->tile[tile].ult &&
           g->key.lrs == st->tile[tile].lrs &&
           g->key.lrt == st->tile[tile].lrt &&
           g->key.cms == st->tile[tile].cms &&
           g->key.cmt == st->tile[tile].cmt &&
           g->key.texScaleS == st->texScaleS &&
           g->key.texScaleT == st->texScaleT &&
           memcmp(g->key.prim, st->prim, 4) == 0 &&
           memcmp(g->key.env, st->env, 4) == 0 &&
           memcmp(g->key.blend, st->blend, 4) == 0;
}

static void fill_group(BtMatGroup *g, const GbiState *st, GroupMat *gm)
{
    int tile, src, fb;
    int ok = material_resolve_tile(st, &tile, &src, &fb);

    memset(g, 0, sizeof(*g));
    g->key.combine[0] = st->combine[0];
    g->key.combine[1] = st->combine[1];
    g->key.omH = st->othermodeH;
    g->key.omL = st->othermodeL;
    g->key.geomode = st->geometryMode;
    g->key.texOn = st->texOn;
    g->key.tile = tile;
    g->key.fallbackTile = fb;
    g->key.texScaleS = st->texScaleS;
    g->key.texScaleT = st->texScaleT;
    if (gm != NULL) {
        memset(gm, 0, sizeof(*gm));
        gm->srcTile = src;
        gm->loadKind = st->loadKind[src];
        gm->imageWidth = st->imageWidth;
        gm->texImagePhys = st->texImagePhys[src];
        gm->line = st->tile[src].line;
        gm->tmem = st->tile[src].tmem;
        gm->maskS = st->tile[tile].maskS;
        gm->maskT = st->tile[tile].maskT;
    }
    if (ok) {
        g->key.fmt = st->tile[tile].fmt;
        g->key.siz = st->tile[tile].siz;
        g->key.palette = st->tile[tile].palette;
        g->key.texAddr = st->texImageAddr[src];
        g->key.uls = st->tile[tile].uls;
        g->key.ult = st->tile[tile].ult;
        g->key.lrs = st->tile[tile].lrs;
        g->key.lrt = st->tile[tile].lrt;
        g->key.cms = st->tile[tile].cms;
        g->key.cmt = st->tile[tile].cmt;
    } else {
        g->key.texOn = 0;   /* no usable tile: draw untextured */
    }
    g->key.tlutAddr = st->tlutAddr;
    g->key.tlutCount = st->tlutCount;
    g->key.tlutMode = (int)((st->othermodeH >> 14) & 3);
    memcpy(g->key.prim, st->prim, 4);
    memcpy(g->key.env, st->env, 4);
    memcpy(g->key.blend, st->blend, 4);
    g->triCount = 0;
}

/* DEC-129: the Scene.texgen index of this texgen state, added when new; -1
 * when the table is full (the vertex then keeps its decode-time st). */
static int texgen_record(Scene *scene, const GbiState *st, const float *mv)
{
    TexgenRec rec;
    int i;

    memset(&rec, 0, sizeof(rec));
    if (mv != NULL) {
        memcpy(rec.mv, mv, sizeof(rec.mv));
        rec.hasMv = 1;
    }
    memcpy(rec.lookat, st->lookat, sizeof(rec.lookat));
    rec.lookatEnable = st->lookatEnable;
    rec.geometryMode = st->geometryMode;
    for (i = 0; i < scene->texgenCount; i++) {
        if (memcmp(&scene->texgen[i], &rec, sizeof(rec)) == 0) {
            return i;
        }
    }
    if (scene->texgenCount >= MAX_TEXGEN) {
        return -1;
    }
    scene->texgen[scene->texgenCount] = rec;
    return scene->texgenCount++;
}

static void on_triangle(void *user, const GbiVtx v[3], const GbiState *st)
{
    Collect *c = (Collect *)user;
    int i, rot;

    c->decoderTriangles++;
    if (c->triCount >= MAX_TRIANGLES) {
        c->overflow = 1;
        return;
    }
    for (i = 0; i < c->scene->groupCount; i++) {
        if (group_equal(&c->scene->groups[i], st)) {
            break;
        }
    }
    if (i == c->scene->groupCount) {
        if (c->scene->groupCount >= MAX_GROUPS) {
            c->scene->droppedGroups++;
            return;
        }
        fill_group(&c->scene->groups[i], st, &c->scene->gmat[i]);
        c->scene->groupCount++;
    }
    {
        int k;
        for (k = 0; k < 3; k++) {
            if (v[k].st[0] != 0 || v[k].st[1] != 0) {
                c->hasSt = 1;
            }
        }
    }
    {
        int k;
        for (k = 0; k < 3 && c->firstVertexCount < 4; k++) {
            c->firstVertex[c->firstVertexCount++] = v[k];
        }
    }
    c->scene->groups[i].triCount++;
    /* DEC-129: store the triangle from its lowest vertex, as the frame path
     * does (gbi_tri_first_corner), so a face drawn twice over the same three
     * vertices in another order rasterises the same depth both times. */
    rot = gbi_tri_first_corner(v);
    c->tris[c->triCount].v[0] = v[rot];
    c->tris[c->triCount].v[1] = v[(rot + 1) % 3];
    c->tris[c->triCount].v[2] = v[(rot + 2) % 3];
    c->tris[c->triCount].group = i;
    c->tris[c->triCount].tg[0] = -1;
    c->tris[c->triCount].tg[1] = -1;
    c->tris[c->triCount].tg[2] = -1;
    /* DEC-96: G_TEXTURE_GEN (frame path: src/frame_geom.c) replaces the loaded
     * st with coordinates generated from the normal and the LookAt. This must
     * run here, not in build_resident: the LookAt state only exists on the
     * decoder state at triangle time. The modelview is the one the vertex was
     * loaded under (GbiVtx.mtx, same rule as the frame path), falling back to
     * the live modelview when the index is out of range. firstVertex and hasSt
     * above already captured the raw values as decoded. */
    if ((st->geometryMode & (G_TEXTURE_GEN | G_LIGHTING)) ==
        (G_TEXTURE_GEN | G_LIGHTING)) {
        int k;

        for (k = 0; k < 3; k++) {
            const GbiVtx *src = &v[(rot + k) % 3];
            const float *mv = c->decoder ?
                gbi_matrix_modelview(c->decoder, (int)src->mtx) : NULL;

            if (!mv && c->decoder) mv = gbi_modelview(c->decoder);
            gbi_texgen_st(st, mv, src, c->tris[c->triCount].v[k].st);
            c->tris[c->triCount].tg[k] = (int16_t)texgen_record(c->scene, st, mv);
        }
    }
    c->triCount++;
}

/* ---------------------------------------------------------------- textures --- */

/* Texture decoding and material building are in src/material.c (A2); the
 * viewer supplies a big-endian image over the asset and the segment-2 base. */

static void mat_source(const MbModel *m, BtMatSource *s, GbiMemory *mem)
{
    memset(mem, 0, sizeof(*mem));
    mem->ram = m->asset;
    mem->ramBase = 0;
    mem->ramSize = (uint32_t)m->size;
    mem->wordSwapped = 0;
    s->mem = mem;
    s->segBase = m->texBase;
    s->dataSize = (uint32_t)m->size;
    /* DEC-87: was never set, so mat_offset read addrMode off the stack: the
     * same key then resolved as segment-2 or absolute depending on the caller.
     * 1949's tlut 0x02000000 resolved to 0 through one path and to 96
     * (segBase + 0x38) through the other. The viewer is always segment-2. */
    s->addrMode = BT_MAT_ADDR_SEG2;
}

static BtTex get_texture_reason(Scene *s, const MbModel *m, const BtMatKey *k,
                                BtTex *palOut, int *cutoutOut, int *reasonOut)
{
    BtMatSource src;
    GbiMemory mem;

    mat_source(m, &src, &mem);
    return material_get_texture_reason(&s->textures, &src, k, palOut, cutoutOut,
                                       reasonOut);
}

/* DEC-87: the per-group material trace and census. BT_MAT_TRACE=1 prints one
 * MAT line per group (the combiner, G_TEXTURE, SETTIMG, the tile, the load,
 * the decode result and the final class); the census over "all" accumulates
 * the groups that expect a texture but draw none, by reason. */
static int mat_trace_enabled(void)
{
    static int on = -1;
    if (on < 0) {
        on = getenv("BT_MAT_TRACE") != NULL;
    }
    return on;
}

/* DEC-87: a group expects a texture when its combiner reads a texel or
 * G_TEXTURE is on. Counts it when no texture was decoded. */
static int group_expects_texture(const BtMatKey *k)
{
    return k->texOn || material_combiner_uses_texel(k->combine);
}

/* One MAT line for a group: the decoder state the group was built from (the
 * trace snapshot in Scene.gmat), the resolved key, and the decode result. */
static void mat_trace_group(int id, int g, const Scene *scene,
                            const BtTex *tex, int reason)
{
    const BtMatKey *k = &scene->groups[g].key;
    const GroupMat *gm = &scene->gmat[g];
    BtMatSource src;
    GbiMemory mem;
    uint32_t off, tlutOff;
    int w, h;

    mat_source(&scene->model, &src, &mem);
    off = material_texture_offset(&src, k);
    tlutOff = material_palette_offset(&src, k);
    w = material_texel_dim(k->uls, k->lrs);
    h = material_texel_dim(k->ult, k->lrt);
    printf("MAT model=%d group=%d tris=%d cc=%08x/%08x texOn=%d tile=%d srcTile=%d fb=%d "
           "load=%d imageW=%d "
           "addr=0x%08x phys=0x%08x off=%u fmt=%d siz=%d line=%d tmem=%d pal=%d "
           "maskS=%d maskT=%d tex=%dx%d uls=%d ult=%d lrs=%d lrt=%d "
           "tlut=0x%08x tlutOff=%u tlutN=%d tlutMode=%d "
           "texid=%u reason=%s\n",
           id, g, scene->groups[g].triCount,
           (unsigned)k->combine[0], (unsigned)k->combine[1],
           k->texOn, k->tile, gm->srcTile, k->fallbackTile,
           gm->loadKind, gm->imageWidth,
           (unsigned)k->texAddr, (unsigned)gm->texImagePhys, (unsigned)off,
           k->fmt, k->siz, gm->line, gm->tmem, k->palette,
           gm->maskS, gm->maskT, w, h,
           k->uls, k->ult, k->lrs, k->lrt,
           (unsigned)k->tlutAddr, (unsigned)tlutOff, k->tlutCount, k->tlutMode,
           (unsigned)tex->id, material_reason_name(reason));
    (void)mem;
}

/* DEC-87: the material census over "all". A model and group with a texture
 * expected (combiner reads a texel, or G_TEXTURE on) but none decoded is
 * counted once per reason; the totals print at the end of the run. */
typedef struct {
    int models;                 /* models with at least one such group */
    int groups;                 /* groups with a texture expected but none drawn */
    int byReason[BT_TEXREASON_COUNT];
    int expectGroups;           /* groups that expect a texture, drawn or not */
    int missedModels;           /* DEC-87: block has SETTIMG, reached DLs ran none */
    int stModels;               /* DEC-87: vertices have st, no combiner reads a texel */
} MatCensus;
static MatCensus g_mat_census;

/* Returns 1 when this model has at least one group that expects a texture and
 * draws none (the census counts the model once). */
static int mat_census_group(const BtMatKey *k, const BtTex *tex, int reason)
{
    if (!group_expects_texture(k)) {
        return 0;
    }
    g_mat_census.expectGroups++;
    if (tex->id != 0 || reason == BT_TEXREASON_OK) {
        return 0;
    }
    g_mat_census.groups++;
    if (reason >= 0 && reason < BT_TEXREASON_COUNT) {
        g_mat_census.byReason[reason]++;
    }
    return 1;
}

/* The class a group belongs to, cached on first use (build_material runs once
 * per group). Kept out of BtMatKey so group_equal stays about GL state only. */
static int group_class(const BtMatGroup *g)
{
    int ref, bl;
    return material_render_class(&g->key, &ref, &bl);
}


/* --------------------------------------------------------------- one model --- */

typedef struct {
    int decoderTriangles;
    int drawnTriangles;
    int groups;
    int textures;
    int texturedGroups;
    int nonEmpty;
    int distinctColours;
    int topColourSharePct;     /* share of the most common non-clear colour, per cent */
    int distinctPositions;
    int fallbackGroups;        /* groups that sampled an unset tile and used tile 0 */
    int expectTexGroups;       /* DEC-87: groups that expect a texture (combiner or G_TEXTURE) */
    int noTexGroups;           /* DEC-87: of those, groups that drew no texture */
    int noTexByReason[BT_TEXREASON_COUNT]; /* DEC-87: noTexGroups per reason */
    int blockSettimg;          /* DEC-87: real SETTIMG in the whole DL block */
    int reachedSettimg;        /* DEC-87: real SETTIMG the reached DLs ran */
    int missedSettimg;         /* DEC-87: block had one, the reached DLs did not */
    int stNoTexCombiner;       /* DEC-87: vertices have st but no group reads a texel */
    int classGroups[RM_CLASSES]; /* groups per render-mode class (triangles > 0) */
    int classTris[RM_CLASSES];   /* triangles per render-mode class */
    int blackPermille;         /* share of near-black drawn pixels */
    int magentaPermille;       /* share of magenta-ish drawn pixels */
    int whitePermille;         /* share of near-white drawn pixels */
    int axMin[3], axMax[3];
    int firstVertexCount;
    GbiVtx firstVertex[4];
    char reason[224];
} ModelResult;

typedef struct {
    int indices[MAX_DLS];      /* display-list index, in walk order */
    int mipMode[MAX_DLS];      /* geo command 0x10 mode seen before this DL */
    int curMip;                /* mode of the last 0x10 command in the walk */
    int count;
    int overflow;
} DlList;

static void on_dl(void *user, int index)
{
    DlList *l = (DlList *)user;

    if (l->count >= MAX_DLS) {
        l->overflow = 1;
        return;
    }
    l->indices[l->count] = index;
    l->mipMode[l->count] = l->curMip;
    l->count++;
}

/* Geo command 0x10: func_800DCEC8 selects the mip template's +0x68 variant
 * (mode 1) or +0 (mode 2). Remember it for the display lists that follow. */
static void on_mip(void *user, int mode)
{
    DlList *l = (DlList *)user;

    if (mode == 1 || mode == 2) {
        l->curMip = mode;
    }
}

/* DEC-87: a real G_SETTIMG is 0xFD with a format texdec knows (RGBA, CI, IA or
 * I). The opcode scan over a DL block counts these so a model whose reached
 * display lists set no texture image can be told from one whose block never
 * sets one at all. */
static int is_real_settimg(uint32_t w0)
{
    int fmt = (int)((w0 >> 21) & 7);
    return (w0 >> 24) == 0xFD && (fmt == 0 || fmt == 2 || fmt == 3 || fmt == 4);
}

static uint32_t asset_be32(const uint8_t *p)
{
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) |
           ((uint32_t)p[2] << 8) | (uint32_t)p[3];
}

/* DEC-87: count real G_SETTIMG in the model's whole DL block. The block is the
 * command list at m->dl: a 4-byte count then that many 8-byte commands. */
static int block_settimg_count(const MbModel *m)
{
    int i, n = 0;

    if (m->dlCount <= 0) {
        return 0;
    }
    for (i = 0; i < m->dlCount; i++) {
        uint32_t off = mb_dl_offset(m, i);
        if (off == 0) {
            break;
        }
        if (is_real_settimg(asset_be32(m->asset + off))) {
            n++;
        }
    }
    return n;
}

/* DEC-87: the decoder's command callback, to see whether a decoded DL ran a
 * real G_SETTIMG. */
static void on_command(void *user, uint8_t opcode, uint32_t w0, uint32_t w1,
                       const GbiState *st)
{
    Collect *c = (Collect *)user;

    (void)w1;
    (void)st;
    if (opcode == 0xFD && is_real_settimg(w0)) {
        c->scene->reachedSettimg++;
    }
}
/* The game sets the model's RDP state before it walks a model, so the model
 * display lists never set it and the decoder's zero state would be wrong:
 *
 *   - G_SETPRIMCOLOR and G_SETENVCOLOR (1EB5E70.c:1244-1245). The env alpha
 *     is the model's fade; the caller sets it (D_8012C988.unk10[3]).
 *   - G_SETBLENDCOLOR (1EB5E70.c:1243): the alpha compare threshold is 0x80.
 *   - The render mode. 1EB5E70.c:1250-1254 binds segment 3 to
 *     D_80122DC8[D_8012CA28].unk0 when env alpha is 0xFF, else .unk4, and
 *     the model display lists call it. That table is filled at init; the
 *     values the ROM holds for it are render-mode templates written with a
 *     29-bit G_SETOTHERMODE_L (0xE2 00 00 1C). Decoded, the templates are:
 *       0x0C1841C8/D8/F8  FORCE_BL, cycle2 (CLR_IN, A_IN, CLR_MEM, 1MA)
 *                         + CLR_ON_CVG/CVG_DST_WRAP: translucent surface
 *       0x0C184240/50/70  FORCE_BL, cycle2 alpha blend, no coverage bits
 *       0x0C192048/58/78  ALPHA_CVG_SEL, cycle2 (CLR_IN, A_IN, CLR_MEM, A_MEM):
 *                         alpha as coverage; no/with Z_CMP/Z_UPD
 *       0x0C184DD8/E50, 0x0C192D58/E10  ZMODE_DEC: decal
 *     A normal zbuffered model with env alpha 0xFF is the 0x0C192078 entry:
 *     Z_CMP|Z_UPD with ALPHA_CVG_SEL. DEC-118: ALPHA_CVG_SEL alone does not
 *     discard (GLideN64 discards only with CVG_X_ALPHA, at 0.125), so the
 *     texture is drawn whole rather than cut out at 0.5. That is the mode to
 *     seed. GUESS:
 *     which of the table's entries a given model gets is chosen by the caller
 *     (func_800DF830, 1EB5E70.c:1664) from a runtime flag not stored in the
 *     asset, so this uses the normal opaque entry for every model.
 *
 * Preamble (vs_seed_dl, src/view_state.c), run through the public decoder
 * API. */
static void seed_defaults(uint8_t *ram, size_t at, GbiDecoder *dec,
                          const GbiMemory *mem)
{
    if (vs_seed_dl(ram + at, 64) == 0) {
        return;
    }
    (void)gbi_run(dec, mem, (uint32_t)at, NULL);
}

/* The game's mip-setup templates (func_800DCEC8, 1EB5E70.c:384-392). The
 * model's ModelBin+0x0A flag picks one (1EB5E70.c:1255-1262, in this order):
 *   bit 0x2   -> D_80122DF0, fmt RGBA16 mips, render tiles 2..6
 *   bit 0x80  -> D_80122EB0, fmt CI8 mips
 *   bit 0x100 -> D_80122F70, fmt CI4 mips
 * Each template is two display lists: +0 configures tiles 2..6 for G_CYC_2CYCLE
 * and +0x68 the same for G_CYC_1CYCLE. Geo command 0x10's s32 at +0x8 selects
 * +0x68 (mode 1) or +0 (mode 2). The game emits the template DL once, at the
 * top of the model's display list (1EB5E70.c:1263-1265), so the tiles are set
 * before any group samples tile 2.
 *
 * The addresses are RAM (KSEG0) addresses. The ROM is mapped 1:1 to KSEG0 from
 * 0x800DCEC8: the code at ROM 0x1EB67B8 is func_800DCEC8, so rom = ram -
 * 0x7E226710. That base is a guess: symbol_addrs.us.txt has D_80122DB0 =
 * 0x80122DB0 but not the template symbols, so the offset is derived from the
 * func_800DCEC8 code address, not from a linker map. GUESS. */
#define MIP_ROM_BASE 0x7E226710u
#define MIP_TEMPLATE_FLAG2 0x80122DF0u
#define MIP_TEMPLATE_FLAG80 0x80122EB0u
#define MIP_TEMPLATE_FLAG100 0x80122F70u
#define MIP_DL_CYCLE1 0x68u   /* +0x68: the G_CYC_1CYCLE variant */

/* Copy the model's mip template into the RAM image, past the synthetic
 * G_ENDDL filler, and run it at `at`; then the model's display lists decode
 * with tiles 2..6 configured exactly as the game leaves them. The template
 * must not end up inside the asset image: it is ROM data, and the synthetic
 * area is ours. `src` is the decompressed ROM image. */
static int run_mip_template(uint8_t *ram, size_t at, size_t ramSize,
                            const uint8_t *src, size_t srcSize,
                            uint32_t templateAddr, int mode,
                            GbiDecoder *dec, const GbiMemory *mem,
                            char *err, size_t errlen)
{
    uint32_t start = templateAddr + (mode == 1 ? MIP_DL_CYCLE1 : 0u);
    uint32_t romOff;
    size_t n = 0;

    if (src == NULL || start < MIP_ROM_BASE) {
        snprintf(err, errlen, "mip template outside the ROM");
        return -1;
    }
    romOff = start - MIP_ROM_BASE;
    /* Copy up to the template's G_ENDDL (0xDF) pair. */
    while (romOff + n + 8 <= srcSize) {
        if (src[romOff + n] == 0xDF) {
            n += 8;
            break;
        }
        n += 8;
    }
    if (n == 0 || n > 0x400 || at + n + 8 > ramSize) {
        snprintf(err, errlen, "mip template copy out of range");
        return -1;
    }
    memcpy(ram + at, src + romOff, n);
    if (gbi_run(dec, mem, (uint32_t)at, NULL) < 0) {
        snprintf(err, errlen, "mip template failed to decode");
        return -1;
    }
    return 0;
}

/* Walk the geo layout, then decode each display list into the scene. */
static int decode_model(const MbModel *m, Scene *scene, Collect *col,
                        TriRec *tris, int *decoderTriangles,
                        char *err, size_t errlen)
{
    GbiDecoder *dec = NULL;
    GbiCallbacks cb;
    GbiMemory mem;
    MbVisitor vis;
    DlList *dls = NULL;
    uint8_t *ram = NULL;
    int i;
    int rc = -1;

    memset(scene, 0, sizeof(*scene));
    scene->model = *m;
    memset(col, 0, sizeof(*col));
    dls = (DlList *)calloc(1, sizeof(DlList));
    ram = (uint8_t *)calloc(1, m->size + SYNTHETIC_RAM);
    dec = gbi_create();
    if (!dls || !ram || !dec) {
        snprintf(err, errlen, "out of memory");
        goto done;
    }
    memcpy(ram, m->asset, m->size);
    {
        size_t pos;
        for (pos = m->size; pos + 8 <= m->size + SYNTHETIC_RAM; pos += 8) {
            ram[pos] = 0xDF;
        }
    }
    memset(&mem, 0, sizeof(mem));
    mem.ram = ram;
    mem.ramSize = (uint32_t)(m->size + SYNTHETIC_RAM);
    mem.segment[1] = m->vtx + 0x18;
    mem.segment[2] = m->texBase;
    mem.segment[3] = (uint32_t)m->size;
    /* DEC-129: segment 3 is the game's render-mode block (D_8011C830, see
     * include/view_state.h); the model DLs call 0x030000XX to pick their
     * render mode (opaque, alpha blended, decal, ...). Copy it from the ROM
     * into the filler region, below the mip template and the seed. Without
     * a ROM image (or for another ROM) segment 3 stays on the G_ENDDL filler
     * and every draw keeps the seed's default render mode. */
    {
        size_t rmAt = m->size + SYNTHETIC_RAM - 64 - 0x400 - 0x1000;
        if (m->romImage != NULL &&
            vs_render_modes(m->romImage, m->romSize, ram + rmAt,
                            VS_RM_BLOCK_SIZE) == VS_RM_BLOCK_SIZE) {
            mem.segment[3] = (uint32_t)rmAt;
        }
    }
    mem.segment[6] = (uint32_t)m->size;
    mem.segment[7] = (uint32_t)m->size;

    memset(&vis, 0, sizeof(vis));
    vis.user = dls;
    vis.dl = on_dl;
    vis.mip = on_mip;
    if (mb_walk(m, &vis, NULL, err, errlen) != 0) {
        goto done;
    }
    if (dls->overflow) {
        snprintf(err, errlen, "more than %d display lists", MAX_DLS);
        goto done;
    }

    col->scene = scene;
    col->tris = tris;
    col->decoder = dec;    /* DEC-96: per-vertex modelview for texgen */
    memset(&cb, 0, sizeof(cb));
    cb.user = col;
    cb.tri = on_triangle;
    cb.command = on_command;
    scene->blockHasSettimg = block_settimg_count(m) > 0;
    scene->reachedSettimg = 0;
    {
        size_t seedAt = m->size + SYNTHETIC_RAM - 64;
        size_t mipAt = seedAt - 0x400;
        /* The model's mip template, if its flag selects one (1EB5E70.c:1255). */
        uint32_t mipAddr = 0;
        if (m->flags & 0x2) {
            mipAddr = MIP_TEMPLATE_FLAG2;
        } else if (m->flags & 0x80) {
            mipAddr = MIP_TEMPLATE_FLAG80;
        } else if (m->flags & 0x100) {
            mipAddr = MIP_TEMPLATE_FLAG100;
        }
        for (i = 0; i < dls->count; i++) {
            uint32_t start = mb_dl_offset(m, dls->indices[i]);
            if (start == 0) {
                snprintf(err, errlen, "display-list index %d outside the block",
                         dls->indices[i]);
                goto done;
            }
            gbi_reset(dec);
            seed_defaults(ram, seedAt, dec, &mem);
            /* The game emits the template once at the top of the model's
             * display list (1EB5E70.c:1263-1265), and geo command 0x10 later
             * switches the variant. This viewer decodes each display list
             * from a fresh seed, so the template is re-run before each one;
             * that reproduces the state the game keeps between them. */
            if (mipAddr != 0) {
                int mode = dls->mipMode[i] != 0 ? dls->mipMode[i] : 2;
                if (run_mip_template(ram, mipAt, m->size + SYNTHETIC_RAM,
                                     m->romImage, m->romSize, mipAddr,
                                     mode, dec, &mem, err, errlen) != 0) {
                    goto done;
                }
            }
            if (gbi_run(dec, &mem, start, &cb) < 0) {
                snprintf(err, errlen, "display-list index %d failed to decode",
                         dls->indices[i]);
                goto done;
            }
        }
    }
    if (col->overflow) {
        snprintf(err, errlen, "more than %d triangles", MAX_TRIANGLES);
        goto done;
    }
    *decoderTriangles = col->decoderTriangles;
    rc = 0;
done:
    if (dec) gbi_destroy(dec);
    free(ram);
    free(dls);
    return rc;
}

/* Count pixels that differ from the clear colour by more than 2. */
static int count_non_empty(const uint8_t *px)
{
    int i, n = 0;

    for (i = 0; i < VIEW_W * VIEW_H; i++) {
        const uint8_t *p = px + (size_t)i * 4;
        if (abs((int)p[0] - (int)BG[0]) > 2 ||
            abs((int)p[1] - (int)BG[1]) > 2 ||
            abs((int)p[2] - (int)BG[2]) > 2) {
            n++;
        }
    }
    return n;
}

/* Share of near-black, magenta-ish and near-white drawn pixels, per mille.
 * T7: the check for the faults reported on 1534 (black) and 7526 (magenta). */
static void pixel_fault_stats(const uint8_t *px, int *blackPm, int *magentaPm,
                              int *whitePm)
{
    int i, drawn = 0, black = 0, magenta = 0, white = 0;

    for (i = 0; i < VIEW_W * VIEW_H; i++) {
        const uint8_t *p = px + (size_t)i * 4;
        if (abs((int)p[0] - (int)BG[0]) <= 2 &&
            abs((int)p[1] - (int)BG[1]) <= 2 &&
            abs((int)p[2] - (int)BG[2]) <= 2) {
            continue;
        }
        drawn++;
        if (p[0] < 16 && p[1] < 16 && p[2] < 16) black++;
        if (p[0] > 200 && p[1] < 90 && p[2] > 200) magenta++;
        if (p[0] > 240 && p[1] > 240 && p[2] > 240) white++;
    }
    *blackPm = drawn ? black * 1000 / drawn : 0;
    *magentaPm = drawn ? magenta * 1000 / drawn : 0;
    *whitePm = drawn ? white * 1000 / drawn : 0;
}

/* Distinct non-clear colours, and the share of the most common one, in per
 * cent of the drawn pixels. The T7 check: a flat plane gives a handful of
 * colours and one colour covers nearly all of it. */
static void colour_stats(const uint8_t *px, int *distinct, int *topSharePct)
{
    enum { MAX_COLOURS = 4096 };
    static uint32_t key[MAX_COLOURS];
    static int count[MAX_COLOURS];
    int nColours = 0;
    int drawn = 0;
    int top = 0;
    int i;

    for (i = 0; i < VIEW_W * VIEW_H; i++) {
        const uint8_t *p = px + (size_t)i * 4;
        uint32_t k;
        int j;

        if (abs((int)p[0] - (int)BG[0]) <= 2 &&
            abs((int)p[1] - (int)BG[1]) <= 2 &&
            abs((int)p[2] - (int)BG[2]) <= 2) {
            continue;
        }
        drawn++;
        k = ((uint32_t)p[0] << 16) | ((uint32_t)p[1] << 8) | (uint32_t)p[2];
        for (j = 0; j < nColours; j++) {
            if (key[j] == k) {
                break;
            }
        }
        if (j == nColours) {
            if (nColours < MAX_COLOURS) {
                key[nColours] = k;
                count[nColours] = 0;
                nColours++;
            }
            j = nColours - 1;
        }
        count[j]++;
        if (count[j] > top) {
            top = count[j];
        }
    }
    *distinct = nColours;
    *topSharePct = drawn > 0 ? (top * 100) / drawn : 0;
}

typedef struct {
    BtVertex *v;
    int nv;
    uint16_t *idx;
    int ni;
    uint32_t *hash;
    int hashMask;
} MeshBuild;

static uint32_t vert_hash(const BtVertex *v)
{
    uint32_t h = 2166136261u;
    const uint8_t *p = (const uint8_t *)v;
    int i;

    for (i = 0; i < 16; i++) {
        h ^= p[i];
        h *= 16777619u;
    }
    return h;
}

static int mesh_add_vertex(MeshBuild *mb, const BtVertex *v)
{
    uint32_t h = vert_hash(v) & (uint32_t)mb->hashMask;
    int probe;

    for (probe = 0; probe <= mb->hashMask; probe++) {
        uint32_t slot = (h + (uint32_t)probe) & (uint32_t)mb->hashMask;
        int at = (int)mb->hash[slot];

        if (at == 0) {
            if (mb->nv >= MAX_VERTICES) {
                return -1;
            }
            mb->hash[slot] = (uint32_t)(mb->nv + 1);
            mb->v[mb->nv] = *v;
            return mb->nv++;
        }
        if (memcmp(&mb->v[at - 1], v, sizeof(*v)) == 0) {
            return at - 1;
        }
    }
    return -1;
}

/* A model held resident: the mesh, one material per group and its box. The
 * native path builds one, draws once and frees it; the web page keeps one so
 * an orbit only re-renders. */
typedef struct {
    BtMesh mesh;
    BtMaterialDesc *mats;
    int groupCount;
    int *groupTri;
    int runCount;                /* DEC-129: submeshes = runs in DL order */
    int *runGroup;               /* the group (material) of each run */
    float *runLevel;             /* its depth level (vs_run_levels) */
    int *runFirst;               /* its first triangle; runFirst[runCount] = all */
    const Scene *scene;          /* DEC-129: the decode the mesh is built from */
    const TriRec *tris;          /* (kept until free_resident) */
    int texgen;                  /* some vertex has G_TEXTURE_GEN st */
    float meshAz, meshEl;        /* the view the mesh's texgen st were made for */
    float bbMin[3], bbMax[3];
    float az, el;
#ifndef __EMSCRIPTEN__
    int fileMesh;
    BtMeshFile *file;
#endif
} Resident;

static void free_resident(Resident *r, Scene *scene)
{
    int g;

    if (r->mesh.id != 0) {
        bt_mesh_destroy(r->mesh);
    }
    for (g = 0; g < scene->textures.texCount; g++) {
        if (scene->textures.tex[g].tex.id != 0) bt_tex_destroy(scene->textures.tex[g].tex);
        if (scene->textures.tex[g].pal.id != 0) bt_tex_destroy(scene->textures.tex[g].pal);
    }
    scene->textures.texCount = 0;
#ifndef __EMSCRIPTEN__
    if (r->fileMesh && r->file != NULL) {
        btmesh_free(r->file);
        free(r->file);
    }
#endif
    free(r->mats);
    free(r->groupTri);
    free(r->runGroup);
    free(r->runLevel);
    free(r->runFirst);
    memset(r, 0, sizeof(*r));
}

/* DEC-129: (re)build the resident mesh: one submesh per draw run, in
 * display-list order. Texgen vertices get st generated for the current view
 * (r->az, r->el; vs_texgen_view), so the mesh is rebuilt when the view
 * changes (draw_resident). Returns 0, or -1 with reason filled. */
static int resident_mesh(Resident *r, char *reason, size_t reasonLen)
{
    const Scene *scene = r->scene;
    MeshBuild mb;
    BtVertex *verts;
    uint16_t *idx, *subFirst;
    float view[16], vp[16];
    GbiState tgState;
    int run, i, k, rc = -1;
    int totalTris = r->runFirst[r->runCount];

    memset(&mb, 0, sizeof(mb));
    verts = (BtVertex *)calloc(MAX_VERTICES, sizeof(BtVertex));
    idx = (uint16_t *)calloc((size_t)totalTris * 3, sizeof(uint16_t));
    subFirst = (uint16_t *)calloc((size_t)r->runCount + 1, sizeof(uint16_t));
    mb.v = verts;
    mb.idx = idx;
    mb.hashMask = 131071;
    mb.hash = (uint32_t *)calloc((size_t)mb.hashMask + 1, sizeof(uint32_t));
    if (!verts || !idx || !subFirst || !mb.hash) {
        snprintf(reason, reasonLen, "out of memory");
        goto done;
    }
    if (r->texgen) {
        build_camera(r->bbMin, r->bbMax, r->az, r->el, vp, view);
        memset(&tgState, 0, sizeof(tgState));
    }
    for (run = 0; run < r->runCount; run++) {
        int g = r->runGroup[run];
        int lit = (scene->groups[g].key.geomode & G_LIGHTING) != 0;

        subFirst[run] = (uint16_t)mb.ni;
        for (i = r->runFirst[run]; i < r->runFirst[run + 1]; i++) {
            const TriRec *t = &r->tris[i];
            for (k = 0; k < 3; k++) {
                BtVertex v;
                GbiVtx gv = t->v[k];
                int vi;

                if (r->texgen && t->tg[k] >= 0) {
                    const TexgenRec *tr = &scene->texgen[t->tg[k]];
                    tgState.geometryMode = tr->geometryMode;
                    tgState.lookatEnable = tr->lookatEnable;
                    memcpy(tgState.lookat, tr->lookat, sizeof(tgState.lookat));
                    vs_texgen_view(&tgState, tr->hasMv ? tr->mv : NULL, view,
                                   &t->v[k], gv.st);
                }
                /* DEC-129: vertex alpha kept (vs_mesh_vertex). */
                vs_mesh_vertex(&gv, lit, &v);
                vi = mesh_add_vertex(&mb, &v);
                if (vi < 0) {
                    snprintf(reason, reasonLen, "more than %d distinct vertices",
                             MAX_VERTICES);
                    goto done;
                }
#ifndef __EMSCRIPTEN__
                if (g_dumpVerts) {
                    dump_vert("gbi", g_dumpId, g, mb.ni, &v);
                }
#endif
                idx[mb.ni++] = (uint16_t)vi;
            }
        }
    }
    subFirst[r->runCount] = (uint16_t)mb.ni;
    if (r->mesh.id != 0) {
        bt_mesh_destroy(r->mesh);
        r->mesh.id = 0;
    }
    r->mesh = bt_mesh_create(verts, mb.nv, idx, mb.ni, subFirst, NULL,
                             r->runCount);
    if (r->mesh.id == 0) {
        snprintf(reason, reasonLen, "mesh creation failed");
        goto done;
    }
    r->meshAz = r->az;
    r->meshEl = r->el;
    rc = 0;
done:
    free(verts);
    free(idx);
    free(subFirst);
    free(mb.hash);
    return rc;
}

/* Decode is already done: turn the collected triangles into one mesh with one
 * submesh per material group. Fills r and res; returns 0 on success. */
static int build_resident(const MbModel *m, Scene *scene, Collect *col,
                          TriRec *tris, Resident *r, ModelResult *res, int id)
{
    int *triGroup = NULL, *runFirst = NULL;
    BtTex *texs = NULL, *pals = NULL;
    int i, g, k;
    int totalTris = col->triCount;
    int censusHit = 0;

    memset(r, 0, sizeof(*r));
    memset(res, 0, sizeof(*res));
    res->decoderTriangles = col->decoderTriangles;
    res->drawnTriangles = totalTris;
    res->groups = scene->groupCount;
    res->firstVertexCount = col->firstVertexCount;
    memcpy(res->firstVertex, col->firstVertex, sizeof(res->firstVertex));

    if (scene->droppedGroups > 0) {
        snprintf(res->reason, sizeof(res->reason),
                 "%d material groups dropped (limit %d)",
                 scene->droppedGroups, MAX_GROUPS);
        return -1;
    }
    if (totalTris == 0) {
        snprintf(res->reason, sizeof(res->reason), "no triangles");
        return 0;
    }

    triGroup = (int *)calloc((size_t)totalTris, sizeof(int));
    /* runFirst is the resident's (free_resident frees it). */
    runFirst = r->runFirst = (int *)calloc((size_t)totalTris + 1, sizeof(int));
    r->runGroup = (int *)calloc((size_t)totalTris, sizeof(int));
    r->runLevel = (float *)calloc((size_t)totalTris, sizeof(float));
    r->mats = (BtMaterialDesc *)calloc((size_t)scene->groupCount, sizeof(BtMaterialDesc));
    r->groupTri = (int *)calloc((size_t)scene->groupCount, sizeof(int));
    texs = (BtTex *)calloc((size_t)scene->groupCount, sizeof(BtTex));
    pals = (BtTex *)calloc((size_t)scene->groupCount, sizeof(BtTex));
    if (!r->mats || !r->groupTri ||
        !texs || !pals || !triGroup || !runFirst || !r->runGroup ||
        !r->runLevel) {
        snprintf(res->reason, sizeof(res->reason), "out of memory");
        goto fail;
    }

    /* Textures must exist before the mesh is drawn (uv normalisation uses
     * their size). */
    for (g = 0; g < scene->groupCount; g++) {
        int cutmask = 0;
        int reason = BT_TEXREASON_OK;

        texs[g] = get_texture_reason(scene, m, &scene->groups[g].key,
                                     &pals[g], &cutmask, &reason);
        material_build(&r->mats[g], &scene->groups[g].key, texs[g], pals[g], cutmask);
        if (mat_trace_enabled() && scene->groups[g].triCount > 0) {
            mat_trace_group(id, g, scene, &texs[g], reason);
        }
        if (scene->groups[g].triCount > 0 &&
            mat_census_group(&scene->groups[g].key, &texs[g], reason)) {
            censusHit = 1;
        }
        if (scene->groups[g].triCount > 0) {
            int cls = group_class(&scene->groups[g]);
            if (cls == RM_CUTOUT && !cutmask) {
                cls = RM_OPAQUE;    /* build_material demoted it too */
            }
            res->classGroups[cls]++;
            res->classTris[cls] += scene->groups[g].triCount;
        }
        if (scene->groups[g].triCount > 0 && texs[g].id != 0) {
            res->texturedGroups++;
        }
        if (scene->groups[g].triCount > 0 && scene->groups[g].key.fallbackTile) {
            res->fallbackGroups++;
        }
#ifndef __EMSCRIPTEN__
        if (g_dumpMats) {
            dump_key("gbi", g_dumpId, g, &scene->groups[g].key,
                     scene->groups[g].triCount);
        }
#endif
        if (scene->groups[g].triCount > 0 && group_expects_texture(&scene->groups[g].key)) {
            res->expectTexGroups++;
            if (texs[g].id == 0) {
                res->noTexGroups++;
                if (reason >= 0 && reason < BT_TEXREASON_COUNT) {
                    res->noTexByReason[reason]++;
                }
            }
        }
    }
    res->textures = scene->textures.texCount;   /* the count is only known after this */
    /* DEC-87: the SETTIMG census. missedSettimg is the class the lead asked for:
     * the model's DL block holds a real G_SETTIMG, but the display lists the
     * geo walk reached ran none, so no texture state ever arrives. */
    res->blockSettimg = block_settimg_count(m);
    res->reachedSettimg = scene->reachedSettimg;
    res->missedSettimg = (res->blockSettimg > 0 && res->reachedSettimg == 0) ? 1 : 0;
    if (col->hasSt && res->expectTexGroups == 0) {
        res->stNoTexCombiner = 1;
    }
    if (censusHit) {
        g_mat_census.models++;
    }
    if (res->missedSettimg) {
        g_mat_census.missedModels++;
    }
    if (res->stNoTexCombiner) {
        g_mat_census.stModels++;
    }

    /* Distinct positions: exact, in a 64K-slot set of the packed int16 xyz. */
    {
        uint64_t *posHash = (uint64_t *)calloc(65536, sizeof(uint64_t));
        int posN = 0;

        r->bbMin[0] = r->bbMin[1] = r->bbMin[2] = 1e30f;
        r->bbMax[0] = r->bbMax[1] = r->bbMax[2] = -1e30f;
        res->axMin[0] = res->axMin[1] = res->axMin[2] = 0;
        res->axMax[0] = res->axMax[1] = res->axMax[2] = 0;
        for (i = 0; i < totalTris; i++) {
            for (k = 0; k < 3; k++) {
                const GbiVtx *pv = &tris[i].v[k];
                uint64_t key;
                uint32_t slot;

                if (posN == 0 || i == 0) {
                    int a2;
                    for (a2 = 0; a2 < 3; a2++) {
                        res->axMin[a2] = pv->pos[a2];
                        res->axMax[a2] = pv->pos[a2];
                    }
                }
                if (pv->pos[0] < res->axMin[0]) res->axMin[0] = pv->pos[0];
                if (pv->pos[0] > res->axMax[0]) res->axMax[0] = pv->pos[0];
                if (pv->pos[1] < res->axMin[1]) res->axMin[1] = pv->pos[1];
                if (pv->pos[1] > res->axMax[1]) res->axMax[1] = pv->pos[1];
                if (pv->pos[2] < res->axMin[2]) res->axMin[2] = pv->pos[2];
                if (pv->pos[2] > res->axMax[2]) res->axMax[2] = pv->pos[2];

                key = (uint64_t)(uint16_t)pv->pos[0] << 32 |
                      (uint64_t)(uint16_t)pv->pos[1] << 16 |
                      (uint64_t)(uint16_t)pv->pos[2];
                key += 1u;   /* 0 means empty */
                if (posHash != NULL) {
                    slot = (uint32_t)((key * 2654435761u) >> 16) & 65535u;
                    for (;;) {
                        if (posHash[slot] == 0) {
                            posHash[slot] = key;
                            posN++;
                            break;
                        }
                        if (posHash[slot] == key) {
                            break;
                        }
                        slot = (slot + 1u) & 65535u;
                    }
                }
            }
        }
        res->distinctPositions = posN;
        free(posHash);
    }
    for (g = 0; g < scene->groupCount; g++) {
        r->groupTri[g] = scene->groups[g].triCount;
    }
    /* DEC-129: one submesh per run of one group, in display-list order (see
     * vs_draw_runs). The material pass order (opaque, decal, alpha) lost the
     * order the game draws coplanar surfaces in: 1893's wall and slats
     * z-fought and its ghost decal landed on the wrong surface. */
    for (i = 0; i < totalTris; i++) {
        triGroup[i] = tris[i].group;
    }
    r->runCount = vs_draw_runs(triGroup, totalTris, runFirst, r->runGroup,
                               totalTris);
    if (r->runCount <= 0) {
        snprintf(res->reason, sizeof(res->reason), "draw runs failed");
        goto fail;
    }
    /* The depth level of each run (vs_run_levels, vs_run_rule): how a run
     * settles a tie with a coplanar surface drawn before it. */
    {
        int16_t *pos = (int16_t *)malloc((size_t)totalTris * 9 * sizeof(int16_t));
        int *rule = (int *)malloc((size_t)r->runCount * sizeof(int));
        unsigned char *drawn = (unsigned char *)calloc((size_t)scene->groupCount + 1, 1);

        if (pos != NULL) {
            for (i = 0; i < totalTris; i++) {
                for (k = 0; k < 3; k++) {
                    memcpy(pos + (size_t)i * 9 + k * 3, tris[i].v[k].pos,
                           3 * sizeof(int16_t));
                }
            }
        }
        if (rule != NULL && drawn != NULL) {
            for (i = 0; i < r->runCount; i++) {
                g = r->runGroup[i];
                rule[i] = vs_run_rule(scene->groups[g].key.omL, drawn[g]);
                drawn[g] = 1;
            }
        }
        vs_run_levels(pos, runFirst, (rule != NULL && drawn != NULL) ? rule : NULL,
                      r->runCount, r->runLevel);
        free(drawn);
        free(rule);
        free(pos);
    }
    /* The box (the camera fits it) over every drawn corner. */
    for (i = 0; i < totalTris; i++) {
        for (k = 0; k < 3; k++) {
            const int16_t *p = tris[i].v[k].pos;
            int a;
            for (a = 0; a < 3; a++) {
                if ((float)p[a] < r->bbMin[a]) r->bbMin[a] = (float)p[a];
                if ((float)p[a] > r->bbMax[a]) r->bbMax[a] = (float)p[a];
            }
            if (tris[i].tg[k] >= 0) {
                r->texgen = 1;
            }
        }
    }
    r->groupCount = scene->groupCount;
    r->az = g_viewAz;
    r->el = g_viewEl;
    r->scene = scene;
    r->tris = tris;
    if (resident_mesh(r, res->reason, sizeof(res->reason)) != 0) {
        goto fail;
    }

    free(triGroup);
    free(texs);
    free(pals);
    return 1;

fail:
    free_resident(r, scene);
    free(triGroup);
    free(texs);
    free(pals);
    return -1;
}

/* ---------------------------------------------------- triangle accounting --- */

/* DEC-70: an opt-in per-triangle accounting. BT_ACCOUNT=1 in the environment
 * makes the viewer classify every G_TRI1/G_TRI2/G_TRI4 triangle into one bucket
 * and print an ACC line per model; "all" also prints a total. It reads the same
 * camera and materials the draw uses and never changes what is drawn. Buckets
 * are exclusive, tested in this order:
 *   badindex  a vertex slot was never loaded by a G_VTX since reset;
 *   degenerate  zero area in object space or on screen (the usual sign of a
 *               triangle command whose indices decoded to one vertex);
 *   backface  a cull is on and the screen winding is the culled one;
 *   clipped   a vertex lies outside the near plane or the depth range;
 *   alpha     a cut-out material whose texture is entirely below the alpha
 *             reference, so the whole triangle is discarded;
 *   drawn     everything else.
 * Cross-cutting counts (not exclusive): v0off = a vertex loaded by a G_VTX with
 * v0 != 0; mtx = a vertex loaded while a non-identity matrix was current (a
 * proxy for "a matrix the viewer may have wrong"). The winding convention is
 * NDC y up, CCW front, as the backend sets SG_FACEWINDING_CCW. */

typedef struct {
    long long total, drawn, badIndex, degenerate, backFace, clipped, alphaFull;
    long long deg05, deg06, deg07;
    long long v0off, mtx;
    long long alphaBelow, alphaTexels;
} AccStats;

static AccStats g_acc;

/* Transform an object-space position by the column-major view-projection and
 * return NDC xyz (w is 1 under the orthographic camera). */
static void acc_project(const float vp[16], const int16_t pos[3], float out[3])
{
    float x = (float)pos[0], y = (float)pos[1], z = (float)pos[2];
    out[0] = vp[0]*x + vp[4]*y + vp[8]*z + vp[12];
    out[1] = vp[1]*x + vp[5]*y + vp[9]*z + vp[13];
    out[2] = vp[2]*x + vp[6]*y + vp[10]*z + vp[14];
}

/* Signed area of a screen triangle; positive is CCW in NDC (y up). */
static float acc_area2(const float a[3], const float b[3], const float c[3])
{
    return (b[0]-a[0])*(c[1]-a[1]) - (c[0]-a[0])*(b[1]-a[1]);
}

/* Object-space cross product length squared: 0 when the three vertices are
 * collinear or identical. */
static float acc_obj_cross2(const TriRec *t)
{
    float e1[3], e2[3], cx, cy, cz;
    int k;
    for (k = 0; k < 3; k++) {
        e1[k] = (float)t->v[1].pos[k] - (float)t->v[0].pos[k];
        e2[k] = (float)t->v[2].pos[k] - (float)t->v[0].pos[k];
    }
    cx = e1[1]*e2[2] - e1[2]*e2[1];
    cy = e1[2]*e2[0] - e1[0]*e2[2];
    cz = e1[0]*e2[1] - e1[1]*e2[0];
    return cx*cx + cy*cy + cz*cz;
}

static void account_model(const MbModel *m, const Resident *r, const TriRec *tris,
                          int triCount, const Scene *scene, int id)
{
    float vp[16];
    int below[MAX_GROUPS], total[MAX_GROUPS], alphaKnown[MAX_GROUPS];
    AccStats s;
    int i, g;

    memset(&s, 0, sizeof(s));
    build_camera(r->bbMin, r->bbMax, r->az, r->el, vp, NULL);

    /* Per group: the cut-out share of its texture (once per group, not per tri). */
    for (g = 0; g < scene->groupCount && g < MAX_GROUPS; g++) {
        BtMatSource src;
        GbiMemory mem;
        int ref = r->mats ? r->mats[g].alphaRef : 0x80;
        below[g] = total[g] = 0;
        alphaKnown[g] = 0;
        if (r->mats == NULL || r->mats[g].blend != BT_BLEND_ALPHATEST) {
            continue;
        }
        mat_source(m, &src, &mem);
        if (material_texture_alpha_stats(&src, &scene->groups[g].key,
                                         ref ? ref : 0x80,
                                         &below[g], &total[g]) == 0) {
            alphaKnown[g] = 1;
        }
    }

    for (i = 0; i < triCount; i++) {
        const TriRec *t = &tris[i];
        float pa[3], pb[3], pc[3], area;
        int vbad = 0, k;
        uint32_t gm;

        s.total++;
        for (k = 0; k < 3; k++) {
            if (!t->v[k].loaded) {
                vbad = 1;
            }
            if (t->v[k].v0off) {
                s.v0off++;
            }
            if (t->v[k].mtx != 0) {
                s.mtx++;
            }
        }
        if (vbad) {
            s.badIndex++;
            continue;
        }
        acc_project(vp, t->v[0].pos, pa);
        acc_project(vp, t->v[1].pos, pb);
        acc_project(vp, t->v[2].pos, pc);
        area = acc_area2(pa, pb, pc);
        if (acc_obj_cross2(t) < 1e-6f || (area > -1e-7f && area < 1e-7f)) {
            s.degenerate++;
            if (t->v[0].opcode == 0x05) s.deg05++;
            else if (t->v[0].opcode == 0x06) s.deg06++;
            else if (t->v[0].opcode == 0x07) s.deg07++;
            continue;
        }
        gm = t->group >= 0 && t->group < scene->groupCount
             ? scene->groups[t->group].key.geomode : 0u;
        if (((gm & G_CULL_BACK) && area < 0.0f) ||
            ((gm & G_CULL_FRONT) && area > 0.0f)) {
            s.backFace++;
            continue;
        }
        if (pa[2] < -1.0f || pa[2] > 1.0f || pb[2] < -1.0f || pb[2] > 1.0f ||
            pc[2] < -1.0f || pc[2] > 1.0f) {
            s.clipped++;
            continue;
        }
        g = t->group;
        if (g >= 0 && g < scene->groupCount && alphaKnown[g] && total[g] > 0) {
            s.alphaBelow += below[g];
            s.alphaTexels += total[g];
            if (below[g] == total[g]) {
                s.alphaFull++;
                continue;
            }
        }
        s.drawn++;
    }

    printf("ACC model=%d total=%lld drawn=%lld badindex=%lld degenerate=%lld "
           "backface=%lld clipped=%lld alpha=%lld deg05=%lld deg06=%lld deg07=%lld "
           "v0off=%lld mtx=%lld alpha-below=%lld/%lld\n",
           id, s.total, s.drawn, s.badIndex, s.degenerate, s.backFace, s.clipped,
           s.alphaFull, s.deg05, s.deg06, s.deg07, s.v0off, s.mtx,
           s.alphaBelow, s.alphaTexels);

    g_acc.total += s.total;
    g_acc.drawn += s.drawn;
    g_acc.badIndex += s.badIndex;
    g_acc.degenerate += s.degenerate;
    g_acc.backFace += s.backFace;
    g_acc.clipped += s.clipped;
    g_acc.alphaFull += s.alphaFull;
    g_acc.deg05 += s.deg05;
    g_acc.deg06 += s.deg06;
    g_acc.deg07 += s.deg07;
    g_acc.v0off += s.v0off;
    g_acc.mtx += s.mtx;
    g_acc.alphaBelow += s.alphaBelow;
    g_acc.alphaTexels += s.alphaTexels;
}

static int account_enabled(void)
{
    static int on = -1;
    if (on < 0) {
        on = getenv("BT_ACCOUNT") != NULL;
    }
    return on;
}

/* Draw the resident model with its current orbit angles.
 *
 * DEC-129: a model decoded from its display lists (build_resident) draws its
 * runs in display-list order, as the game and the frame path do: each run is
 * one submesh drawn with its group's material, shifted in depth by its level
 * (vs_run_levels), so a coplanar surface settles its tie with an earlier one
 * cleanly instead of z-fighting with it (1893's slats over its wall; see
 * view_state.h for the rule). A BTMESH file (view_btm_one)
 * keeps no display-list order and draws by material pass: opaque and
 * cut-out first (they write depth), then decal, then translucent last. */
static void draw_resident(Resident *r)
{
    float vp[16];
    int g, pass;

    /* DEC-129: texgen st follow the view, so a new view needs new st. */
    if (r->texgen && r->tris != NULL &&
        (r->az != r->meshAz || r->el != r->meshEl)) {
        char reason[128];
        if (resident_mesh(r, reason, sizeof(reason)) != 0) {
            fprintf(stderr, "bt_view: %s\n", reason);
        }
    }
    build_camera(r->bbMin, r->bbMax, r->az, r->el, vp, NULL);
    bt_frame_begin(VIEW_W, VIEW_H, 0);
    bt_clear(BG, 1, 1);
    bt_camera(vp, 1.0f);
    if (r->runGroup != NULL) {
        int run;
        for (run = 0; run < r->runCount; run++) {
            g = r->runGroup[run];
            /* Coplanar ties settled per run (view_state.h); the ortho
             * camera has w = 1, so this is a constant NDC z shift. */
            bt_depth_uniform(1.0f, vs_run_depth_bias(r->runLevel[run], r->runCount),
                             0.0f, 0);
            bt_draw_mesh_override(r->mesh, run, NULL, &r->mats[g], WHITE, WHITE);
        }
        bt_depth_uniform(1.0f, 0.0f, 0.0f, 0);
        bt_frame_end();
        return;
    }
    for (pass = 0; pass < 3; pass++) {
        for (g = 0; g < r->groupCount; g++) {
            BtBlend b = r->mats[g].blend;
            int want = (b == BT_BLEND_ALPHA) ? 2 : (b == BT_BLEND_DECAL) ? 1 : 0;

            if (r->groupTri[g] == 0 || want != pass) {
                continue;
            }
            bt_draw_mesh_override(r->mesh, g, NULL, &r->mats[g], WHITE, WHITE);
        }
    }
    bt_frame_end();
}

/* Decode, build the mesh, draw it, read it back. Writes the PNG when asked. */
static int view_scene(const MbModel *m, Scene *scene, Collect *col, TriRec *tris,
                      uint8_t *pixels, const char *pngPath, ModelResult *res, int id)
{
    Resident r;
    int built;

    built = build_resident(m, scene, col, tris, &r, res, id);
    if (built <= 0) {
        return built < 0 ? -1 : 0;
    }
    if (account_enabled()) {
        account_model(m, &r, tris, col->triCount, scene, id);
    }
    (void)m;
    draw_resident(&r);

#ifndef __EMSCRIPTEN__
    if (bt_read_screen_rgba8(pixels, VIEW_W, VIEW_H) != 0) {
        snprintf(res->reason, sizeof(res->reason), "readback failed");
        free_resident(&r, scene);
        return -1;
    }
    res->nonEmpty = count_non_empty(pixels);
    colour_stats(pixels, &res->distinctColours, &res->topColourSharePct);
    pixel_fault_stats(pixels, &res->blackPermille, &res->magentaPermille,
                      &res->whitePermille);
    if (pngPath != NULL) {
        if (!stbi_write_png(pngPath, VIEW_W, VIEW_H, 4, pixels, VIEW_W * 4)) {
            snprintf(res->reason, sizeof(res->reason), "PNG write failed for %s", pngPath);
            free_resident(&r, scene);
            return -1;
        }
    }
#else
    (void)pixels;
    (void)pngPath;
    bt_present(VIEW_W, VIEW_H);
#endif
    free_resident(&r, scene);
    return 0;
}

/* ------------------------------------------------------------------ driver --- */

static int load_asset(BtAssetRom *rom, int id, uint8_t **asset, size_t *size,
                      char *err, size_t errlen)
{
    int type = -1;
    int flags = 0;
    uint32_t comp = 0;

    *asset = NULL;
    *size = 0;
    if (id < 0 || id >= bta_count(rom)) {
        snprintf(err, errlen, "asset id %d is out of range (0..%d)",
                 id, bta_count(rom) - 1);
        return -1;
    }
    if (bta_info(rom, id, &type, &flags, NULL, &comp) != 0) {
        snprintf(err, errlen, "asset id %d has no table entry", id);
        return -1;
    }
    if (comp == 0) {
        snprintf(err, errlen, "asset id %d is empty", id);
        return -1;
    }
    if (type != 0) {
        snprintf(err, errlen, "asset id %d is type %d, not a model (type 0)", id, type);
        return -1;
    }
    *asset = bta_load(rom, id, size);
    if (*asset == NULL) {
        snprintf(err, errlen, "asset id %d failed to decompress", id);
        return -1;
    }
    return 0;
}

/* DEC-129: a model whose texture header has the external flag (0x100) has
 * no texture data of its own (models 1831-1848): the game's dbtex loads
 * each entry's texture asset (id + 0x1EF6) back to back after the header
 * and points segment 2 there. Do the same: append the textures to the asset
 * buffer, re-parse, and point texBase at them. Without this, segment 2
 * pointed into the display lists and their bytes drew as garbled texels.
 * Returns 0 (also when there is nothing to do), or -1 with a message. */
static int load_ext_textures(BtAssetRom *rom, uint8_t **asset, size_t *size,
                             MbModel *model, char *err, size_t errlen)
{
    int ids[4096];
    int n, i;
    size_t base, total;
    uint8_t *buf;

    n = mb_ext_texture_ids(model, ids, 4096);
    if (n <= 0 || n > 4096) {
        return 0;
    }
    base = (*size + 7u) & ~(size_t)7u;
    total = base;
    buf = (uint8_t *)realloc(*asset, base);
    if (buf == NULL) {
        snprintf(err, errlen, "out of memory for external textures");
        return -1;
    }
    memset(buf + *size, 0, base - *size);
    *asset = buf;
    for (i = 0; i < n; i++) {
        size_t tsize = 0;
        uint8_t *tex;

        if (ids[i] < 0 || ids[i] >= bta_count(rom)) {
            continue;
        }
        tex = bta_load(rom, ids[i], &tsize);
        if (tex == NULL || tsize == 0) {
            free(tex);
            continue;
        }
        buf = (uint8_t *)realloc(*asset, total + tsize);
        if (buf == NULL) {
            free(tex);
            snprintf(err, errlen, "out of memory for external textures");
            return -1;
        }
        memcpy(buf + total, tex, tsize);
        free(tex);
        *asset = buf;
        total += tsize;
    }
    *size = total;
    if (mb_parse(*asset, *size, model, err, errlen) != 0) {
        return -1;
    }
    model->texBase = (uint32_t)base;
    return 0;
}

#ifndef __EMSCRIPTEN__
/* Render a BTMESH file using only mesh records for geometry and material state. */
static int view_btm_one(int id, const char *outdir, uint8_t *pixels, ModelResult *res)
{
    char path[512];
    char err[200];
    BtMeshFile *file;
    Resident r;
    Scene scene;
    MbModel model;
    GbiMemory mem;
    BtMatSource source;
    BtVertex *vertices = NULL;
    uint16_t *indices = NULL;
    uint16_t *first = NULL;
    BtMaterial *subMat = NULL;
    int g;
    int k;
    int rc = -1;

    memset(&r, 0, sizeof(r));
    memset(&scene, 0, sizeof(scene));
    memset(res, 0, sizeof(*res));
    file = (BtMeshFile *)calloc(1, sizeof(*file));
    if (file == NULL) {
        snprintf(res->reason, sizeof(res->reason), "out of memory");
        return -1;
    }
    snprintf(path, sizeof(path), "%s/%d.btm", g_btmDir, id);
    if (btmesh_load(path, file, err, sizeof(err)) != 0) {
        snprintf(res->reason, sizeof(res->reason), "%s", err);
        free(file);
        return -1;
    }
    if (file->assetId != (uint32_t)id || file->geoOffset > file->geoDataSize ||
        mb_parse(file->geoData, file->geoDataSize, &model, err, sizeof(err)) != 0) {
        snprintf(res->reason, sizeof(res->reason), "invalid source asset in BTMESH");
        btmesh_free(file);
        free(file);
        return -1;
    }

    /* The embedded asset is only a texture-data source. The mesh arrays below
     * provide every position, index and draw material. */
    memset(&mem, 0, sizeof(mem));
    mem.ram = model.asset;
    mem.ramSize = (uint32_t)model.size;
    source.mem = &mem;
    source.segBase = model.texBase;
    source.dataSize = (uint32_t)model.size;
    source.addrMode = BT_MAT_ADDR_SEG2;
    if (file->vertexCount == 0 || file->indexCount == 0 || file->materialCount == 0) {
        /* The gbi path's build_resident returns 0 with "no triangles" for a
         * model whose display lists draw nothing, and view_scene writes no
         * PNG then. Do the same so both paths produce the same file set. */
        snprintf(res->reason, sizeof(res->reason), "no triangles");
        res->nonEmpty = 0;
        rc = 0;
        goto done;
    }

    vertices = (BtVertex *)calloc(file->vertexCount ? file->vertexCount : 1, sizeof(*vertices));
    indices = (uint16_t *)calloc(file->indexCount ? file->indexCount : 1, sizeof(*indices));
    first = (uint16_t *)calloc((size_t)file->materialCount + 1, sizeof(*first));
    subMat = (BtMaterial *)calloc(file->materialCount ? file->materialCount : 1, sizeof(*subMat));
    r.mats = (BtMaterialDesc *)calloc(file->materialCount ? file->materialCount : 1, sizeof(*r.mats));
    r.groupTri = (int *)calloc(file->materialCount ? file->materialCount : 1, sizeof(*r.groupTri));
    if (vertices == NULL || indices == NULL || first == NULL || subMat == NULL ||
        r.mats == NULL || r.groupTri == NULL) {
        snprintf(res->reason, sizeof(res->reason), "out of memory");
        goto done;
    }

    for (g = 0; g < 3; g++) {
        r.bbMin[g] = 1e30f;
        r.bbMax[g] = -1e30f;
    }
    for (k = 0; k < (int)file->vertexCount; k++) {
        const BtMeshFileVertex *in = &file->vertices[k];
        BtVertex *v = &vertices[k];
        v->pos[0] = in->position[0];
        v->pos[1] = in->position[1];
        v->pos[2] = in->position[2];
        /* DEC-129: keep the stored vertex alpha, as the gbi path now does
         * (vs_mesh_vertex), so the two paths shade identically. */
        memcpy(v->rgbaOrNormal, in->rgbaOrNormal, 4);
        for (g = 0; g < 3; g++) {
            if (v->pos[g] < r.bbMin[g]) r.bbMin[g] = (float)v->pos[g];
            if (v->pos[g] > r.bbMax[g]) r.bbMax[g] = (float)v->pos[g];
        }
    }
    for (k = 0; k < (int)file->indexCount; k++) {
        if (file->indices[k] > 65535) {
            snprintf(res->reason, sizeof(res->reason), "mesh index exceeds renderer capacity");
            goto done;
        }
        indices[k] = (uint16_t)file->indices[k];
    }

    for (g = 0; g < (int)file->materialCount; g++) {
        const BtMeshFileMaterial *m = &file->materials[g];
        BtMatKey key;
        BtTex tex;
        BtTex pal;
        int cutmask = 0;
        int tw = material_texel_dim(m->uls, m->lrs);
        int th = material_texel_dim(m->ult, m->lrt);
        int j;

        memset(&key, 0, sizeof(key));
        key.combine[0] = m->combine[0];
        key.combine[1] = m->combine[1];
        key.omH = m->othermodeH;
        key.omL = m->othermodeL;
        key.geomode = m->geometryMode;
        key.texOn = m->texOn;
        key.fmt = m->fmt;
        key.siz = m->siz;
        key.palette = m->palette;
        key.tlutMode = m->tlutMode;
        key.texAddr = (uint32_t)m->texAddrRaw;
        key.tlutAddr = (uint32_t)m->tlutAddrRaw;
        key.tlutCount = m->tlutCount;
        key.uls = m->uls;
        key.ult = m->ult;
        key.lrs = m->lrs;
        key.lrt = m->lrt;
        key.texScaleS = (int)m->texScaleS32;
        key.texScaleT = (int)m->texScaleT32;
        key.cms = m->cms;
        key.cmt = m->cmt;
        key.fallbackTile = m->fallbackTile;
        memcpy(key.prim, m->prim, 4);
        memcpy(key.env, m->env, 4);
        memcpy(key.blend, m->blend, 4);
        tex = material_get_texture(&scene.textures, &source, &key, &pal, &cutmask);
        material_build(&r.mats[g], &key, tex, pal, cutmask);
        r.groupTri[g] = (int)m->indexCount / 3;
        first[g] = (uint16_t)m->firstIndex;
        if (g_dumpMats) {
            dump_key("btm", id, g, &key, r.groupTri[g]);
        }
        for (j = 0; j < (int)m->indexCount; j++) {
            uint32_t vi = file->indices[m->firstIndex + (uint32_t)j];
            const BtMeshFileVertex *src = &file->vertices[vi];
            BtVertex *dst = &vertices[vi];
            if (m->geometryMode & G_LIGHTING) {
                dst->rgbaOrNormal[0] = 255;
                dst->rgbaOrNormal[1] = 255;
                dst->rgbaOrNormal[2] = 255;
            }
            dst->uv[0] = (int16_t)(src->uv[0] * 32.0f * tw * 65536.0f /
                                   (m->texScaleS32 ? m->texScaleS32 : 65536));
            dst->uv[1] = (int16_t)(src->uv[1] * 32.0f * th * 65536.0f /
                                   (m->texScaleT32 ? m->texScaleT32 : 65536));
            if (g_dumpVerts) {
                dump_vert("btm", id, g, j, dst);
            }
        }
    }
    first[file->materialCount] = (uint16_t)file->indexCount;
    r.mesh = bt_mesh_create(vertices, (int)file->vertexCount, indices,
                            (int)file->indexCount, first, subMat,
                            (int)file->materialCount);
    if (r.mesh.id == 0) {
        snprintf(res->reason, sizeof(res->reason), "mesh creation failed");
        goto done;
    }
    res->drawnTriangles = (int)file->indexCount / 3;
    res->decoderTriangles = res->drawnTriangles;   /* the file is the only geometry source */
    r.groupCount = (int)file->materialCount;
    r.az = 45.0f;
    r.el = 30.0f;
    r.fileMesh = 1;
    r.file = file;
    file = NULL;
    res->groups = r.groupCount;
    draw_resident(&r);
    if (bt_read_screen_rgba8(pixels, VIEW_W, VIEW_H) != 0) {
        snprintf(res->reason, sizeof(res->reason), "readback failed");
        goto done;
    }
    res->nonEmpty = count_non_empty(pixels);
    if (outdir != NULL) {
        snprintf(path, sizeof(path), "%s/%d.png", outdir, id);
        if (!stbi_write_png(path, VIEW_W, VIEW_H, 4, pixels, VIEW_W * 4)) {
            snprintf(res->reason, sizeof(res->reason), "PNG write failed");
            goto done;
        }
    }
    rc = 0;

done:
    free(vertices);
    free(indices);
    free(first);
    free(subMat);
    if (file != NULL) {
        btmesh_free(file);
        free(file);
    }
    free_resident(&r, &scene);
    return rc;
}
#endif

#ifndef __EMSCRIPTEN__ /* DEC-113: the capture writes files; native only */
/* ------------------------------------------------- model oracle capture --- */
/*
 * DEC-113: write one model's draw as a web-port-style capture, so GLideN64's
 * native replay (side A) and bt_replay (side B) can render the same thing and
 * be diffed.
 *
 *   <dir>/cap_<id>/events.bin   LE uint32: type 1 + 16 OSTask words + snapshot
 *                               index; then type 2 + VI count + 14 ViRegs.
 *   <dir>/cap_<id>/rdram_0.bin  8 MB RDRAM, word-swapped (byte a at a^3), the
 *                               layout both replays read (bt_replay's
 *                               wordSwapped=1, GLideN64's RDRAM as the port
 *                               stores it).
 *
 * The asset is copied to RDRAM at 0x00200000. The ucode the game runs is
 * F3DEX.NoN (the string at ucode_data+0x138 in the ROM), so GLideN64 identifies
 * it by text, not CRC; the code block only has to sit in range. Both blocks are
 * copied out of the ROM image at the ROM offsets found from that string.
 *
 * The frame display list is written in the same word-swapped RDRAM and is
 * F3DEX-encoded (opcode 0x01 G_MTX is F3DEX's; the model's own DLs are F3DEX
 * too). Segment table: GLideN64 resolves a segment address to a PHYSICAL RDRAM
 * address (RSP_SegmentToPhysical), so 1/2/3/6/7 hold assetBase + the same
 * offsets bt_view's decoder uses (src/gbi_decode.c image_offset), and every
 * address operand is a physical RDRAM address.
 *
 * Camera: bt_view frames an orthographic 3/4 view (build_camera). The split
 * below reproduces it as P (clip = P*eye) and MV (eye = MV*obj) so that the
 * N64 viewport mapping (GLideN64 uVScale/uVTrans, frame_geom.c) maps the model
 * onto the 320x240 colour image exactly as bt_view's own draw does.
 */

#define CAP_ASSET_BASE   0x00200000u
#define CAP_UCODE_CODE   0x00039120u
#define CAP_UCODE_DATA   0x00042750u
#define CAP_COLOR_IMAGE  0x00380000u
#define CAP_DEPTH_IMAGE  0x003C0000u
#define CAP_FRAME_DL     0x003F0000u
#define CAP_VIEWPORT     0x003F2000u
#define CAP_MTX_P        0x003F2100u
#define CAP_MTX_MV       0x003F2140u
#define CAP_VI_OFFSET    0x260u     /* bt_replay: colorImage == viOrigin - 0x260 */
#define CAP_RDRAM_SIZE   (8u * 1024u * 1024u)
#define CAP_FILL_5551    0x18C9u    /* bt_view BG (24,24,32) as 5551 */

/* The real capture's ViRegs (cap_1200: NTSC, 304-wide VI, identical for every
 * event in that capture). Only VI_ORIGIN is changed, to our colour image. */
static const uint32_t CAP_VI_REGS[14] = {
    0x00013006u, 0x003bc6e0u, 0x00000130u, 0x00000002u, 0x00000000u,
    0x03e52239u, 0x0000020du, 0x00000c15u, 0x0c150c15u, 0x008002e0u,
    0x003001f4u, 0x000e0204u, 0x00000200u, 0x00000400u
};

typedef struct {
    uint8_t *ram;       /* 8 MB RDRAM image, word-swapped */
    uint32_t at;        /* where the frame DL is being written (physical) */
} CapWriter;

static void cap_word(CapWriter *w, uint32_t v)
{
    w->ram[w->at ^ 3u] = (uint8_t)(v >> 24);
    w->ram[(w->at + 1u) ^ 3u] = (uint8_t)(v >> 16);
    w->ram[(w->at + 2u) ^ 3u] = (uint8_t)(v >> 8);
    w->ram[(w->at + 3u) ^ 3u] = (uint8_t)v;
    w->at += 4;
}

/* Copy n big-endian bytes from src into RDRAM at a physical address, honouring
 * the word-swap so the reader sees the same bytes it would read big-endian. */
static void cap_bytes(CapWriter *w, uint32_t addr, const uint8_t *src, size_t n)
{
    size_t i;

    for (i = 0; i < n; i++) {
        w->ram[(addr + (uint32_t)i) ^ 3u] = src[i];
    }
}

/* DEC-121: the matrix writer and camera moved to src/cap_matrix.c so a ctest
 * can round-trip them without a ROM. cap_matrix_encode is the same 64-byte
 * big-endian N64 Mtx layout described above (both readers recover M), but it
 * clamps a 16.16 overflow instead of letting the cast wrap: a translation past
 * +-32768 used to become -32768 and push the model past the far plane. */
static int cap_matrix_at(CapWriter *w, uint32_t addr, const float *m)
{
    uint8_t buf[64];
    int clamped = cap_matrix_encode(buf, m);

    cap_bytes(w, addr, buf, sizeof(buf));
    return clamped;
}

/* Camera: reproduce bt_view's framing exactly, as separate N64 P and MV.
 *
 * build_camera (above) gives vp = ortho * view in bt_gfx's column-vector
 * convention. The N64 keeps P and MV separately and applies the viewport to
 * clip/w afterwards, but a guOrthoF-style ortho has w = 1 and its x/y
 * translate in row 3, so clip.xy/w is already the -1..1 NDC bt_view's shader
 * produces. With the viewport vscale = (160,120), vtrans = (160,120) in 10.2,
 * the hardware maps NDC to (ndc*160+160, ndc*120+120) over the 320x240 image,
 * which is exactly bt_view's (ndc+1)/2 * size. So P = the ortho (translate
 * included, w = 1) and MV = the look-at view reproduce bt_view's picture on
 * both replays. cap_camera_build (src/cap_matrix.c) also scales both by a
 * power of two so no 16.16 entry overflows (DEC-121). */
static float cap_camera(const float bbMin[3], const float bbMax[3],
                        float P[16], float MV[16])
{
    return cap_camera_build(bbMin, bbMax, VIEW_W, VIEW_H, P, MV);
}

/* Write the capture for one model. Returns 0, or -1 with a message. */
static int capture_one(BtAssetRom *rom, int id, const char *capRoot,
                       const float bbMin[3], const float bbMax[3],
                       const DlList *dls, const MbModel *model,
                       char *err, size_t errlen)
{
    uint8_t *ram = NULL;
    CapWriter w;
    const uint8_t *romBytes;
    size_t romSize = 0;
    char dir[400], path[600];
    FILE *f;
    float P[16], MV[16];
    float camScale;
    int clamped = 0;
    int i;
    uint32_t capRm = 0;   /* DEC-129: segment 3 render-mode block, or 0 */

    romBytes = bta_rom_bytes(rom, &romSize);
    ram = (uint8_t *)calloc(1, CAP_RDRAM_SIZE);
    if (!ram) {
        snprintf(err, errlen, "out of memory for RDRAM");
        return -1;
    }
    w.ram = ram;

    /* Asset image at CAP_ASSET_BASE. */
    if ((uint64_t)CAP_ASSET_BASE + model->size > CAP_RDRAM_SIZE) {
        snprintf(err, errlen, "asset too large for RDRAM");
        free(ram);
        return -1;
    }
    cap_bytes(&w, CAP_ASSET_BASE, model->asset, model->size);

    /* bt_view fills the region past the asset with G_ENDDL pairs
     * (decode_model's SYNTHETIC_RAM) and points segments 3/6/7 at m->size, so
     * a display list that branches there terminates. Do the same, or a DL that
     * jumps to segment 3 walks zeros until it runs off the end of RDRAM. */
    {
        uint32_t at = CAP_ASSET_BASE + (uint32_t)model->size;
        uint32_t end = at + (1024u * 1024u);
        if (end > CAP_RDRAM_SIZE) {
            end = CAP_RDRAM_SIZE;
        }
        for (; at + 8u <= end; at += 8u) {
            w.at = at;
            cap_word(&w, 0xDF000000u);
            cap_word(&w, 0x00000000u);
        }
    }
    /* DEC-129: segment 3 = the game's render-mode block, as decode_model. */
    {
        uint8_t rm[VS_RM_BLOCK_SIZE];
        uint32_t at = (CAP_ASSET_BASE + (uint32_t)model->size + 0x1000u) &
                      ~0xFu;
        if (romBytes != NULL &&
            (uint64_t)at + VS_RM_BLOCK_SIZE <= CAP_RDRAM_SIZE &&
            vs_render_modes(romBytes, romSize, rm, sizeof(rm)) ==
                VS_RM_BLOCK_SIZE) {
            cap_bytes(&w, at, rm, sizeof(rm));
            capRm = at;
        }
    }

    /* Ucode. GLideN64 identifies the game's microcode by the text at
     * ucode_data + 0x138 ("RSP Gfx ucode F3DEX.NoN   fifo 2.08"); uc_str[31]
     * is '2', so it is treated as F3DEX2, and the frame DL below uses F3DEX2
     * encodings. The CRC path never matches, so the code block only has to sit
     * in range; it is left zeroed. GUESS: the code block need not be real. */
    {
        const char *tag = "RSP Gfx ucode";
        size_t tagLen = strlen(tag);
        size_t pos = 0, dataOff = 0;
        int found = 0;

        for (pos = 0; pos + tagLen <= romSize; pos++) {
            if (memcmp(romBytes + pos, tag, tagLen) == 0) {
                dataOff = pos - 0x138u;
                found = 1;
                break;
            }
        }
        if (!found) {
            snprintf(err, errlen, "ucode text not found in ROM");
            free(ram);
            return -1;
        }
        if (dataOff + 0x1000u <= romSize) {
            cap_bytes(&w, CAP_UCODE_DATA, romBytes + dataOff, 0x1000u);
        } else {
            snprintf(err, errlen, "ucode data block outside the ROM");
            free(ram);
            return -1;
        }
    }

    /* The frame DL, F3DEX2-encoded. */
    w.at = CAP_FRAME_DL;

    /* G_SETCIMG: colour image RGBA16 320x240 (fmt 0, siz 2). */
    cap_word(&w, 0xFF100000u | (320u - 1u));
    cap_word(&w, CAP_COLOR_IMAGE);
    /* G_SETZIMG. */
    cap_word(&w, 0xFE000000u);
    cap_word(&w, CAP_DEPTH_IMAGE);
    /* G_SETSCISSOR (10.2): full 320x240. */
    cap_word(&w, 0xED000000u);
    cap_word(&w, ((320u * 4u) << 12) | (240u * 4u));
    /* Fill the colour image: cycle type FILL (3), G_SETFILLCOLOR, G_FILLRECT
     * over the whole image, then cycle type back to 2. */
    cap_word(&w, 0xE300010Au); cap_word(&w, 0x00300000u);
    /* DEC-129: clear the depth image first, as the game does each frame
     * (colour image = the z-buffer, fill 0xFFFC = G_MAXFBZ, fill rect).
     * GLideN64 takes a fill into the depth image as its depth clear. The
     * preamble now sets G_ZBUFFER, so an uncleared depth buffer would make
     * the reference's depth test meaningless. */
    cap_word(&w, 0xFF100000u | (320u - 1u));
    cap_word(&w, CAP_DEPTH_IMAGE);
    cap_word(&w, 0xF7000000u);
    cap_word(&w, 0xFFFCFFFCu);
    cap_word(&w, 0xF6000000u | ((320u - 1u) << 14) | ((240u - 1u) << 2));
    cap_word(&w, 0x00000000u);
    cap_word(&w, 0xFF100000u | (320u - 1u));
    cap_word(&w, CAP_COLOR_IMAGE);
    cap_word(&w, 0xF7000000u);
    cap_word(&w, (CAP_FILL_5551 << 16) | CAP_FILL_5551);
    cap_word(&w, 0xF6000000u | ((320u - 1u) << 14) | ((240u - 1u) << 2));
    cap_word(&w, 0x00000000u);
    cap_word(&w, 0xE300010Au); cap_word(&w, 0x00200000u);

    /* G_MOVEMEM viewport (F3DEX2 MV_VIEWPORT = 8), written the way the N64
     * SDK's standard Vp is: vscale = {SCREEN_WD*2, SCREEN_HT*2, G_MAXZ/2, 0},
     * vtrans = {SCREEN_WD*2, SCREEN_HT*2, G_MAXZ/2, 0}, in s16 units of 1/4
     * pixel. For 320x240 that is {640,480,511,0} for both. 8 s16 per vector,
     * big-endian, word-swapped like the rest of RDRAM (both gSPViewport and
     * bt's gbi_read16 read it big-endian; verified in Python). The command's
     * w1 is the ADDRESS of the Vp, as gDma1p(G_MOVEMEM,...,G_MV_VIEWPORT)
     * encodes it. */
    {
        uint8_t buf[16];
        int16_t vp[8] = { 640, 480, 511, 0, 640, 480, 511, 0 };
        int k;
        for (k = 0; k < 8; k++) {
            buf[k * 2] = (uint8_t)((uint16_t)vp[k] >> 8);
            buf[k * 2 + 1] = (uint8_t)(uint16_t)vp[k];
        }
        cap_bytes(&w, CAP_VIEWPORT, buf, sizeof(buf));
        cap_word(&w, 0xDC000008u);
        cap_word(&w, CAP_VIEWPORT);
    }
    /* G_MOVEWORD SEGMENT for 1,2,3,6,7,13,14,15 -> physical asset addresses.
     * F3DEX2 MOVEWORD: index in bits 16-23, offset (segment*4) in bits 0-15.
     *
     * DEC-118: the game installs the model's texture table in segments 13, 14
     * and 15 as well as 2 (func_800DE498 writes gSPSegment for 0xDB060034,
     * 0xDB060038 and 0xDB06003C), all at the texture base. 2190 uses only
     * 0xD/0xE/0xF; without them the replay resolves each texture to RDRAM 0
     * and draws it untextured. */
    {
        static const unsigned segs[8] = { 1, 2, 3, 6, 7, 13, 14, 15 };
        for (i = 0; i < 8; i++) {
            uint32_t base;
            switch (segs[i]) {
            case 1: base = CAP_ASSET_BASE + model->vtx + 0x18u; break;
            case 2: case 13: case 14: case 15:
                base = CAP_ASSET_BASE + model->texBase; break;
            case 3:
                base = capRm != 0 ? capRm
                                  : CAP_ASSET_BASE + (uint32_t)model->size;
                break;
            default: base = CAP_ASSET_BASE + (uint32_t)model->size; break;
            }
            cap_word(&w, 0xDB000000u | (0x06u << 16) | (segs[i] * 4u));
            cap_word(&w, base);
        }
    }
    /* Projection, load. F3DEX2 MTX: param = (w0 & 0xff) ^ G_MTX_PUSH (1), so
     * the low byte is param ^ 1. param PROJECTION|LOAD = 0x06 -> 0x07. w1 is
     * the ADDRESS of the 64-byte Mtx. */
    camScale = cap_camera(bbMin, bbMax, P, MV);
    clamped += cap_matrix_at(&w, CAP_MTX_P, P);
    clamped += cap_matrix_at(&w, CAP_MTX_MV, MV);
    if (clamped > 0) {
        printf("capture: %d matrix entries clamped\n", clamped);
    }
    if (camScale != 1.0f) {
        printf("capture: camera scaled by %g to fit 16.16\n", (double)camScale);
    }
    cap_word(&w, 0xDA000000u | 0x07u);
    cap_word(&w, CAP_MTX_P);
    /* Modelview, load. param MODELVIEW|LOAD = 0x02 -> low byte 0x03. */
    cap_word(&w, 0xDA000000u | 0x03u);
    cap_word(&w, CAP_MTX_MV);

    /* The bt_view seeds (seed_defaults, vs_seed_dl in src/view_state.c):
     * prim/env white, blend 0x80, cycle 2, render mode 0x0C192078
     * (ALPHA_CVG_SEL, no CVG_X_ALPHA: not cut-out, DEC-118), texture filter
     * G_TF_BILERP (DEC-129). The same words as the viewer's own draw, minus
     * the preamble's G_ENDDL, so both replays see the viewer's state. */
    {
        uint8_t seed[64];
        size_t n = vs_seed_dl(seed, sizeof(seed));
        size_t k;
        for (k = 0; k + 8 <= n; k += 8) {
            if (seed[k] == 0xDF) {
                break;
            }
            cap_word(&w, ((uint32_t)seed[k] << 24) | ((uint32_t)seed[k + 1] << 16) |
                         ((uint32_t)seed[k + 2] << 8) | seed[k + 3]);
            cap_word(&w, ((uint32_t)seed[k + 4] << 24) | ((uint32_t)seed[k + 5] << 16) |
                         ((uint32_t)seed[k + 6] << 8) | seed[k + 7]);
        }
    }

    /* Call each display list the geo walk reached. F3DEX2 G_DL (0xDE), no
     * push. */
    for (i = 0; i < dls->count; i++) {
        uint32_t start = mb_dl_offset(model, dls->indices[i]);
        if (start == 0) {
            continue;
        }
        cap_word(&w, 0xDE000000u);
        cap_word(&w, CAP_ASSET_BASE + start);
    }
    /* G_ENDDL. */
    cap_word(&w, 0xDF000000u);
    cap_word(&w, 0x00000000u);

    /* Clear the colour image in RDRAM to the same grey, so the VI present path
     * (which reads RDRAM when no drawn target covers the origin) matches the
     * FILLRECT. */
    {
        uint32_t a;
        for (a = 0; a < (uint32_t)VIEW_W * (uint32_t)VIEW_H * 2u; a += 2u) {
            uint32_t at = CAP_COLOR_IMAGE + a;
            ram[at ^ 3u] = (uint8_t)(CAP_FILL_5551 >> 8);
            ram[(at + 1u) ^ 3u] = (uint8_t)CAP_FILL_5551;
        }
        /* DEC-129: and the depth image to 0xFFFC, as the fill above. */
        for (a = 0; a < (uint32_t)VIEW_W * (uint32_t)VIEW_H * 2u; a += 2u) {
            uint32_t at = CAP_DEPTH_IMAGE + a;
            ram[at ^ 3u] = 0xFFu;
            ram[(at + 1u) ^ 3u] = 0xFCu;
        }
    }

    /* Write the capture directory. */
    snprintf(dir, sizeof(dir), "%s/cap_%d", capRoot, id);
    ensure_dir(capRoot);
    ensure_dir(dir);

    snprintf(path, sizeof(path), "%s/rdram_0.bin", dir);
    f = fopen(path, "wb");
    if (!f) {
        snprintf(err, errlen, "cannot write %s", path);
        free(ram);
        return -1;
    }
    if (fwrite(ram, 1, CAP_RDRAM_SIZE, f) != CAP_RDRAM_SIZE) {
        fclose(f);
        snprintf(err, errlen, "short write to %s", path);
        free(ram);
        return -1;
    }
    fclose(f);

    snprintf(path, sizeof(path), "%s/events.bin", dir);
    f = fopen(path, "wb");
    if (!f) {
        snprintf(err, errlen, "cannot write %s", path);
        free(ram);
        return -1;
    }
    {
        uint32_t words[16];
        uint32_t vi[15];
        int k;
        memset(words, 0, sizeof(words));
        words[0] = 1;                              /* graphics task */
        words[2] = CAP_UCODE_CODE;
        words[3] = 0x1000u;
        words[4] = CAP_UCODE_CODE;
        words[5] = 0x1000u;
        words[6] = CAP_UCODE_DATA;
        words[7] = 0x800u;
        words[8] = 0x80000400u;
        words[9] = 0x400u;
        words[10] = 0x80000800u;
        words[11] = 0x8000e800u;
        words[12] = CAP_FRAME_DL;                  /* DL (word 12) */
        words[13] = 0x1000u;
        words[14] = 0x800777b0u;
        words[15] = 0xc00u;
        {
            uint8_t b[4] = { 1, 0, 0, 0 };
            fwrite(b, 1, 4, f);
        }
        for (k = 0; k < 16; k++) {
            uint8_t b[4] = { (uint8_t)words[k], (uint8_t)(words[k] >> 8),
                             (uint8_t)(words[k] >> 16), (uint8_t)(words[k] >> 24) };
            fwrite(b, 1, 4, f);
        }
        {
            uint8_t b[4] = { 0, 0, 0, 0 };          /* snapshot index 0 */
            fwrite(b, 1, 4, f);
        }
        vi[0] = 0;                                  /* VI count */
        for (k = 0; k < 14; k++) {
            vi[k + 1] = CAP_VI_REGS[k];
        }
        vi[2] = CAP_COLOR_IMAGE + CAP_VI_OFFSET;    /* VI_ORIGIN */
        {
            uint8_t b[4] = { 2, 0, 0, 0 };
            fwrite(b, 1, 4, f);
        }
        for (k = 0; k < 15; k++) {
            uint8_t b[4] = { (uint8_t)vi[k], (uint8_t)(vi[k] >> 8),
                             (uint8_t)(vi[k] >> 16), (uint8_t)(vi[k] >> 24) };
            fwrite(b, 1, 4, f);
        }
    }
    fclose(f);

    free(ram);
    return 0;
}

/* DEC-113: walk the geo layout for its DL list and take the bounding box of
 * the decoded triangles, then write the capture. */
static int capture_model(BtAssetRom *rom, int id, const char *capRoot,
                         const MbModel *model, const TriRec *tris, int triCount,
                         char *err, size_t errlen)
{
    DlList *dls = NULL;
    MbVisitor vis;
    float bbMin[3], bbMax[3];
    int rc;

    dls = (DlList *)calloc(1, sizeof(DlList));
    if (!dls) {
        snprintf(err, errlen, "out of memory");
        return -1;
    }
    memset(&vis, 0, sizeof(vis));
    vis.user = dls;
    vis.dl = on_dl;
    vis.mip = on_mip;
    if (mb_walk(model, &vis, NULL, err, errlen) != 0) {
        free(dls);
        return -1;
    }
    /* DEC-129: every corner of every triangle (cap_bbox). */
    cap_bbox(triCount > 0 ? tris[0].v[0].pos : NULL, triCount, sizeof(TriRec),
             sizeof(GbiVtx), bbMin, bbMax);
    rc = capture_one(rom, id, capRoot, bbMin, bbMax, dls, model, err, errlen);
    free(dls);
    return rc;
}
#endif /* !__EMSCRIPTEN__: model oracle capture */

/* Render one model. Returns 0 when drawn, -1 when it failed (reason set). */
static int view_one(BtAssetRom *rom, int id, const char *outdir,
                    uint8_t *pixels, ModelResult *res, int writePng)
{
    uint8_t *asset = NULL;
    size_t size = 0;
    MbModel model;
    Scene scene;
    Collect col;
    TriRec *tris = NULL;
    char err[200];
    char path[512];
    int decoderTriangles = 0;
    int rc = -1;

    memset(res, 0, sizeof(*res));
    err[0] = '\0';
    if (load_asset(rom, id, &asset, &size, err, sizeof(err)) != 0) {
        snprintf(res->reason, sizeof(res->reason), "%s", err);
        return -1;
    }
    if (mb_parse(asset, size, &model, err, sizeof(err)) != 0 ||
        load_ext_textures(rom, &asset, &size, &model, err, sizeof(err)) != 0) {
        snprintf(res->reason, sizeof(res->reason), "%s", err);
        goto done;
    }
    model.romImage = bta_rom_bytes(rom, &model.romSize);
    tris = (TriRec *)malloc(sizeof(TriRec) * (size_t)MAX_TRIANGLES);
    if (!tris) {
        snprintf(res->reason, sizeof(res->reason), "out of memory");
        goto done;
    }
    if (decode_model(&model, &scene, &col, tris, &decoderTriangles,
                     err, sizeof(err)) != 0) {
        snprintf(res->reason, sizeof(res->reason), "%s", err);
        goto done;
    }
#ifndef __EMSCRIPTEN__
    if (g_captureDir != NULL) {
        if (capture_model(rom, id, g_captureDir, &model, tris, col.triCount,
                          err, sizeof(err)) != 0) {
            snprintf(res->reason, sizeof(res->reason), "capture: %s", err);
            goto done;
        }
    }
#endif
    if (writePng) {
        snprintf(path, sizeof(path), "%s/%d.png", outdir, id);
    } else {
        path[0] = '\0';
    }
    if (view_scene(&model, &scene, &col, tris, pixels,
                   writePng ? path : NULL, res, id) != 0) {
        goto done;
    }
    res->decoderTriangles = decoderTriangles;
    rc = 0;
done:
    free(tris);
    free(asset);
    return rc;
}

static int parse_id(const char *s, int *out)
{
    char *end = NULL;
    long v;

    errno = 0;
    v = strtol(s, &end, 0);
    if (end == s || *end != '\0' || errno != 0 || v < 0 || v > 0x7FFFFFFF) {
        return -1;
    }
    *out = (int)v;
    return 0;
}

/* Downsample a 320x240 RGBA image into an 160x120 tile at (tx,ty). */
static void blit_tile(uint8_t *sheet, int sheetW, int tx, int ty,
                      const uint8_t *src)
{
    int x, y;

    for (y = 0; y < TILE_H; y++) {
        for (x = 0; x < TILE_W; x++) {
            const uint8_t *s = src + ((size_t)(y * 2) * VIEW_W + (size_t)(x * 2)) * 4;
            uint8_t *d = sheet + ((size_t)(ty + y) * sheetW + (size_t)(tx + x)) * 4;
            d[0] = s[0];
            d[1] = s[1];
            d[2] = s[2];
            d[3] = s[3];
        }
    }
}

#ifndef __EMSCRIPTEN__
int main(int argc, char **argv)
{
    BtAssetRom *rom;
    EglCtx egl;
    BtInitDesc init;
    uint8_t *pixels;
    const char *romPath, *target, *outdir;
    int singleId = -1;
    int wantAll;
    int rc = 0;
    int i;

    int arg;
    if (argc < 4) {
        fprintf(stderr, "usage: bt_view <rom> <assetId|all> <outdir> [WxH] [--from-btm <dir>] [--angle az,el]\n");
        return 2;
    }
    romPath = argv[1];
    target = argv[2];
    outdir = argv[3];
    for (arg = 4; arg < argc; arg++) {
        if (strcmp(argv[arg], "--from-btm") == 0 && arg + 1 < argc) {
            g_fromBtm = 1;
            g_btmDir = argv[++arg];
        } else if (strcmp(argv[arg], "--capture") == 0 && arg + 1 < argc) {
            g_captureDir = argv[++arg];
        } else if (strcmp(argv[arg], "--angle") == 0 && arg + 1 < argc) {
            /* DEC-129: draw at another orbit angle (degrees). */
            if (sscanf(argv[++arg], "%f,%f", &g_viewAz, &g_viewEl) != 2) {
                fprintf(stderr, "bt_view: --angle wants az,el\n");
                return 2;
            }
        } else {
            int w = 0, h = 0;
            if (sscanf(argv[arg], "%dx%d", &w, &h) != 2 || w < 16 || h < 16 ||
                w > 4096 || h > 4096) {
                fprintf(stderr, "bt_view: unexpected option '%s'\n", argv[arg]);
                return 2;
            }
            g_viewW = w;
            g_viewH = h;
        }
    }

    wantAll = (strcmp(target, "all") == 0);
    if (!wantAll && strcmp(target, "--list-models") != 0 &&
        parse_id(target, &singleId) != 0) {
        fprintf(stderr, "bt_view: '%s' is not an asset id, 'all' or '--list-models'\n", target);
        return 2;
    }
    if (strcmp(target, "--list-models") != 0 &&
        strncmp(outdir, OUT_BASE, strlen(OUT_BASE)) != 0) {
        fprintf(stderr, "bt_view: outdir must be under %s\n", OUT_BASE);
        return 2;
    }
    if (g_fromBtm && g_btmDir == NULL) {
        fprintf(stderr, "bt_view: --from-btm requires a directory\n");
        return 2;
    }
    g_dumpMats = getenv("BT_DUMP_MATS") != NULL;
    g_dumpVerts = getenv("BT_DUMP_VERTS") != NULL;
    /* DEC-107: a replacement (upscaled) texture pack. A pack that will not
     * load is reported and ignored: the viewer draws the originals. */
    {
        const char *pack = getenv("BT_TEXPACK");

        if (pack != NULL && pack[0] != '\0' && bt_texpack_load(pack) != 0) {
            fprintf(stderr, "bt_view: BT_TEXPACK: %s (drawing originals)\n",
                    bt_texpack_error());
        }
    }

    rom = bta_open(romPath);
    if (!rom) {
        fprintf(stderr, "bt_view: cannot open ROM %s\n", romPath);
        return 2;
    }
    /* DEC-113: `bt_view <rom> --list-models <unused>` prints every type-0
     * model id, one per line, and exits without touching GL. The model oracle
     * uses it to pick its controls. The outdir argument is still required by
     * the argument count but is not used, so the path check below is skipped. */
    if (strcmp(target, "--list-models") == 0) {
        int id, n = 0;

        for (id = 0; id < bta_count(rom); id++) {
            int type = -1, flags = 0;
            uint32_t comp = 0;

            if (bta_info(rom, id, &type, &flags, NULL, &comp) != 0 || type != 0 || comp == 0) {
                continue;
            }
            printf("%d\n", id);
            n++;
        }
        fprintf(stderr, "bt_view: %d type-0 models\n", n);
        bta_close(rom);
        return 0;
    }
    /* Validate the id before opening GL, so a bad id fails fast and cheap. */
    if (!wantAll) {
        uint8_t *probe = NULL;
        size_t probeSize = 0;
        char err[200];

        if (load_asset(rom, singleId, &probe, &probeSize, err, sizeof(err)) != 0) {
            fprintf(stderr, "bt_view: %s\n", err);
            bta_close(rom);
            return 3;
        }
        free(probe);
    }

    memset(&egl, 0, sizeof(egl));
    egl.dpy = EGL_NO_DISPLAY;
    egl.ctx = EGL_NO_CONTEXT;
    egl.surf = EGL_NO_SURFACE;
    if (egl_open(&egl) != 0) {
        egl_close(&egl);
        bta_close(rom);
        return 4;
    }
    memset(&init, 0, sizeof(init));
    init.width = VIEW_W;
    init.height = VIEW_H;
    if (bt_init(&init) != 0) {
        fprintf(stderr, "bt_view: bt_init failed\n");
        egl_close(&egl);
        bta_close(rom);
        return 5;
    }
    ensure_dir(outdir);
    pixels = (uint8_t *)malloc((size_t)VIEW_W * VIEW_H * 4);
    if (!pixels) {
        fprintf(stderr, "bt_view: out of memory\n");
        rc = 6;
        goto cleanup;
    }

    if (!wantAll) {
        ModelResult res;
        char path[512];

        g_dumpId = singleId;
        snprintf(path, sizeof(path), "%s/%d.png", outdir, singleId);
        if ((g_fromBtm ? view_btm_one(singleId, outdir, pixels, &res) :
                         view_one(rom, singleId, outdir, pixels, &res, 1)) != 0) {
            fprintf(stderr, "bt_view: model %d failed: %s\n", singleId, res.reason);
            rc = 7;
        } else {
            printf("bt_view: model %d: decoder triangles=%d drawn triangles=%d %s\n",
                   singleId, res.decoderTriangles, res.drawnTriangles,
                   res.decoderTriangles == res.drawnTriangles ? "(equal)" : "(DIFFER)");
            printf("bt_view: model %d: groups=%d textures=%d textured groups=%d non-empty pixels=%d of %d\n",
                   singleId, res.groups, res.textures, res.texturedGroups, res.nonEmpty,
                   VIEW_W * VIEW_H);
            printf("bt_view: model %d: colours=%d top-share=%d%% positions=%d\n",
                   singleId, res.distinctColours, res.topColourSharePct, res.distinctPositions);
            printf("bt_view: model %d: black=%dpm magenta=%dpm white=%dpm fallback-groups=%d\n",
                   singleId, res.blackPermille, res.magentaPermille, res.whitePermille,
                   res.fallbackGroups);
            printf("bt_view: model %d: settimg block=%d reached=%d missed=%d "
                   "expect-tex-groups=%d no-tex-groups=%d st-no-texcombiner=%d\n",
                   singleId, res.blockSettimg, res.reachedSettimg, res.missedSettimg,
                   res.expectTexGroups, res.noTexGroups, res.stNoTexCombiner);
            printf("bt_view: model %d: classes opaque=%d cut-out=%d decal=%d translucent=%d "
                   "(groups; triangles %d/%d/%d/%d)\n",
                   singleId, res.classGroups[RM_OPAQUE], res.classGroups[RM_CUTOUT],
                   res.classGroups[RM_DECAL], res.classGroups[RM_XLU],
                   res.classTris[RM_OPAQUE], res.classTris[RM_CUTOUT],
                   res.classTris[RM_DECAL], res.classTris[RM_XLU]);
            printf("bt_view: model %d: x=[%d,%d] y=[%d,%d] z=[%d,%d]\n",
                   singleId, res.axMin[0], res.axMax[0], res.axMin[1], res.axMax[1],
                   res.axMin[2], res.axMax[2]);
            for (i = 0; i < res.firstVertexCount; i++) {
                const GbiVtx *fv = &res.firstVertex[i];
                printf("bt_view: model %d: vtx %d src=0x%08x pos=(%d,%d,%d) st=(%d,%d) rgba=%02x%02x%02x%02x\n",
                       singleId, i, fv->src, fv->pos[0], fv->pos[1], fv->pos[2],
                       fv->st[0], fv->st[1], fv->rgba[0], fv->rgba[1], fv->rgba[2],
                       fv->rgba[3]);
            }
            printf("bt_view: model %d: wrote %s\n", singleId, path);
            if (res.decoderTriangles != res.drawnTriangles) {
                rc = 8;
            }
        }
    } else {
        int total = bta_count(rom);
        int models = 0, drawn = 0, failed = 0, empty = 0, nonEmptyOk = 0;
        char summaryPath[512];
        FILE *summary;
        uint8_t *sheet = NULL;
        int sheetW = TILE_W * 8, sheetH = TILE_H * 8;
        int sheetCount = 0;
        int id;

        snprintf(summaryPath, sizeof(summaryPath), "%s/summary.txt", outdir);
        summary = fopen(summaryPath, "w");
        if (!summary) {
            fprintf(stderr, "bt_view: cannot write %s\n", summaryPath);
            rc = 9;
            free(pixels);
            goto cleanup;
        }
        sheet = (uint8_t *)calloc((size_t)sheetW * sheetH, 4);
        if (!sheet) {
            fprintf(stderr, "bt_view: out of memory for the contact sheet\n");
            fclose(summary);
            rc = 9;
            free(pixels);
            goto cleanup;
        }
        memset(sheet, 0, (size_t)sheetW * sheetH * 4);
        {
            int p;
            for (p = 0; p < sheetW * sheetH; p++) {
                sheet[(size_t)p * 4 + 0] = BG[0];
                sheet[(size_t)p * 4 + 1] = BG[1];
                sheet[(size_t)p * 4 + 2] = BG[2];
                sheet[(size_t)p * 4 + 3] = 255;
            }
        }

        for (id = 0; id < total; id++) {
            int type = -1;
            uint32_t comp = 0;
            ModelResult res;

            if (bta_info(rom, id, &type, NULL, NULL, &comp) != 0) {
                continue;
            }
            if (type != 0 || comp == 0) {
                continue;
            }
            models++;
            g_dumpId = id;
            if ((g_fromBtm ? view_btm_one(id, outdir, pixels, &res) :
                             view_one(rom, id, outdir, pixels, &res, 1)) != 0) {
                failed++;
                fprintf(summary, "failed %d: %s\n", id, res.reason);
                if (res.drawnTriangles > 0 || res.reason[0] == '\0') {
                    fprintf(stderr, "bt_view: model %d failed: %s\n", id, res.reason);
                }
                continue;
            }
            drawn++;
            fprintf(summary,
                    "model %d: colours=%d top-share=%d%% positions=%d "
                    "x=[%d,%d] y=[%d,%d] z=[%d,%d] textures=%d textured-groups=%d "
                    "black=%dpm magenta=%dpm white=%dpm fallback-groups=%d\n",
                    id, res.distinctColours, res.topColourSharePct,
                    res.distinctPositions, res.axMin[0], res.axMax[0],
                    res.axMin[1], res.axMax[1], res.axMin[2], res.axMax[2],
                    res.textures, res.texturedGroups,
                    res.blackPermille, res.magentaPermille, res.whitePermille,
                    res.fallbackGroups);
            fprintf(summary, "  settimg block=%d reached=%d missed=%d "
                    "expect-tex-groups=%d no-tex-groups=%d st-no-texcombiner=%d\n",
                    res.blockSettimg, res.reachedSettimg, res.missedSettimg,
                    res.expectTexGroups, res.noTexGroups, res.stNoTexCombiner);
            if (res.axMax[0] == res.axMin[0] || res.axMax[1] == res.axMin[1] ||
                res.axMax[2] == res.axMin[2]) {
                fprintf(summary, "flat %d: an axis range is 0\n", id);
            }
            if (res.nonEmpty * 100 > VIEW_W * VIEW_H * 2) {
                nonEmptyOk++;
            } else {
                empty++;
                fprintf(summary, "empty %d: %d of %d pixels differ\n",
                        id, res.nonEmpty, VIEW_W * VIEW_H);
            }
            if (sheetCount < 64) {
                int tx = (sheetCount % 8) * TILE_W;
                int ty = (sheetCount / 8) * TILE_H;
                blit_tile(sheet, sheetW, tx, ty, pixels);
                sheetCount++;
            }
        }

        {
            char sheetPath[512];
            snprintf(sheetPath, sizeof(sheetPath), "%s/contact_sheet.png", outdir);
            if (!stbi_write_png(sheetPath, sheetW, sheetH, 4, sheet, sheetW * 4)) {
                fprintf(stderr, "bt_view: contact sheet write failed\n");
                rc = 9;
            } else {
                printf("bt_view: wrote %s (%dx%d, %d models)\n",
                       sheetPath, sheetW, sheetH, sheetCount);
            }
        }

        if (account_enabled()) {
            printf("ACC total=%lld drawn=%lld badindex=%lld degenerate=%lld backface=%lld clipped=%lld alpha=%lld deg05=%lld deg06=%lld deg07=%lld v0off=%lld mtx=%lld alpha-below=%lld/%lld\n",
                   g_acc.total, g_acc.drawn, g_acc.badIndex, g_acc.degenerate,
                   g_acc.backFace, g_acc.clipped, g_acc.alphaFull, g_acc.deg05,
                   g_acc.deg06, g_acc.deg07, g_acc.v0off, g_acc.mtx,
                   g_acc.alphaBelow, g_acc.alphaTexels);
        }
        /* DEC-87: the material census. A group "expects" a texture when its
         * combiner reads TEXEL0/1 or G_TEXTURE is on; the count is of those
         * that drew none, by reason. */
        {
            int r;
            printf("MATCENSUS models=%d groups=%d expect-groups=%d missed-settimg-models=%d st-no-texcombiner-models=%d",
                   g_mat_census.models, g_mat_census.groups,
                   g_mat_census.expectGroups, g_mat_census.missedModels,
                   g_mat_census.stModels);
            for (r = 0; r < BT_TEXREASON_COUNT; r++) {
                if (g_mat_census.byReason[r] > 0) {
                    printf(" %s=%d", material_reason_name(r), g_mat_census.byReason[r]);
                }
            }
            printf("\n");
        }
        fprintf(summary, "models=%d drawn=%d failed=%d empty=%d non_empty=%d\n",
                models, drawn, failed, empty, nonEmptyOk);
        fclose(summary);
        printf("bt_view: models=%d drawn=%d failed=%d empty=%d non_empty=%d\n",
               models, drawn, failed, empty, nonEmptyOk);
        printf("bt_view: failed %.2f%%, non-empty %.2f%% (wrote %s)\n",
               models ? 100.0 * (double)failed / (double)models : 0.0,
               models ? 100.0 * (double)nonEmptyOk / (double)models : 0.0,
               summaryPath);
        free(sheet);
    }
    free(pixels);
    /* DEC-107: the pack's hit ratio, only when one was loaded (with no pack
     * this line does not appear and the output is byte-identical to before). */
    if (bt_texpack_active()) {
        BtTexpackStats ts = bt_texpack_stats();

        printf("bt_view: texpack entries=%d hits=%ld misses=%ld decoded=%ld "
               "bad-png=%ld\n",
               ts.entries, ts.hits, ts.misses, ts.decoded, ts.badPng);
    }

cleanup:
    bt_shutdown();
    egl_close(&egl);
    bta_close(rom);
    return rc;
}
#endif

/*
 * ------------------------------------------------------------------- web ---
 *
 * The page (web/viewer.html) loads the ROM itself and hands it in, so the
 * viewer never reads a path. Three calls:
 *
 *   bt_viewer_start(romBytes, romSize)   once; returns 0 or -1
 *   bt_viewer_load(id)                   decode a model and keep it resident
 *   bt_viewer_render(w, h, az, el)       orbit and draw it on the canvas
 *
 * A model that fails to load leaves the reason in bt_viewer_status().
 */
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#include <emscripten/html5.h>

static BtAssetRom *g_rom;
static Scene g_scene;
static Resident g_res;
static TriRec *g_tris;
static int g_loaded;
static char g_status[256] = "starting";

EMSCRIPTEN_KEEPALIVE int bt_viewer_start(const void *romBytes, int romSize)
{
    BtAssetRom *rom;
    BtInitDesc init;
    EmscriptenWebGLContextAttributes attribs;
    EMSCRIPTEN_WEBGL_CONTEXT_HANDLE ctx;

    if (romBytes == NULL || romSize <= 0) {
        snprintf(g_status, sizeof(g_status), "no ROM data");
        return -1;
    }
    /*
     * sokol_gfx does not create a WebGL context by itself (sokol_app usually
     * does). Without one, GLctx is undefined inside sokol and every GL call
     * throws "Cannot read properties of undefined (reading 'getError')".
     */
    emscripten_webgl_init_context_attributes(&attribs);
    attribs.majorVersion = 2;
    attribs.minorVersion = 0;
    attribs.alpha = 0;
    attribs.antialias = 0;
    attribs.depth = 1;
    attribs.stencil = 1;
    ctx = emscripten_webgl_create_context("#canvas", &attribs);
    if (ctx <= 0) {
        snprintf(g_status, sizeof(g_status), "WebGL2 is not available");
        return -1;
    }
    if (emscripten_webgl_make_context_current(ctx) != EMSCRIPTEN_RESULT_SUCCESS) {
        snprintf(g_status, sizeof(g_status), "could not make the WebGL2 context current");
        return -1;
    }
    rom = bta_open_memory(romBytes, (size_t)romSize);
    if (rom == NULL) {
        snprintf(g_status, sizeof(g_status), "ROM is not a decompressed US ROM");
        return -1;
    }
    memset(&init, 0, sizeof(init));
    init.width = VIEW_W;
    init.height = VIEW_H;
    if (bt_init(&init) != 0) {
        snprintf(g_status, sizeof(g_status), "bt_init failed");
        bta_close(rom);
        return -1;
    }
    g_rom = rom;
    g_tris = (TriRec *)malloc(sizeof(TriRec) * (size_t)MAX_TRIANGLES);
    if (g_tris == NULL) {
        snprintf(g_status, sizeof(g_status), "out of memory");
        return -1;
    }
    snprintf(g_status, sizeof(g_status), "ready, %d assets", bta_count(rom));
    return 0;
}

EMSCRIPTEN_KEEPALIVE int bt_viewer_load(int id)
{
    uint8_t *asset = NULL;
    size_t size = 0;
    MbModel model;
    Collect col;
    ModelResult res;
    char err[200];
    int decoderTriangles = 0;

    if (g_rom == NULL || g_tris == NULL) {
        return -1;
    }
    if (g_loaded) {
        free_resident(&g_res, &g_scene);
        g_loaded = 0;
    }
    err[0] = '\0';
    if (load_asset(g_rom, id, &asset, &size, err, sizeof(err)) != 0) {
        snprintf(g_status, sizeof(g_status), "%s", err);
        return -1;
    }
    if (mb_parse(asset, size, &model, err, sizeof(err)) != 0 ||
        load_ext_textures(g_rom, &asset, &size, &model, err, sizeof(err)) != 0) {
        snprintf(g_status, sizeof(g_status), "%s", err);
        free(asset);
        return -1;
    }
    model.romImage = bta_rom_bytes(g_rom, &model.romSize);
    if (decode_model(&model, &g_scene, &col, g_tris, &decoderTriangles,
                     err, sizeof(err)) != 0) {
        snprintf(g_status, sizeof(g_status), "%s", err);
        free(asset);
        return -1;
    }
    if (build_resident(&model, &g_scene, &col, g_tris, &g_res, &res, id) <= 0) {
        snprintf(g_status, sizeof(g_status), "%s", res.reason);
        free(asset);
        return -1;
    }
    g_loaded = 1;
    snprintf(g_status, sizeof(g_status),
             "model %d: %d triangles, %d groups, %d textures",
             id, res.drawnTriangles, res.groups, res.textures);
    free(asset);
    return 0;
}

EMSCRIPTEN_KEEPALIVE void bt_viewer_render(int w, int h, float az, float el)
{
    if (!g_loaded) {
        return;
    }
    g_res.az = az;
    g_res.el = el;
    draw_resident(&g_res);
    bt_present(w, h);
}

EMSCRIPTEN_KEEPALIVE const char *bt_viewer_status(void)
{
    return g_status;
}

EMSCRIPTEN_KEEPALIVE int bt_viewer_asset_count(void)
{
    return g_rom != NULL ? bta_count(g_rom) : 0;
}

/* 1 when the asset is a type-0 model with data, so the page can list only
 * those. type/flags come back through the pointers. */
EMSCRIPTEN_KEEPALIVE int bt_viewer_asset_info(int id, int *type, int *flags)
{
    uint32_t comp = 0;
    int t = -1, f = 0;

    if (g_rom == NULL || bta_info(g_rom, id, &t, &f, NULL, &comp) != 0) {
        return 0;
    }
    if (type) *type = t;
    if (flags) *flags = f;
    return (t == 0 && comp != 0) ? 1 : 0;
}
#endif /* __EMSCRIPTEN__ */
