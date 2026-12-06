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
#include "gbi_decode.h"
#include "modelbin.h"
#include "texdec.h"

#ifndef __EMSCRIPTEN__
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"
#endif

#define VIEW_W g_viewW
#define VIEW_H g_viewH
#define OUT_BASE "/home/ward/source/bt-bench/tmp/render/t7"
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

/* Render-mode classes, in draw order: opaque, cut-out, decal, translucent. */
enum { RM_OPAQUE, RM_CUTOUT, RM_DECAL, RM_XLU, RM_CLASSES };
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
                         float azDeg, float elDeg, float outVP[16])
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

typedef struct {
    uint32_t combine[2], omH, omL, geomode;
    int texOn, tile, fmt, siz;
    int palette;               /* tile palette bank (CI4) */
    uint32_t texAddr, tlutAddr;
    int tlutCount;
    int tlutMode;              /* G_TT_* from othermode_H bits 14-15 (0 none, 2 RGBA16, 3 IA16) */
    int uls, ult, lrs, lrt;
    int texScaleS, texScaleT;  /* G_TEXTURE scale, 0.16 fixed point (65536 = 1.0) */
    int fallbackTile;          /* 1 when the selected tile was unset and tile 0 was used */
    uint8_t prim[4], env[4], blend[4];
    int cms, cmt;
    int triCount;
} Group;

typedef struct {
    uint32_t addr;
    int fmt, siz, w, h;
    uint32_t tlutAddr;
    int tlutCount;
    int tlutMode;              /* G_TT_* the palette was decoded as */
    int cutoutMask;            /* 1 = the texture has both transparent and opaque texels */
    int palette;               /* tile palette bank */
    BtTex tex;
    BtTex pal;
} TexEntry;

typedef struct {
    Group groups[MAX_GROUPS];
    int groupCount;
    TexEntry tex[MAX_TEXTURES];
    int texCount;
    int droppedGroups;
    int droppedTextures;
} Scene;

/* ------------------------------------------------------------- decode pass --- */

typedef struct {
    GbiVtx v[3];
    int group;
} TriRec;

typedef struct {
    Scene *scene;
    TriRec *tris;
    int triCount;
    int decoderTriangles;
    int overflow;
    int firstVertexCount;      /* T7 diagnostics: up to 4 vertices, as decoded */
    GbiVtx firstVertex[4];
} Collect;

/* Pick the tile a draw actually samples. A tile the game never configured has
 * no size (lrs == lrt == 0) and no image address; sampling it gives one texel
 * smeared over the submesh. Fall back to tile 0's whole descriptor in that
 * case (the RDP keeps tile 0 as the render tile), and report it so the caller
 * can count the fallbacks. Returns 0 when even tile 0 is unset. */
static int resolve_tile(const GbiState *st, int *tileOut, int *fallback)
{
    unsigned tile = st->texTile & 7;

    *fallback = 0;
    if (tile != 0 && st->tile[tile].lrs == 0 && st->tile[tile].lrt == 0 &&
        st->texImageAddr[tile] == 0) {
        *tileOut = 0;
        *fallback = 1;
        return st->tile[0].lrs != 0 || st->tile[0].lrt != 0 ||
               st->texImageAddr[0] != 0;
    }
    *tileOut = (int)tile;
    return 1;
}

static int group_equal(const Group *g, const GbiState *st)
{
    int tile, fb;

    if (!resolve_tile(st, &tile, &fb)) {
        return g->texOn == 0;
    }
    return g->combine[0] == st->combine[0] &&
           g->combine[1] == st->combine[1] &&
           g->omH == st->othermodeH &&
           g->omL == st->othermodeL &&
           g->geomode == st->geometryMode &&
           g->texOn == st->texOn &&
           g->tile == tile &&
           g->fallbackTile == fb &&
           g->fmt == st->tile[tile].fmt &&
           g->siz == st->tile[tile].siz &&
           g->palette == st->tile[tile].palette &&
           g->texAddr == st->texImageAddr[tile] &&
           g->tlutAddr == st->tlutAddr &&
           g->tlutCount == st->tlutCount &&
           g->tlutMode == (int)((st->othermodeH >> 14) & 3) &&
           g->uls == st->tile[tile].uls &&
           g->ult == st->tile[tile].ult &&
           g->lrs == st->tile[tile].lrs &&
           g->lrt == st->tile[tile].lrt &&
           g->cms == st->tile[tile].cms &&
           g->cmt == st->tile[tile].cmt &&
           g->texScaleS == st->texScaleS &&
           g->texScaleT == st->texScaleT &&
           memcmp(g->prim, st->prim, 4) == 0 &&
           memcmp(g->env, st->env, 4) == 0 &&
           memcmp(g->blend, st->blend, 4) == 0;
}

