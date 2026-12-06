/*
 * test_gfx_render: the T6 scene test for the bt_gfx sokol backend
 * (RENDERER-PHASE0.md, "T6 bt_gfx backend").
 *
 * Opens the same headless EGL context as tools/bt_smoke.c (native branch),
 * draws a synthetic 320x240 scene through the public bt_gfx API, reads it back
 * with bt_read_screen_rgba8, checks one fixed pixel per scene item against
 * values written literally below (tolerance 2), writes a PNG and exits 0 when
 * every check passes.
 *
 * Scene (top-left origin; background cleared to (20,40,60,255)):
 *   1  opaque RGBA8 textured quad       (8,8)      td_decode(TD_RGBA16), 8x16, half/half colour
 *   2  CI4 quad with a palette          (76,8)     td_decode_index + td_palette_rgba8, 16x4, half/half index
 *   3  alpha-test quad (alphaRef 128)   (144,8)    td_decode(TD_RGBA16), 8x16, as a mesh
 *   4  translucent quad                 (8,136)    td_decode(TD_RGBA32), 8x16
 *   5  fogged quad                      (76,136)   td_decode(TD_RGBA16), 8x8, as a mesh
 *   6  mesh skinned with 2 bones        (144,136)  vertex colours, white fallback tex
 *
 * The textures are deliberately wider than tall in one case and taller than
 * wide in the others, and each is split into halves of different colour in
 * both axes: a uv normalisation that divides the wrong axis by the texture
 * size (a known defect candidate in applyUniforms) fails these checks.
 *
 * Items 3 and 5 are quads drawn through bt_draw_mesh + a BtMaterial because
 * bt_draw_quad has no alphaRef and no fog flag.
 *
 * Edge cases in the same frame: bt_draw_mesh_checked with 65 bones must return
 * an error, and drawing a destroyed mesh handle and a zero handle twice each
 * must log exactly once per kind (counted through bt_log_set_callback) and not
 * crash.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <errno.h>
#include <sys/stat.h>

/* GL include recipe shared with tools/bt_smoke.c: no GL headers exist in WSL,
 * so pull in the vendored glcorearb.h first. */
#include "sokol_gl_backend.h"

#define EGL_EGLEXT_PROTOTYPES
#include <EGL/egl.h>
#include <EGL/eglplatform.h>

#include "bt_gfx.h"
#include "texdec.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#define SCENE_W 320
#define SCENE_H 240

static const uint8_t BG[4] = { 20, 40, 60, 255 };
static const uint8_t FOGC[4] = { 255, 200, 0, 255 };
static const uint8_t WHITE[4] = { 255, 255, 255, 255 };

static const char *PNG_PATH = "/home/ward/source/bt-bench/tmp/render/t6/scene.png";

static int g_failures;

/* ------------------------------------------------------------- log count --- */

static int g_logZeroMesh;       /* "draw with zero mesh handle" messages */
static int g_logDeadMesh;       /* "draw with destroyed mesh handle" messages */
static int g_logOther;

static void log_cb(const char *msg) {
    if (strstr(msg, "zero mesh handle") != NULL) {
        g_logZeroMesh++;
    } else if (strstr(msg, "destroyed mesh handle") != NULL) {
        g_logDeadMesh++;
    } else {
        g_logOther++;
    }
    printf("  [log] %s\n", msg);
}

/* ------------------------------------------------------------ pixel check --- */

static const uint8_t *g_pixels;

static const uint8_t *pixel_at(int x, int y) {
    return g_pixels + ((size_t)y * SCENE_W + (size_t)x) * 4;
}

static void expect(const char *name, int x, int y,
                   uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
    const uint8_t *p = pixel_at(x, y);
    int ok = abs((int)p[0] - (int)r) <= 2 &&
             abs((int)p[1] - (int)g) <= 2 &&
             abs((int)p[2] - (int)b) <= 2 &&
             abs((int)p[3] - (int)a) <= 2;

    printf("CHECK %-30s (%3d,%3d) got (%3d,%3d,%3d,%3d) "
           "want (%3d,%3d,%3d,%3d) %s\n",
           name, x, y, p[0], p[1], p[2], p[3], r, g, b, a,
           ok ? "PASS" : "FAIL");
    if (!ok) {
        g_failures++;
    }
}

