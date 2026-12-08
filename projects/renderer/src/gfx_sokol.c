/*
 * gfx_sokol.c: the bt_gfx backend on sokol_gfx (task T6).
 *
 * Design notes:
 *  - One uber-shader (shaders/uber.glsl) covers the 8 model combiners of
 *    RENDERER-PLAN.md section 4.1 (named BtCombiner values) and BT_CC_CUSTOM
 *    (raw G_SETCOMBINE words decoded on the CPU into canonical mux sources).
 *  - This sokol version has no sg_update_buffer: per-frame dynamic geometry
 *    (2D quads) is staged on the CPU during the frame and uploaded once per
 *    frame in bt_frame_end() with sg_write_buffer_transient, which may only be
 *    called before the buffer is bound in that frame. Draw calls therefore
 *    only *record* commands; bt_frame_end() writes the pool, opens the pass,
 *    replays the commands, closes the pass and sg_commit()s.
 *  - sokol requires an open pass for draws, and bt_clear() may be called
 *    after bt_frame_begin(), so the pass opens lazily at flush time.
 *  - Handle 0 ("screen") maps to an implicit offscreen colour+depth image
 *    (the native test renders headless; there is no swapchain).
 *  - Invalid handles are ignored and logged exactly once per kind.
 *
 * Vertex layout (BtVertex, 16 bytes): pos int16[3] + bone u8 + pad u8 read as
 * one short4 at offset 0 (low byte of w = bone), uv int16[2] at offset 8
 * (N64 S10.5 texel units, normalised against the texture size on the CPU),
 * rgbaOrNormal u8[4] at offset 12 as UBYTE4N.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <math.h>

#include "bt_gfx.h"
#include "bt_frame.h"

#include "sokol_gl_backend.h"
#include "sokol_gfx.h"
#include "sokol_log.h"
#define SOKOL_SHDC_IMPL
#include "uber_shader.h"

#include "gl_readback.h"

#ifdef __EMSCRIPTEN__
#include <emscripten/html5.h>
#include <GLES3/gl3.h>   /* glEnable: sokol_gfx.h declares GL only in its
                          * implementation file */
#endif

/* Fail the build early if BtVertex stops matching the shader's expectations. */
typedef char bt_vertex_is_16_bytes[(sizeof(BtVertex) == 16) ? 1 : -1];

#define BT_MAX_TEX    512   /* T7: a CI texture takes two slots (image + palette) */
#define BT_MAX_MAT    512
#define BT_MAX_MESH   256
#define BT_MAX_TGT    16
#define BT_MAX_BONES  64
#define BT_MAX_CMDS   8192  /* T7: one draw per material group; big levels have ~7800 */
#define BT_DYN_BYTES  (64 * 1024)   /* staged quad vertex bytes, per frame */
#define BT_DYN_IBYTES (64 * 1024)   /* staged quad index bytes, per frame */
#define BT_MAX_PIPS   96

/* ------------------------------------------------------------------ log --- */

static BtLogFn g_logFn;

void bt_log_set_callback(BtLogFn fn) {
    g_logFn = fn;
}

static void btlog(const char *fmt, ...) {
    char buf[512];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    if (g_logFn) {
        g_logFn(buf);
    } else {
        fprintf(stderr, "%s\n", buf);
    }
}

/* ------------------------------------------------------------ DEC-117 phase --- */
/* The end-frame phase hook (bt_frame.h): a null-safe sink for bt_phase, so the
 * harness can watch the exact call bt_frame_end_frame is inside. In this file
 * (part of btgfx, which every consumer links) rather than frame.c, so the EGL
 * tests and tools that link only btgfx still resolve it. */
static BtPhaseHook g_phaseHook;

void bt_frame_set_phase_hook(BtPhaseHook h) {
    g_phaseHook = h;
}

void bt_phase(int code, uint32_t arg) {
    if (g_phaseHook) {
        g_phaseHook(code, arg);
    }
}

const char *bt_phase_name(int code) {
    switch (code) {
    case BT_PHASE_END_FRAME_BEGIN:   return "END_FRAME_BEGIN";
    case BT_PHASE_GEOM_END_BEGIN:    return "GEOM_END_BEGIN";
    case BT_PHASE_GEOM_END_END:      return "GEOM_END_END";
    case BT_PHASE_FLUSH_TASK_BEGIN:  return "FLUSH_TASK_BEGIN";
    case BT_PHASE_FLUSH_TASK_END:    return "FLUSH_TASK_END";
    case BT_PHASE_RDP_PRESENT_BEGIN: return "RDP_PRESENT_BEGIN";
    case BT_PHASE_TARGET_PRESENT:    return "TARGET_PRESENT";
    case BT_PHASE_FRAME_FLUSH_BEGIN: return "FRAME_FLUSH_BEGIN";
    case BT_PHASE_FRAME_FLUSH_END:   return "FRAME_FLUSH_END";
    case BT_PHASE_FLUSHQ_BEGIN:      return "FLUSHQ_BEGIN";
    case BT_PHASE_FLUSHQ_WRITE_V:    return "FLUSHQ_WRITE_V";
    case BT_PHASE_FLUSHQ_WRITE_I:    return "FLUSHQ_WRITE_I";
    case BT_PHASE_FLUSHQ_REPLAY:     return "FLUSHQ_REPLAY";
    case BT_PHASE_FLUSHQ_END:        return "FLUSHQ_END";
    case BT_PHASE_FRAME_END_END:     return "FRAME_END_END";
    case BT_PHASE_END_FRAME_END:     return "END_FRAME_END";
    case BT_PHASE_REPLAY_CMD:        return "REPLAY_CMD";
    case BT_PHASE_SG_BEGIN_PASS:     return "SG_BEGIN_PASS";
    case BT_PHASE_SG_BEGIN_PASS_OK:  return "SG_BEGIN_PASS_OK";
    case BT_PHASE_SG_APPLY:          return "SG_APPLY";
    case BT_PHASE_SG_APPLY_OK:       return "SG_APPLY_OK";
    case BT_PHASE_SG_DRAW:           return "SG_DRAW";
    case BT_PHASE_SG_DRAW_OK:        return "SG_DRAW_OK";
    case BT_PHASE_SG_END_PASS:       return "SG_END_PASS";
    case BT_PHASE_SG_END_PASS_OK:    return "SG_END_PASS_OK";
    case BT_PHASE_SG_COMMIT:         return "SG_COMMIT";
    case BT_PHASE_SG_COMMIT_OK:      return "SG_COMMIT_OK";
    case BT_PHASE_SG_UPDATE:         return "SG_UPDATE";
    case BT_PHASE_SG_UPDATE_OK:      return "SG_UPDATE_OK";
    case BT_PHASE_GL_READ_BEGIN:     return "GL_READ_BEGIN";
    case BT_PHASE_GL_READ_END:       return "GL_READ_END";
    default:                         return "BT_PHASE_?";
    }
}

/* DEC-117: report before AND after one sg_* call through a single expression,
 * so the result can be used directly (the phases are consumed as rvalues). A
 * stall between the two calls names the exact sg_* call the main thread is
 * inside: if the hook never reports X_OK, the hang is in X itself. */
#define BT_PHASE_CALL(begin, end, expr) \
    (bt_phase(begin, 0), (expr), bt_phase(end, 0))

/* ------------------------------------------------------------- resources --- */

typedef struct {
    sg_image img;
    sg_view view;
    int w, h;
    BtTexFormat fmt;
    int alive;
} TexSlot;

typedef struct {
    BtMaterialDesc desc;
    int alive;
} MatSlot;

typedef struct {
    sg_buffer vbuf;
    sg_buffer ibuf;
    int *subFirst;          /* nsub+1 entries: index ranges into ibuf */
    uint32_t *subMat;       /* material slot ids (0 = use inline default) */
    int nsub;
    int alive;
} MeshSlot;

typedef struct {
    BtGlTarget t;
    int hasDepth;
    int alive;
} TgtSlot;

typedef struct {
    BtBlend blend;
    int zTest, zWrite;      /* cull: 0 none, 1 front, 2 back (guess, see report) */
    int cull;
    int decal;              /* 1 = ZMODE_DEC: polygon offset, depth test LEQUAL */
    int zLess;              /* DEC-129: 1 = depth test LESS (ZMODE_OPA/XLU) */
} PipKey;

/* ------------------------------------------------------------ frame state --- */

typedef struct {
    int isQuad;                  /* 1 = 2D quad/fill, 0 = mesh submesh */
    int kind;                    /* DEC-95: 0 draw, 1 clear, 2 fill, 3 texrect */
    int seq;                     /* DEC-95: submission order, for the cmd trace */
    int inlineMat;               /* 1 = mdesc came from bt_draw_mesh_override */
    uint32_t mesh;               /* mesh slot id (quads: 0) */
    int submesh;
    float model[16];
    int nBones;
    float bones[BT_MAX_BONES][16];
    uint32_t prim, env;          /* packed RGBA8, byte 0 = R */
    uint32_t shade;              /* vertex colour of quad geometry */
    int frameFog;
    float frameFogMul, frameFogOff;
    uint8_t frameFogColor[4];
    uint32_t mat;                /* material slot id; 0 = inline or default */
    BtMaterialDesc mdesc;        /* inline material (quads, overrides) */
    float quadX, quadY, quadW, quadH;
    uint32_t targetId;           /* target bound when the command was recorded */
    int scissorOn, scissorX, scissorY, scissorW, scissorH;
    int scissorRefW, scissorRefH;
    float depth[4];            /* DEC-125: viewport-z fold (2s, 2t-1, primDepth, zsrc) */
    uint32_t quadVOff, quadIOff; /* assigned at flush time */
} DrawCmd;

typedef struct {
    int inited;

    TexSlot tex[BT_MAX_TEX];
    MatSlot mat[BT_MAX_MAT];
    MeshSlot mesh[BT_MAX_MESH];
    TgtSlot tgt[BT_MAX_TGT];
    int nTex, nMat, nMesh, nTgt;

    sg_shader shd;
    sg_pipeline pips[BT_MAX_PIPS];
    PipKey pipKeys[BT_MAX_PIPS];
    int nPips;

    sg_buffer dynVbuf, dynIbuf;  /* write-transient pool */
    uint8_t *dynCpu;             /* vertex bytes + index bytes staging */
    uint32_t dynVOff, dynIOff;   /* staged bytes this frame */

    sg_view whiteView;           /* 1x1 white fallback for untextured draws */

    int frameOpen, passOpen;
    BtGlTarget *boundTarget;     /* NULL = implicit screen target */
    BtGlTarget screen;
    int present;                 /* T7 web: draw the screen target to the canvas */
    int frameW, frameH;
    float viewProj[16];
    float perspNorm;
    uint32_t fogRGBA;
    int fogOn;
    float fogNear, fogFar;
    uint32_t clearRGBA;
    int clearColor, clearDepth;
    int viewportX, viewportY, viewportW, viewportH;
    int scissorOn, scissorX, scissorY, scissorW, scissorH;
    int scissorRefW, scissorRefH;

    DrawCmd *cmds;
    int nCmds;
    int cmdSeq;                 /* DEC-95: submission counter for the cmd trace */
    int traceOn;                /* DEC-95: BT_GFX_TRACE dumps the replay order */

    /* DEC-124: smpPoint is the palette lookup (nearest, clamp). A CI index
     * texture needs the same nearest filtering but the tile's wrap mode, per
     * axis, so smpPointWrap[wrapS][wrapT] holds one nearest sampler for each
     * of the 9 wrap pairs; sampling an index stream with the clamped one
     * collapsed a triangle whose ST left the tile to its edge row
     * (cap_1134 seq 1872, T = 73.5..88 on a 64-row texture). */
    sg_sampler smpRepeat, smpMirror, smpClamp, smpPoint;
    sg_sampler smpPointWrap[3][3];   /* indexed by BtWrap: repeat, mirror, clamp */
    /* DEC-130: the filtered sampler per wrap pair too. A mesh picked one
     * linear sampler from wrapS and used it for both axes, so a tile that
     * clamps S and repeats T clamped T as well: the intro rain (cms=2, cmt=0,
     * T = -29.5..-13.6 texels) read row 0, whose alpha is 0, and vanished. */
    sg_sampler smpLinearWrap[3][3];

    sg_pipeline presentPip;      /* T7 web: canvas blit, built on first use */
    sg_buffer presentVb, presentIb;

    int loggedBadMesh, loggedBadTex, loggedBadMat, loggedBadTgt;
    int loggedZeroMesh, loggedDeadMesh;   /* draw: count each kind of bad handle once */

    /* DEC-100: internal resolution scale (1..3). The frame path works in N64
     * pixels; every target, the viewport and the scissor are s times larger, so
     * NDC geometry computed from N64 coordinates lands on the physical target
     * through the scaled viewport. */
    int ndcScale;

    /* DEC-125: the viewport-z depth fold for the NEXT recorded draw, captured
     * into each DrawCmd by drawMeshCommon. Identity (1,0,...) until
     * bt_depth_uniform says otherwise, so recorded quads/fills and frames with
     * no viewport keep gl_Position = clip (the pre-fold behaviour). */
    float depth[4];
} BtState;

static BtState G;

/* T7 web: defined with the replay helpers below. */
static void applyUniforms(const DrawCmd *c, const BtMaterialDesc *m);

/* ------------------------------------------------------------- utilities --- */

static uint32_t packRGBA(const uint8_t *c) {
    return (uint32_t)c[0] | ((uint32_t)c[1] << 8) | ((uint32_t)c[2] << 16) |
           ((uint32_t)c[3] << 24);
}

static void identity(float m[16]) {
    memset(m, 0, 16 * sizeof(float));
    m[0] = m[5] = m[10] = m[15] = 1.0f;
}

/* DEC-100: internal resolution scale, 1..3. */
#define BT_MAX_SCALE 3

static int clamp_scale(int s) {
    if (s < 1) return 1;
    return s > BT_MAX_SCALE ? BT_MAX_SCALE : s;
}

int bt_gfx_set_scale(int s) {
    G.ndcScale = clamp_scale(s);
    return G.ndcScale;
}

int bt_gfx_scale(void) {
    return G.ndcScale > 0 ? G.ndcScale : 1;
}

/* ---------------------------------------------------------- combiner pack --- */