static void fill_group(Group *g, const GbiState *st)
{
    int tile, fb;
    int ok = resolve_tile(st, &tile, &fb);

    memset(g, 0, sizeof(*g));
    g->combine[0] = st->combine[0];
    g->combine[1] = st->combine[1];
    g->omH = st->othermodeH;
    g->omL = st->othermodeL;
    g->geomode = st->geometryMode;
    g->texOn = st->texOn;
    g->tile = tile;
    g->fallbackTile = fb;
    g->texScaleS = st->texScaleS;
    g->texScaleT = st->texScaleT;
    if (ok) {
        g->fmt = st->tile[tile].fmt;
        g->siz = st->tile[tile].siz;
        g->palette = st->tile[tile].palette;
        g->texAddr = st->texImageAddr[tile];
        g->uls = st->tile[tile].uls;
        g->ult = st->tile[tile].ult;
        g->lrs = st->tile[tile].lrs;
        g->lrt = st->tile[tile].lrt;
        g->cms = st->tile[tile].cms;
        g->cmt = st->tile[tile].cmt;
    } else {
        g->texOn = 0;   /* no usable tile: draw untextured */
    }
    g->tlutAddr = st->tlutAddr;
    g->tlutCount = st->tlutCount;
    g->tlutMode = (int)((st->othermodeH >> 14) & 3);
    memcpy(g->prim, st->prim, 4);
    memcpy(g->env, st->env, 4);
    memcpy(g->blend, st->blend, 4);
    g->triCount = 0;
}

static void on_triangle(void *user, const GbiVtx v[3], const GbiState *st)
{
    Collect *c = (Collect *)user;
    int i;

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
        fill_group(&c->scene->groups[i], st);
        c->scene->groupCount++;
    }
    {
        int k;
        for (k = 0; k < 3 && c->firstVertexCount < 4; k++) {
            c->firstVertex[c->firstVertexCount++] = v[k];
        }
    }
    c->scene->groups[i].triCount++;
    c->tris[c->triCount].v[0] = v[0];
    c->tris[c->triCount].v[1] = v[1];
    c->tris[c->triCount].v[2] = v[2];
    c->tris[c->triCount].group = i;
    c->triCount++;
}

/* ---------------------------------------------------------------- textures --- */

static TdFormat map_format(int fmt, int siz, int *ok)
{
    *ok = 1;
    switch (fmt) {
    case 0:  /* RGBA */
        if (siz == 2) return TD_RGBA16;
        if (siz == 3) return TD_RGBA32;
        break;
    case 2:  /* CI */
        if (siz == 0) return TD_CI4;
        if (siz == 1) return TD_CI8;
        break;
    case 3:  /* IA */
        if (siz == 0) return TD_IA4;
        if (siz == 1) return TD_IA8;
        if (siz == 2) return TD_IA16;
        break;
    case 4:  /* I */
        if (siz == 0) return TD_I4;
        if (siz == 1) return TD_I8;
        break;
    default:
        break;
    }
    *ok = 0;
    return TD_RGBA16;
}

/* Tile bounds are 10.2 fixed point texel coordinates: (hi - lo) >> 2 + 1. */
static int texel_dim(int lo, int hi)
{
    int d;

    if (hi < lo) {
        return 1;
    }
    d = ((hi - lo) >> 2) + 1;
    if (d < 1) d = 1;
    if (d > 1024) d = 1024;
    return d;
}

/* Resolve a segment-2 address to an asset offset, or 0 when out of range. */
static uint32_t seg2_offset(const MbModel *m, uint32_t addr)
{
    uint32_t off;

    if (addr == 0 || (addr >> 24) != 0x02) {
        return 0;
    }
    off = m->texBase + (addr & 0xFFFFFFu);
    if ((uint64_t)off + 8 > m->size) {
        return 0;
    }
    return off;
}