/* --------------------------------------------------------------- textures --- */

static void fill_be16(uint8_t *buf, int n, uint16_t word) {
    int i;
    for (i = 0; i < n; i++) {
        buf[i * 2 + 0] = (uint8_t)(word >> 8);
        buf[i * 2 + 1] = (uint8_t)(word & 0xFF);
    }
}

/* ------------------------------------------------------------------ EGL ---- */

#define EGL_PLATFORM_SURFACELESS_MESA 0x31DD
#define EGL_PLATFORM_DEVICE_EXT       0x313F
#define EGL_PLATFORM_GBM_KHR          0x31D7

typedef EGLDisplay (*PFNEGLGETPLATFORMDISPLAYPROC_LOCAL)(EGLenum, void *, const EGLAttrib *);

/* Same platform choice as tools/bt_smoke.c: surfaceless first, then default. */
static EGLDisplay open_display(void) {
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

typedef struct {
    EGLDisplay dpy;
    EGLContext ctx;
    EGLSurface surf;
} EglCtx;

static int egl_open(EglCtx *e) {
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
    EGLint pb_attribs[] = { EGL_WIDTH, SCENE_W, EGL_HEIGHT, SCENE_H, EGL_NONE };

    e->dpy = open_display();
    if (e->dpy == EGL_NO_DISPLAY) {
        fprintf(stderr, "test_gfx_render: EGL could not open a display\n");
        return -1;
    }
    if (!eglInitialize(e->dpy, &major, &minor)) {
        fprintf(stderr, "test_gfx_render: eglInitialize failed (0x%04x)\n",
                (unsigned)eglGetError());
        return -1;
    }
    if (!eglChooseConfig(e->dpy, cfg_attribs, &cfg, 1, &n_cfg) || n_cfg < 1) {
        fprintf(stderr, "test_gfx_render: eglChooseConfig failed (0x%04x)\n",
                (unsigned)eglGetError());
        return -1;
    }
    if (!eglBindAPI(EGL_OPENGL_API)) {
        fprintf(stderr, "test_gfx_render: eglBindAPI failed (0x%04x)\n",
                (unsigned)eglGetError());
        return -1;
    }
    e->ctx = eglCreateContext(e->dpy, cfg, EGL_NO_CONTEXT, ctx_attribs);
    if (e->ctx == EGL_NO_CONTEXT) {
        fprintf(stderr, "test_gfx_render: eglCreateContext failed (0x%04x)\n",
                (unsigned)eglGetError());
        return -1;
    }
    e->surf = eglCreatePbufferSurface(e->dpy, cfg, pb_attribs);
    if (e->surf == EGL_NO_SURFACE) {
        fprintf(stderr, "test_gfx_render: eglCreatePbufferSurface failed (0x%04x)\n",
                (unsigned)eglGetError());
        return -1;
    }
    if (!eglMakeCurrent(e->dpy, e->surf, e->surf, e->ctx)) {
        fprintf(stderr, "test_gfx_render: eglMakeCurrent failed (0x%04x)\n",
                (unsigned)eglGetError());
        return -1;
    }
    printf("test_gfx_render: EGL %d.%d, GL %s\n", major, minor,
           (const char *)glGetString(GL_VERSION));
    return 0;
}

static void egl_close(EglCtx *e) {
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

/* Create every missing directory component of the path's parent. */
static void ensure_parent_dir(const char *path) {
    char tmp[256];
    char *slash;
    size_t i;

    snprintf(tmp, sizeof(tmp), "%s", path);
    slash = strrchr(tmp, '/');
    if (slash == NULL) {
        return;
    }
    *slash = '\0';
    for (i = 1; tmp[i] != '\0'; i++) {
        if (tmp[i] == '/') {
            tmp[i] = '\0';
            mkdir(tmp, 0755);
            tmp[i] = '/';
        }
    }
    mkdir(tmp, 0755);
}

/* ------------------------------------------------------------------ mesh ---- */

/* 8x16 screen-space quad in pixel coordinates (camera is an ortho projection).
 * The uv is N64 S10.5: 8 texels * 32 = 256 across, 16 texels * 32 = 512 down. */
static const BtVertex QUAD_V[4] = {
    { { 144, 8, 0 },   0, 0, { 0, 0 },   { 255, 255, 255, 255 } },
    { { 204, 8, 0 },   0, 0, { 256, 0 }, { 255, 255, 255, 255 } },
    { { 204, 68, 0 },  0, 0, { 256, 512 }, { 255, 255, 255, 255 } },
    { { 144, 68, 0 },  0, 0, { 0, 512 }, { 255, 255, 255, 255 } },
};

static const BtVertex FOG_V[4] = {
    { { 76, 136, 0 },  0, 0, { 0, 0 },   { 255, 255, 255, 255 } },
    { { 136, 136, 0 }, 0, 0, { 256, 0 }, { 255, 255, 255, 255 } },
    { { 136, 196, 0 }, 0, 0, { 256, 256 }, { 255, 255, 255, 255 } },
    { { 76, 196, 0 },  0, 0, { 0, 256 }, { 255, 255, 255, 255 } },
};

/*
 * Two disjoint rectangles: the left one (bone 0, red) sits at x 144..174 and
 * the right one (bone 1, green) at x 174..204. Bone 1 translates +20 px in x,
 * so after skinning the green rectangle moves to x 194..224 and the gap
 * 174..194 shows the background - proof that the palette was applied.
 */
static const BtVertex SKIN_V[8] = {
    { { 144, 136, 0 }, 0, 0, { 0, 0 }, { 255, 0, 0, 255 } },
    { { 174, 136, 0 }, 0, 0, { 0, 0 }, { 255, 0, 0, 255 } },
    { { 174, 196, 0 }, 0, 0, { 0, 0 }, { 255, 0, 0, 255 } },
    { { 144, 196, 0 }, 0, 0, { 0, 0 }, { 255, 0, 0, 255 } },
    { { 174, 136, 0 }, 1, 0, { 0, 0 }, { 0, 255, 0, 255 } },
    { { 204, 136, 0 }, 1, 0, { 0, 0 }, { 0, 255, 0, 255 } },
    { { 204, 196, 0 }, 1, 0, { 0, 0 }, { 0, 255, 0, 255 } },
    { { 174, 196, 0 }, 1, 0, { 0, 0 }, { 0, 255, 0, 255 } },
};

static const uint16_t QUAD_I[6] = { 0, 1, 2, 0, 2, 3 };
static const uint16_t SKIN_I[12] = { 0, 1, 2, 0, 2, 3, 4, 5, 6, 4, 6, 7 };

static void base_material(BtMaterialDesc *m) {
    memset(m, 0, sizeof(*m));
    m->combiner = BT_CC_TEX_PRIM_ENV;
    m->blend = BT_BLEND_OPAQUE;
    m->zTest = 1;
    m->zWrite = 1;
    m->cull = 0;
    m->fog = 0;
    m->wrapS = BT_WRAP_REPEAT;
    m->wrapT = BT_WRAP_REPEAT;
    m->uvScale[0] = 1.0f;
    m->uvScale[1] = 1.0f;
    m->uvOffset[0] = 0.0f;
    m->uvOffset[1] = 0.0f;
    m->lodFrac = 0.0f;
}

/* ------------------------------------------------------------------ main ---- */

int main(void) {
    EglCtx egl;
    BtInitDesc init;
    uint8_t *pixels = NULL;
    int rc;

    /* Texture sources, in N64 (big-endian) order, and their decoded output.
     * The opaque, alpha-test and translucent textures are 8x16 (taller than
     * wide), so a uv normalisation that uses the width for both axes shows up
     * as a wrong row; the CI4 texture is 16x4 (wider than tall). */
    uint8_t src16_opaque[8 * 16 * 2];
    uint8_t src16_alpha[8 * 16 * 2];
    uint8_t src16_fog[8 * 8 * 2];
    uint8_t src32_alphaBlend[8 * 16 * 4];
    uint8_t src_ci4[16 * 4 / 2];
    uint8_t tlut[16 * 2];
    uint8_t out_rgba[8 * 16 * 4];
    uint8_t out_idx[16 * 4];
    uint8_t out_pal[256 * 4];

    BtTex texOpaque, texAlpha, texFog, texBlend, texIdx, texPal;
    BtMaterialDesc dAlpha, dFog, dSkin;
    BtMaterial mAlpha, mFog, mSkin;
    BtMesh meshAlpha, meshFog, meshSkin, meshDead;
    uint16_t subFirst[2] = { 0, 6 };
    uint16_t subFirstSkin[2] = { 0, 12 };
    float bones[2][16];
    float bones65[65][16];
    float ortho[16];

    memset(&egl, 0, sizeof(egl));
    egl.dpy = EGL_NO_DISPLAY;
    egl.ctx = EGL_NO_CONTEXT;
    egl.surf = EGL_NO_SURFACE;

    bt_log_set_callback(log_cb);

    if (egl_open(&egl) != 0) {
        egl_close(&egl);
        return 2;
    }

    memset(&init, 0, sizeof(init));
    init.width = SCENE_W;
    init.height = SCENE_H;
    if (bt_init(&init) != 0) {
        fprintf(stderr, "test_gfx_render: bt_init failed\n");
        egl_close(&egl);
        return 3;
    }

    /* --- textures through texdec ---------------------------------------- */

    /* 1: RGBA16 5551, 8x16. Top half r=31,g=0,b=16,a=1 -> (255,0,132,255),
     *    bottom half g=31,a=1 -> (0,255,0,255). 5->8 bit replication:
     *    (31<<3)|(31>>2) = 255, (16<<3)|(16>>2) = 132. */
    {
        int y, x;
        for (y = 0; y < 16; y++) {
            uint16_t word = (y < 8) ? 0xF821 : 0x07C1;
            for (x = 0; x < 8; x++) {
                uint8_t *p = src16_opaque + (y * 8 + x) * 2;
                p[0] = (uint8_t)(word >> 8);
                p[1] = (uint8_t)(word & 0xFF);
            }
        }
    }
    if (td_decode(TD_RGBA16, 8, 16, src16_opaque, sizeof(src16_opaque),
                  NULL, 0, out_rgba) != 0) {
        fprintf(stderr, "test_gfx_render: td_decode(RGBA16, opaque) failed\n");
        return 4;
    }
    texOpaque = bt_tex_create(8, 16, BT_FMT_RGBA8, out_rgba, 1);

    /* 3: 8x16, varied in both axes so a wrong uv normalisation shows up:
     *    left half  a=1 (255,0,0,255) top and (0,0,255,255) bottom,
     *    right half a=0 (below the 128 alpha ref, so it is discarded). */
    {
        int y, x;
        for (y = 0; y < 16; y++) {
            for (x = 0; x < 8; x++) {
                uint16_t word;
                uint8_t *p = src16_alpha + (y * 8 + x) * 2;
                if (x < 4) {
                    word = (y < 8) ? 0xF801 : 0x003F;   /* red / blue, a=1 */
                } else {
                    word = (y < 8) ? 0x07C0 : 0x07C0;   /* green, a=0 */
                }
                p[0] = (uint8_t)(word >> 8);
                p[1] = (uint8_t)(word & 0xFF);
            }
        }
    }
    if (td_decode(TD_RGBA16, 8, 16, src16_alpha, sizeof(src16_alpha),
                  NULL, 0, out_rgba) != 0) {
        fprintf(stderr, "test_gfx_render: td_decode(RGBA16, alpha) failed\n");
        return 4;
    }
    texAlpha = bt_tex_create(8, 16, BT_FMT_RGBA8, out_rgba, 1);

    /* 5: b=31, a=1 -> (0,0,255,255); the fog colour replaces it completely. */
    fill_be16(src16_fog, 8 * 8, 0x003F);
    if (td_decode(TD_RGBA16, 8, 8, src16_fog, sizeof(src16_fog),
                  NULL, 0, out_rgba) != 0) {
        fprintf(stderr, "test_gfx_render: td_decode(RGBA16, fog) failed\n");
        return 4;
    }
    texFog = bt_tex_create(8, 8, BT_FMT_RGBA8, out_rgba, 1);

    /* 4: RGBA32 straight through: (200,100,50) at alpha 128. */
    {
        int i;
        for (i = 0; i < 8 * 16; i++) {
            src32_alphaBlend[i * 4 + 0] = 200;
            src32_alphaBlend[i * 4 + 1] = 100;
            src32_alphaBlend[i * 4 + 2] = 50;
            src32_alphaBlend[i * 4 + 3] = 128;
        }
    }
    if (td_decode(TD_RGBA32, 8, 16, src32_alphaBlend, sizeof(src32_alphaBlend),
                  NULL, 0, out_rgba) != 0) {
        fprintf(stderr, "test_gfx_render: td_decode(RGBA32) failed\n");
        return 4;
    }
    texBlend = bt_tex_create(8, 16, BT_FMT_RGBA8, out_rgba, 1);

    /* 2: CI4, 16x4, high nibble first: each row of 16 texels is packed into
     *    8 bytes, so texels 0-7 (the high nibble of bytes 0-3) hold index 5
     *    and texels 8-15 (the low nibble of bytes 4-7) hold index 9.
     *    Palette entry 5 is RGBA16 0x550D: r=10 -> 82, g=20 -> 165, b=6 -> 49;
     *    entry 9 is 0x003F -> (0,0,255,255). */
    {
        int y, x;
        for (y = 0; y < 4; y++) {
            for (x = 0; x < 8; x++) {
                src_ci4[y * 8 + x] = (x < 4) ? 0x55 : 0x59;
            }
        }
    }
    memset(tlut, 0, sizeof(tlut));
    tlut[5 * 2 + 0] = 0x55;
    tlut[5 * 2 + 1] = 0x0D;
    tlut[9 * 2 + 0] = 0x00;
    tlut[9 * 2 + 1] = 0x3F;
    if (td_decode_index(TD_CI4, 16, 4, src_ci4, sizeof(src_ci4), out_idx) != 0) {
        fprintf(stderr, "test_gfx_render: td_decode_index(CI4) failed\n");
        return 4;
    }
    memset(out_pal, 0, sizeof(out_pal));
    td_palette_rgba8(tlut, 16, 0, out_pal);
    texIdx = bt_tex_create(16, 4, BT_FMT_R8_INDEX, out_idx, 1);
    texPal = bt_tex_create(256, 1, BT_FMT_PALETTE_RGBA8, out_pal, 1);

    /* --- materials and meshes ------------------------------------------- */

    base_material(&dAlpha);
    dAlpha.blend = BT_BLEND_ALPHATEST;
    dAlpha.alphaRef = 128;
    dAlpha.tex0 = texAlpha;
    mAlpha = bt_material_create(&dAlpha);

    base_material(&dFog);
    dFog.fog = 1;
    dFog.tex0 = texFog;
    mFog = bt_material_create(&dFog);

    base_material(&dSkin);
    dSkin.combiner = BT_CC_SHADE_PRIM_ENV;   /* vertex colour, untextured */
    mSkin = bt_material_create(&dSkin);

    meshAlpha = bt_mesh_create(QUAD_V, 4, QUAD_I, 6, subFirst, &mAlpha, 1);
    meshFog = bt_mesh_create(FOG_V, 4, QUAD_I, 6, subFirst, &mFog, 1);
    meshSkin = bt_mesh_create(SKIN_V, 8, SKIN_I, 12, subFirstSkin, &mSkin, 1);
    meshDead = bt_mesh_create(QUAD_V, 4, QUAD_I, 6, subFirst, &mAlpha, 1);
    if (texOpaque.id == 0 || texAlpha.id == 0 || texFog.id == 0 ||
        texBlend.id == 0 || texIdx.id == 0 || texPal.id == 0 ||
        meshAlpha.id == 0 || meshFog.id == 0 || meshSkin.id == 0 ||
        meshDead.id == 0 || mAlpha.id == 0 || mFog.id == 0 || mSkin.id == 0) {
        fprintf(stderr, "test_gfx_render: resource creation failed\n");
        return 5;
    }
    bt_mesh_destroy(meshDead);

    /* --- the frame ------------------------------------------------------- */

    memset(bones, 0, sizeof(bones));
    bones[0][0] = bones[0][5] = bones[0][10] = bones[0][15] = 1.0f;
    bones[1][0] = bones[1][5] = bones[1][10] = bones[1][15] = 1.0f;
    bones[1][12] = 20.0f;                     /* bone 1: +20 px in x */

    memset(bones65, 0, sizeof(bones65));
    {
        int i;
        for (i = 0; i < 65; i++) {
            bones65[i][0] = bones65[i][5] = bones65[i][10] = bones65[i][15] = 1.0f;
        }
    }

    /* Ortho: pixel (0,0) top-left, (320,240) bottom-right, z pass-through. */
    memset(ortho, 0, sizeof(ortho));
    ortho[0] = 2.0f / (float)SCENE_W;
    ortho[5] = -2.0f / (float)SCENE_H;
    ortho[10] = 1.0f;
    ortho[12] = -1.0f;
    ortho[13] = 1.0f;
    ortho[15] = 1.0f;

    bt_frame_begin(SCENE_W, SCENE_H, 0);
    bt_clear(BG, 1, 1);
    bt_camera(ortho, 1.0f);
    bt_fog(FOGC, 0.0f, 1.0f);   /* fog is cleared by bt_frame_begin: set it after */

    /* 1: opaque RGBA8 textured quad (white tint, opaque blend). */
    bt_draw_quad(texOpaque, (BtTex){ 0 }, 8, 8, 60, 60, 0, 0, 1, 1,
                 WHITE, BT_BLEND_OPAQUE);
    /* 2: CI4 quad with the palette. */
    bt_draw_quad(texIdx, texPal, 76, 8, 60, 60, 0, 0, 1, 1,
                 WHITE, BT_BLEND_OPAQUE);
    /* 3: alpha-test quad (as a mesh: only materials carry alphaRef). */
    bt_draw_mesh_checked(meshAlpha, 0, NULL, NULL, 0, WHITE, WHITE);
    /* 4: translucent quad over the background. */
    bt_draw_quad(texBlend, (BtTex){ 0 }, 8, 136, 60, 60, 0, 0, 1, 1,
                 WHITE, BT_BLEND_ALPHA);
    /* 5: fogged quad (as a mesh: only materials carry the fog flag). */
    bt_draw_mesh_checked(meshFog, 0, NULL, NULL, 0, WHITE, WHITE);
    /* 6: mesh skinned with 2 bones. */
    bt_draw_mesh_checked(meshSkin, 0, NULL, &bones[0][0], 2, WHITE, WHITE);

    /* Edge cases: must return an error, log once per kind, and not crash. */
    rc = bt_draw_mesh_checked(meshSkin, 0, NULL, &bones65[0][0], 65, WHITE, WHITE);
    printf("edge: bt_draw_mesh_checked with 65 bones returned %d (want a negative error)\n", rc);
    if (rc >= 0) {
        g_failures++;
    }
    bt_draw_mesh(meshDead, 0, NULL, NULL, 0, WHITE, WHITE);
    bt_draw_mesh(meshDead, 0, NULL, NULL, 0, WHITE, WHITE);
    {
        BtMesh zero = { 0 };
        bt_draw_mesh(zero, 0, NULL, NULL, 0, WHITE, WHITE);
        bt_draw_mesh(zero, 0, NULL, NULL, 0, WHITE, WHITE);
    }

    bt_frame_end();

    /* --- read back and check -------------------------------------------- */

    pixels = (uint8_t *)malloc((size_t)SCENE_W * SCENE_H * 4);
    if (!pixels) {
        fprintf(stderr, "test_gfx_render: out of memory\n");
        return 6;
    }
    if (bt_read_screen_rgba8(pixels, SCENE_W, SCENE_H) != 0) {
        fprintf(stderr, "test_gfx_render: bt_read_screen_rgba8 failed\n");
        free(pixels);
        return 7;
    }
    g_pixels = pixels;

    /* 1: opaque quad, top half of the 8x16 texture (255,0,132) and bottom
     *    half (0,255,0): a uv normalisation that uses the width for t would
     *    sample rows 0..8 only and never reach the green bottom half. */
    expect("opaque quad, top half", 38, 23, 255, 0, 132, 255);
    expect("opaque quad, bottom half", 38, 53, 0, 255, 0, 255);
    /* 2: CI4 16x4: left 8 texels palette entry 5 (82,165,49), right 8 entry 9. */
    expect("CI4 quad + palette, left", 90, 38, 82, 165, 49, 255);
    expect("CI4 quad + palette, right", 120, 38, 0, 0, 255, 255);
    /* 3: alpha test: the opaque left half keeps its texel (red on top, blue
     *    below - again a v-axis check), ... */
    expect("alpha-test opaque half, top", 151, 23, 255, 0, 0, 255);
    expect("alpha-test opaque half, bottom", 151, 53, 0, 0, 255, 255);
    /* ... and the below-threshold texel must show the background. */
    expect("alpha-test hole = background", 196, 38, BG[0], BG[1], BG[2], BG[3]);
    /* 4: src*a + dst*(1-a) with a = 128/255: (110,70,55). */
    expect("translucent quad", 38, 166, 110, 70, 55, 255);
    /* 5: fog factor 1: the quad becomes the fog colour exactly. */
    expect("fogged quad", 106, 166, 255, 200, 0, 255);
    /* 6: bone 0 rectangle stays put (red), ... */
    expect("skinned mesh, bone 0", 150, 166, 255, 0, 0, 255);
    /* ... the gap proves bone 1's +20 px translation, ... */
    expect("skinned mesh, gap = background", 184, 166, BG[0], BG[1], BG[2], BG[3]);
    /* ... and the shifted bone 1 rectangle is green where it moved to. */
    expect("skinned mesh, bone 1 shifted", 214, 166, 0, 255, 0, 255);

    printf("edge: destroyed mesh handle logged %d time(s) (want 1), "
           "zero handle logged %d time(s) (want 1), other messages %d\n",
           g_logDeadMesh, g_logZeroMesh, g_logOther);
    if (g_logDeadMesh != 1) {
        g_failures++;
    }
    if (g_logZeroMesh != 1) {
        g_failures++;
    }

    /* T7: a destroyed texture slot is reusable. Create and destroy 100
     * textures in turn, then one more must still succeed. Without slot reuse
     * the 64-slot limit would reject the 65th texture. */
    {
        int i;
        int ok = 1;
        uint8_t oneTexel[4] = { 255, 255, 255, 255 };

        for (i = 0; i < 100; i++) {
            BtTex t = bt_tex_create(1, 1, BT_FMT_RGBA8, oneTexel, 1);
            if (t.id == 0) {
                ok = 0;
                break;
            }
            bt_tex_destroy(t);
        }
        if (ok) {
            BtTex last = bt_tex_create(1, 1, BT_FMT_RGBA8, oneTexel, 1);
            printf("edge: 100 create/destroy cycles then one more: id=%u %s\n",
                   last.id, last.id != 0 ? "PASS" : "FAIL");
            if (last.id == 0) {
                g_failures++;
            } else {
                bt_tex_destroy(last);
            }
        } else {
            printf("edge: texture create failed at cycle %d FAIL\n", i);
            g_failures++;
        }
    }

    ensure_parent_dir(PNG_PATH);
    if (!stbi_write_png(PNG_PATH, SCENE_W, SCENE_H, 4, pixels, SCENE_W * 4)) {
        fprintf(stderr, "test_gfx_render: stbi_write_png failed for %s (errno %d)\n",
                PNG_PATH, errno);
        g_failures++;
    } else {
        printf("wrote %s (%dx%d)\n", PNG_PATH, SCENE_W, SCENE_H);
    }

    printf("test_gfx_render: %d failure(s)\n", g_failures);

    free(pixels);
    bt_shutdown();
    egl_close(&egl);
    return (g_failures == 0) ? 0 : 1;
}