/*
 * Decode raw G_SETCOMBINE word pairs into the shader's canonical mux sources.
 * Field layout from gbi.h GCCc0w0/GCCc0w1/GCCc1w0/GCCc1w1 macros; the per-field
 * aliasing from GLideN64 Combiner.cpp (saRGBExpanded, sbRGBExpanded,
 * mRGBExpanded, aRGBExpanded, saAExpanded, sbAExpanded, mAExpanded,
 * aAExpanded). Verified against all 8 rows of RENDERER-PLAN.md 4.1.
 *
 *   m0 (w0 low 24): saRGB0[23:20] mRGB0[19:15] saA0[14:12] mA0[11:9]
 *                   saRGB1[8:5]  mRGB1[4:0]
 *   m1 (w1):        sbRGB0[31:28] aRGB0[17:15] sbA0[14:12] aA0[11:9]
 *                   sbRGB1[27:24] saA1[23:21] mA1[20:18] aRGB1[8:6]
 *                   sbA1[5:3]     aA1[2:0]
 */
#define SRC_ZERO        0
#define SRC_ONE         1
#define SRC_TEXEL0      2
#define SRC_TEXEL1      3
#define SRC_PRIM        4
#define SRC_SHADE       5
#define SRC_ENV         6
#define SRC_TEXEL0_A    7
#define SRC_TEXEL1_A    8
#define SRC_PRIM_A      9
#define SRC_SHADE_A    10
#define SRC_ENV_A      11
#define SRC_LOD_FRAC   12
#define SRC_COMBINED   13
#define SRC_PRIM_LOD   14
#define SRC_COMBINED_A 15

static int rgbField4(int v, int isB) {        /* saRGB/sbRGB: 4 bits */
    switch (v) {
        case 0: return SRC_COMBINED;
        case 1: return SRC_TEXEL0;
        case 2: return SRC_TEXEL1;
        case 3: return SRC_PRIM;
        case 4: return SRC_SHADE;
        case 5: return SRC_ENV;
        case 6: return isB ? SRC_ZERO /*CENTER approximated as 0*/ : SRC_ONE;
        case 7: return SRC_ZERO;              /* NOISE / K4 -> 0 */
        default: return SRC_ZERO;             /* 8..15 = ZERO */
    }
}

static int rgbFieldM(int v) {                /* mRGB: 5 bits */
    switch (v) {
        case 0: return SRC_COMBINED;
        case 1: return SRC_TEXEL0;
        case 2: return SRC_TEXEL1;
        case 3: return SRC_PRIM;
        case 4: return SRC_SHADE;
        case 5: return SRC_ENV;
        case 6: return SRC_ONE;               /* SCALE */
        case 7: return SRC_COMBINED_A;
        case 8: return SRC_TEXEL0_A;
        case 9: return SRC_TEXEL1_A;
        case 10: return SRC_PRIM_A;
        case 11: return SRC_SHADE_A;
        case 12: return SRC_ENV_A;
        case 13: return SRC_LOD_FRAC;
        case 14: return SRC_PRIM_LOD;
        case 15: return SRC_ZERO;             /* K5 -> 0 */
        default: return SRC_ZERO;             /* 16..31 = ZERO */
    }
}

static int rgbFieldA(int v) {                /* aRGB: 3 bits */
    switch (v) {
        case 0: return SRC_COMBINED;
        case 1: return SRC_TEXEL0;
        case 2: return SRC_TEXEL1;
        case 3: return SRC_PRIM;
        case 4: return SRC_SHADE;
        case 5: return SRC_ENV;
        case 6: return SRC_ONE;
        default: return SRC_ZERO;
    }
}

static int alphaFieldS(int v) {              /* saA/sbA: 3 bits */
    switch (v) {
        case 0: return SRC_COMBINED_A;
        case 1: return SRC_TEXEL0_A;
        case 2: return SRC_TEXEL1_A;
        case 3: return SRC_PRIM_A;
        case 4: return SRC_SHADE_A;
        case 5: return SRC_ENV_A;
        case 6: return SRC_ONE;
        default: return SRC_ZERO;
    }
}

static int alphaFieldA(int v) {              /* aA: 3 bits, 0 = COMBINED */
    if (v == 0) {
        return SRC_COMBINED_A;
    }
    return alphaFieldS(v);
}

static int alphaFieldM(int v) {              /* mA: 3 bits, 0 = LOD_FRAC */
    switch (v) {
        case 0: return SRC_LOD_FRAC;
        case 1: return SRC_TEXEL0_A;
        case 2: return SRC_TEXEL1_A;
        case 3: return SRC_PRIM_A;
        case 4: return SRC_SHADE_A;
        case 5: return SRC_ENV_A;
        case 6: return SRC_PRIM_LOD;
        default: return SRC_ZERO;
    }
}

static float pack2(int lo, int hi) {
    return (float)(lo + hi * 64);
}

/*
 * Fill the fs_params floats for one draw. Custom fields are packed two per
 * float (lo + hi*64) into fs_a.w, fs_b.x..w, fs_c.x..z, exactly where
 * shaders/uber.glsl reads them. Flags (fs_a.z): 1 = CI palette lookup,
 * 2 = fog, 4 = run cycle 2 (BT_CC_CUSTOM only), 8 = RDP G_TF_POINT, so a CI
 * draw reads a single index instead of filtering four palette colours.
 */
static int texWidthOf(uint32_t id);
static int texHeightOf(uint32_t id);

static void buildFsParams(const DrawCmd *c, const BtMaterialDesc *m, float *fs) {
    int i;
    float *prim = &fs[0];
    float *env = &fs[4];
    float *fsa = &fs[8];
    float *fsb = &fs[12];
    float *fsc = &fs[16];
    float *fog = &fs[20];
    float *fnf = &fs[24];
    float *f3fog = &fs[28];

    prim[0] = (float)((c->prim >> 0) & 0xFF) * (1.0f / 255.0f);
    prim[1] = (float)((c->prim >> 8) & 0xFF) * (1.0f / 255.0f);
    prim[2] = (float)((c->prim >> 16) & 0xFF) * (1.0f / 255.0f);
    prim[3] = (float)((c->prim >> 24) & 0xFF) * (1.0f / 255.0f);
    env[0] = (float)((c->env >> 0) & 0xFF) * (1.0f / 255.0f);
    env[1] = (float)((c->env >> 8) & 0xFF) * (1.0f / 255.0f);
    env[2] = (float)((c->env >> 16) & 0xFF) * (1.0f / 255.0f);
    env[3] = (float)((c->env >> 24) & 0xFF) * (1.0f / 255.0f);

    fsa[0] = (float)m->combiner;
    fsa[1] = (float)m->alphaRef;
    fsa[2] = 0.0f;
    if (m->palette.id != 0) {
        fsa[2] += 1.0f;
    }
    if (m->fog && G.fogOn) {
        fsa[2] += 2.0f;
    }
    /* DEC-124 part 2: flag bit 8 = this draw asked for G_TF_POINT (material.c
     * records otherModeH bits 12-13), so its CI lookup stays nearest instead
     * of filtering four palette colours. */
    if (m->pointFilter) {
        fsa[2] += 8.0f;
    }
    fsa[3] = 0.0f;
    fsb[0] = fsb[1] = fsb[2] = fsb[3] = 0.0f;
    fsc[0] = fsc[1] = fsc[2] = 0.0f;

    if (m->combiner == BT_CC_CUSTOM) {
        uint32_t m0 = m->combineWords[0] & 0x00FFFFFFu;
        uint32_t m1 = m->combineWords[1];
        int f[16];
        int cyc2id;

        f[0] = rgbField4((int)((m0 >> 20) & 0xF), 0);
        f[1] = rgbField4((int)((m1 >> 28) & 0xF), 1);
        f[2] = rgbFieldM((int)((m0 >> 15) & 0x1F));
        f[3] = rgbFieldA((int)((m1 >> 15) & 0x7));
        f[4] = alphaFieldS((int)((m0 >> 12) & 0x7));
        f[5] = alphaFieldS((int)((m1 >> 12) & 0x7));
        f[6] = alphaFieldM((int)((m0 >> 9) & 0x7));
        f[7] = alphaFieldA((int)((m1 >> 9) & 0x7));
        f[8] = rgbField4((int)((m0 >> 5) & 0xF), 0);
        f[9] = rgbField4((int)((m1 >> 24) & 0xF), 1);
        f[10] = rgbFieldM((int)(m0 & 0x1F));
        f[11] = rgbFieldA((int)((m1 >> 6) & 0x7));
        f[12] = alphaFieldS((int)((m1 >> 21) & 0x7));
        f[13] = alphaFieldS((int)((m1 >> 3) & 0x7));
        f[14] = alphaFieldM((int)((m1 >> 18) & 0x7));
        f[15] = alphaFieldA((int)(m1 & 0x7));

        fsa[3] = pack2(f[0], f[1]);
        fsb[0] = pack2(f[2], f[3]);
        fsb[1] = pack2(f[4], f[5]);
        fsb[2] = pack2(f[6], f[7]);
        fsb[3] = pack2(f[8], f[9]);
        fsc[0] = pack2(f[10], f[11]);
        fsc[1] = pack2(f[12], f[13]);
        fsc[2] = pack2(f[14], f[15]);

        /* flag bit 4 = run cycle 2, unless it is exactly the identity
         * (COMBINED - 0) * 1 + COMBINED for colour and alpha alike. */
        cyc2id = (f[8] == SRC_COMBINED && f[9] == SRC_ZERO &&
                  f[10] == SRC_ONE && f[11] == SRC_COMBINED &&
                  f[12] == SRC_COMBINED_A && f[13] == SRC_ZERO &&
                  f[14] == SRC_ONE && f[15] == SRC_COMBINED_A);
        if (!cyc2id) {
            fsa[2] += 4.0f;
        }
    }

    fog[0] = (float)((G.fogRGBA >> 0) & 0xFF) * (1.0f / 255.0f);
    fog[1] = (float)((G.fogRGBA >> 8) & 0xFF) * (1.0f / 255.0f);
    fog[2] = (float)((G.fogRGBA >> 16) & 0xFF) * (1.0f / 255.0f);
    fog[3] = G.fogOn ? 1.0f : 0.0f;
    fnf[0] = G.fogNear;
    fnf[1] = G.fogFar;
    f3fog[0] = (float)c->frameFogColor[0] * (1.0f / 255.0f);
    f3fog[1] = (float)c->frameFogColor[1] * (1.0f / 255.0f);
    f3fog[2] = (float)c->frameFogColor[2] * (1.0f / 255.0f);
    f3fog[3] = c->frameFog ? 1.0f : 0.0f;
    for (i = 26; i < 28; i++) {
        fs[i] = 0.0f;
    }
    /* DEC-124: the tile window in TEXELS (fs_d), per-axis clamp/mirror flags
     * (fs_e), the mask (fs_f.xy) and k = 1 / tileSize (fs_f.zw). The shader
     * divides v_uv by k to get an image texel, maps it, and multiplies back.
     *
     * The unit matters. v_uv = rawST/32 * uvScale / tileSize (applyUniforms),
     * so v_uv * tileSize = rawST/32 * uvScale: the S/T the RDP actually
     * compares against the tile window, which is why k is 1/tileSize and not
     * uvScale/tileSize. Dividing by uvScale/tileSize instead recovers the raw
     * ST, which is 1/uvScale (2x here, every model sets 0x8000) too large for
     * the window: the clamp then lands halfway across the image and the A6
     * cull/matching median went 17.52 -> 29.09. */
    {
        float tw = (float)((m->texSizeN64[0] > 0) ? m->texSizeN64[0]
                                                  : (int)texWidthOf(m->tex0.id));
        float th = (float)((m->texSizeN64[1] > 0) ? m->texSizeN64[1]
                                                  : (int)texHeightOf(m->tex0.id));
        float kx, ky;

        if (tw < 1.0f) tw = 1.0f;
        if (th < 1.0f) th = 1.0f;
        /* DEC-54: a bilinear triangle's texel centres sit on whole S/T, as in
         * GLideN64's Accurate textureEngine0/1 (glsl_CombinerProgramBuilder-
         * Accurate.cpp:1142-1150: intPart = floor(st - uls), the fraction
         * st - intPart weights texel intPart against intPart + 1, each read
         * at its centre, :659-662), evaluated at the GL fragment centre (no
         * vertex offset above native resolution,
         * glsl_CombinerProgramUniformFactoryAccurate.cpp:32; uBilinearOffset
         * cancels with hdRatio 1, :242 / :1143). GL_LINEAR puts texel n's
         * centre at n + 0.5, so the same ST showed every textured triangle
         * half a texel ahead of side A. fogNF.zw (fs[26], fs[27]) shifts the
         * sample by that half texel, in uv units (uv = texel / tw). A
         * G_TF_POINT draw reads texel floor(st) on both sides, and a TEXRECT
         * quad already matches (GLideN64 moves bilinear rects back by -0.5,
         * UniformFactoryAccurate.cpp:53-55 with Config.cpp:81
         * nativeResFactor = 0), so neither shifts. */
        if (!c->isQuad && !m->pointFilter) {
            fs[26] = 0.5f / tw;
            fs[27] = 0.5f / th;
        }
        kx = 1.0f / tw;
        ky = 1.0f / th;
        if (kx < 1e-6f) kx = 1e-6f;
        if (ky < 1e-6f) ky = 1e-6f;
        fs[32] = m->texWindow[0];           /* lo S (texels) */
        fs[33] = m->texWindow[1];           /* lo T */
        fs[34] = m->texWindow[2];           /* hi S */
        fs[35] = m->texWindow[3];           /* hi T */
        fs[36] = (float)m->uvClamp[0];
        fs[37] = (float)m->uvClamp[1];
        fs[38] = (float)m->uvMirror[0];
        fs[39] = (float)m->uvMirror[1];
        fs[40] = (float)m->uvMask[0];
        fs[41] = (float)m->uvMask[1];
        fs[42] = kx;
        fs[43] = ky;
        /* A 2D quad (TEXRECT) already spans the whole texture and GLideN64
         * does not apply the triangle path's clamp/mask there
         * (glsl_CombinerProgramBuilder*: the rect shader has no
         * clampWrapMirror); leave its uv untouched. */
        if (c->isQuad) {
            fs[36] = fs[37] = 0.0f;
            fs[38] = fs[39] = 0.0f;
            fs[40] = fs[41] = -1.0f;
            fs[42] = fs[43] = 1.0f;
        }
        /* DEC-132: the TEXEL1 tile's own mapping (fs_g, fs_h, fs_i; see
         * BtMaterialDesc.tex1Scale). Flag 16 tells the shader tex1 is a tile
         * of its own; without it t1 samples tex0's uv as before. */
        if (m->tex1.id != 0 && m->tex1Size[0] > 0 && m->tex1Size[1] > 0) {
            fsa[2] += 16.0f;
            fs[44] = m->tex1Scale[0];
            fs[45] = m->tex1Scale[1];
            fs[46] = m->tex1Offset[0];
            fs[47] = m->tex1Offset[1];
            fs[48] = (float)m->tex1Size[0];
            fs[49] = (float)m->tex1Size[1];
            fs[50] = (float)m->tex1Mask[0];
            fs[51] = (float)m->tex1Mask[1];
            fs[52] = (float)m->tex1Clamp[0];
            fs[53] = (float)m->tex1Clamp[1];
            fs[54] = (float)m->tex1Mirror[0];
            fs[55] = (float)m->tex1Mirror[1];
            /* DEC-132 LOD (fs_j): tile-0 size (v_uv * size = texel S/T), the
             * render scale (dFdx runs per output pixel and one N64 pixel
             * spans `scale` of them, so dFdx * scale is texels per N64
             * pixel, as GLideN64's uScreenScale factor gives), uMaxTile.
             * Flags 32 = LOD fraction, 64 = G_TL_LOD tile selection. */
            if (m->tex1Lod) {
                float tw = (float)((m->texSizeN64[0] > 0) ? m->texSizeN64[0]
                                                          : (int)texWidthOf(m->tex0.id));
                float th = (float)((m->texSizeN64[1] > 0) ? m->texSizeN64[1]
                                                          : (int)texHeightOf(m->tex0.id));
                fsa[2] += 32.0f;
                if (m->tex1TileLod) {
                    fsa[2] += 64.0f;
                }
                fs[56] = tw;
                fs[57] = th;
                fs[58] = (float)bt_gfx_scale();
                fs[59] = (float)m->tex1MaxTile;
            }
        }
        /* DEC-124: the per-axis clamp/wrap/mirror is OFF by default; set
         * BT_UV_CLAMP=1 to turn it on. It follows GLideN64's Accurate
         * clampWrapMirror exactly (tile-relative coordinate, clamp when the
         * tile has no mask, mirror mod(-x-1, size)), but it is still worse on
         * the cull/matching set: A6 17.10 off -> 17.27 on, while play and the
         * F9 Grunty-head capture improve (play 8.88 -> 8.69, F9 22.42 ->
         * 22.21). The masked tiles are the whole regression (cap_3000
         * +1.13); see the DEC-124 report. */
        if (getenv("BT_UV_CLAMP") == NULL || getenv("BT_UV_CLAMP")[0] != '1') {
            fs[36] = fs[37] = 0.0f;
            fs[38] = fs[39] = 0.0f;
            fs[40] = fs[41] = -1.0f;
            fs[42] = fs[43] = 1.0f;
        }
    }
}