/* Does the decoded texture use alpha as a cut-out mask? True only when it has
 * both texels below the 0.5 threshold and texels at or above it. A texture
 * that is alpha 255 everywhere has nothing to cut, and one that is alpha 0
 * everywhere would be erased completely - many BT textures are RGBA16 5551
 * with the alpha bit cleared, used as plain opaque art, so treating those as
 * cut-out masks would blank whole models. GUESS: the game selects the cut-out
 * entry per model, not per texture, so this heuristic stands in for that. */
static int texture_is_cutout_mask(const uint8_t *rgba, int w, int h);

static BtTex get_texture(Scene *s, const MbModel *m, const Group *g, BtTex *palOut,
                         int *cutoutOut)
{
    TdFormat fmt;
    int ok, w, h;
    int cutout = 0;
    uint32_t src, tlutOff = 0;
    uint8_t *rgba = NULL;
    BtTex out = { 0 };
    BtTex palTex = { 0 };
    int i;

    *palOut = (BtTex){ 0 };
    *cutoutOut = 0;
    if (!g->texOn || g->texAddr == 0) {
        return out;
    }
    src = seg2_offset(m, g->texAddr);
    if (src == 0) {
        return out;
    }
    fmt = map_format(g->fmt, g->siz, &ok);
    if (!ok) {
        return out;
    }
    w = texel_dim(g->uls, g->lrs);
    h = texel_dim(g->ult, g->lrt);
    if (w < 1 || h < 1 || (size_t)w * (size_t)h > 1024u * 1024u) {
        return out;
    }
    if (fmt == TD_CI4 || fmt == TD_CI8) {
        if (g->tlutAddr == 0) {
            return out;
        }
        tlutOff = seg2_offset(m, g->tlutAddr);
        if (tlutOff == 0) {
            return out;
        }
    }

    for (i = 0; i < s->texCount; i++) {
        TexEntry *e = &s->tex[i];
        if (e->addr == src && e->fmt == (int)fmt && e->siz == g->siz &&
            e->w == w && e->h == h && e->tlutAddr == tlutOff &&
            e->tlutCount == g->tlutCount && e->tlutMode == g->tlutMode) {
            *palOut = e->pal;
            *cutoutOut = e->cutoutMask;
            return e->tex;
        }
    }
    if (s->texCount >= MAX_TEXTURES) {
        s->droppedTextures++;
        return out;
    }

    rgba = (uint8_t *)malloc((size_t)w * (size_t)h * 4u);
    if (!rgba) {
        return out;
    }
    if (fmt == TD_CI4 || fmt == TD_CI8) {
        int n = (fmt == TD_CI4) ? 16 : 256;
        int tlutBytes = (g->tlutCount > 0 ? g->tlutCount : n) * 2;
        uint8_t *tlut;
        uint8_t palRGBA[256 * 4];
        uint8_t *index;

        if ((uint64_t)tlutOff + (uint64_t)tlutBytes > m->size) {
            tlutBytes = (int)(m->size - tlutOff);
        }
        if (tlutBytes <= 0) {
            free(rgba);
            return out;
        }
        tlut = (uint8_t *)malloc((size_t)tlutBytes);
        index = (uint8_t *)malloc((size_t)w * (size_t)h);
        if (!tlut || !index) {
            free(tlut);
            free(index);
            free(rgba);
            return out;
        }
        memcpy(tlut, m->asset + tlutOff, (size_t)tlutBytes);
        /* T7 fix: the CI texture is the index stream, one byte per texel. It
         * used to upload the decoded RGBA buffer as R8, so the shader read the
         * red channel of each palette colour as an index. */
        if (td_decode_index(fmt, w, h, m->asset + src,
                            m->size - src, index) != 0) {
            free(tlut);
            free(index);
            free(rgba);
            return out;
        }
        memset(palRGBA, 0, sizeof(palRGBA));
        /* G_TT_IA16 (3): palette entries are IA16 (alpha is the low byte, which
         * is what carries the transparency of a glow/sprite palette). Any other
         * mode is RGBA16 5551. The old code always used RGBA16, so an IA16
         * palette lost its alpha and every transparent entry became a solid
         * white or black texel. */
        td_palette_rgba8(tlut, n < tlutBytes / 2 ? n : tlutBytes / 2,
                         g->tlutMode == 3, palRGBA);
        free(tlut);
        /* Decide the cut-out mask from the palette entries the texture uses. */
        {
            int i2, used[256];
            memset(used, 0, sizeof(used));
            for (i2 = 0; i2 < w * h; i2++) {
                used[index[i2]] = 1;
            }
            cutout = 0;
            for (i2 = 0; i2 < 256; i2++) {
                if (used[i2] && palRGBA[i2 * 4 + 3] < 128) {
                    cutout = 1;
                }
            }
            /* A palette where every used entry is transparent is opaque art
             * with the alpha bit cleared; do not cut it all away. */
            {
                int anyOpaque = 0;
                for (i2 = 0; i2 < 256; i2++) {
                    if (used[i2] && palRGBA[i2 * 4 + 3] >= 128) {
                        anyOpaque = 1;
                    }
                }
                cutout = cutout && anyOpaque;
            }
        }
        out = bt_tex_create(w, h, BT_FMT_R8_INDEX, index, 1);
        palTex = bt_tex_create(256, 1, BT_FMT_PALETTE_RGBA8, palRGBA, 1);
        free(index);
        if (out.id == 0 || palTex.id == 0) {
            if (out.id != 0) bt_tex_destroy(out);
            if (palTex.id != 0) bt_tex_destroy(palTex);
            free(rgba);
            return (BtTex){ 0 };
        }
    } else {
        if (td_decode(fmt, w, h, m->asset + src,
                      m->size - src, NULL, 0, rgba) != 0) {
            free(rgba);
            return out;
        }
        cutout = texture_is_cutout_mask(rgba, w, h);
        out = bt_tex_create(w, h, BT_FMT_RGBA8, rgba, 1);
    }
    free(rgba);
    if (out.id == 0) {
        if (palTex.id != 0) bt_tex_destroy(palTex);
        return (BtTex){ 0 };
    }

    s->tex[s->texCount].addr = src;
    s->tex[s->texCount].fmt = (int)fmt;
    s->tex[s->texCount].siz = g->siz;
    s->tex[s->texCount].w = w;
    s->tex[s->texCount].h = h;
    s->tex[s->texCount].tlutAddr = tlutOff;
    s->tex[s->texCount].tlutCount = g->tlutCount;
    s->tex[s->texCount].tlutMode = g->tlutMode;
    s->tex[s->texCount].cutoutMask = cutout;
    s->tex[s->texCount].palette = g->palette;
    s->tex[s->texCount].tex = out;
    s->tex[s->texCount].pal = palTex;
    s->texCount++;
    *palOut = palTex;
    *cutoutOut = cutout;
    return out;
}

