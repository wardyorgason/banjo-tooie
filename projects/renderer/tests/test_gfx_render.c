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
 *   7  CI4 wrap quad                    (8,200)    8x1, uv 0..3, so ST leaves the tile
 *   8  CI4 blend quad                   (144,200)  4x1 black|white, 62 px, sample at texel boundary
 *
 * Item 7 is DEC-124 part 1: the CI index stream must WRAP like the tile. The
 * quad samples uv 0..3 (three tiles of an 8-wide one), so every pixel past
 * uv = 1 is outside the tile. At (29,216) the uv is 1.075 -> texel 8.6 of the
 * repeat -> texel 8 mod 8 = 0 -> palette 0, black. Through the old
 * clamp-to-edge smp_point binding uv clamps to 1.0 -> edge texel 7 -> white,
 * and the check fails. (This relies on the default buildFsParams: with
 * BT_UV_CLAMP unset it forces mask -1, so wrap_axis is a no-op and the
 * sampler owns the wrap - which is exactly what part 1 changed.)
 * The material carries pointFilter, so part 2 reads one index instead of
 * filtering: without the flag the neighbouring texel 1 (white) would pull the
 * pixel to ~26 grey.
 *
 * Item 8 is DEC-124 part 2: at (159,216) the sample lands exactly on the
 * boundary between index texel 0 (palette 0, black) and index texel 1
 * (palette 1, white), so the CI lookup must filter the four palette colours
 * and give 127.5 -> 127 or 128 (+/-2). Nearest-index sampling gives texel 1,
 * white, and fails.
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

/* DEC-125: the depth-fold probe, one quad per colour at clip z = 1 (the ortho
 * camera passes z through, so ndc z = 1 = the far plane). Drawn into the empty
 * region x 216..304, y 8..68. Untextured vertex colours, like SKIN_V. */
static const BtVertex FOLD_V_GREEN[4] = {
    { { 216, 8, 1 },  0, 0, { 0, 0 }, { 0, 255, 0, 255 } },
    { { 304, 8, 1 },  0, 0, { 0, 0 }, { 0, 255, 0, 255 } },
    { { 304, 68, 1 }, 0, 0, { 0, 0 }, { 0, 255, 0, 255 } },
    { { 216, 68, 1 }, 0, 0, { 0, 0 }, { 0, 255, 0, 255 } },
};

static const BtVertex FOLD_V_RED[4] = {
    { { 216, 8, 1 },  0, 0, { 0, 0 }, { 255, 0, 0, 255 } },
    { { 304, 8, 1 },  0, 0, { 0, 0 }, { 255, 0, 0, 255 } },
    { { 304, 68, 1 }, 0, 0, { 0, 0 }, { 255, 0, 0, 255 } },
    { { 216, 68, 1 }, 0, 0, { 0, 0 }, { 255, 0, 0, 255 } },
};

/* DEC-130: near and far planes. With the ortho camera clip z = vertex z and
 * w = 1. The blue quad sits at z = -2, in front of the near plane: F3DEX2.NoN
 * does not clip there and GLideN64 draws it with GL_DEPTH_CLAMP, so it must
 * show (GL's near clipping would cut it away entirely). The yellow quad sits
 * at z = +2, past the far plane, and must stay clipped (GLideN64's
 * gl_ClipDistance[0] = w - z). Region x 8..136, y 72..128. */
static const BtVertex NEAR_V[4] = {
    { { 8, 72, -2 },   0, 0, { 0, 0 }, { 0, 0, 255, 255 } },
    { { 68, 72, -2 },  0, 0, { 0, 0 }, { 0, 0, 255, 255 } },
    { { 68, 128, -2 }, 0, 0, { 0, 0 }, { 0, 0, 255, 255 } },
    { { 8, 128, -2 },  0, 0, { 0, 0 }, { 0, 0, 255, 255 } },
};

