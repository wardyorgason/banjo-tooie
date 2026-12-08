/* bt_gfx: small C renderer API (C99). No C++ in this header. */
#ifndef BTREND_BT_GFX_H
#define BTREND_BT_GFX_H

#include <stdint.h>

/* Handles. An id of 0 means none. */
typedef struct { uint32_t id; } BtTex;
typedef struct { uint32_t id; } BtMesh;
typedef struct { uint32_t id; } BtTarget;
typedef struct { uint32_t id; } BtMaterial;

typedef enum { BT_FMT_RGBA8, BT_FMT_R8_INDEX, BT_FMT_PALETTE_RGBA8 } BtTexFormat;
typedef enum { BT_WRAP_REPEAT, BT_WRAP_MIRROR, BT_WRAP_CLAMP } BtWrap;
typedef enum { BT_BLEND_OPAQUE, BT_BLEND_ALPHA, BT_BLEND_ADD, BT_BLEND_DECAL, BT_BLEND_ALPHATEST } BtBlend;

/* The 8 model combiners of RENDERER-PLAN.md section 4.1, by name, plus BT_CC_CUSTOM.
 *
 *   BT_CC_TEX_PRIM_ENV          FC129804 3F15FFFF  lerp(PRIM, TEXEL0, ENV)        TEXEL0*SHADE
 *   BT_CC_SHADE_PRIM_ENV        FC62FE04 3F15F9FF  lerp(PRIM, 1, ENV)             SHADE
 *   BT_CC_MIP_LERP              FC269804 1F14FFFF  lerp(TEXEL0, TEXEL1, LOD_FRAC)  TEXEL0*SHADE
 *   BT_CC_TEX_PRIM_ENV_PRIM_A   FC129604 3F15FFFF  lerp(PRIM, TEXEL0, ENV)        TEXEL0*PRIM
 *   BT_CC_TEX_PRIM_ENV_ALT      FC1299FF 3F15FE3F  lerp(PRIM, TEXEL0, ENV)        TEXEL0*SHADE
 *   BT_CC_TEX1_PRIM_LERP        FC219804 1F14FFFF  lerp(TEXEL0, TEXEL1, PRIM)     TEXEL0*SHADE
 *   BT_CC_SHADE_PRIM_ENV_PRIM_A FC62FE04 3F15F7FF  lerp(PRIM, 1, ENV)             PRIM
 *   BT_CC_MIP_LERP_PRIM_A       FC269604 1F14FFFF  lerp(TEXEL0, TEXEL1, LOD_FRAC)  TEXEL0*PRIM
 *   BT_CC_CUSTOM                raw words in BtMaterialDesc.combineWords
 */
typedef enum {
    BT_CC_TEX_PRIM_ENV,
    BT_CC_SHADE_PRIM_ENV,
    BT_CC_MIP_LERP,
    BT_CC_TEX_PRIM_ENV_PRIM_A,
    BT_CC_TEX_PRIM_ENV_ALT,
    BT_CC_TEX1_PRIM_LERP,
    BT_CC_SHADE_PRIM_ENV_PRIM_A,
    BT_CC_MIP_LERP_PRIM_A,
    BT_CC_CUSTOM
} BtCombiner;