/* --------------------------------------------------------------- material --- */

static BtWrap map_wrap(int cm)
{
    if (cm == 1) return BT_WRAP_MIRROR;
    if (cm == 2) return BT_WRAP_CLAMP;
    return BT_WRAP_REPEAT;
}

/* Render-mode class from othermode_L. The render mode is the 29 bits above
 * G_MDSFT_RENDERMODE (3), so AA_EN/Z_CMP/... read directly; the blender words
 * are bits 16-31. The N64 decides here whether a texel is cut out, blended or
 * written opaque, and that is what the faults on 1517/1547/1549 need.
 *   ZMODE_XLU or FORCE_BL with a real blender -> translucent (alpha blend,
 *     depth test, no depth write, drawn last);
 *   ZMODE_DEC -> decal (depth test, no depth write);
 *   CVG_X_ALPHA + ALPHA_CVG_SEL -> cut-out (alpha test at 0.5);
 *   otherwise opaque.
 * The blend-colour alpha is the alpha-compare threshold when G_AC_THRESHOLD
 * is set (othermode_L bits 0-1). */
static int render_class(const Group *g, int *alphaRef, int *blender)
{
    uint32_t L = g->omL;
    int ac = (int)(L & 3);
    int cyc = (int)((g->omH >> 20) & 3);     /* G_MDSFT_CYCLETYPE */
    /* The blender is four 2-bit fields per cycle: P=31:30, A=29:26,
     * M=25:22, B=21:18; cycle 2 sits four bits lower. A real alpha blend is
     * (CLR_IN, A_IN, CLR_MEM, 1MA) = (0, 0, 1, 0). With G_CYC_2CYCLE the
     * second word is the one that runs, so test that one. */
    int blend1 = ((L >> 30) & 3) == 0 && ((L >> 26) & 3) == 0 &&
                 ((L >> 22) & 3) == 1 && ((L >> 18) & 3) == 0;
    int blend2 = ((L >> 28) & 3) == 0 && ((L >> 24) & 3) == 0 &&
                 ((L >> 20) & 3) == 1 && ((L >> 16) & 3) == 0;
    int alphaBlend = (cyc == 1) ? blend2 : blend1;

    *alphaRef = 0;
    *blender = (int)((L >> 16) & 0xFFFF);
    if (ac == 1) {
        /* threshold: the reference is the blend colour's alpha */
        *alphaRef = g->blend[3];
    }
    if ((L & OM_ZMODE_MASK) == OM_ZMODE_XLU ||
        ((L & OM_FORCE_BL) && alphaBlend)) {
        return RM_XLU;
    }
    if ((L & OM_ZMODE_MASK) == OM_ZMODE_DEC) {
        return RM_DECAL;
    }
    if (L & OM_ALPHA_CVG_SEL) {
        /* ALPHA_CVG_SEL: the texel alpha drives coverage, so alpha below 0.5
         * is cut out (with or without CVG_X_ALPHA, which only scales it). */
        return RM_CUTOUT;
    }
    return RM_OPAQUE;
}