static const BtVertex FAR_V[4] = {
    { { 76, 72, 2 },   0, 0, { 0, 0 }, { 255, 255, 0, 255 } },
    { { 136, 72, 2 },  0, 0, { 0, 0 }, { 255, 255, 0, 255 } },
    { { 136, 128, 2 }, 0, 0, { 0, 0 }, { 255, 255, 0, 255 } },
    { { 76, 128, 2 },  0, 0, { 0, 0 }, { 255, 255, 0, 255 } },
};

/* DEC-130: S clamps, T repeats. T runs -8..0 texels (raw S10.5 -256..0) on
 * the 8x16 opaque texture, so the repeat reads rows 8..16 (green); a sampler
 * that clamps T as S does reads row 0 (magenta). */
static const BtVertex WRAPT_V[4] = {
    { { 250, 136, 0 }, 0, 0, { 0, -256 },  { 255, 255, 255, 255 } },
    { { 310, 136, 0 }, 0, 0, { 256, -256 }, { 255, 255, 255, 255 } },
    { { 310, 196, 0 }, 0, 0, { 256, 0 },   { 255, 255, 255, 255 } },
    { { 250, 196, 0 }, 0, 0, { 0, 0 },     { 255, 255, 255, 255 } },
};
/* DEC-54: texel centres of a bilinear triangle. A 2x1 texture (black, white),
 * S = 1 texel per pixel starting at x = 160 (raw S10.5 32 per texel). GLideN64
 * (Accurate texture engine, above native resolution) reads pixel 160 at its
 * centre, S = 0.5, and blends texel 0 and texel 1 half and half: grey 127.
 * GL_LINEAR's own convention (texel centre at n + 0.5) read pure black there.
 * The G_TF_POINT twin at x = 180 must stay black (texel floor(0.5) = 0). */