/* ------------------------------------------------------------- pipelines --- */

static sg_pipeline makePipeline(const PipKey *k) {
    sg_pipeline_desc d;
    memset(&d, 0, sizeof(d));
    d.shader = G.shd;
    d.layout.attrs[ATTR_uber_a_pos] = (sg_vertex_attr_state){
        .buffer_index = 0, .offset = 0, .format = SG_VERTEXFORMAT_SHORT4 };
    d.layout.attrs[ATTR_uber_a_uv] = (sg_vertex_attr_state){
        .buffer_index = 0, .offset = 8, .format = SG_VERTEXFORMAT_SHORT2 };
    d.layout.attrs[ATTR_uber_a_rgba] = (sg_vertex_attr_state){
        .buffer_index = 0, .offset = 12, .format = SG_VERTEXFORMAT_UBYTE4N };
    d.layout.buffers[0].stride = (int)sizeof(BtVertex);
    d.layout.buffers[0].step_func = SG_VERTEXSTEP_PER_VERTEX;
    d.primitive_type = SG_PRIMITIVETYPE_TRIANGLES;
    d.index_type = SG_INDEXTYPE_UINT16;
    d.color_count = 1;
    d.colors[0].pixel_format = SG_PIXELFORMAT_RGBA8;
    d.depth.pixel_format = SG_PIXELFORMAT_DEPTH;
    d.depth.compare = !k->zTest ? SG_COMPAREFUNC_ALWAYS
                    : k->zLess ? SG_COMPAREFUNC_LESS : SG_COMPAREFUNC_LESS_EQUAL;
    d.depth.write_enabled = k->zWrite != 0;
    if (k->decal) {
        /* N64 ZMODE_DEC: test the depth buffer with LEQUAL and pull the polygon
         * toward the viewer by one depth unit so a coplanar decal wins. */
        d.depth.compare = SG_COMPAREFUNC_LESS_EQUAL;
        d.depth.bias = -1.0f;
        d.depth.bias_slope_scale = -1.0f;
    }
    d.cull_mode = (k->cull == 1) ? SG_CULLMODE_FRONT
                : (k->cull == 2) ? SG_CULLMODE_BACK : SG_CULLMODE_NONE;
    d.face_winding = SG_FACEWINDING_CCW;
    d.sample_count = 1;
    switch (k->blend) {
        case BT_BLEND_ALPHA:
            d.colors[0].blend = (sg_blend_state){
                .enabled = true,
                .src_factor_rgb = SG_BLENDFACTOR_SRC_ALPHA,
                .dst_factor_rgb = SG_BLENDFACTOR_ONE_MINUS_SRC_ALPHA,
                .src_factor_alpha = SG_BLENDFACTOR_ONE,
                .dst_factor_alpha = SG_BLENDFACTOR_ONE_MINUS_SRC_ALPHA };
            break;
        case BT_BLEND_ADD:
            d.colors[0].blend = (sg_blend_state){
                .enabled = true,
                .src_factor_rgb = SG_BLENDFACTOR_SRC_ALPHA,
                .dst_factor_rgb = SG_BLENDFACTOR_ONE,
                .src_factor_alpha = SG_BLENDFACTOR_ONE,
                .dst_factor_alpha = SG_BLENDFACTOR_ONE };
            break;
        case BT_BLEND_DECAL:
            d.colors[0].blend = (sg_blend_state){
                .enabled = true,
                .src_factor_rgb = SG_BLENDFACTOR_SRC_ALPHA,
                .dst_factor_rgb = SG_BLENDFACTOR_ONE_MINUS_SRC_ALPHA,
                .src_factor_alpha = SG_BLENDFACTOR_ZERO,
                .dst_factor_alpha = SG_BLENDFACTOR_ONE };
            break;
        default:
            break;  /* OPAQUE and ALPHATEST: the alpha test is in the shader */
    }
    d.label = "bt_pip";
    return sg_make_pipeline(&d);
}

static sg_pipeline pipelineFor(const PipKey *k) {
    int i;
    for (i = 0; i < G.nPips; i++) {
        if (G.pipKeys[i].blend == k->blend &&
            G.pipKeys[i].zTest == k->zTest &&
            G.pipKeys[i].zWrite == k->zWrite &&
            G.pipKeys[i].cull == k->cull &&
            G.pipKeys[i].decal == k->decal &&
            G.pipKeys[i].zLess == k->zLess) {
            return G.pips[i];
        }
    }
    if (G.nPips >= BT_MAX_PIPS) {
        btlog("bt_gfx: pipeline cache full (draw skipped)");
        return (sg_pipeline){ 0 };
    }
    sg_pipeline p = makePipeline(k);
    if (sg_query_pipeline_state(p) != SG_RESOURCESTATE_VALID) {
        btlog("bt_gfx: pipeline creation failed");
        return (sg_pipeline){ 0 };
    }
    G.pipKeys[G.nPips] = *k;
    G.pips[G.nPips] = p;
    G.nPips++;
    return p;
}

/* -------------------------------------------------------------- frame API --- */

static BtGlTarget *curTarget(void) {
    return G.boundTarget ? G.boundTarget : &G.screen;
}

void bt_frame_begin(int width, int height, int widescreen) {
    (void)widescreen;
    if (!G.inited) {
        return;
    }
    G.frameOpen = 1;
    G.nCmds = 0;
    G.clearColor = 0;
    G.clearDepth = 0;
    G.dynVOff = 0;
    G.dynIOff = 0;
    G.frameW = width > 0 ? width : 1;
    G.frameH = height > 0 ? height : 1;
    /* DEC-100: bt_frame_init may set the scale after bt_init created the screen
     * at N64 size; recreate it once at the physical size. */
    {
        int s = bt_gfx_scale();
        int wantW = G.frameW * s, wantH = G.frameH * s;

        if (G.screen.ready && (G.screen.w != wantW || G.screen.h != wantH)) {
            bt_gl_target_destroy(&G.screen);
            if (bt_gl_target_create(&G.screen, wantW, wantH) != 0) {
                btlog("bt_gfx: scaled screen target failed");
            }
        }
    }
    G.passOpen = 0;
    G.boundTarget = NULL;
    G.viewportX = 0;
    G.viewportY = 0;
    /* DEC-100: the frame is in N64 pixels; the viewport covers the whole
     * physical (scaled) target, which scales NDC geometry drawn in N64 units. */
    G.viewportW = G.frameW * bt_gfx_scale();
    G.viewportH = G.frameH * bt_gfx_scale();
    G.scissorOn = 0;
    identity(G.viewProj);
    G.perspNorm = 1.0f;
    G.fogOn = 0;
    /* DEC-125: identity depth fold until the frame path reports a viewport. */
    G.depth[0] = 1.0f;
    G.depth[1] = G.depth[2] = G.depth[3] = 0.0f;
    G.traceOn = getenv("BT_GFX_TRACE") != NULL;   /* DEC-95 */
    G.cmdSeq = 0;
    if (G.traceOn) {
        fprintf(stderr, "GFXTRACE frame begin\n");
    }
}

void bt_target_bind(BtTarget t) {
    if (t.id == 0) {
        G.boundTarget = NULL;
        return;
    }
    if (!G.inited || t.id > (uint32_t)G.nTgt || !G.tgt[t.id - 1].alive) {
        if (!G.loggedBadTgt) {
            G.loggedBadTgt = 1;
            btlog("bt_gfx: target bind with destroyed or zero handle (ignored)");
        }
        return;
    }
    G.boundTarget = &G.tgt[t.id - 1].t;
}

/* DEC-95: draw one colour image into the implicit screen target as a quad.
 *
 * This replaced a raw glBlitFramebuffer outside sokol (bt_gl_target_blit).
 * That blit silently wrote nothing: both FBOs reported COMPLETE and glGetError
 * stayed clean, but a glReadPixels of the draw FBO after it returned the old
 * pixels. The cause was the GL scissor sokol's last replay pass left enabled
 * (the source target's size), which clips a blit; disabling it made the blit
 * write. Drawing through sokol's own pass setup has no such ambient state to
 * get wrong, and it is the same quad bt_present() already draws to the web
 * canvas.
 *
 * w x h is the source image's size in pixels; dstW/dstH is where it is drawn
 * (see the placement note below). */
static void presentView(sg_view tex, int w, int h, int dstW, int dstH) {
    static BtVertex v[4];
    static uint16_t idx[6] = { 0, 1, 2, 0, 2, 3 };
    DrawCmd c;
    BtMaterialDesc m;
    PipKey key;
    sg_pipeline pip;
    int i;

    if (G.presentVb.id == 0) {
        G.presentVb = sg_make_buffer(&(sg_buffer_desc){
            .size = sizeof(v),
            .usage = { .vertex_buffer = true, .write_transient = true },
            .label = "bt_present_vb" });
        G.presentIb = sg_make_buffer(&(sg_buffer_desc){
            .size = sizeof(idx),
            .usage = { .index_buffer = true, .write_transient = true },
            .label = "bt_present_ib" });
        if (G.presentVb.id == 0 || G.presentIb.id == 0) {
            btlog("bt_gfx: present buffer creation failed");
            return;
        }
    }

    /* Place the source at the top-left of the screen target at dstW x dstH,
     * not stretched over it. The N64 colour image is a rectangle inside the VI
     * frame (304x228 of a 320x240 frame on the title captures; the tests use
     * narrower buffers), and GLideN64 shows it at its own size (FrameBuffer.cpp
     * renderBuffer: srcCoord from srcWidth/srcHeight, dstCoord from the VI
     * window). Stretching a 64-wide test target over 320 moved every pixel.
     * DEC-100: dst is the source scaled by the internal resolution scale (the
     * caller computes it), so an N64-sized RDRAM image fills the same screen
     * area it would at scale 1. v is flipped: GL texture row 0 is the bottom of
     * the source, and NDC -1 is the bottom of the screen target, so the rows
     * keep their order (the same convention bt_present uses for the canvas). */
    {
        float sx = (float)dstW / (float)G.screen.w;
        float sy = (float)dstH / (float)G.screen.h;
        float x1, y0;
        if (sx > 1.0f) sx = 1.0f;
        if (sy > 1.0f) sy = 1.0f;
        /* Left edge is NDC -1 (top-left of the screen target); the right edge
         * is -1 + 2*sx. Bottom edge is 1 - 2*sy. */
        x1 = 32767.0f * (2.0f * sx - 1.0f);
        y0 = 32767.0f * (1.0f - 2.0f * sy);
        memset(v, 0, sizeof(v));
        v[0].pos[0] = -32767;                   v[0].pos[1] =  32767;
        v[1].pos[0] = (int16_t)lrintf(x1);      v[1].pos[1] =  32767;
        v[2].pos[0] = (int16_t)lrintf(x1);      v[2].pos[1] = (int16_t)lrintf(y0);
        v[3].pos[0] = -32767;                   v[3].pos[1] = (int16_t)lrintf(y0);
    }
    v[0].uv[0] = 0;  v[0].uv[1] = 32;
    v[1].uv[0] = 32; v[1].uv[1] = 32;
    v[2].uv[0] = 32; v[2].uv[1] = 0;
    v[3].uv[0] = 0;  v[3].uv[1] = 0;
    for (i = 0; i < 4; i++) {
        v[i].rgbaOrNormal[0] = 255;
        v[i].rgbaOrNormal[1] = 255;
        v[i].rgbaOrNormal[2] = 255;
        v[i].rgbaOrNormal[3] = 255;
    }
    sg_write_buffer_transient(&(sg_write_buffer_desc){
        .src.data = { v, sizeof(v) }, .dst.buffer = G.presentVb });
    sg_write_buffer_transient(&(sg_write_buffer_desc){
        .src.data = { idx, sizeof(idx) }, .dst.buffer = G.presentIb });

    memset(&key, 0, sizeof(key));
    key.blend = BT_BLEND_OPAQUE;
    key.zTest = 0; key.zWrite = 0; key.cull = 0; key.decal = 0;
    pip = pipelineFor(&key);
    if (!pip.id) return;

    memset(&m, 0, sizeof(m));
    m.combiner = BT_CC_TEX_PRIM_ENV_ALT;   /* TEXEL0 * SHADE, white prim/env */
    m.blend = BT_BLEND_OPAQUE;
    m.zTest = 0;
    m.zWrite = 0;
    m.uvScale[0] = 1.0f;
    m.uvScale[1] = 1.0f;
    memset(&c, 0, sizeof(c));
    identity(c.model);
    c.depth[0] = 1.0f;         /* DEC-125: no viewport-z fold for the blit */
    c.isQuad = 1;              /* identity viewProj, 1/32767 model, uv/32 */
    c.prim = 0xFFFFFFFFu;
    c.env = 0xFFFFFFFFu;
    c.shade = 0xFFFFFFFFu;

    BT_PHASE_CALL(BT_PHASE_SG_BEGIN_PASS, BT_PHASE_SG_BEGIN_PASS_OK,
    sg_begin_pass(&(sg_pass){
        .action = { .colors[0] = { .load_action = SG_LOADACTION_CLEAR,
                                   .clear_value = { 0.0f, 0.0f, 0.0f, 1.0f } },
                    .depth = { .load_action = SG_LOADACTION_CLEAR,
                               .clear_value = 1.0f } },
        .attachments = {
            .colors[0] = G.screen.color_att,
            .depth_stencil = G.screen.depth_att,
        },
    }));
    BT_PHASE_CALL(BT_PHASE_SG_APPLY, BT_PHASE_SG_APPLY_OK,
                  sg_apply_viewport(0, 0, G.screen.w, G.screen.h, true));
    BT_PHASE_CALL(BT_PHASE_SG_APPLY, BT_PHASE_SG_APPLY_OK,
                  sg_apply_scissor_rect(0, 0, G.screen.w, G.screen.h, true));
    BT_PHASE_CALL(BT_PHASE_SG_APPLY, BT_PHASE_SG_APPLY_OK, sg_apply_pipeline(pip));
    BT_PHASE_CALL(BT_PHASE_SG_APPLY, BT_PHASE_SG_APPLY_OK, sg_apply_bindings(&(sg_bindings){
        .vertex_buffers[0] = G.presentVb,
        .index_buffer = G.presentIb,
        .views[VIEW_tex0] = tex,
        .views[VIEW_tex1] = tex,
        .views[VIEW_pal] = G.whiteView,
        .samplers[SMP_smp_linear] = G.smpClamp,
        .samplers[SMP_smp_point] = G.smpPoint,
        .samplers[SMP_smp_index] = G.smpPointWrap[2][2],
        .samplers[SMP_smp_tex1] = G.smpClamp,
    }));
    applyUniforms(&c, &m);
    BT_PHASE_CALL(BT_PHASE_SG_DRAW, BT_PHASE_SG_DRAW_OK, sg_draw(0, 6, 1));
    BT_PHASE_CALL(BT_PHASE_SG_END_PASS, BT_PHASE_SG_END_PASS_OK, sg_end_pass());
    BT_PHASE_CALL(BT_PHASE_SG_COMMIT, BT_PHASE_SG_COMMIT_OK, sg_commit());
}