/* The class a group belongs to, cached on first use (build_material runs once
 * per group). Kept out of Group so group_equal stays about GL state only. */
static int group_class(const Group *g)
{
    int ref, bl;
    return render_class(g, &ref, &bl);
}

/* Does the decoded texture use alpha as a cut-out mask? True only when it has
 * both texels below the 0.5 threshold and texels at or above it. A texture
 * that is alpha 255 everywhere has nothing to cut, and one that is alpha 0
 * everywhere would be erased completely - many BT textures are RGBA16 5551
 * with the alpha bit cleared, used as plain opaque art, so treating those as
 * cut-out masks would blank whole models. GUESS: the game selects the cut-out
 * entry per model, not per texture, so this heuristic stands in for that. */
static int texture_is_cutout_mask(const uint8_t *rgba, int w, int h)
{
    int i, lo = 0, hi = 0;
    for (i = 0; i < w * h; i++) {
        if (rgba[i * 4 + 3] < 128) {
            lo = 1;
        } else {
            hi = 1;
        }
        if (lo && hi) {
            return 1;
        }
    }
    return 0;
}

static void build_material(BtMaterialDesc *d, const Group *g, BtTex tex, BtTex pal,
                           int cutoutMask)
{
    int ref, bl, cls;

    memset(d, 0, sizeof(*d));
    d->combiner = BT_CC_CUSTOM;
    d->combineWords[0] = g->combine[0];
    d->combineWords[1] = g->combine[1];

    cls = render_class(g, &ref, &bl);
    /* ALPHA_CVG_SEL only cuts where the texture actually has holes. A texture
     * that is fully opaque is left opaque; one that is fully transparent is
     * opaque art with the 5551 alpha bit cleared, not a hole. */
    if (cls == RM_CUTOUT && !cutoutMask) {
        cls = RM_OPAQUE;
    }
    switch (cls) {
    case RM_XLU:
        d->blend = BT_BLEND_ALPHA;
        break;
    case RM_DECAL:
        d->blend = BT_BLEND_DECAL;
        break;
    case RM_CUTOUT:
        /* ALPHA_CVG_SEL: the texel alpha drives coverage, so a texel below 0.5
         * is cut out. G_AC_THRESHOLD (ac == 1) uses the blend colour's alpha;
         * with G_AC_NONE the hardware cuts at the 0.5 coverage threshold. */
        d->blend = BT_BLEND_ALPHATEST;
        d->alphaRef = ref ? ref : 0x80;
        break;
    default:
        d->blend = BT_BLEND_OPAQUE;
        if (ref) {
            /* G_AC_THRESHOLD on an otherwise opaque surface: the alpha test
             * still discards below the blend-colour alpha. */
            d->alphaRef = ref;
        }
        break;
    }
    d->zTest = (g->omL & OM_Z_CMP) ? 1 : 0;
    d->zWrite = (g->omL & OM_Z_UPD) ? 1 : 0;
    if (cls == RM_XLU || cls == RM_DECAL) {
        d->zWrite = 0;      /* translucent/decal never write depth */
    }
    if (g->geomode & G_CULL_BACK) {
        d->cull = 2;
    } else if (g->geomode & G_CULL_FRONT) {
        d->cull = 1;
    } else {
        d->cull = 0;
    }
    d->fog = 0;
    d->tex0 = tex;
    d->palette = pal;
    d->wrapS = map_wrap(g->cms);
    d->wrapT = map_wrap(g->cmt);
    /* T7 fix: G_TEXTURE scale is a 0.16 fixed-point multiplier on the S10.5
     * texture coordinates. It was decoded into GbiState (src/gbi_decode.c:109)
     * but never applied, so every UV was too large by 1/scale (2x here, since
     * every model in the ROM sets 0x8000 = 0.5) and textures repeated twice as
     * often as intended. */
    d->uvScale[0] = g->texScaleS ? (float)g->texScaleS / 65536.0f : 1.0f;
    d->uvScale[1] = g->texScaleT ? (float)g->texScaleT / 65536.0f : 1.0f;
    d->lodFrac = 0.0f;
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
    int indices[MAX_DLS];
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
    l->indices[l->count++] = index;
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
 *                         alpha as coverage = cut-out; no/with Z_CMP/Z_UPD
 *       0x0C184DD8/E50, 0x0C192D58/E10  ZMODE_DEC: decal
 *     A normal zbuffered model with env alpha 0xFF is the 0x0C192078 entry:
 *     Z_CMP|Z_UPD with ALPHA_CVG_SEL, i.e. a texel whose alpha is below 0.5 is
 *     cut out rather than written black. That is the mode to seed. GUESS:
 *     which of the table's entries a given model gets is chosen by the caller
 *     (func_800DF830, 1EB5E70.c:1664) from a runtime flag not stored in the
 *     asset, so this uses the normal opaque cut-out entry for every model.
 *
 * Preamble, run through the public decoder API. */
#define SEED_OM_L 0x0C192078u   /* Z_CMP|Z_UPD|ALPHA_CVG_SEL: cut-out at 0.5 */

static void put_be32(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)(v >> 24);
    p[1] = (uint8_t)(v >> 16);
    p[2] = (uint8_t)(v >> 8);
    p[3] = (uint8_t)v;
}