typedef struct {
    BtCombiner combiner;
    BtBlend blend;
    uint8_t zTest, zWrite, cull, fog, lighting, texgen, alphaRef;
    BtTex tex0, tex1, palette;
    BtWrap wrapS, wrapT;
    /* DEC-124: G_TF_POINT (otherModeH bits 12-13 == 0) means the RDP samples
     * the nearest texel; GLideN64 binds FILTER_NEAREST for it
     * (Textures.cpp:1888-1889). bt records the flag, but the backend does not
     * yet sample with it: a NEAREST sampler measured worse on every set
     * (cap_1134 whole 46.44 -> 46.54, R1 38.89 -> 39.16, R2 47.85 -> 48.26;
     * A6 cull 17.10 -> 17.22, play 8.88 -> 8.89), so the linear sampler stays.
     * tests/test_wrap.c checks the rule this flag encodes. */
    uint8_t pointFilter;
    /* DEC-129: othermode L ZMODE_DEC, whatever the blend class. A decal with
     * FORCE_BL and an alpha blender (render mode 0x0C184DD8, the game's
     * segment-3 entry 0x1A0) is classed translucent, which lost the depth
     * bias: the decal z-fought the face it lies on (model 1893). GLideN64
     * applies the polygon offset for ZMODE_DEC in every blend mode. */
    uint8_t zDecal;
    /* DEC-129: depth test LESS instead of LEQUAL. GLideN64 compares
     * ZMODE_OPA and ZMODE_XLU with GL_LESS ("Infront") and only ZMODE_INTER
     * and ZMODE_DEC with GL_LEQUAL (GraphicsDrawer.cpp:118-138). A face drawn
     * twice at the same depth (a two-sided billboard: front and back face
     * share their vertices, model 1819) keeps its first draw there; with
     * LEQUAL the second, darker face replaced it. 0 keeps LEQUAL. */
    uint8_t zLess;
    float uvScale[2], uvOffset[2];
    /* DEC-107: the N64 tile's texel size (0 = derive from the texture, as
     * before). A replacement texture from a pack is larger than its tile, and
     * the mesh uv normalisation must still divide by the tile size so wrap,
     * mask and shift behave exactly as they did. */
    int texSizeN64[2];
    uint32_t combineWords[2];  /* G_SETCOMBINE words, used when combiner == BT_CC_CUSTOM */
    float lodFrac;             /* added by T6: LOD_FRAC input of the mip combiners (0 = level 0) */
    float fogMul, fogOff;       /* F3DEX2 depth/w fog alpha: z/w * mul + off */
    uint8_t fogColor[4];       /* F3DEX2 SETFOGCOLOR */
    /* DEC-124: per-axis tile wrap. texWindow is the resolved tile window in
     * TEXELS: {uls/4, ult/4, lrs/4, lrt/4} (the 10.2 bounds converted).
     * uvClamp[axis] is 1 for a clamp-only tile (G_TX_CLAMP without
     * G_TX_MIRROR), uvMirror[axis] is 1 for G_TX_MIRROR, and uvMask[axis] is
     * the tile mask (log2 of the wrap size in texels, 0 = no mask). GLideN64
     * applies these per axis in the shader
     * (glsl_CombinerProgramBuilderFast.cpp:1290-1310); bt picked one sampler
     * from wrapS and used it for both axes, so T followed S. */
    float texWindow[4];
    uint8_t uvClamp[2], uvMirror[2], uvMask[2];
    /* DEC-132: the TEXEL1 tile's own coordinate mapping, used when tex1.id is
     * set. GLideN64 gives each tile its own offset, shift scale and
     * clamp/wrap/mirror (UTextureEngine,
     * glsl_CombinerProgramUniformFactoryAccurate.cpp:192-330, applied per
     * tile in glsl_CombinerProgramBuilderAccurate.cpp:1115-1172):
     *   local1 = v_uv * tex1Scale + tex1Offset   (tile-1 texels, from uls1)
     *   local1 = clampWrapMirror(local1)         (tex1Clamp/Mirror/Mask)
     *   uv1    = local1 / tex1Size
     * v_uv * size0 is the draw's texel S/T, so tex1Scale = size0 * shift
     * scale of tile 1 and tex1Offset = -uls1. tex1Mask 0 = no mask. */
    float tex1Scale[2], tex1Offset[2];
    int tex1Size[2];
    uint8_t tex1Clamp[2], tex1Mirror[2], tex1Mask[2];
    BtWrap tex1WrapS, tex1WrapT;
    /* DEC-132: GLideN64 mipmap() (glsl_CombinerProgramBuilderAccurate.cpp
     * :738-790). tex1Lod: the combiner reads LOD_FRACTION, so the fragment
     * stage computes it from the screen-space texel rate; tex1TileLod: G_TL_LOD
     * also picks TEXEL0/TEXEL1 by LOD from tex0 and tex1's mip levels (tex1
     * level n is tile + 1 + n); tex1MaxTile: gSP.texture.level. */
    uint8_t tex1Lod, tex1TileLod, tex1MaxTile;
} BtMaterialDesc;