void bt_target_present(BtTarget target) {
    BtGlTarget *src;

    if (!G.inited || target.id == 0 || target.id > (uint32_t)G.nTgt ||
        !G.tgt[target.id - 1].alive) return;
    bt_phase(BT_PHASE_FRAME_FLUSH_BEGIN, target.id);
    bt_frame_flush();
    bt_phase(BT_PHASE_FRAME_FLUSH_END, target.id);
    src = &G.tgt[target.id - 1].t;
    /* DEC-100: an offscreen target is already physical-sized. */
    presentView(src->color_tex, src->w, src->h, src->w, src->h);
}

/* DEC-95: present an RGBA8 image the caller filled (the RDRAM copy of a VI
 * buffer the RDP never drew into). Same quad, same placement; w/h are N64
 * pixels, scaled up by DEC-100 to fill the same screen area as at scale 1. */
void bt_present_rgba8(const uint8_t *rgba8, int w, int h) {
    static sg_image img;
    static sg_view view;
    static int curW, curH;
    int s;

    if (!G.inited || !rgba8 || w <= 0 || h <= 0) return;
    s = bt_gfx_scale();
    if (w * s > G.screen.w) w = G.screen.w / s;
    if (h * s > G.screen.h) h = G.screen.h / s;
    if (w <= 0 || h <= 0) return;
    /* Images are immutable in this sokol version, so a size change recreates
     * it. The VI buffer's size is stable for a capture, so this happens once. */
    if (img.id != 0 && (curW != w || curH != h)) {
        sg_destroy_view(view);
        sg_destroy_image(img);
        img = (sg_image){ 0 };
        view = (sg_view){ 0 };
    }
    if (img.id == 0) {
        img = sg_make_image(&(sg_image_desc){
            .width = w, .height = h, .num_mipmaps = 1,
            .pixel_format = SG_PIXELFORMAT_RGBA8, .sample_count = 1,
            .data = { rgba8, (size_t)w * (size_t)h * 4u },
            .label = "bt_present_rdram",
        });
        if (sg_query_image_state(img) != SG_RESOURCESTATE_VALID) {
            btlog("bt_gfx: RDRAM present image creation failed");
            img = (sg_image){ 0 };
            return;
        }
        view = sg_make_view(&(sg_view_desc){ .texture.image = img });
        curW = w; curH = h;
    }
    presentView(view, w, h, w * s, h * s);
}

static uint32_t targetId(void) {
    int i;
    if (!G.boundTarget) return 0;
    for (i = 0; i < G.nTgt; i++) {
        if (G.boundTarget == &G.tgt[i].t) return (uint32_t)i + 1u;
    }
    return 0;
}

void bt_clear(const uint8_t rgba[4], int color, int depth) {
    G.clearRGBA = packRGBA(rgba);
    G.clearColor = color;
    G.clearDepth = depth;
    if (G.traceOn) {
        fprintf(stderr, "GFXTRACE bt_clear color=%d depth=%d target=%u seq=%d\n",
                color, depth, targetId(), G.cmdSeq);
    }
}

void bt_scissor(int x, int y, int w, int h) {
    bt_scissor_scaled(x, y, w, h, G.frameW, G.frameH);
}

void bt_scissor_scaled(int x, int y, int w, int h, int refW, int refH) {
    /* DEC-100: x/y/w/h and the reference stay in N64 pixels. replay maps them
     * with x * t->w / refW, and t->w is physical, so the same N64 rectangle
     * lands at s times its size on a scaled target automatically. */
    G.scissorOn = 1;
    G.scissorX = x;
    G.scissorY = y;
    G.scissorW = w;
    G.scissorH = h;
    G.scissorRefW = refW > 0 ? refW : G.frameW;
    G.scissorRefH = refH > 0 ? refH : G.frameH;
}

void bt_viewport(int x, int y, int w, int h) {
    int s = bt_gfx_scale();
    G.viewportX = x * s;
    G.viewportY = y * s;
    G.viewportW = w * s;
    G.viewportH = h * s;
}

void bt_camera(const float viewProj[16], float perspNorm) {
    if (!G.inited) {
        return;
    }
    memcpy(G.viewProj, viewProj, 16 * sizeof(float));
    G.perspNorm = perspNorm;
}

void bt_fog(const uint8_t rgba[4], float nearZ, float farZ) {
    if (!G.inited) {
        return;
    }
    G.fogRGBA = packRGBA(rgba);
    G.fogNear = nearZ;
    G.fogFar = farZ;
    G.fogOn = 1;
}

void bt_light(const float dir[3], const uint8_t col[4], const uint8_t amb[4]) {
    (void)dir;
    (void)col;
    (void)amb;
    /* GPU lighting is out of scope for T6: vertex colours already carry the
     * CPU-lit result (RENDERER-PLAN.md sections 2.3 and 6). */
}

/* ----------------------------------------------------------- resource API --- */

/* First free slot, or -1. Handles are slot index + 1, so a slot that was
 * destroyed is reusable and handles stay valid for the slot's lifetime. */
static int texFreeSlot(void) {
    int i;
    for (i = 0; i < BT_MAX_TEX; i++) {
        if (!G.tex[i].alive) {
            return i;
        }
    }
    return -1;
}

static int meshFreeSlot(void) {
    int i;
    for (i = 0; i < BT_MAX_MESH; i++) {
        if (!G.mesh[i].alive) {
            return i;
        }
    }
    return -1;
}

BtTex bt_tex_create(int w, int h, BtTexFormat fmt, const void *pixels, int mipLevels) {
    BtTex t = { 0 };
    sg_image_desc d;
    sg_image img;
    sg_view v;
    TexSlot *s;
    sg_pixel_format pf;
    int slot;

    slot = G.inited ? texFreeSlot() : -1;
    if (!G.inited || w <= 0 || h <= 0 || !pixels || slot < 0) {
        btlog("bt_gfx: bt_tex_create rejected (state, args or limit)");
        return t;
    }
    /* DEC-132: an RGBA8 texture may carry a mip chain (the TEXEL1 unit's
     * tiles tile+1, tile+2, ... of the game's mip template), packed level
     * after level, each max(1, size >> level). Anything else is one level. */
    if (mipLevels < 1 || fmt != BT_FMT_RGBA8) {
        mipLevels = 1;
    }
    if (mipLevels > 7) {
        mipLevels = 7;
    }
    pf = (fmt == BT_FMT_R8_INDEX) ? SG_PIXELFORMAT_R8 : SG_PIXELFORMAT_RGBA8;
    memset(&d, 0, sizeof(d));
    d.width = w;
    d.height = h;
    d.num_mipmaps = mipLevels;
    d.pixel_format = pf;
    d.sample_count = 1;
    {
        size_t bytes = 0;
        int l;

        for (l = 0; l < mipLevels; l++) {
            size_t lw = (size_t)((w >> l) > 0 ? (w >> l) : 1);
            size_t lh = (size_t)((h >> l) > 0 ? (h >> l) : 1);
            bytes += lw * lh * (fmt == BT_FMT_R8_INDEX ? 1u : 4u);
        }
        d.data = (sg_range){ pixels, bytes };
    }
    d.label = "bt_tex";
    img = sg_make_image(&d);
    if (sg_query_image_state(img) != SG_RESOURCESTATE_VALID) {
        btlog("bt_gfx: bt_tex_create failed (sokol image)");
        return t;
    }
    v = sg_make_view(&(sg_view_desc){ .texture.image = img });
    if (sg_query_view_state(v) != SG_RESOURCESTATE_VALID) {
        sg_destroy_image(img);
        btlog("bt_gfx: bt_tex_create failed (sokol view)");
        return t;
    }
    s = &G.tex[slot];
    s->img = img;
    s->view = v;
    s->w = w;
    s->h = h;
    s->fmt = fmt;
    s->alive = 1;
    if (slot + 1 > G.nTex) {
        G.nTex = slot + 1;
    }
    t.id = (uint32_t)(slot + 1);
    return t;
}

void bt_tex_update(BtTex t, const void *pixels) {
    TexSlot *s;
    if (!G.inited || t.id == 0 || t.id > (uint32_t)G.nTex || !G.tex[t.id - 1].alive) {
        if (!G.loggedBadTex) {
            G.loggedBadTex = 1;
            btlog("bt_gfx: bt_tex_update with destroyed or zero handle (ignored)");
        }
        return;
    }
    if (!pixels) {
        btlog("bt_gfx: bt_tex_update with NULL pixels (ignored)");
        return;
    }
    s = &G.tex[t.id - 1];
    (void)s;
    /* Textures are immutable in this sokol version (no sg_update_image), and
     * write-transient images must be declared .write_transient at creation
     * and rewritten every frame - wrong for palette anims. Not in T6 scope. */
    btlog("bt_gfx: bt_tex_update not implemented in T6 (ignored)");
}

void bt_tex_destroy(BtTex t) {
    TexSlot *s;
    if (!G.inited || t.id == 0 || t.id > (uint32_t)G.nTex || !G.tex[t.id - 1].alive) {
        return;
    }
    s = &G.tex[t.id - 1];
    sg_destroy_view(s->view);
    sg_destroy_image(s->img);
    memset(s, 0, sizeof(*s));
}

BtMaterial bt_material_create(const BtMaterialDesc *d) {
    BtMaterial m = { 0 };
    int slot = -1;
    int i;

    if (!G.inited || !d) {
        btlog("bt_gfx: bt_material_create rejected");
        return m;
    }
    /* DEC-92: reuse a destroyed slot before growing the table. Draw commands
     * copy the description when they are recorded (drawMeshCommon), so a slot
     * that a later material takes over cannot change a draw already queued in
     * this frame. */
    for (i = 0; i < G.nMat; i++) {
        if (!G.mat[i].alive) {
            slot = i;
            break;
        }
    }
    if (slot < 0) {
        if (G.nMat >= BT_MAX_MAT) {
            btlog("bt_gfx: bt_material_create rejected");
            return m;
        }
        slot = G.nMat++;
    }
    G.mat[slot].desc = *d;
    G.mat[slot].alive = 1;
    m.id = (uint32_t)slot + 1u;
    return m;
}

void bt_material_destroy(BtMaterial m) {
    if (!G.inited || m.id == 0 || m.id > (uint32_t)G.nMat || !G.mat[m.id - 1].alive) {
        return;
    }
    /* DEC-92: the slot is free at once. A draw command copies the material
     * description when it is recorded (drawMeshCommon), so a draw already
     * queued in this frame keeps its own copy and does not read this slot. */
    memset(&G.mat[m.id - 1], 0, sizeof(MatSlot));
}