static void seed_defaults(uint8_t *ram, size_t at, GbiDecoder *dec,
                          const GbiMemory *mem)
{
    put_be32(ram + at + 0, 0xFA000000u);   /* G_SETPRIMCOLOR */
    put_be32(ram + at + 4, 0xFFFFFFFFu);
    put_be32(ram + at + 8, 0xFB000000u);   /* G_SETENVCOLOR */
    put_be32(ram + at + 12, 0xFFFFFFFFu);
    put_be32(ram + at + 16, 0xF9000000u);  /* G_SETBLENDCOLOR */
    put_be32(ram + at + 20, 0x00000080u);  /* threshold alpha 0x80 */
    /* G_SETOTHERMODE_H, 2-bit cycle type (G_MDSFT_CYCLETYPE = 20) = 1
     * (G_CYC_2CYCLE), as 1EB5E70.c:1242 does: len-1 = 1, 32-sft-len = 10. */
    put_be32(ram + at + 24, 0xE300010Au);
    put_be32(ram + at + 28, 0x00100000u);
    /* G_SETOTHERMODE_L, 29-bit render-mode field: len-1 = 28, 32-sft-len = 0 */
    put_be32(ram + at + 32, 0xE200001Cu);
    put_be32(ram + at + 36, SEED_OM_L);
    put_be32(ram + at + 40, 0xDF000000u);  /* G_ENDDL */
    put_be32(ram + at + 44, 0x00000000u);
    (void)gbi_run(dec, mem, (uint32_t)at, NULL);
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
    mem.segment[6] = (uint32_t)m->size;
    mem.segment[7] = (uint32_t)m->size;

    memset(&vis, 0, sizeof(vis));
    vis.user = dls;
    vis.dl = on_dl;
    if (mb_walk(m, &vis, NULL, err, errlen) != 0) {
        goto done;
    }
    if (dls->overflow) {
        snprintf(err, errlen, "more than %d display lists", MAX_DLS);
        goto done;
    }

    col->scene = scene;
    col->tris = tris;
    memset(&cb, 0, sizeof(cb));
    cb.user = col;
    cb.tri = on_triangle;
    {
        size_t seedAt = m->size + SYNTHETIC_RAM - 64;
        for (i = 0; i < dls->count; i++) {
            uint32_t start = mb_dl_offset(m, dls->indices[i]);
            if (start == 0) {
                snprintf(err, errlen, "display-list index %d outside the block",
                         dls->indices[i]);
                goto done;
            }
            gbi_reset(dec);
            seed_defaults(ram, seedAt, dec, &mem);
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
    float bbMin[3], bbMax[3];
    float az, el;
} Resident;

static void free_resident(Resident *r, Scene *scene)
{
    int g;

    if (r->mesh.id != 0) {
        bt_mesh_destroy(r->mesh);
    }
    for (g = 0; g < scene->texCount; g++) {
        if (scene->tex[g].tex.id != 0) bt_tex_destroy(scene->tex[g].tex);
        if (scene->tex[g].pal.id != 0) bt_tex_destroy(scene->tex[g].pal);
    }
    scene->texCount = 0;
    free(r->mats);
    free(r->groupTri);
    memset(r, 0, sizeof(*r));
}

/* Decode is already done: turn the collected triangles into one mesh with one
 * submesh per material group. Fills r and res; returns 0 on success. */
static int build_resident(const MbModel *m, Scene *scene, Collect *col,
                          TriRec *tris, Resident *r, ModelResult *res)
{
    MeshBuild mb;
    uint16_t *idx = NULL;
    uint16_t *subFirst = NULL;
    BtVertex *verts = NULL;
    BtTex *texs = NULL, *pals = NULL;
    int i, g, k;
    int totalTris = col->triCount;

    memset(&mb, 0, sizeof(mb));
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

    verts = (BtVertex *)calloc(MAX_VERTICES, sizeof(BtVertex));
    idx = (uint16_t *)calloc((size_t)totalTris * 3, sizeof(uint16_t));
    subFirst = (uint16_t *)calloc((size_t)scene->groupCount + 1, sizeof(uint16_t));
    r->mats = (BtMaterialDesc *)calloc((size_t)scene->groupCount, sizeof(BtMaterialDesc));
    r->groupTri = (int *)calloc((size_t)scene->groupCount, sizeof(int));
    texs = (BtTex *)calloc((size_t)scene->groupCount, sizeof(BtTex));
    pals = (BtTex *)calloc((size_t)scene->groupCount, sizeof(BtTex));
    mb.v = verts;
    mb.idx = idx;
    mb.hashMask = 131071;
    mb.hash = (uint32_t *)calloc((size_t)mb.hashMask + 1, sizeof(uint32_t));
    if (!verts || !idx || !subFirst || !r->mats || !r->groupTri ||
        !texs || !pals || !mb.hash) {
        snprintf(res->reason, sizeof(res->reason), "out of memory");
        goto fail;
    }

    /* Textures must exist before the mesh is drawn (uv normalisation uses
     * their size). */
    for (g = 0; g < scene->groupCount; g++) {
        int cutmask = 0;
        texs[g] = get_texture(scene, m, &scene->groups[g], &pals[g], &cutmask);
        build_material(&r->mats[g], &scene->groups[g], texs[g], pals[g], cutmask);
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
        if (scene->groups[g].triCount > 0 && scene->groups[g].fallbackTile) {
            res->fallbackGroups++;
        }
    }
    res->textures = scene->texCount;   /* the count is only known after this */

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
        subFirst[g] = (uint16_t)mb.ni;
        for (i = 0; i < totalTris; i++) {
            TriRec *t = &tris[i];
            if (t->group != g) {
                continue;
            }
            for (k = 0; k < 3; k++) {
                BtVertex v;
                int vi;
                const GbiVtx *gv = &t->v[k];

                memset(&v, 0, sizeof(v));
                v.pos[0] = gv->pos[0];
                v.pos[1] = gv->pos[1];
                v.pos[2] = gv->pos[2];
                v.uv[0] = gv->st[0];
                v.uv[1] = gv->st[1];
                if (scene->groups[g].geomode & G_LIGHTING) {
                    v.rgbaOrNormal[0] = 255;
                    v.rgbaOrNormal[1] = 255;
                    v.rgbaOrNormal[2] = 255;
                } else {
                    v.rgbaOrNormal[0] = gv->rgba[0];
                    v.rgbaOrNormal[1] = gv->rgba[1];
                    v.rgbaOrNormal[2] = gv->rgba[2];
                }
                v.rgbaOrNormal[3] = 255;
                vi = mesh_add_vertex(&mb, &v);
                if (vi < 0) {
                    snprintf(res->reason, sizeof(res->reason),
                             "more than %d distinct vertices", MAX_VERTICES);
                    goto fail;
                }
                idx[mb.ni++] = (uint16_t)vi;

                if (v.pos[0] < r->bbMin[0]) r->bbMin[0] = (float)v.pos[0];
                if (v.pos[1] < r->bbMin[1]) r->bbMin[1] = (float)v.pos[1];
                if (v.pos[2] < r->bbMin[2]) r->bbMin[2] = (float)v.pos[2];
                if (v.pos[0] > r->bbMax[0]) r->bbMax[0] = (float)v.pos[0];
                if (v.pos[1] > r->bbMax[1]) r->bbMax[1] = (float)v.pos[1];
                if (v.pos[2] > r->bbMax[2]) r->bbMax[2] = (float)v.pos[2];
            }
        }
        r->groupTri[g] = scene->groups[g].triCount;
    }
    subFirst[scene->groupCount] = (uint16_t)mb.ni;

    r->mesh = bt_mesh_create(verts, mb.nv, idx, mb.ni, subFirst, NULL,
                             scene->groupCount);
    if (r->mesh.id == 0) {
        snprintf(res->reason, sizeof(res->reason), "mesh creation failed");
        goto fail;
    }
    r->groupCount = scene->groupCount;
    r->az = 45.0f;
    r->el = 30.0f;

    free(verts);
    free(idx);
    free(subFirst);
    free(texs);
    free(pals);
    free(mb.hash);
    return 1;

fail:
    free_resident(r, scene);
    free(verts);
    free(idx);
    free(subFirst);
    free(texs);
    free(pals);
    free(mb.hash);
    return -1;
}

/* Draw the resident model with its current orbit angles. Draw order follows the
 * N64: opaque and cut-out first (they write depth), then decal, then
 * translucent last, so a blended plane always lands on top of the solid
 * surfaces behind it. Within a pass the group order is unchanged. */
static void draw_resident(Resident *r)
{
    float vp[16];
    int g, pass;

    build_camera(r->bbMin, r->bbMax, r->az, r->el, vp);
    bt_frame_begin(VIEW_W, VIEW_H, 0);
    bt_clear(BG, 1, 1);
    bt_camera(vp, 1.0f);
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
                      uint8_t *pixels, const char *pngPath, ModelResult *res)
{
    Resident r;
    int built;

    built = build_resident(m, scene, col, tris, &r, res);
    if (built <= 0) {
        return built < 0 ? -1 : 0;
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
    if (mb_parse(asset, size, &model, err, sizeof(err)) != 0) {
        snprintf(res->reason, sizeof(res->reason), "%s", err);
        goto done;
    }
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
    if (writePng) {
        snprintf(path, sizeof(path), "%s/%d.png", outdir, id);
    } else {
        path[0] = '\0';
    }
    if (view_scene(&model, &scene, &col, tris, pixels,
                   writePng ? path : NULL, res) != 0) {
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

    if (argc != 4 && argc != 5) {
        fprintf(stderr, "usage: bt_view <rom> <assetId|all> <outdir> [WxH]\n");
        return 2;
    }
    romPath = argv[1];
    target = argv[2];
    outdir = argv[3];
    if (argc == 5) {
        int w = 0, h = 0;
        if (sscanf(argv[4], "%dx%d", &w, &h) != 2 || w < 16 || h < 16 ||
            w > 4096 || h > 4096) {
            fprintf(stderr, "bt_view: '%s' is not a WxH size (16..4096)\n", argv[4]);
            return 2;
        }
        g_viewW = w;
        g_viewH = h;
    }

    wantAll = (strcmp(target, "all") == 0);
    if (!wantAll && parse_id(target, &singleId) != 0) {
        fprintf(stderr, "bt_view: '%s' is not an asset id or 'all'\n", target);
        return 2;
    }
    if (strncmp(outdir, OUT_BASE, strlen(OUT_BASE)) != 0) {
        fprintf(stderr, "bt_view: outdir must be under %s\n", OUT_BASE);
        return 2;
    }

    rom = bta_open(romPath);
    if (!rom) {
        fprintf(stderr, "bt_view: cannot open ROM %s\n", romPath);
        return 2;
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

        snprintf(path, sizeof(path), "%s/%d.png", outdir, singleId);
        if (view_one(rom, singleId, outdir, pixels, &res, 1) != 0) {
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
            if (view_one(rom, id, outdir, pixels, &res, 1) != 0) {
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
        decode_model(&model, &g_scene, &col, g_tris, &decoderTriangles,
                     err, sizeof(err)) != 0) {
        snprintf(g_status, sizeof(g_status), "%s", err);
        free(asset);
        return -1;
    }
    if (build_resident(&model, &g_scene, &col, g_tris, &g_res, &res) <= 0) {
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