typedef struct {               /* one vertex, host order */
    int16_t pos[3]; uint8_t bone; uint8_t pad;
    int16_t uv[2];
    uint8_t rgbaOrNormal[4];
} BtVertex;

typedef struct {               /* backend setup */
    int width, height;
    int scale;                 /* DEC-100: internal resolution scale 1..3 for the
                                * implicit screen target; <= 0 means 1. */
    void *context;             /* backend-specific (EGL context on native, none on web) */
} BtInitDesc;

/* setup */
int  bt_init(const BtInitDesc *d);
void bt_shutdown(void);

/* DEC-100: internal resolution scale, in force from the next bt_frame_begin.
 * The caller then works in N64-sized coordinates (the frame width/height) while
 * every target, the viewport and the scissor are s times larger. Returns the
 * clamped scale (1..3); 0 or a negative value selects the default of 1. */
int  bt_gfx_set_scale(int s);
int  bt_gfx_scale(void);

/* tests (added by T6): where "logged" messages go. NULL restores stderr. */
typedef void (*BtLogFn)(const char *msg);
void bt_log_set_callback(BtLogFn fn);

/* resources */
BtTex      bt_tex_create(int w, int h, BtTexFormat fmt, const void *pixels, int mipLevels);
void       bt_tex_update(BtTex t, const void *pixels);           /* palette anims, dynamic textures */
void       bt_tex_destroy(BtTex t);
BtMaterial bt_material_create(const BtMaterialDesc *d);
void       bt_material_destroy(BtMaterial m);
BtMesh     bt_mesh_create(const BtVertex *v, int nv, const uint16_t *idx, int ni,
                          const uint16_t *submeshFirst, const BtMaterial *submeshMat, int nsub);
void       bt_mesh_update_vertices(BtMesh m, int first, int count, const BtVertex *v); /* CPU vertex mods */
void       bt_mesh_destroy(BtMesh m);
/* DEC-100: w,h are N64-frame pixels; the backing images are created at w*s x
 * h*s (the internal resolution scale), depth included. */
BtTarget   bt_target_create(int w, int h, int withDepth);
void       bt_target_destroy(BtTarget t);

/* frame */
void bt_frame_begin(int width, int height, int widescreen);
void bt_frame_end(void);
void bt_frame_flush(void);  /* replay queued draws, then continue recording */
void bt_target_bind(BtTarget t);                 /* 0 = screen */
void bt_target_present(BtTarget target);
/* DEC-95: present a caller-filled RGBA8 image (top row first) at the top-left
 * of the screen target. Used for a VI buffer the RDP did not draw this frame:
 * GLideN64 shows such a buffer from RDRAM (RDRAMtoColorBuffer). */
void bt_present_rgba8(const uint8_t *rgba8, int w, int h);
void bt_clear(const uint8_t rgba[4], int color, int depth);
void bt_scissor(int x, int y, int w, int h);
void bt_scissor_scaled(int x, int y, int w, int h, int refW, int refH);
void bt_viewport(int x, int y, int w, int h);
void bt_camera(const float viewProj[16], float perspNorm);
void bt_fog(const uint8_t rgba[4], float nearZ, float farZ);
void bt_light(const float dir[3], const uint8_t col[4], const uint8_t amb[4]);

/* 3D */
void bt_draw_mesh(BtMesh m, int submesh, const float model[16],
                  const float *bonePalette, int nBones,
                  const uint8_t prim[4], const uint8_t env[4]);
/* Per-draw F3DEX2 fog override; captures fog state with deferred draws. */
void bt_draw_mesh_fog(BtMesh m, int submesh, const float model[16],
                      const uint8_t prim[4], const uint8_t env[4],
                      int enabled, float mul, float off, const uint8_t fog[4]);