BtMesh bt_mesh_create(const BtVertex *v, int nv, const uint16_t *idx, int ni,
                      const uint16_t *submeshFirst, const BtMaterial *submeshMat, int nsub) {
    BtMesh m = { 0 };
    MeshSlot *s;
    int i;
    int slot;

    slot = G.inited ? meshFreeSlot() : -1;
    if (!G.inited || !v || nv <= 0 || !idx || ni <= 0 || !submeshFirst ||
        nsub <= 0 || slot < 0) {
        btlog("bt_gfx: bt_mesh_create rejected (args or limit)");
        return m;
    }
    s = &G.mesh[slot];
    s->vbuf = sg_make_buffer(&(sg_buffer_desc){
        .size = (size_t)nv * sizeof(BtVertex),
        .data = { v, (size_t)nv * sizeof(BtVertex) },
        .label = "bt_mesh_vb",
    });
    s->ibuf = sg_make_buffer(&(sg_buffer_desc){
        .usage = { .index_buffer = true },
        .size = (size_t)ni * sizeof(uint16_t),
        .data = { idx, (size_t)ni * sizeof(uint16_t) },
        .label = "bt_mesh_ib",
    });
    if (sg_query_buffer_state(s->vbuf) != SG_RESOURCESTATE_VALID ||
        sg_query_buffer_state(s->ibuf) != SG_RESOURCESTATE_VALID) {
        btlog("bt_gfx: bt_mesh_create failed (sokol buffers)");
        sg_destroy_buffer(s->vbuf);
        sg_destroy_buffer(s->ibuf);
        memset(s, 0, sizeof(*s));
        return m;
    }
    s->subFirst = (int *)malloc(sizeof(int) * (size_t)(nsub + 1));
    s->subMat = (uint32_t *)calloc((size_t)nsub, sizeof(uint32_t));
    if (!s->subFirst || !s->subMat) {
        btlog("bt_gfx: bt_mesh_create out of memory");
        free(s->subFirst);
        free(s->subMat);
        sg_destroy_buffer(s->vbuf);
        sg_destroy_buffer(s->ibuf);
        memset(s, 0, sizeof(*s));
        return m;
    }
    for (i = 0; i <= nsub; i++) {
        if ((int)submeshFirst[i] > ni) {
            btlog("bt_gfx: bt_mesh_create submesh range out of bounds");
            free(s->subFirst);
            free(s->subMat);
            sg_destroy_buffer(s->vbuf);
            sg_destroy_buffer(s->ibuf);
            memset(s, 0, sizeof(*s));
            return m;
        }
        s->subFirst[i] = (int)submeshFirst[i];
    }
    for (i = 0; i < nsub; i++) {
        s->subMat[i] = submeshMat ? submeshMat[i].id : 0;
    }
    s->nsub = nsub;
    s->alive = 1;
    if (slot + 1 > G.nMesh) {
        G.nMesh = slot + 1;
    }
    m.id = (uint32_t)(slot + 1);
    return m;
}

void bt_mesh_update_vertices(BtMesh m, int first, int count, const BtVertex *v) {
    (void)first;
    (void)count;
    (void)v;
    if (!G.inited || m.id == 0 || m.id > (uint32_t)G.nMesh || !G.mesh[m.id - 1].alive) {
        if (!G.loggedBadMesh) {
            G.loggedBadMesh = 1;
            btlog("bt_gfx: bt_mesh_update_vertices with destroyed or zero handle (ignored)");
        }
        return;
    }
    /* This sokol version has no in-place buffer update; CPU vertex streaming
     * is out of scope for T6 (the 2D path uses the dynamic pool). */
    btlog("bt_gfx: bt_mesh_update_vertices not implemented in T6 (ignored)");
}

void bt_mesh_destroy(BtMesh m) {
    MeshSlot *s;
    if (!G.inited || m.id == 0 || m.id > (uint32_t)G.nMesh || !G.mesh[m.id - 1].alive) {
        return;
    }
    s = &G.mesh[m.id - 1];
    sg_destroy_buffer(s->vbuf);
    sg_destroy_buffer(s->ibuf);
    free(s->subFirst);
    free(s->subMat);
    memset(s, 0, sizeof(*s));
}

BtTarget bt_target_create(int w, int h, int withDepth) {
    BtTarget t = { 0 };
    TgtSlot *s;
    int sc;
    if (!G.inited || w <= 0 || h <= 0 || G.nTgt >= BT_MAX_TGT) {
        btlog("bt_gfx: bt_target_create rejected");
        return t;
    }
    /* DEC-100: the only caller is the frame path, which passes N64 pixels; the
     * backing images are physical (w*s x h*s). Depth matches colour inside
     * bt_gl_target_create. */
    sc = bt_gfx_scale();
    w *= sc;
    h *= sc;
    s = &G.tgt[G.nTgt];
    if (bt_gl_target_create(&s->t, w, h) != 0) {
        btlog("bt_gfx: bt_target_create failed");
        return t;
    }
    s->hasDepth = withDepth;
    s->alive = 1;
    G.nTgt++;
    t.id = (uint32_t)G.nTgt;
    return t;
}

void bt_target_destroy(BtTarget t) {
    TgtSlot *s;
    if (!G.inited || t.id == 0 || t.id > (uint32_t)G.nTgt || !G.tgt[t.id - 1].alive) {
        return;
    }
    s = &G.tgt[t.id - 1];
    bt_gl_target_destroy(&s->t);
    memset(s, 0, sizeof(*s));
    if (G.boundTarget == &s->t) {
        G.boundTarget = NULL;
    }
}

/* ------------------------------------------------------------- draw record --- */

/* DEC-95: what a queued command is, for the BT_GFX_TRACE order dump. */
static const char *cmdKind(const DrawCmd *c) {
    if (c->kind == 1) return "clear";
    if (c->kind == 2) return "fill";
    if (c->kind == 3) return "texrect";
    return c->isQuad ? "quad" : "mesh";
}

static DrawCmd *pushCmd(int kind) {
    DrawCmd *c;
    if (!G.inited || !G.frameOpen) {
        btlog("bt_gfx: draw outside bt_frame_begin/bt_frame_end (ignored)");
        return NULL;
    }
    if (G.nCmds >= BT_MAX_CMDS) {
        btlog("bt_gfx: command buffer full (draw ignored)");
        return NULL;
    }
    c = &G.cmds[G.nCmds++];
    memset(c, 0, sizeof(*c));
    c->kind = kind;
    c->seq = G.cmdSeq++;
    /* DEC-125: no depth fold by default: the identity (1,0) leaves
     * gl_Position = clip for quads, fills and any frame without a viewport;
     * drawMeshCommon overwrites this from the depth uniform set by
     * bt_depth_uniform. */
    c->depth[0] = 1.0f;
    c->depth[1] = 0.0f;
    return c;
}

/* DEC-95: one line per queued command, after the caller filled it in. */
static void traceCmd(const DrawCmd *c) {
    if (!G.traceOn) return;
    if (!c->isQuad) {
        fprintf(stderr, "GFXTRACE cmd seq=%d kind=%s target=%u mesh=%u sub=%d "
                "scissor=%d(%d,%d %dx%d) comb=%d blend=%d zT=%d zW=%d prim=%08X "
                "fog=%d(%02X%02X%02X)\n",
                c->seq, cmdKind(c), c->targetId, c->mesh, c->submesh,
                c->scissorOn, c->scissorX, c->scissorY, c->scissorW, c->scissorH,
                (int)c->mdesc.combiner, (int)c->mdesc.blend, c->mdesc.zTest,
                c->mdesc.zWrite, c->prim,
                c->frameFog, c->frameFogColor[0], c->frameFogColor[1],
                c->frameFogColor[2]);
        return;
    }
    fprintf(stderr, "GFXTRACE cmd seq=%d kind=%s target=%u rect=(%.0f,%.0f %gx%g) "
            "scissor=%d(%d,%d %dx%d) comb=%d blend=%d zT=%d zW=%d prim=%08X\n",
            c->seq, cmdKind(c), c->targetId,
            (double)c->quadX, (double)c->quadY, (double)c->quadW, (double)c->quadH,
            c->scissorOn, c->scissorX, c->scissorY, c->scissorW, c->scissorH,
            (int)c->mdesc.combiner, (int)c->mdesc.blend, c->mdesc.zTest,
            c->mdesc.zWrite, c->prim);
}

static void defaultMaterial(BtMaterialDesc *m) {
    memset(m, 0, sizeof(*m));
    m->combiner = BT_CC_TEX_PRIM_ENV;
    m->blend = BT_BLEND_OPAQUE;
    m->zTest = 1;
    m->zWrite = 1;
    m->cull = 0;
    m->fog = 0;
    m->wrapS = BT_WRAP_REPEAT;
    m->wrapT = BT_WRAP_REPEAT;
    m->uvScale[0] = m->uvScale[1] = 1.0f;
    m->uvOffset[0] = m->uvOffset[1] = 0.0f;
    m->lodFrac = 0.0f;
}

static int drawMeshCommon(BtMesh m, int submesh, const float model[16],
                          const float *bonePalette, int nBones,
                          const uint8_t prim[4], const uint8_t env[4],
                          const BtMaterialDesc *ovr) {
    MeshSlot *s;
    DrawCmd *c;

    if (!G.inited) {
        return -1;
    }
    if (nBones > BT_MAX_BONES) {
        btlog("bt_gfx: bone palette too large (%d > %d) (rejected)", nBones, BT_MAX_BONES);
        return -2;
    }
    if (nBones < 0) {
        btlog("bt_gfx: negative bone count (rejected)");
        return -3;
    }
    if (m.id == 0) {
        if (!G.loggedZeroMesh) {
            G.loggedZeroMesh = 1;
            btlog("bt_gfx: draw with zero mesh handle (ignored)");
        }
        return -4;
    }
    if (m.id > (uint32_t)G.nMesh || !G.mesh[m.id - 1].alive) {
        if (!G.loggedDeadMesh) {
            G.loggedDeadMesh = 1;
            btlog("bt_gfx: draw with destroyed mesh handle (ignored)");
        }
        return -4;
    }
    s = &G.mesh[m.id - 1];
    if (submesh < 0 || submesh >= s->nsub) {
        btlog("bt_gfx: submesh index out of range (rejected)");
        return -5;
    }
    if (nBones > 0 && !bonePalette) {
        btlog("bt_gfx: bone palette missing (rejected)");
        return -6;
    }
    c = pushCmd(0);
    if (!c) {
        return -7;
    }
    c->isQuad = 0;
    c->targetId = targetId();
    c->scissorOn = G.scissorOn;
    c->scissorX = G.scissorX; c->scissorY = G.scissorY;
    c->scissorW = G.scissorW; c->scissorH = G.scissorH;
    /* DEC-123 Fix B: keep the reference bt_scissor_scaled stored (the frame
     * layer passes the colour image's width; a bare bt_scissor passes the
     * frame's), instead of hardcoding the frame width. */
    c->scissorRefW = G.scissorRefW > 0 ? G.scissorRefW : G.frameW;
    c->scissorRefH = G.scissorRefH > 0 ? G.scissorRefH : G.frameH;
    c->mesh = m.id;
    c->submesh = submesh;
    if (model) {
        memcpy(c->model, model, 16 * sizeof(float));
    } else {
        identity(c->model);
    }
    c->nBones = nBones;
    if (nBones > 0) {
        memcpy(c->bones, bonePalette, sizeof(float) * 16 * (size_t)nBones);
    }
    c->prim = packRGBA(prim);
    c->env = packRGBA(env);
    /* DEC-125: capture the depth fold current when the draw was recorded. */
    memcpy(c->depth, G.depth, sizeof(c->depth));
    c->mat = s->subMat[submesh];
    if (ovr) {
        c->mat = 0;
        c->inlineMat = 1;
        c->mdesc = *ovr;
    } else if (c->mat != 0 && c->mat <= (uint32_t)G.nMat && G.mat[c->mat - 1].alive) {
        /* DEC-92: copy the description now, so the slot may be destroyed (its
         * slot reused by another material) before bt_frame_end without
         * changing this draw. */
        c->mdesc = G.mat[c->mat - 1].desc;
        c->mat = 0;
        c->inlineMat = 1;
    }
    traceCmd(c);
    return 0;
}

int bt_draw_mesh_checked(BtMesh m, int submesh, const float model[16],
                         const float *bonePalette, int nBones,
                         const uint8_t prim[4], const uint8_t env[4]) {
    return drawMeshCommon(m, submesh, model, bonePalette, nBones, prim, env, NULL);
}

/* DEC-125: the viewport-z depth fold the next recorded mesh draws use. The
 * frame path calls this before each bt_draw_mesh_fog with the viewport z it
 * last received; nothing calls it, so G.depth stays the identity (1,0) and the
 * fold is a no-op. See bt_gfx.h. */
void bt_depth_uniform(float s2, float t2m1, float primDepth, int zsrc) {
    if (!G.inited) {
        return;
    }
    G.depth[0] = s2;
    G.depth[1] = t2m1;
    G.depth[2] = primDepth;
    G.depth[3] = zsrc != 0 ? 1.0f : 0.0f;
}

void bt_draw_mesh(BtMesh m, int submesh, const float model[16],
                  const float *bonePalette, int nBones,
                  const uint8_t prim[4], const uint8_t env[4]) {
    drawMeshCommon(m, submesh, model, bonePalette, nBones, prim, env, NULL);
}

void bt_draw_mesh_fog(BtMesh m, int submesh, const float model[16],
                      const uint8_t prim[4], const uint8_t env[4],
                      int enabled, float mul, float off, const uint8_t fog[4]) {
    if (drawMeshCommon(m, submesh, model, NULL, 0, prim, env, NULL) == 0) {
        DrawCmd *c = &G.cmds[G.nCmds - 1];
        c->frameFog = enabled != 0;
        c->frameFogMul = mul;
        c->frameFogOff = off;
        if (fog) memcpy(c->frameFogColor, fog, 4);
    }
}

void bt_draw_mesh_override(BtMesh m, int submesh, const float model[16],
                           const BtMaterialDesc *ovr,
                           const uint8_t prim[4], const uint8_t env[4]) {
    if (!ovr) {
        btlog("bt_gfx: bt_draw_mesh_override with NULL material (ignored)");
        return;
    }
    drawMeshCommon(m, submesh, model, NULL, 0, prim, env, ovr);
}

void bt_draw_quad(BtTex t, BtTex palette, float x, float y, float w, float h,
                  float s0, float t0, float s1, float t1,
                  const uint8_t rgba[4], BtBlend b) {
    DrawCmd *c;
    if (!G.inited || t.id == 0 || t.id > (uint32_t)G.nTex || !G.tex[t.id - 1].alive) {
        if (!G.loggedBadTex) {
            G.loggedBadTex = 1;
            btlog("bt_gfx: quad with destroyed or zero texture handle (ignored)");
        }
        return;
    }
    c = pushCmd(0);
    if (!c) {
        return;
    }
    c->isQuad = 1;
    identity(c->model);
    c->targetId = targetId();
    defaultMaterial(&c->mdesc);
    /* lerp(PRIM, TEXEL0, 1) * SHADE = TEXEL0 * colour; env.a = 1 keeps alpha. */
    c->mdesc.combiner = BT_CC_TEX_PRIM_ENV;
    c->mdesc.blend = b;
    c->mdesc.tex0 = t;
    c->mdesc.palette = palette;
    c->mdesc.uvScale[0] = s1 - s0;
    c->mdesc.uvScale[1] = t1 - t0;
    c->mdesc.uvOffset[0] = s0;
    c->mdesc.uvOffset[1] = t0;
    /* lerp(PRIM, TEXEL0, env.rgb=1) * SHADE = TEXEL0 * rgba */
    c->prim = 0xFFFFFFFFu;
    c->env = 0xFFFFFFFFu;
    c->shade = packRGBA(rgba);
    c->quadX = x;
    c->quadY = y;
    c->quadW = w;
    c->quadH = h;
    traceCmd(c);
}