static const BtVertex HALF_V[4] = {
    { { 160, 90, 0 }, 0, 0, { 0, 0 },     { 255, 255, 255, 255 } },
    { { 168, 90, 0 }, 0, 0, { 256, 0 },   { 255, 255, 255, 255 } },
    { { 168, 98, 0 }, 0, 0, { 256, 256 }, { 255, 255, 255, 255 } },
    { { 160, 98, 0 }, 0, 0, { 0, 256 },   { 255, 255, 255, 255 } },
};
static const BtVertex HALF_POINT_V[4] = {
    { { 180, 90, 0 }, 0, 0, { 0, 0 },     { 255, 255, 255, 255 } },
    { { 188, 90, 0 }, 0, 0, { 256, 0 },   { 255, 255, 255, 255 } },
    { { 188, 98, 0 }, 0, 0, { 256, 256 }, { 255, 255, 255, 255 } },
    { { 180, 98, 0 }, 0, 0, { 0, 256 },   { 255, 255, 255, 255 } },
};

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
    uint8_t src_ci4_wrap[4];       /* DEC-124 part 1: CI4, 8 texels, one row */
    uint8_t src_ci4_blend[2];      /* DEC-124 part 2: CI4, black | white | black | black */
    uint8_t tlut[16 * 2];
    uint8_t tlut2[8 * 2];          /* palette 0..7 for the two DEC-124 quads */
    uint8_t out_rgba[8 * 16 * 4];
    uint8_t out_idx[16 * 4];
    uint8_t out_pal[256 * 4];

    BtTex texOpaque, texAlpha, texFog, texBlend, texIdx, texPal;
    BtTex texCiWrap, texCiBlend, texPal2;
    BtMaterialDesc dAlpha, dFog, dSkin, dCiWrap, dCiBlend, dWrapT;
    BtMaterial mWrapT;
    BtMesh meshWrapT;
    BtMaterialDesc dHalf, dHalfPoint;
    BtMaterial mHalf, mHalfPoint;
    BtMesh meshHalf, meshHalfPoint;
    BtMaterial mAlpha, mFog, mSkin, mCiWrap, mCiBlend;
    BtMesh meshAlpha, meshFog, meshSkin, meshDead;
    BtMesh meshFoldGreen, meshFoldRed;
    BtMesh meshNear, meshFar;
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

    /* 7: CI4, 8 texels x 1 row, packed high nibble first (td_nibble: even
     *    texel = high nibble of byte i/2), so texel i = i. Entry 0 is black
     *    with alpha 1, entries 1..7 white: the WRAPPED texel 0 is black and
     *    the clamped edge texel 7 is white. */
    {
        int i;

        memset(src_ci4_wrap, 0, sizeof(src_ci4_wrap));
        for (i = 0; i < 8; i++) {
            src_ci4_wrap[i / 2] = (uint8_t)(src_ci4_wrap[i / 2] |
                                            ((i & 1) ? (uint8_t)i : (uint8_t)(i << 4)));
        }
    }
    /* 8: CI4, 4 texels x 1 row, black | white | black | black. */
    src_ci4_blend[0] = 0x01;
    src_ci4_blend[1] = 0x00;

    memset(tlut2, 0, sizeof(tlut2));
    /* Entry 0 is black WITH alpha 1: td_rgba16_px derives alpha from bit 0, so
     * a zeroed entry would be transparent and item 7's black would fade to the
     * background. 0x0001 = rgb 0,0,0 with a=1 -> (0,0,0,255). */
    tlut2[0] = 0x00;
    tlut2[1] = 0x01;
    {
        int i;

        for (i = 1; i < 8; i++) {
            /* RGBA16 0xFFFF -> each 5-bit channel 31 -> (31<<3)|(31>>2) = 255,
             * alpha 1: (255,255,255,255). 0x7FFF would be 0,15,31 -> (123,...) */
            tlut2[i * 2 + 0] = 0xFF;
            tlut2[i * 2 + 1] = 0xFF;
        }
    }
    if (td_decode_index(TD_CI4, 8, 1, src_ci4_wrap, sizeof(src_ci4_wrap),
                        out_idx) != 0) {
        fprintf(stderr, "test_gfx_render: td_decode_index(CI4, wrap) failed\n");
        return 4;
    }
    texCiWrap = bt_tex_create(8, 1, BT_FMT_R8_INDEX, out_idx, 1);
    if (td_decode_index(TD_CI4, 4, 1, src_ci4_blend, sizeof(src_ci4_blend),
                        out_idx) != 0) {
        fprintf(stderr, "test_gfx_render: td_decode_index(CI4, blend) failed\n");
        return 4;
    }
    texCiBlend = bt_tex_create(4, 1, BT_FMT_R8_INDEX, out_idx, 1);
    memset(out_pal, 0, sizeof(out_pal));
    td_palette_rgba8(tlut2, 8, 0, out_pal);
    texPal2 = bt_tex_create(256, 1, BT_FMT_PALETTE_RGBA8, out_pal, 1);
    if (texCiWrap.id == 0 || texCiBlend.id == 0 || texPal2.id == 0) {
        fprintf(stderr, "test_gfx_render: DEC-124 texture creation failed\n");
        return 5;
    }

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

    /* DEC-124: pointFilter marks G_TF_POINT so item 7 stays nearest (only its
     * binding differs) while item 8 keeps the default, bilinear draw. The
     * window in texels makes wrap_axis the identity for both (span >= raw uv). */
    base_material(&dCiWrap);
    dCiWrap.tex0 = texCiWrap;
    dCiWrap.palette = texPal2;
    dCiWrap.pointFilter = 1;
    dCiWrap.texSizeN64[0] = 8;
    dCiWrap.texSizeN64[1] = 1;
    dCiWrap.texWindow[0] = dCiWrap.texWindow[1] = 0.0f;
    dCiWrap.texWindow[2] = dCiWrap.texWindow[3] = 7.0f;
    dCiWrap.uvMask[0] = dCiWrap.uvMask[1] = 3;      /* repeat every 8 texels */
    dCiWrap.uvClamp[0] = dCiWrap.uvClamp[1] = 0;
    dCiWrap.uvMirror[0] = dCiWrap.uvMirror[1] = 0;
    mCiWrap = bt_material_create(&dCiWrap);

    base_material(&dCiBlend);
    dCiBlend.tex0 = texCiBlend;
    dCiBlend.palette = texPal2;
    dCiBlend.texSizeN64[0] = 4;
    dCiBlend.texSizeN64[1] = 1;
    dCiBlend.texWindow[0] = dCiBlend.texWindow[1] = 0.0f;
    dCiBlend.texWindow[2] = dCiBlend.texWindow[3] = 3.0f;
    dCiBlend.uvMask[0] = dCiBlend.uvMask[1] = 2;     /* repeat every 4 texels */
    dCiBlend.uvClamp[0] = dCiBlend.uvClamp[1] = 0;
    dCiBlend.uvMirror[0] = dCiBlend.uvMirror[1] = 0;
    mCiBlend = bt_material_create(&dCiBlend);

    base_material(&dWrapT);
    dWrapT.tex0 = texOpaque;
    dWrapT.wrapS = BT_WRAP_CLAMP;
    dWrapT.wrapT = BT_WRAP_REPEAT;
    mWrapT = bt_material_create(&dWrapT);
    meshWrapT = bt_mesh_create(WRAPT_V, 4, QUAD_I, 6, subFirst, &mWrapT, 1);
    {
        static const uint8_t blackWhite[2 * 4] = { 0, 0, 0, 255, 255, 255, 255, 255 };
        BtTex texHalf = bt_tex_create(2, 1, BT_FMT_RGBA8, blackWhite, 1);

        base_material(&dHalf);
        dHalf.tex0 = texHalf;
        dHalf.wrapS = BT_WRAP_CLAMP;
        dHalf.wrapT = BT_WRAP_CLAMP;
        dHalfPoint = dHalf;
        dHalfPoint.pointFilter = 1;
        mHalf = bt_material_create(&dHalf);
        mHalfPoint = bt_material_create(&dHalfPoint);
        meshHalf = bt_mesh_create(HALF_V, 4, QUAD_I, 6, subFirst, &mHalf, 1);
        meshHalfPoint = bt_mesh_create(HALF_POINT_V, 4, QUAD_I, 6, subFirst,
                                       &mHalfPoint, 1);
        if (texHalf.id == 0 || meshHalf.id == 0 || meshHalfPoint.id == 0) {
            fprintf(stderr, "test_gfx_render: DEC-54 resource creation failed\n");
            return 5;
        }
    }
    meshAlpha = bt_mesh_create(QUAD_V, 4, QUAD_I, 6, subFirst, &mAlpha, 1);
    meshFog = bt_mesh_create(FOG_V, 4, QUAD_I, 6, subFirst, &mFog, 1);
    meshSkin = bt_mesh_create(SKIN_V, 8, SKIN_I, 12, subFirstSkin, &mSkin, 1);
    meshDead = bt_mesh_create(QUAD_V, 4, QUAD_I, 6, subFirst, &mAlpha, 1);
    meshFoldGreen = bt_mesh_create(FOLD_V_GREEN, 4, QUAD_I, 6, subFirst, &mSkin, 1);
    meshFoldRed = bt_mesh_create(FOLD_V_RED, 4, QUAD_I, 6, subFirst, &mSkin, 1);
    meshNear = bt_mesh_create(NEAR_V, 4, QUAD_I, 6, subFirst, &mSkin, 1);
    meshFar = bt_mesh_create(FAR_V, 4, QUAD_I, 6, subFirst, &mSkin, 1);
    if (texOpaque.id == 0 || texAlpha.id == 0 || texFog.id == 0 ||
        texBlend.id == 0 || texIdx.id == 0 || texPal.id == 0 ||
        meshAlpha.id == 0 || meshFog.id == 0 || meshSkin.id == 0 ||
        meshDead.id == 0 || meshFoldGreen.id == 0 || meshFoldRed.id == 0 ||
        meshNear.id == 0 || meshFar.id == 0 ||
        mAlpha.id == 0 || mFog.id == 0 || mSkin.id == 0) {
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
    /* DEC-130: per-axis sampler wrap (WRAPT_V). */
    bt_draw_mesh_checked(meshWrapT, 0, NULL, NULL, 0, WHITE, WHITE);
    /* DEC-54: bilinear texel centres on whole S/T (HALF_V, HALF_POINT_V). */
    bt_draw_mesh_checked(meshHalf, 0, NULL, NULL, 0, WHITE, WHITE);
    bt_draw_mesh_checked(meshHalfPoint, 0, NULL, NULL, 0, WHITE, WHITE);

    /* 7 and 8: the material-quad path treats the uv span as raw N64 S10.5 and
     * multiplies it by 32 (applyUniforms quad branch: vs_b = uvScale/32, and
     * bt_draw_material_quad sets uvScale = (s1 - s0) * 32), so the spans here
     * are the wanted texel spans divided by 32.
     * 7: uv 0..3 over an 8-tile wrap: pixels past uv = 1 leave the tile and
     *    must show WRAPPED texels, not the clamped edge texel.
     * 8: uv 0..1 over 4 texels: at x = 159 uv is exactly 0.25, i.e. texel
     *    coordinate 1.0, half way between index texel 0 (palette 0, black)
     *    and index texel 1 (palette 1, white), so only a filtered palette
     *    lookup gives ~127.5; nearest reads texel 1 (white). */
    bt_draw_material_quad(mCiWrap, 8, 200, 60, 32, 0.0f, 0.0f,
                          3.0f / 32.0f, 1.0f / 32.0f, WHITE);
    bt_draw_material_quad(mCiBlend, 144, 200, 62, 32, 0.0f, 0.0f,
                          1.0f / 32.0f, 1.0f / 32.0f, WHITE);
    /* DEC-130 probe: a material quad carries the draw's PRIM and ENV. The
     * base combiner is lerp(PRIM, TEXEL0, ENV); with ENV black it gives PRIM,
     * so the quad shows the gold PRIM only when the colours reach the shader
     * (white PRIM/ENV, the old fixed values, would show the texture). */
    bt_draw_material_quad_pe(mCiWrap, 240, 200, 40, 32, 0.0f, 0.0f,
                             1.0f / 32.0f, 1.0f / 32.0f, WHITE,
                             (const uint8_t[]){200, 150, 40, 255},
                             (const uint8_t[]){0, 0, 0, 255});
    /* DEC-125 depth-fold probe (region x 216..304, y 8..68, both quads at clip
     * z = 1 = ndc far plane, zTest/zWrite on via mSkin):
     *   green first with the viewport-z fold (s2 = 0.9980469, t2m1 = -0.0019531
     *   = side A's vscale[2]/vtrans[2] = 511): its fragment depth is 0.998 and
     *   the depth buffer becomes 0.998, not the 1.0 clear.
     *   red second with the identity (no fold): its fragment depth is 1.0, so
     *   the LEQUAL test passes only when the buffer still holds the 1.0 clear -
     *   i.e. red shows if and only if the fold was NOT applied. The check wants
     *   green. */
    bt_depth_uniform(0.9980469f, -0.0019531f, 0.0f, 0);
    bt_draw_mesh_checked(meshFoldGreen, 0, NULL, NULL, 0, WHITE, WHITE);
    bt_depth_uniform(1.0f, 0.0f, 0.0f, 0);
    bt_draw_mesh_checked(meshFoldRed, 0, NULL, NULL, 0, WHITE, WHITE);
    /* DEC-130: near quad (z = -2) drawn, far quad (z = +2) clipped. */
    bt_draw_mesh_checked(meshNear, 0, NULL, NULL, 0, WHITE, WHITE);
    bt_draw_mesh_checked(meshFar, 0, NULL, NULL, 0, WHITE, WHITE);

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
    /* 2: CI4 16x4: left 8 texels palette entry 5 (82,165,49). The right half
     *    is a per-texel index 5/9 CHECKERBOARD (the comment in the fixture says
     *    "index 9", but 0x59 packs nibbles 5 and 9 alternately), so under
     *    DEC-124 part 2 the sample at (120,38) is 0.633 of entry 9 (blue) +
     *    0.367 of entry 5 (green) = (30,61,179), not the pure entry-9 colour. */
    expect("CI4 quad + palette, left", 90, 38, 82, 165, 49, 255);
    expect("CI4 quad + palette, right", 120, 38, 30, 61, 179, 255);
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
    /* 7: DEC-124 part 1 - the CI index stream wrapped past the tile (wrapped
     *    index 0 = black) instead of clamping to the edge texel 7 (white). */
    expect("CI4 wrap past tile edge", 29, 216, 0, 0, 0, 255);
    /* 8: DEC-124 part 2 - the CI lookup filtered the two palette colours half
     *    way between index texel 0 (black) and 1 (white): 127.5, +/-2. */
    expect("CI4 blend at texel boundary", 159, 216, 127, 127, 127, 255);
    /* DEC-125: the fold probe. Green (drawn first, folded depth 0.998) must
     * still hold the pixel against the later red drawn at identity depth 1.0;
     * without the fold the red LEQUAL test would pass on the 1.0 clear. */
    expect("depth fold hides far draw", 250, 18, 0, 255, 0, 255);
    expect("depth fold hides far draw 2", 260, 58, 0, 255, 0, 255);
    /* DEC-130: no near clipping (F3DEX2.NoN), but the far plane clips. */
    expect("in front of near plane still drawn", 38, 100, 0, 0, 255, 255);
    expect("past far plane clipped", 106, 100, BG[0], BG[1], BG[2], BG[3]);
    /* DEC-130: TEXRECT quads take PRIM/ENV from the draw. */
    expect("material quad uses PRIM/ENV", 260, 216, 200, 150, 40, 255);
    /* DEC-130: S clamps but T repeats: T = -4 texels wraps to row 12. */
    expect("mesh T repeats while S clamps", 280, 166, 0, 255, 0, 255);
    /* DEC-54: S = 0.5 at pixel 160 blends texels 0 and 1 (GLideN64); S = 1.5
     * at pixel 161 is texel 1 against the clamped texel 1. */
    expect("bilinear tri: texel centre on S=0", 160, 94, 127, 127, 127, 255);
    expect("bilinear tri: S=1.5 is texel 1", 161, 94, 255, 255, 255, 255);
    expect("point tri: S=0.5 is texel 0", 180, 94, 0, 0, 0, 255);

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

    /* DEC-130: offscreen readback, the path the browser now shares. A target
     * keeps its read framebuffer between reads, so a second read must see the
     * second fill, and a target made after the first is destroyed (another size)
     * must read its own image, not the old framebuffer. */
    {
        static const uint8_t RED[4] = { 255, 0, 0, 255 };
        static const uint8_t BLUE[4] = { 0, 0, 255, 255 };
        static const uint8_t GREEN[4] = { 0, 255, 0, 255 };
        struct { int w, h; const uint8_t *c; int recreate; } steps[3] = {
            { 32, 16, RED, 1 }, { 32, 16, BLUE, 0 }, { 24, 40, GREEN, 1 },
        };
        uint8_t *rb = (uint8_t *)malloc((size_t)24 * 40 * 4);
        BtTarget tgt = { 0 };
        int s;
        for (s = 0; rb && s < 3; s++) {
            int w = steps[s].w, h = steps[s].h, rc, bad = 0, k;
            if (steps[s].recreate) {
                if (tgt.id) bt_target_destroy(tgt);
                tgt = bt_target_create(w, h, 1);
            }
            bt_frame_begin(SCENE_W, SCENE_H, 0);
            bt_target_bind(tgt);
            bt_draw_fill(0, 0, w, h, steps[s].c);
            bt_frame_flush();
            rc = tgt.id ? bt_target_read_rgba8(tgt, rb, w, h) : -9;
            bt_target_bind((BtTarget){ 0 });
            bt_frame_end();
            for (k = 0; rc == 0 && k < w * h; k++)
                if (memcmp(rb + (size_t)k * 4, steps[s].c, 4) != 0) { bad++; }
            printf("readback step %d (%dx%d): rc=%d mismatched=%d first=%u,%u,%u,%u %s\n",
                   s, w, h, rc, bad, rb[0], rb[1], rb[2], rb[3],
                   (rc == 0 && bad == 0) ? "PASS" : "FAIL");
            if (rc != 0 || bad != 0) g_failures++;
        }
        if (tgt.id) bt_target_destroy(tgt);
        if (!rb) g_failures++;
        free(rb);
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