/* DEC-125: set the depth uniform the NEXT recorded draw uses (gl_Position.z =
 * clip.z*s2 + clip.w*(t2m1), matching GLideN64's viewport-z fragment mapping).
 * Captured into the DrawCmd by drawMeshCommon, so it must be called before
 * each bt_draw_mesh* whose draws should carry it; recorded 2D quads/fills keep
 * the identity default set by pushCmd. s2 = 2*vscale[2]/1024,
 * t2m1 = 2*vtrans[2]/1024 - 1 (identity (1,0) when no viewport was received).
 *
 * KNOWN LIMITATION (DEC-125, not implemented): when othermodeL bit 2 selects
 * G_ZS_PRIM, GLideN64 writes the constant gDP.primDepth.z as the fragment
 * depth instead of the mapped vertex depth (glsl_CombinerProgramBuilderCommon
 * writeDepth: uDepthSource != 0 -> uPrimDepth). primDepth and zsrc are decoded
 * and carried here for that purpose, but the shader still uses the vertex
 * depth; no measured capture issues G_SETPRIMDEPTH (0xEE), so this cannot
 * affect the current captures. Adding it needs a fragment-stage gl_FragDepth
 * (or a vertex-stage constant) gated on zsrc. */
void bt_depth_uniform(float s2, float t2m1, float primDepth, int zsrc);
/* Added by T6: same as bt_draw_mesh but returns an error code, so callers can
 * check limits (nBones > 64 fails; invalid handles are ignored and logged). */
int  bt_draw_mesh_checked(BtMesh m, int submesh, const float model[16],
                          const float *bonePalette, int nBones,
                          const uint8_t prim[4], const uint8_t env[4]);
void bt_draw_mesh_override(BtMesh m, int submesh, const float model[16], const BtMaterialDesc *ovr,
                           const uint8_t prim[4], const uint8_t env[4]);

/* 2D */
/* Screen-space quad, top-left origin (y down), NDC-derived pixel coords.
 * x,y,w,h are in pixels of the current target. rgba multiplies the texture. */
void bt_draw_quad(BtTex t, BtTex palette, float x, float y, float w, float h,
                  float s0, float t0, float s1, float t1, const uint8_t rgba[4], BtBlend b);
/* Screen-space filled rectangle, top-left origin, write-in (no blending). */
void bt_draw_fill(int x, int y, int w, int h, const uint8_t rgba[4]);
/* Screen-space quad using a cached BtMaterial (frame renderer TEXRECT path).
 * UVs are normalised texture coordinates; rgba multiplies the sampled texel. */
void bt_draw_material_quad(BtMaterial m, float x, float y, float w, float h,
                           float s0, float t0, float s1, float t1,
                           const uint8_t rgba[4]);
/* DEC-130: the same quad with the draw's G_SETPRIMCOLOR / G_SETENVCOLOR, which
 * the material's combiner reads as PRIM and ENV (bt_draw_material_quad passes
 * white for both). */
void bt_draw_material_quad_pe(BtMaterial m, float x, float y, float w, float h,
                              float s0, float t0, float s1, float t1,
                              const uint8_t rgba[4], const uint8_t prim[4],
                              const uint8_t env[4]);

/* effects */
void bt_copy_screen_to_tex(BtTex dst);           /* freeze frame, bubble lens */
int  bt_read_depth(int x, int y, float *depth01, int nPoints);  /* lens flare; may be one frame late */
void bt_read_color(BtTarget t, void *rgba5551);  /* jiggy game CPU patch; slow path */
int  bt_target_read_rgba8(BtTarget t, void *rgba8, int w, int h);

/* tests */
int  bt_read_screen_rgba8(void *out, int w, int h);

/* Added by T7: show the screen target on the browser canvas (Emscripten only;
 * a no-op natively). width/height are the canvas size in pixels. Call after
 * bt_frame_end(). */
void bt_present(int width, int height);

#endif /* BTREND_BT_GFX_H */