void bt_draw_material_quad(BtMaterial m, float x, float y, float w, float h,
                           float s0, float t0, float s1, float t1,
                           const uint8_t rgba[4]) {
    static const uint8_t white[4] = { 255, 255, 255, 255 };

    bt_draw_material_quad_pe(m, x, y, w, h, s0, t0, s1, t1, rgba, white, white);
}

/* DEC-130: see bt_gfx.h. */
void bt_draw_material_quad_pe(BtMaterial m, float x, float y, float w, float h,
                              float s0, float t0, float s1, float t1,
                              const uint8_t rgba[4], const uint8_t prim[4],
                              const uint8_t env[4]) {
    DrawCmd *c;
    if (w <= 0.0f || h <= 0.0f) return;
    if (!G.inited || m.id == 0 || m.id > (uint32_t)G.nMat || !G.mat[m.id - 1].alive) {
        if (!G.loggedBadMat) {
            G.loggedBadMat = 1;
            btlog("bt_gfx: material quad with destroyed or zero material handle (ignored)");
        }
        return;
    }
    c = pushCmd(3);
    if (!c) return;
    c->isQuad = 1;
    identity(c->model);
    c->mat = m.id;
    c->mdesc = G.mat[m.id - 1].desc;
    c->targetId = targetId();
    c->scissorOn = G.scissorOn;
    c->scissorX = G.scissorX; c->scissorY = G.scissorY;
    c->scissorW = G.scissorW; c->scissorH = G.scissorH;
    /* DEC-123 Fix B: the reference bt_scissor_scaled stored (see drawMeshCommon). */
    c->scissorRefW = G.scissorRefW > 0 ? G.scissorRefW : G.frameW;
    c->scissorRefH = G.scissorRefH > 0 ? G.scissorRefH : G.frameH;
    c->mdesc.uvScale[0] = (s1 - s0) * 32.0f;
    c->mdesc.uvScale[1] = (t1 - t0) * 32.0f;
    c->mdesc.uvOffset[0] = s0;
    c->mdesc.uvOffset[1] = t0;
    c->prim = packRGBA(prim);
    c->env = packRGBA(env);
    c->shade = packRGBA(rgba);
    c->quadX = x;
    c->quadY = y;
    c->quadW = w;
    c->quadH = h;
    traceCmd(c);
}

void bt_draw_fill(int x, int y, int w, int h, const uint8_t rgba[4]) {
    DrawCmd *c;
    if (w <= 0 || h <= 0) return;
    c = pushCmd(2);
    if (!c) {
        return;
    }
    c->isQuad = 1;
    identity(c->model);
    c->targetId = targetId();
    c->scissorOn = G.scissorOn;
    c->scissorX = G.scissorX; c->scissorY = G.scissorY;
    c->scissorW = G.scissorW; c->scissorH = G.scissorH;
    /* DEC-123 Fix B: the reference bt_scissor_scaled stored (see drawMeshCommon). */
    c->scissorRefW = G.scissorRefW > 0 ? G.scissorRefW : G.frameW;
    c->scissorRefH = G.scissorRefH > 0 ? G.scissorRefH : G.frameH;
    defaultMaterial(&c->mdesc);
    c->mdesc.combiner = BT_CC_TEX_PRIM_ENV;
    c->mdesc.blend = BT_BLEND_OPAQUE;
    c->mdesc.zTest = 0;
    c->mdesc.zWrite = 0;
    /* tex0 stays 0: white 1x1 fallback; lerp(PRIM, white, env.rgb=0) * SHADE
     * with shade = white gives exactly prim = rgba. packRGBA is byte0=R, so
     * RGB 0 with A 255 is 0xFF000000 (0x000000FF would be RED=255: the fill
     * turned red - DEC-95). */
    c->prim = packRGBA(rgba);
    c->env = 0xFF000000u;
    c->shade = 0xFFFFFFFFu;
    c->quadX = (float)x;
    c->quadY = (float)y;
    c->quadW = (float)w;
    c->quadH = (float)h;
    traceCmd(c);
}

/* ---------------------------------------------------------------- effects --- */

void bt_copy_screen_to_tex(BtTex dst) {
    (void)dst;
    btlog("bt_gfx: bt_copy_screen_to_tex not implemented in T6 (ignored)");
}

int bt_read_depth(int x, int y, float *depth01, int nPoints) {
    (void)x;
    (void)y;
    (void)depth01;
    (void)nPoints;
    btlog("bt_gfx: bt_read_depth not implemented in T6");
    return -1;
}

void bt_read_color(BtTarget t, void *rgba5551) {
    (void)t;
    (void)rgba5551;
    btlog("bt_gfx: bt_read_color not implemented in T6 (ignored)");
}

/* DEC-100: read a scaled target back at N64 size. The target must be exactly
 * w*s x h*s for an integer s >= 1; the pixel is the box-filtered (area) average
 * of its s x s block, so a uniform block reproduces its colour exactly. */
static int bt_target_read_downsampled(const BtGlTarget *t, void *rgba8, int w, int h) {
    int s, y, x, k, j;
    uint8_t *full;
    uint8_t *out = (uint8_t *)rgba8;
    size_t fullBytes;

    if (!t || w <= 0 || h <= 0) return -1;
    s = (t->w % w == 0 && t->h % h == 0) ? t->w / w : 0;
    if (s < 1 || t->h != h * s) return -2;
    fullBytes = (size_t)t->w * (size_t)t->h * 4u;
    full = (uint8_t *)malloc(fullBytes);
    if (!full) return -3;
    if (bt_gl_target_read(t, full) != 0) {
        free(full);
        return -4;
    }
    for (y = 0; y < h; y++) {
        for (x = 0; x < w; x++) {
            unsigned sum[4] = { 0, 0, 0, 0 };
            for (j = 0; j < s; j++) {
                const uint8_t *row = full +
                    ((size_t)(y * s + j) * (size_t)t->w + (size_t)(x * s)) * 4u;
                for (k = 0; k < s; k++) {
                    sum[0] += row[k * 4 + 0];
                    sum[1] += row[k * 4 + 1];
                    sum[2] += row[k * 4 + 2];
                    sum[3] += row[k * 4 + 3];
                }
            }
            {
                uint8_t *d = out + ((size_t)y * (size_t)w + (size_t)x) * 4u;
                unsigned div = (unsigned)(s * s);
                d[0] = (uint8_t)((sum[0] + div / 2u) / div);
                d[1] = (uint8_t)((sum[1] + div / 2u) / div);
                d[2] = (uint8_t)((sum[2] + div / 2u) / div);
                d[3] = (uint8_t)((sum[3] + div / 2u) / div);
            }
        }
    }
    free(full);
    return 0;
}

int bt_target_read_rgba8(BtTarget target, void *rgba8, int w, int h) {
    BtGlTarget *t;
    if (!G.inited || !rgba8 || w <= 0 || h <= 0) return -1;
    t = target.id == 0 ? &G.screen :
        (target.id <= (uint32_t)G.nTgt && G.tgt[target.id - 1].alive ?
         &G.tgt[target.id - 1].t : NULL);
    if (!t) return -1;
    if (t->w == w && t->h == h) return bt_gl_target_read(t, rgba8);
    /* DEC-100: the caller asked for the N64-sized image of a scaled target:
     * read it full size, then box-filter by the scale. */
    if (bt_gfx_scale() > 1 && t->w == w * bt_gfx_scale() &&
        t->h == h * bt_gfx_scale())
        return bt_target_read_downsampled(t, rgba8, w, h);
    return -2;
}

int bt_read_screen_rgba8(void *out, int w, int h) {
    BtGlTarget *t;
    if (!G.inited || !out) {
        return -1;
    }
    if (G.frameOpen) {
        bt_frame_end();
    }
    t = curTarget();
    if (t->w == w && t->h == h) {
        return bt_gl_target_read(t, out);
    }
    /* DEC-100: an N64-sized read of a scaled screen: downsample by the scale. */
    if (bt_gfx_scale() > 1 && t->w == w * bt_gfx_scale() &&
        t->h == h * bt_gfx_scale()) {
        return bt_target_read_downsampled(t, out, w, h);
    }
    btlog("bt_gfx: bt_read_screen_rgba8 size mismatch (%dx%d wanted, %dx%d bound)",
          w, h, t->w, t->h);
    return -2;
}

/*
 * T7 web: show the implicit screen target on the canvas. A browser build has
 * no default swapchain pass of its own, so this ends the current frame, opens
 * a swapchain pass over the canvas and draws the screen target as one
 * full-screen textured quad through the same uber-shader the models use. The
 * combiner is the plain textured one, with white prim/env so it is the
 * identity, and the screen image is bound as tex0.
 *
 * width/height are the canvas size in pixels, passed in by the page so this
 * file needs no <emscripten/html5.h>. Native builds are offscreen only, so
 * there this is a no-op (the PNG comes from bt_read_screen_rgba8).
 */
void bt_present(int width, int height) {
#ifdef __EMSCRIPTEN__
    BtVertex v[4];
    uint16_t idx[6] = { 0, 1, 2, 0, 2, 3 };
    DrawCmd c;
    BtMaterialDesc m;
    sg_pipeline_desc pd;
    int i;

    if (!G.inited) {
        return;
    }
    if (G.frameOpen) {
        bt_frame_end();
    }
    if (width <= 0 || height <= 0) {
        width = G.frameW;
        height = G.frameH;
    }

    if (G.presentPip.id == 0) {
        memset(&pd, 0, sizeof(pd));
        pd.shader = G.shd;
        pd.layout.attrs[ATTR_uber_a_pos] = (sg_vertex_attr_state){
            .buffer_index = 0, .offset = 0, .format = SG_VERTEXFORMAT_SHORT4 };
        pd.layout.attrs[ATTR_uber_a_uv] = (sg_vertex_attr_state){
            .buffer_index = 0, .offset = 8, .format = SG_VERTEXFORMAT_SHORT2 };
        pd.layout.attrs[ATTR_uber_a_rgba] = (sg_vertex_attr_state){
            .buffer_index = 0, .offset = 12, .format = SG_VERTEXFORMAT_UBYTE4N };
        pd.layout.buffers[0].stride = (int)sizeof(BtVertex);
        pd.layout.buffers[0].step_func = SG_VERTEXSTEP_PER_VERTEX;
        pd.primitive_type = SG_PRIMITIVETYPE_TRIANGLES;
        pd.index_type = SG_INDEXTYPE_UINT16;
        pd.color_count = 1;
        pd.colors[0].pixel_format = SG_PIXELFORMAT_RGBA8;
        pd.depth.pixel_format = SG_PIXELFORMAT_NONE;
        pd.depth.compare = SG_COMPAREFUNC_ALWAYS;
        pd.cull_mode = SG_CULLMODE_NONE;
        pd.sample_count = 1;
        pd.label = "bt_present";
        G.presentPip = sg_make_pipeline(&pd);
        if (sg_query_pipeline_state(G.presentPip) != SG_RESOURCESTATE_VALID) {
            btlog("bt_gfx: bt_present pipeline creation failed");
            G.presentPip = (sg_pipeline){ 0 };
            return;
        }
    }
    if (G.presentVb.id == 0) {
        G.presentVb = sg_make_buffer(&(sg_buffer_desc){
            .size = sizeof(v),
            .usage = { .vertex_buffer = true, .write_transient = true },
            .label = "bt_present_vb" });
        G.presentIb = sg_make_buffer(&(sg_buffer_desc){
            .size = sizeof(idx),
            .usage = { .index_buffer = true, .write_transient = true },
            .label = "bt_present_ib" });
        if (G.presentVb.id == 0 || G.presentIb.id == 0) {
            btlog("bt_gfx: bt_present buffer creation failed");
            return;
        }
    }

    /* NDC quad with row 0 of the screen image at the top of the canvas.
     * T7 fix: the quad uv is in the bt_draw_quad convention (0..32 spans the
     * whole texture, the uniform divides by 32). It used to be 32*width, which
     * made every fragment sample the last texel and painted one colour over
     * the whole canvas. The v axis is flipped because GL texture row 0 is the
     * bottom of the screen target, while the canvas top is NDC +1. */
    memset(v, 0, sizeof(v));
    v[0].pos[0] = -32767; v[0].pos[1] =  32767;
    v[1].pos[0] =  32767; v[1].pos[1] =  32767;
    v[2].pos[0] =  32767; v[2].pos[1] = -32767;
    v[3].pos[0] = -32767; v[3].pos[1] = -32767;
    v[0].uv[0] = 0;  v[0].uv[1] = 32;
    v[1].uv[0] = 32; v[1].uv[1] = 32;
    v[2].uv[0] = 32; v[2].uv[1] = 0;
    v[3].uv[0] = 0;  v[3].uv[1] = 0;
    for (i = 0; i < 4; i++) {
        v[i].rgbaOrNormal[0] = 255;
        v[i].rgbaOrNormal[1] = 255;
        v[i].rgbaOrNormal[2] = 255;
        v[i].rgbaOrNormal[3] = 255;
    }
    sg_write_buffer_transient(&(sg_write_buffer_desc){
        .src.data = { v, sizeof(v) }, .dst.buffer = G.presentVb });
    sg_write_buffer_transient(&(sg_write_buffer_desc){
        .src.data = { idx, sizeof(idx) }, .dst.buffer = G.presentIb });

    memset(&m, 0, sizeof(m));
    m.combiner = BT_CC_TEX_PRIM_ENV_ALT;
    m.blend = BT_BLEND_OPAQUE;
    m.zTest = 0;
    m.zWrite = 0;
    m.cull = 0;
    m.uvScale[0] = 1.0f;
    m.uvScale[1] = 1.0f;
    memset(&c, 0, sizeof(c));
    identity(c.model);
    c.depth[0] = 1.0f;         /* DEC-125: no viewport-z fold for the canvas blit */
    /* Take the quad path of applyUniforms: identity viewProj, model scale
     * 1/32767 and uv divided by 32. The mesh path would apply the model
     * camera and turn the full-screen quad into a pinprick sample. */
    c.isQuad = 1;
    c.prim = 0xFFFFFFFFu;
    c.env = 0xFFFFFFFFu;

    sg_begin_pass(&(sg_pass){
        .action = { .colors[0] = { .load_action = SG_LOADACTION_CLEAR,
                                   .clear_value = { 0.0f, 0.0f, 0.0f, 1.0f } } },
        .swapchain = { .width = width, .height = height, .sample_count = 1,
                       .color_format = SG_PIXELFORMAT_RGBA8,
                       .depth_format = SG_PIXELFORMAT_NONE },
    });
    sg_apply_viewport(0, 0, width, height, true);
    sg_apply_pipeline(G.presentPip);
    sg_apply_bindings(&(sg_bindings){
        .vertex_buffers[0] = G.presentVb,
        .index_buffer = G.presentIb,
        .views[VIEW_tex0] = G.screen.color_tex,
        .views[VIEW_tex1] = G.screen.color_tex,
        .views[VIEW_pal] = G.whiteView,
        .samplers[SMP_smp_linear] = G.smpClamp,
        .samplers[SMP_smp_point] = G.smpPoint,
        .samplers[SMP_smp_index] = G.smpPointWrap[2][2],
        .samplers[SMP_smp_tex1] = G.smpClamp,
    });
    applyUniforms(&c, &m);
    sg_draw(0, 6, 1);
    sg_end_pass();
    sg_commit();
#else
    (void)width;
    (void)height;
#endif
}

/* ------------------------------------------------- quad staging + replay --- */

/* Screen-space quad into raw int16 NDC scaled positions (top-left origin,
 * y down); the model matrix scales by 1/32767 at replay time. */
static int stageQuad(DrawCmd *c) {
    float x = c->quadX, y = c->quadY, w = c->quadW, h = c->quadH;
    float W = (float)G.frameW, H = (float)G.frameH;
    BtVertex v[4];
    uint16_t rel[6];
    float ndc[8];
    int i;

    if (G.dynVOff + sizeof(v) > BT_DYN_BYTES || G.dynIOff + sizeof(rel) > BT_DYN_IBYTES) {
        btlog("bt_gfx: dynamic pool full (quad dropped)");
        return -1;
    }
    ndc[0] = (x / W) * 2.0f - 1.0f;         ndc[1] = 1.0f - (y / H) * 2.0f;
    ndc[2] = ((x + w) / W) * 2.0f - 1.0f;   ndc[3] = 1.0f - (y / H) * 2.0f;
    ndc[4] = ((x + w) / W) * 2.0f - 1.0f;   ndc[5] = 1.0f - ((y + h) / H) * 2.0f;
    ndc[6] = (x / W) * 2.0f - 1.0f;         ndc[7] = 1.0f - ((y + h) / H) * 2.0f;

    memset(v, 0, sizeof(v));
    for (i = 0; i < 4; i++) {
        v[i].pos[0] = (int16_t)lrintf(ndc[i * 2] * 32767.0f);
        v[i].pos[1] = (int16_t)lrintf(ndc[i * 2 + 1] * 32767.0f);
        v[i].rgbaOrNormal[0] = (uint8_t)((c->shade >> 0) & 0xFF);
        v[i].rgbaOrNormal[1] = (uint8_t)((c->shade >> 8) & 0xFF);
        v[i].rgbaOrNormal[2] = (uint8_t)((c->shade >> 16) & 0xFF);
        v[i].rgbaOrNormal[3] = (uint8_t)((c->shade >> 24) & 0xFF);
    }
    /* uv raw = 32 spans the whole texture; uvScale/uvOffset map to s0..s1 */
    v[0].uv[0] = 0;  v[0].uv[1] = 0;
    v[1].uv[0] = 32; v[1].uv[1] = 0;
    v[2].uv[0] = 32; v[2].uv[1] = 32;
    v[3].uv[0] = 0;  v[3].uv[1] = 32;

    c->quadVOff = G.dynVOff;
    c->quadIOff = G.dynIOff;
    memcpy(G.dynCpu + G.dynVOff, v, sizeof(v));
    G.dynVOff += (uint32_t)sizeof(v);

    {
        uint16_t base = (uint16_t)(c->quadVOff / sizeof(BtVertex));
        static const uint16_t pattern[6] = { 0, 1, 2, 0, 2, 3 };
        for (i = 0; i < 6; i++) {
            rel[i] = (uint16_t)(pattern[i] + base);
        }
    }
    memcpy(G.dynCpu + BT_DYN_BYTES + G.dynIOff, rel, sizeof(rel));
    G.dynIOff += (uint32_t)sizeof(rel);
    return 0;
}

/* Resolve a texture view with the white fallback for untextured draws. */
static sg_view texView(uint32_t id) {
    if (id != 0 && id <= (uint32_t)G.nTex && G.tex[id - 1].alive) {
        return G.tex[id - 1].view;
    }
    return G.whiteView;
}

/* DEC-124: the nearest sampler for a material's per-axis wrap, used for CI
 * index textures (a filtered index stream corrupts the palette lookup, but
 * clamping one hides every texel outside the tile). */
static sg_sampler pointWrapSampler(BtWrap s, BtWrap t) {
    int si = (int)s, ti = (int)t;

    if (si < 0 || si > 2) si = 0;
    if (ti < 0 || ti > 2) ti = 0;
    return G.smpPointWrap[si][ti];
}

static sg_sampler linearWrapSampler(BtWrap s, BtWrap t) {
    int si = (int)s, ti = (int)t;

    if (si < 0 || si > 2) si = 0;
    if (ti < 0 || ti > 2) ti = 0;
    return G.smpLinearWrap[si][ti];
}

static int texWidthOf(uint32_t id) {
    if (id != 0 && id <= (uint32_t)G.nTex && G.tex[id - 1].alive) {
        return G.tex[id - 1].w;
    }
    return 1;
}

static int texHeightOf(uint32_t id) {
    if (id != 0 && id <= (uint32_t)G.nTex && G.tex[id - 1].alive) {
        return G.tex[id - 1].h;
    }
    return 1;
}

static void applyUniforms(const DrawCmd *c, const BtMaterialDesc *m) {
    vs_params_t vs;
    fs_params_t fs;
    static const float ident[16] = {
        1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1
    };
    int b;

    memset(&vs, 0, sizeof(vs));
    if (c->isQuad) {
        /* quads: NDC positions scaled by 1/32767, identity projection */
        memcpy(vs.viewProj, ident, sizeof(ident));
        vs.model[0] = 1.0f / 32767.0f;
        vs.model[5] = 1.0f / 32767.0f;
        vs.model[10] = 1.0f / 32767.0f;
        vs.model[15] = 1.0f;
        /* quad uv raw spans 0..32 for the whole texture: divide by 32 */
        vs.vs_b[0] = m->uvScale[0] * (1.0f / 32.0f);
        vs.vs_b[1] = m->uvScale[1] * (1.0f / 32.0f);
        vs.vs_b[2] = m->uvOffset[0];
        vs.vs_b[3] = m->uvOffset[1];
    } else {
        /* mesh uv is N64 S10.5 texels: s spans 32*width, t spans 32*height.
         * DEC-107: a material that says what the N64 tile was (a pack
         * replacement is a bigger image than its tile) divides by that, so the
         * normalisation - and with it wrap, mask and shift - is unchanged. */
        float tw = (float)((m->texSizeN64[0] > 0) ? m->texSizeN64[0]
                                                  : texWidthOf(m->tex0.id));
        float th = (float)((m->texSizeN64[1] > 0) ? m->texSizeN64[1]
                                                  : texHeightOf(m->tex0.id));
        memcpy(vs.viewProj, G.viewProj, sizeof(vs.viewProj));
        memcpy(vs.model, c->model, sizeof(vs.model));
        vs.vs_b[0] = m->uvScale[0] / (32.0f * tw);
        vs.vs_b[1] = m->uvScale[1] / (32.0f * th);
        vs.vs_b[2] = m->uvOffset[0];
        vs.vs_b[3] = m->uvOffset[1];
    }
    for (b = 0; b < c->nBones; b++) {
        memcpy(&vs.bones[b][0], c->bones[b], sizeof(ident));
    }
    /* Only the first nBones matrices are ever read: the shader clamps the bone
     * index to nBones-1, so the rest of the 4 KiB palette can stay zero. */
    vs.vs_a[0] = (float)c->nBones;
    vs.vs_a[3] = m->lodFrac;
    vs.vs_c[0] = c->frameFogMul;
    vs.vs_c[1] = c->frameFogOff;
    vs.vs_c[2] = c->frameFog ? 1.0f : 0.0f;
    /* DEC-125: viewport-z fold (gl_Position.z in the vertex stage). */
    vs.vs_d[0] = c->depth[0];
    vs.vs_d[1] = c->depth[1];
    vs.vs_d[2] = c->depth[2];
    vs.vs_d[3] = c->depth[3];

    memset(&fs, 0, sizeof(fs));
    buildFsParams(c, m, &fs.prim[0]);

    BT_PHASE_CALL(BT_PHASE_SG_APPLY, BT_PHASE_SG_APPLY_OK,
                  sg_apply_uniforms(UB_vs_params, &SG_RANGE(vs)));
    BT_PHASE_CALL(BT_PHASE_SG_APPLY, BT_PHASE_SG_APPLY_OK,
                  sg_apply_uniforms(UB_fs_params, &SG_RANGE(fs)));
}

static BtGlTarget *targetById(uint32_t id) {
    if (id == 0 || id > (uint32_t)G.nTgt || !G.tgt[id - 1].alive) return &G.screen;
    return &G.tgt[id - 1].t;
}

static void replay(void) {
    int i, opened = 0;
    uint32_t activeId = G.nCmds > 0 ? G.cmds[0].targetId : targetId();
    BtGlTarget *t = targetById(activeId);

    /* Always open the pass and commit, even with no draws, so a clear-only
     * frame still renders (bt_clear may be called after bt_frame_begin). */
    BT_PHASE_CALL(BT_PHASE_SG_BEGIN_PASS, BT_PHASE_SG_BEGIN_PASS_OK,
    sg_begin_pass(&(sg_pass){
        .action = {
            .colors[0] = {
                .load_action = G.clearColor ? SG_LOADACTION_CLEAR : SG_LOADACTION_LOAD,
                .clear_value = {
                    (float)((G.clearRGBA >> 0) & 0xFF) * (1.0f / 255.0f),
                    (float)((G.clearRGBA >> 8) & 0xFF) * (1.0f / 255.0f),
                    (float)((G.clearRGBA >> 16) & 0xFF) * (1.0f / 255.0f),
                    (float)((G.clearRGBA >> 24) & 0xFF) * (1.0f / 255.0f),
                },
            },
            .depth = {
                .load_action = G.clearDepth ? SG_LOADACTION_CLEAR : SG_LOADACTION_LOAD,
                .clear_value = 1.0f,
            },
        },
        .attachments = {
            .colors[0] = t->color_att,
            .depth_stencil = t->depth_att,
        },
    }));
    G.passOpen = 1;
    opened = 1;

    if (G.traceOn) {
        fprintf(stderr, "GFXTRACE replay: pass0 target=%u clearColor=%d clearDepth=%d rgba=%08X\n",
                activeId, G.clearColor, G.clearDepth, G.clearRGBA);
        for (i = 0; i < G.nCmds; i++) {
            fprintf(stderr, "GFXTRACE replay seq=%d kind=%s target=%u idx=%d\n",
                    G.cmds[i].seq, cmdKind(&G.cmds[i]), G.cmds[i].targetId, i);
        }
    }

    BT_PHASE_CALL(BT_PHASE_SG_APPLY, BT_PHASE_SG_APPLY_OK,
              sg_apply_viewport(G.viewportX, G.viewportY, G.viewportW, G.viewportH, true));

    for (i = 0; i < G.nCmds; i++) {
        DrawCmd *c = &G.cmds[i];
        /* DEC-117: name the command about to replay: (index << 8) | kind. */
        bt_phase(BT_PHASE_REPLAY_CMD, ((uint32_t)i << 8) | (uint32_t)c->kind);
        if (c->targetId != activeId) {
            if (opened) {
                BT_PHASE_CALL(BT_PHASE_SG_END_PASS, BT_PHASE_SG_END_PASS_OK, sg_end_pass());
                opened = 0;
            }
            activeId = c->targetId;
            t = targetById(activeId);
            BT_PHASE_CALL(BT_PHASE_SG_BEGIN_PASS, BT_PHASE_SG_BEGIN_PASS_OK,
            sg_begin_pass(&(sg_pass){
                .action.colors[0].load_action = SG_LOADACTION_LOAD,
                .action.depth.load_action = SG_LOADACTION_LOAD,
                .attachments.colors[0] = t->color_att,
                .attachments.depth_stencil = t->depth_att,
            }));
            opened = 1;
            BT_PHASE_CALL(BT_PHASE_SG_APPLY, BT_PHASE_SG_APPLY_OK,
                          sg_apply_viewport(G.viewportX, G.viewportY, G.viewportW, G.viewportH, true));
        }
        if (c->scissorOn) {
            int refW = c->scissorRefW > 0 ? c->scissorRefW :
                       (G.scissorRefW > 0 ? G.scissorRefW : G.frameW);
            int refH = c->scissorRefH > 0 ? c->scissorRefH :
                       (G.scissorRefH > 0 ? G.scissorRefH : G.frameH);
            int sx = c->scissorX * t->w / refW;
            int sy = c->scissorY * t->h / refH;
            int sw = c->scissorW * t->w / refW;
            int sh = c->scissorH * t->h / refH;
            BT_PHASE_CALL(BT_PHASE_SG_APPLY, BT_PHASE_SG_APPLY_OK,
                          sg_apply_scissor_rect(sx, sy, sw, sh, true));
        } else {
            BT_PHASE_CALL(BT_PHASE_SG_APPLY, BT_PHASE_SG_APPLY_OK,
                          sg_apply_scissor_rect(0, 0, t->w, t->h, true));
        }
        const BtMaterialDesc *m;
        BtMaterialDesc built;
        PipKey key;
        sg_pipeline pip;
        int baseElem = 0, numElem = 0;

        if (c->isQuad) {
            m = &c->mdesc;
            baseElem = (int)(c->quadIOff / sizeof(uint16_t));
            numElem = 6;
        } else if (c->inlineMat) {
            m = &c->mdesc;
            {
                MeshSlot *s = &G.mesh[c->mesh - 1];
                baseElem = s->subFirst[c->submesh];
                numElem = s->subFirst[c->submesh + 1] - baseElem;
            }
        } else {
            MeshSlot *s = &G.mesh[c->mesh - 1];
            if (c->mat != 0 && c->mat <= (uint32_t)G.nMat && G.mat[c->mat - 1].alive) {
                m = &G.mat[c->mat - 1].desc;
            } else {
                defaultMaterial(&built);
                m = &built;
            }
            baseElem = s->subFirst[c->submesh];
            numElem = s->subFirst[c->submesh + 1] - baseElem;
        }
        if (numElem <= 0) {
            continue;
        }

        key.blend = m->blend;
        key.zTest = m->zTest;
        key.zWrite = m->zWrite;
        key.cull = m->cull;
        key.decal = (m->blend == BT_BLEND_DECAL || m->zDecal) ? 1 : 0;
        key.zLess = (!key.decal && m->zLess) ? 1 : 0;
        pip = pipelineFor(&key);
        if (!pip.id) {
            continue;
        }

        BT_PHASE_CALL(BT_PHASE_SG_APPLY, BT_PHASE_SG_APPLY_OK, sg_apply_pipeline(pip));
        if (c->isQuad) {
            BT_PHASE_CALL(BT_PHASE_SG_APPLY, BT_PHASE_SG_APPLY_OK, sg_apply_bindings(&(sg_bindings){
                .vertex_buffers[0] = G.dynVbuf,
                .index_buffer = G.dynIbuf,
                .views[VIEW_tex0] = texView(m->tex0.id),
                .views[VIEW_tex1] = texView(m->tex1.id != 0 ? m->tex1.id : m->tex0.id),
                .views[VIEW_pal] = texView(m->palette.id),
                .samplers[SMP_smp_linear] = G.smpRepeat,
                .samplers[SMP_smp_point] = G.smpPoint,
                .samplers[SMP_smp_index] = pointWrapSampler(m->wrapS, m->wrapT),
                .samplers[SMP_smp_tex1] = linearWrapSampler(m->tex1WrapS, m->tex1WrapT),
            }));
        } else {
            MeshSlot *s = &G.mesh[c->mesh - 1];
            /* DEC-130: per-axis wrap (see smpLinearWrap). */
            sg_sampler wrap = linearWrapSampler(m->wrapS, m->wrapT);
            /* DEC-124: the CI index stream samples nearest (no filtering) but
             * with the tile's per-axis wrap, so the clamped point sampler no
             * longer collapses an out-of-window ST to the edge texel. */
            sg_sampler indexSmp = pointWrapSampler(m->wrapS, m->wrapT);
            BT_PHASE_CALL(BT_PHASE_SG_APPLY, BT_PHASE_SG_APPLY_OK, sg_apply_bindings(&(sg_bindings){
                .vertex_buffers[0] = s->vbuf,
                .index_buffer = s->ibuf,
                .views[VIEW_tex0] = texView(m->tex0.id),
                .views[VIEW_tex1] = texView(m->tex1.id != 0 ? m->tex1.id : m->tex0.id),
                .views[VIEW_pal] = texView(m->palette.id),
                .samplers[SMP_smp_linear] = wrap,
                .samplers[SMP_smp_point] = G.smpPoint,
                .samplers[SMP_smp_index] = indexSmp,
                .samplers[SMP_smp_tex1] = linearWrapSampler(m->tex1WrapS, m->tex1WrapT),
            }));
        }
        applyUniforms(c, m);
        BT_PHASE_CALL(BT_PHASE_SG_DRAW, BT_PHASE_SG_DRAW_OK,
                      sg_draw(baseElem, numElem, 1));
    }

    if (opened) {
        BT_PHASE_CALL(BT_PHASE_SG_END_PASS, BT_PHASE_SG_END_PASS_OK, sg_end_pass());
    }
    G.passOpen = 0;
    BT_PHASE_CALL(BT_PHASE_SG_COMMIT, BT_PHASE_SG_COMMIT_OK, sg_commit());
}

static void flush_queued(void) {
    int i;

    bt_phase(BT_PHASE_FLUSHQ_BEGIN, (uint32_t)G.nCmds);
    if (!G.inited || !G.frameOpen || G.nCmds == 0) return;

    /* Stage quad geometry, then upload the dynamic pool BEFORE the first
     * bind (sg_write_buffer_transient may only run before the resource is
     * bound in the same frame; binds happen in replay() below). */
    G.dynVOff = 0;
    G.dynIOff = 0;
    for (i = 0; i < G.nCmds; i++) {
        DrawCmd *c = &G.cmds[i];
        if (c->isQuad) {
            stageQuad(c);
        }
    }
    if (G.dynVOff > 0) {
        bt_phase(BT_PHASE_FLUSHQ_WRITE_V, G.dynVOff);
        BT_PHASE_CALL(BT_PHASE_SG_UPDATE, BT_PHASE_SG_UPDATE_OK,
            sg_write_buffer_transient(&(sg_write_buffer_desc){
                .src.data = { G.dynCpu, G.dynVOff },
                .dst.buffer = G.dynVbuf,
                .dst.offset = 0,
            }));
    }
    if (G.dynIOff > 0) {
        bt_phase(BT_PHASE_FLUSHQ_WRITE_I, G.dynIOff);
        BT_PHASE_CALL(BT_PHASE_SG_UPDATE, BT_PHASE_SG_UPDATE_OK,
            sg_write_buffer_transient(&(sg_write_buffer_desc){
                .src.data = { G.dynCpu + BT_DYN_BYTES, G.dynIOff },
                .dst.buffer = G.dynIbuf,
                .dst.offset = 0,
            }));
    }

    bt_phase(BT_PHASE_FLUSHQ_REPLAY, 0);
    replay();
    G.nCmds = 0;
    G.clearColor = 0;
    G.clearDepth = 0;
    bt_phase(BT_PHASE_FLUSHQ_END, 0);
}

void bt_frame_flush(void) {
    flush_queued();
}

void bt_frame_end(void) {
    if (!G.inited || !G.frameOpen) return;
    flush_queued();
    G.frameOpen = 0;
    bt_phase(BT_PHASE_FRAME_END_END, 0);
}

/* ------------------------------------------------------------------ init --- */

int bt_init(const BtInitDesc *d) {
    static const uint8_t whitePixel[4] = { 255, 255, 255, 255 };
    sg_image wimg;
    /* DEC-100: bt_frame_init can precede bt_init; keep the scale it chose. */
    int pendingScale = (!G.inited && G.ndcScale > 0) ? G.ndcScale : 1;

    if (G.inited) {
        btlog("bt_gfx: bt_init called twice");
        return -1;
    }
    memset(&G, 0, sizeof(G));

    sg_setup(&(sg_desc){
        .logger.func = slog_func,
        /* sokol's defaults (128 images, 256 views, 64 pipelines) are smaller
         * than the slot tables above, so a full model viewer would exhaust a
         * pool before it exhausted a table. */
        .buffer_pool_size = 256,
        .image_pool_size = BT_MAX_TEX + 16,
        .view_pool_size = BT_MAX_TEX + 16,
        .pipeline_pool_size = BT_MAX_PIPS + 16,
        .environment.defaults.color_format = SG_PIXELFORMAT_RGBA8,
        .environment.defaults.depth_format = SG_PIXELFORMAT_DEPTH,
        .environment.defaults.sample_count = 1,
    });
    if (!sg_isvalid()) {
        btlog("bt_gfx: sg_setup failed");
        return -2;
    }
    /* DEC-130: no near-plane clipping. Banjo-Tooie runs the F3DEX2.NoN
     * microcode (its ucode text says ".NoN"), which does not clip at the near
     * plane; geometry in front of it still rasterises. GLideN64 reads that
     * flag (GBI.cpp:476) and sets ClampMode::NoNearPlaneClipping (GBI.cpp:342,
     * skipping the per-draw switch in GraphicsDrawer.cpp:149-155), which is
     * glEnable(GL_DEPTH_CLAMP) (opengl_ContextImpl.cpp:110-112); its software
     * clipper skips the near plane too (ClipPolygon.cpp:283). Without this, a
     * character right in front of the camera (the intro's close-up of
     * Kazooie, play cap_11600) is cut away. Depth clamp also stops GL's far
     * clipping; the uber-shader discards past the far plane instead.
     * sokol_gfx never touches GL_DEPTH_CLAMP, so enabling it once holds. On
     * WebGL2 it needs EXT_depth_clamp (same enum, 0x864F); without the
     * extension the web build keeps GL's near clipping. */
#ifdef __EMSCRIPTEN__
    {
        EMSCRIPTEN_WEBGL_CONTEXT_HANDLE ctx = emscripten_webgl_get_current_context();
        if (ctx > 0 && emscripten_webgl_enable_extension(ctx, "EXT_depth_clamp")) {
            glEnable(0x864F);   /* DEPTH_CLAMP_EXT */
        } else {
            btlog("bt_gfx: EXT_depth_clamp unavailable; near-plane clipping stays on");
        }
    }
#else
    glEnable(GL_DEPTH_CLAMP);
#endif

    G.shd = sg_make_shader(uber_shader_desc(sg_query_backend()));
    if (sg_query_shader_state(G.shd) != SG_RESOURCESTATE_VALID) {
        btlog("bt_gfx: uber-shader creation failed");
        sg_shutdown();
        return -3;
    }

    G.smpRepeat = sg_make_sampler(&(sg_sampler_desc){
        .min_filter = SG_FILTER_LINEAR, .mag_filter = SG_FILTER_LINEAR,
        .wrap_u = SG_WRAP_REPEAT, .wrap_v = SG_WRAP_REPEAT });
    G.smpMirror = sg_make_sampler(&(sg_sampler_desc){
        .min_filter = SG_FILTER_LINEAR, .mag_filter = SG_FILTER_LINEAR,
        .wrap_u = SG_WRAP_MIRRORED_REPEAT, .wrap_v = SG_WRAP_MIRRORED_REPEAT });
    G.smpClamp = sg_make_sampler(&(sg_sampler_desc){
        .min_filter = SG_FILTER_LINEAR, .mag_filter = SG_FILTER_LINEAR,
        .wrap_u = SG_WRAP_CLAMP_TO_EDGE, .wrap_v = SG_WRAP_CLAMP_TO_EDGE });
    G.smpPoint = sg_make_sampler(&(sg_sampler_desc){
        .min_filter = SG_FILTER_NEAREST, .mag_filter = SG_FILTER_NEAREST,
        .wrap_u = SG_WRAP_CLAMP_TO_EDGE, .wrap_v = SG_WRAP_CLAMP_TO_EDGE });
    /* DEC-124: nearest samplers carrying each per-axis wrap, for CI index
     * textures (they must not filter, but they must wrap like the tile). */
    {
        static const sg_wrap wrapOf[3] = {
            SG_WRAP_REPEAT, SG_WRAP_MIRRORED_REPEAT, SG_WRAP_CLAMP_TO_EDGE
        };
        int wi, wj;

        for (wi = 0; wi < 3; wi++) {
            for (wj = 0; wj < 3; wj++) {
                G.smpPointWrap[wi][wj] = sg_make_sampler(&(sg_sampler_desc){
                    .min_filter = SG_FILTER_NEAREST,
                    .mag_filter = SG_FILTER_NEAREST,
                    .wrap_u = wrapOf[wi], .wrap_v = wrapOf[wj] });
                G.smpLinearWrap[wi][wj] = sg_make_sampler(&(sg_sampler_desc){
                    .min_filter = SG_FILTER_LINEAR,
                    .mag_filter = SG_FILTER_LINEAR,
                    .wrap_u = wrapOf[wi], .wrap_v = wrapOf[wj] });
            }
        }
    }

    wimg = sg_make_image(&(sg_image_desc){
        .width = 1, .height = 1, .num_mipmaps = 1,
        .pixel_format = SG_PIXELFORMAT_RGBA8, .sample_count = 1,
        .data = SG_RANGE(whitePixel), .label = "bt_white",
    });
    if (sg_query_image_state(wimg) != SG_RESOURCESTATE_VALID) {
        btlog("bt_gfx: white fallback texture failed");
        sg_shutdown();
        return -4;
    }
    G.whiteView = sg_make_view(&(sg_view_desc){ .texture.image = wimg });

    G.dynVbuf = sg_make_buffer(&(sg_buffer_desc){
        .size = BT_DYN_BYTES,
        .usage = { .vertex_buffer = true, .write_transient = true },
        .label = "bt_dyn_vb",
    });
    G.dynIbuf = sg_make_buffer(&(sg_buffer_desc){
        .size = BT_DYN_IBYTES,
        .usage = { .index_buffer = true, .write_transient = true },
        .label = "bt_dyn_ib",
    });
    G.dynCpu = (uint8_t *)malloc(BT_DYN_BYTES + BT_DYN_IBYTES);
    G.cmds = (DrawCmd *)calloc(BT_MAX_CMDS, sizeof(DrawCmd));
    if (!G.dynCpu || !G.cmds) {
        btlog("bt_gfx: out of memory in bt_init");
        bt_shutdown();
        return -5;
    }

    {
        int s = (d && d->scale > 0) ? clamp_scale(d->scale) : pendingScale;
        int w = (d && d->width > 0) ? d->width : 320;
        int h = (d && d->height > 0) ? d->height : 240;
        G.ndcScale = s;
        /* DEC-100: the implicit screen target holds the whole scaled frame. */
        if (bt_gl_target_create(&G.screen, w * s, h * s) != 0) {
            btlog("bt_gfx: implicit screen target failed");
            bt_shutdown();
            return -6;
        }
    }

    G.fogOn = 0;
    G.clearColor = 1;
    G.clearDepth = 1;
    G.clearRGBA = 0xFF000000u;   /* opaque black */
    G.inited = 1;
    return 0;
}

void bt_shutdown(void) {
    int i;
    for (i = 0; i < G.nPips; i++) {
        sg_destroy_pipeline(G.pips[i]);
    }
    for (i = 0; i < G.nTex; i++) {
        if (G.tex[i].alive) {
            sg_destroy_view(G.tex[i].view);
            sg_destroy_image(G.tex[i].img);
        }
    }
    for (i = 0; i < G.nMesh; i++) {
        if (G.mesh[i].alive) {
            sg_destroy_buffer(G.mesh[i].vbuf);
            sg_destroy_buffer(G.mesh[i].ibuf);
            free(G.mesh[i].subFirst);
            free(G.mesh[i].subMat);
        }
    }
    for (i = 0; i < G.nTgt; i++) {
        if (G.tgt[i].alive) {
            bt_gl_target_destroy(&G.tgt[i].t);
        }
    }
    if (G.screen.ready) {
        bt_gl_target_destroy(&G.screen);
    }
    if (G.dynVbuf.id) {
        sg_destroy_buffer(G.dynVbuf);
    }
    if (G.dynIbuf.id) {
        sg_destroy_buffer(G.dynIbuf);
    }
    free(G.dynCpu);
    free(G.cmds);
    G.dynCpu = NULL;
    G.cmds = NULL;
    if (sg_isvalid()) {
        sg_shutdown();
    }
    memset(&G, 0, sizeof(G));
}
