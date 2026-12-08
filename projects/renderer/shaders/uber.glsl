// bt_gfx uber-shader (task T6). One shader covers the 8 model combiners of
// RENDERER-PLAN.md section 4.1 (BtCombiner values, by name) and BT_CC_CUSTOM
// (raw G_SETCOMBINE words unpacked on the CPU into canonical mux sources),
// plus alpha compare, fog, CI palette lookup and 2-matrix-range skinning.
// Blend/depth/cull state lives in the sokol pipeline, not here.
//
// Built with sokol-shdc for glsl410:glsl300es:wgsl.

// ---------------------------------------------------------------- vertex ---

@vs vs
// One block for the vertex stage: the mat4[64] bone palette folds in here so
// the block stays under SG_MAX_UNIFORMBLOCK_MEMBERS (16), because a std140
// mat4[64] counts as a single member.
layout(binding=0) uniform vs_params {
    mat4 viewProj;
    mat4 model;
    mat4 bones[64];   // skinning palette; unused when nBones == 0
    vec4 vs_a;        // nBones, -, -, lodFrac
    vec4 vs_b;        // uvScale.xy, uvOffset.xy
    vec4 vs_c;        // F3DEX2 fog multiplier, offset, enable, reserved
    vec4 vs_d;        // DEC-125 depth: 2s, 2t-1 (viewport z fold), primDepth, zsrc
                      // defaults (1,0,0,0): gl_Position.z = clip.z unchanged
};

// BtVertex: pos int16[3] + bone u8 + pad u8 read as one short4 (w = bone,
// pad must be 0), uv int16[2] as short2 (N64 S10.5), colour as ubyte4n.
in ivec4 a_pos;
in ivec2 a_uv;
in vec4 a_rgba;

out vec4 v_rgba;
out vec2 v_uv;
out float v_lodFrac;
out float v_clipW;    // clip.w == view depth, drives fog
out float v_clipZ;    // DEC-130: unfolded clip.z, for the far-plane test

void main() {
    vec4 p = vec4(float(a_pos.x), float(a_pos.y), float(a_pos.z), 1.0);
    if (vs_a.x > 0.5) {
        int nb = int(vs_a.x + 0.5);
        int b = clamp(a_pos.w & 0xFF, 0, nb - 1);
        p = bones[b] * p;
    }
    vec4 clip = viewProj * model * p;
    v_clipW = clip.w;
    v_clipZ = clip.z;
    v_rgba = a_rgba;
    if (vs_c.z > 0.5) {
        v_rgba.a = clamp(clip.z / clip.w * vs_c.x + vs_c.y, 0.0, 1.0);
    }
    v_uv = vec2(a_uv) * vs_b.xy + vs_b.zw;   /* vs_b normalises S10.5 raw */
    v_lodFrac = vs_a.w;
    /* DEC-125: fold the N64 viewport's z scale/translate into clip z, the way
     * the x/y fold sits in the model matrix (frame_geom.c build_model).
     * GLideN64 maps ndc z through (vscale[2], vtrans[2]) in the fragment stage
     * (glsl_CombinerProgramBuilderCommon.cpp:1146, UniformFactoryCommon.cpp:514),
     * so its written depth is s*ndc + t with s = vscale[2]/1024 and t =
     * vtrans[2]/1024; bt's implicit GL mapping gives (ndc+1)/2, which lands the
     * far plane at 1.0 = the depth clear value instead of side A's 0.998.
     * Applied here rather than after the fog read above, which stays on the
     * unfolded clip.z. Defaults vs_d = (1,0) leave gl_Position = clip. */
    gl_Position = vec4(clip.xy, clip.z * vs_d.x + clip.w * vs_d.y, clip.w);
}
@end

// ------------------------------------------------------------ fragment ---

@fs fs
layout(binding=1) uniform fs_params {
    vec4 prim;    // primitive colour (tint)
    vec4 env;     // environment colour: rgb = cycle-1 lerp factor, a = cycle-2 alpha
    vec4 fs_a;    // mode, alphaRef, flags, pack0
    vec4 fs_b;    // pack1..pack4
    vec4 fs_c;    // pack5..pack7, unused
    vec4 fog;     // legacy fog.rgb, fog enable (a)
    vec4 fogNF;   // legacy fog near, far; zw = DEC-54 half-texel uv shift
    vec4 f3FogColor; // F3DEX2 fog RGB, enabled in .a
    vec4 fs_d;    // DEC-124: tile window lo.xy, hi.xy in tile-texel units
    vec4 fs_e;    // DEC-124: clamp S, clamp T, mirror S, mirror T
    vec4 fs_f;    // DEC-124: mask S, mask T, 1/kS, 1/kT
    vec4 fs_g;    // DEC-132: TEXEL1 tile: scale S, T, offset S, T (v_uv -> tile-1 texels)
    vec4 fs_h;    // DEC-132: TEXEL1 tile: size S, T (texels), mask S, T
    vec4 fs_i;    // DEC-132: TEXEL1 tile: clamp S, T, mirror S, T
    vec4 fs_j;    // DEC-132: LOD: tile-0 size S, T (texels), render scale, max tile
};

/* DEC-124: GLideN64's per-axis tile mapping, as the reference build runs it
 * (glsl_CombinerProgramBuilderAccurate.cpp:1119-1134, clampWrapMirror, with
 * the enables from glsl_CombinerProgramUniformFactoryAccurate.cpp:296-302;
 * the replay keeps enableInaccurateTextureCoordinates = 0, Config.cpp:52, so
 * the Accurate builder is the one side A draws with).
 *
 * The coordinate is TILE-RELATIVE texels: GLideN64 subtracts the tile origin
 * uTexOffset = fuls before the mapping (glsl_CombinerProgramUniformFactoryFast
 * .cpp:214-227, Accurate factory:241-251), so the wrap and the mirror are
 * anchored at uls/ult, not at the image origin. bt used to wrap absolute
 * texels, which shifts every masked tile whose origin is not a multiple of
 * the mask size.
 *
 *   local = t - lo
 *   if (clamp || mask == 0) local = clamp(local, 0, hi - lo)  // span = w-1
 *   if (mask > 0) {
 *       if (mirror && mod(local, 2*size) >= size) local = mod(-local - 1, size)
 *       local = mod(local, size)
 *   }
 * The clamp is on when the tile has NO mask at all (aTexClampEn = masks == 0
 * ? 1 : clamps) and the wrap and the mirror need a mask (aTexWrapEn = masks
 * != 0, aTexMirrorEn = masks != 0 ? mirrors : 0). Everything is continuous
 * (not floored): the mirror is mod(-x - 1, size), which reflects about the
 * texel grid centre, so it is one texel off from the 2*size - p form bt had.
 * A negative mask means the mapping is off for that axis (BT_UV_CLAMP=0), so
 * the raw coordinate is returned untouched. */
float wrap_axis(float t, float lo, float hi, float doClamp, float doMirror, float mask) {
    float local, span, w;

    if (mask < 0.0) return t;
    local = t - lo;
    span = max(hi - lo, 0.0);
    if (doClamp > 0.5 || mask < 0.5) {
        local = clamp(local, 0.0, span);
    }
    if (mask >= 0.5) {
        w = exp2(mask);
        if (doMirror > 0.5 && mod(local, 2.0 * w) >= w) {
            local = mod(-local - 1.0, w);
        }
        local = mod(local, w);
    }
    return lo + local;
}

// flags (fs_a.z): 1 = CI palette lookup, 2 = fog, 4 = evaluate cycle 2
// (BT_CC_CUSTOM only; the named combiners spell their cycle 2 out directly),
// 8 = point-filtered CI draw (RDP G_TF_POINT), so CI stays nearest,
// 16 = tex1 is the TEXEL1 tile (DEC-132), mapped through fs_g/fs_h/fs_i,
// 32 = compute LOD_FRACTION per pixel (fs_j), 64 = G_TL_LOD: pick
// TEXEL0/TEXEL1 by LOD from tex0 and tex1's mip levels.
// BT_CC_CUSTOM mux fields are packed two per float: value = lo + hi * 64,
// decoded on the CPU from the raw G_SETCOMBINE words.

layout(binding=0) uniform texture2D tex0;
layout(binding=1) uniform texture2D tex1;
layout(binding=2) uniform texture2D pal;
layout(binding=0) uniform sampler smp_linear;   // material wrap (repeat/mirror/clamp)
layout(binding=2) uniform sampler smp_point;    // palette lookup (nearest, clamp)
/* DEC-124: the CI index stream is point-sampled so filtering cannot blend two
 * indices, but it must still WRAP the way the tile does. It used to sample
 * through smp_point, which is CLAMP_TO_EDGE, so a CI triangle whose ST left
 * the tile showed the edge row over its whole surface (cap_1134 seq 1872,
 * T = 73.5..88 on a 64-row texture: every texel clamped to row 63). */
layout(binding=3) uniform sampler smp_index;    // CI index texels (nearest, material wrap)
/* DEC-132: the TEXEL1 tile's own wrap (its cms/cmt), when flags bit 16 says
 * tex1 is a tile of its own. */
layout(binding=4) uniform sampler smp_tex1;

in vec4 v_rgba;
in vec2 v_uv;
in float v_lodFrac;
in float v_clipW;
in float v_clipZ;

out vec4 frag_color;

// ---- named combiners: BtCombiner in include/bt_gfx.h ----------------------
#define CC_TEX_PRIM_ENV            0
#define CC_SHADE_PRIM_ENV          1
#define CC_MIP_LERP                2
#define CC_TEX_PRIM_ENV_PRIM_A     3
#define CC_TEX_PRIM_ENV_ALT        4
#define CC_TEX1_PRIM_LERP          5
#define CC_SHADE_PRIM_ENV_PRIM_A   6
#define CC_MIP_LERP_PRIM_A         7
#define CC_CUSTOM                  8

// ---- canonical mux sources (CPU expands the raw G_CCMUX/G_ACMUX fields) ----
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
#define SRC_PRIM_LOD   14   // approximated as 0 on the GPU (see T6 report)
#define SRC_COMBINED_A 15

// Everything the generic 2-cycle decoder reads, in one value so the helpers
// can take it as a parameter (GLSL has no accessible locals across functions).
struct Ctx {
    vec4 prim;
    vec4 env;
    vec4 shade;
    vec4 t0;
    vec4 t1;
    float lod;
    vec3 comb;    // cycle-1 colour result
    float combA;  // cycle-1 alpha result
};

vec3 rgbSrc(int id, Ctx x) {
    if (id == SRC_ZERO)       { return vec3(0.0); }
    if (id == SRC_ONE)        { return vec3(1.0); }
    if (id == SRC_TEXEL0)     { return x.t0.rgb; }
    if (id == SRC_TEXEL1)     { return x.t1.rgb; }
    if (id == SRC_PRIM)       { return x.prim.rgb; }
    if (id == SRC_SHADE)      { return x.shade.rgb; }
    if (id == SRC_ENV)        { return x.env.rgb; }
    if (id == SRC_TEXEL0_A)   { return vec3(x.t0.a); }
    if (id == SRC_TEXEL1_A)   { return vec3(x.t1.a); }
    if (id == SRC_PRIM_A)     { return vec3(x.prim.a); }
    if (id == SRC_SHADE_A)    { return vec3(x.shade.a); }
    if (id == SRC_ENV_A)      { return vec3(x.env.a); }
    if (id == SRC_LOD_FRAC)   { return vec3(x.lod); }
    if (id == SRC_COMBINED)   { return x.comb; }
    if (id == SRC_COMBINED_A) { return vec3(x.combA); }
    return vec3(0.0);         // SRC_PRIM_LOD approximated as 0
}

float alphaSrc(int id, Ctx x) {
    if (id == SRC_ZERO)       { return 0.0; }
    if (id == SRC_ONE)        { return 1.0; }
    if (id == SRC_TEXEL0 || id == SRC_TEXEL0_A) { return x.t0.a; }
    if (id == SRC_TEXEL1 || id == SRC_TEXEL1_A) { return x.t1.a; }
    if (id == SRC_PRIM  || id == SRC_PRIM_A)    { return x.prim.a; }
    if (id == SRC_SHADE || id == SRC_SHADE_A)   { return x.shade.a; }
    if (id == SRC_ENV   || id == SRC_ENV_A)     { return x.env.a; }
    if (id == SRC_LOD_FRAC)   { return x.lod; }
    if (id == SRC_COMBINED || id == SRC_COMBINED_A) { return x.combA; }
    return 0.0;               // SRC_PRIM_LOD approximated as 0
}

/* DEC-124 part 2: GLideN64 filters CI textures by decoding the 4 neighbouring
 * indices and filtering the PALETTE COLOURS (a CI image is expanded to RGBA
 * before its sampler runs), so rock and terrain show gradients instead of the
 * flat bands of nearest-index sampling. Same 4-tap here.
 *
 * The taps go through the SAME smp_index sampler with textureOffset, so the
 * wrap of each neighbour (repeat/mirror/clamp, or the clampWrapMirror window
 * when uv has already been through wrap_axis) is decided by exactly the code
 * part 1 chose for the index stream - texelFetch could not see any of it.
 *
 * Fetching rather than filtering keeps the palette a separate texture, so
 * bt_tex_update still animates it. uv is a fraction of the image, so texels
 * are uv * size, the sample sits at p, and the bracketing texels are
 * floor(p - 0.5) and its neighbour with fraction p - 0.5 (a texel's centre is
 * at +0.5). Draws with the RDP G_TF_POINT filter (flags bit 8) stay nearest,
 * like GLideN64's FILTER_NEAREST. */
vec4 palFetch(float index) {
    return texture(sampler2D(pal, smp_point), vec2((index + 0.5) / 256.0, 0.5));
}

/* tex0.r is an 8-bit index; palette lookup of a sampled index texel. */
vec4 indexColour(vec4 t) {
    return palFetch(floor(t.r * 255.0 + 0.5));
}

vec4 ciFiltered(vec2 uv) {
    ivec2 sz = textureSize(sampler2D(tex0, smp_index), 0);
    vec2 st = uv * vec2(sz);
    vec2 base = floor(st - 0.5);
    vec2 f = st - 0.5 - base;
    vec2 c = (base + 0.5) / vec2(sz);        /* centre of the base texel */
    vec4 c00 = indexColour(textureOffset(sampler2D(tex0, smp_index), c, ivec2(0, 0)));
    vec4 c10 = indexColour(textureOffset(sampler2D(tex0, smp_index), c, ivec2(1, 0)));
    vec4 c01 = indexColour(textureOffset(sampler2D(tex0, smp_index), c, ivec2(0, 1)));
    vec4 c11 = indexColour(textureOffset(sampler2D(tex0, smp_index), c, ivec2(1, 1)));
    return mix(mix(c00, c10, f.x), mix(c01, c11, f.x), f.y);
}

void main() {
    int flags = int(fs_a.z + 0.5);
    int mode = int(fs_a.x + 0.5);
    int ci = (flags & 1) != 0 ? 1 : 0;

    /* CI index textures must be point-sampled or filtering corrupts indices. */
    /* DEC-124: per-axis clamp/wrap/mirror at the tile window. v_uv is
     * texel * k where k = uvScale / tileSize (applyUniforms), so texel =
     * v_uv / fs_f.zw; fs_d is the window in texels. Map in texels, then scale
     * back. */
    vec2 uv = v_uv;
    uv.x = wrap_axis(v_uv.x / fs_f.z, fs_d.x, fs_d.z, fs_e.x, fs_e.z, fs_f.x) * fs_f.z;
    uv.y = wrap_axis(v_uv.y / fs_f.w, fs_d.y, fs_d.w, fs_e.y, fs_e.w, fs_f.y) * fs_f.w;
    /* DEC-54: half a texel (uv units) for a bilinear triangle, else 0, so the
     * linear sample puts texel n's centre on whole S/T as GLideN64's Accurate
     * texture engine does (see buildFsParams fs[26..27]). */
    uv += fogNF.zw;
    vec4 t0 = ci != 0
        ? texture(sampler2D(tex0, smp_index), uv)
        : texture(sampler2D(tex0, smp_linear), uv);
    vec4 t1;
    vec2 uv1 = uv;
    float lodF = v_lodFrac;
    if ((flags & 16) != 0) {
        /* DEC-132: GLideN64 textureEngine1: tile-1 texels = texCoord *
         * shiftScale1 - offset1, then clampWrapMirror with tile 1's own
         * enables (glsl_CombinerProgramBuilderAccurate.cpp:1115-1172). The
         * clamp keeps the coordinate inside 0..size-1 (span = size - 1). */
        vec2 l1 = v_uv * fs_g.xy + fs_g.zw;
        float m1s = fs_h.z > 0.5 ? fs_h.z : 0.0;
        float m1t = fs_h.w > 0.5 ? fs_h.w : 0.0;
        l1.x = wrap_axis(l1.x, 0.0, fs_h.x - 1.0, fs_i.x, fs_i.z, m1s);
        l1.y = wrap_axis(l1.y, 0.0, fs_h.y - 1.0, fs_i.y, fs_i.w, m1t);
        /* Same texel convention as tex0 (uv = texel / size). */
        /* DEC-54: the same half-texel shift as tex0 (textureEngine1). */
        uv1 = (l1 + (fogNF.z > 0.0 ? 0.5 : 0.0)) / fs_h.xy;
        t1 = textureLod(sampler2D(tex1, smp_tex1), uv1, 0.0);
    } else {
        t1 = texture(sampler2D(tex1, smp_linear), uv);
    }

    /* CI palette lookup: tex0 holds 8-bit indices, pal is a 256x1 RGBA8
     * palette. Applies before the combiner, so any combiner can be a CI one.
     * DEC-124 part 2: the draw's own filter decides the lookup — a
     * point-filtered draw reads one index, everything else filters the four
     * surrounding PALETTE COLOURS, as GLideN64 does. ciFiltered takes uv as an
     * image fraction and converts to texels itself. */
    if (ci != 0) {
        if ((flags & 8) != 0) {
            float idx = floor(t0.r * 255.0 + 0.5);
            t0 = texture(sampler2D(pal, smp_point), vec2((idx + 0.5) / 256.0, 0.5));
        } else {
            t0 = ciFiltered(uv);
        }
    }

    /* DEC-132: GLideN64 mipmap() with G_TD_CLAMP
     * (glsl_CombinerProgramBuilderAccurate.cpp:738-790): lod is the larger
     * screen-space texel rate in N64 pixels, clamped to [1, 2^maxTile - 1/32];
     * lod_tile = floor(log2(lod)); G_TL_LOD reads TEXEL0 from tile lod_tile
     * and TEXEL1 from lod_tile + 1 (tile n > 0 is tex1 mip level n - 1);
     * LOD_FRACTION = lod / 2^lod_tile - 1. */
    if ((flags & 32) != 0) {
        vec2 tc = v_uv * fs_j.xy;
        vec2 ddx = abs(dFdx(tc)) * fs_j.z;
        vec2 ddy = abs(dFdy(tc)) * fs_j.z;
        float lod = max(max(ddx.x, ddx.y), max(ddy.x, ddy.y));
        int maxTile = min(7, int(fs_j.w + 0.5));
        float maxLod = exp2(float(maxTile)) - 1.0 / 32.0;
        float lodc = min(max(lod, 1.0), maxLod);
        int lodTile = clamp(int(log2(lodc)), 0, maxTile);
        lodF = clamp(lodc / exp2(float(lodTile)) - 1.0, -1.0, 1.0);
        if ((flags & 64) != 0 && (flags & 16) != 0) {
            if (lodTile > 0) {
                t0 = textureLod(sampler2D(tex1, smp_tex1), uv1, float(lodTile - 1));
            }
            t1 = textureLod(sampler2D(tex1, smp_tex1), uv1, float(lodTile));
        }
    }

    Ctx x;
    x.prim = prim;
    x.env = env;
    x.shade = v_rgba;
    x.t0 = t0;
    x.t1 = t1;
    x.lod = lodF;
    x.comb = vec3(0.0);
    x.combA = 0.0;

    vec3 c;
    float a;
    // DEC-125: GLideN64 alpha-tests the cycle-1 alpha (alpha1,
    // glsl_CombinerProgramBuilder.cpp:259-267), before cycle 2 runs. The named
    // combiners below all end in cycle 2 = COMBINED * ENV_ALPHA, so their
    // cycle-1 alpha is the product without env.a.
    float aTest;

    if (mode == CC_TEX_PRIM_ENV || mode == CC_TEX_PRIM_ENV_PRIM_A) {
        // cyc1 lerp(PRIM, TEXEL0, ENV); cyc2 COMBINED*SHADE, alpha COMBINED*ENV_A
        c = mix(prim.rgb, t0.rgb, env.rgb) * v_rgba.rgb;
        aTest = t0.a * ((mode == CC_TEX_PRIM_ENV_PRIM_A) ? prim.a : v_rgba.a);
        a = aTest * env.a;
    } else if (mode == CC_TEX_PRIM_ENV_ALT) {
        // cyc2 colour is the identity for these words (3F15FE3F)
        c = mix(prim.rgb, t0.rgb, env.rgb);
        aTest = t0.a * v_rgba.a;
        a = aTest * env.a;
    } else if (mode == CC_SHADE_PRIM_ENV || mode == CC_SHADE_PRIM_ENV_PRIM_A) {
        c = mix(prim.rgb, vec3(1.0), env.rgb) * v_rgba.rgb;
        aTest = (mode == CC_SHADE_PRIM_ENV_PRIM_A) ? prim.a : v_rgba.a;
        a = aTest * env.a;
    } else if (mode == CC_MIP_LERP || mode == CC_MIP_LERP_PRIM_A) {
        c = mix(t0.rgb, t1.rgb, lodF) * v_rgba.rgb;
        aTest = t0.a * ((mode == CC_MIP_LERP_PRIM_A) ? prim.a : v_rgba.a);
        a = aTest * env.a;
    } else if (mode == CC_TEX1_PRIM_LERP) {
        c = mix(t0.rgb, t1.rgb, prim.a) * v_rgba.rgb;
        aTest = t0.a * v_rgba.a;
        a = aTest * env.a;
    } else {
        // CC_CUSTOM: 16 mux fields packed two per float, cycle 1 then cycle 2,
        // each cycle (a - b) * m + d for colour and for alpha.
        int f0  = int(mod(fs_a.w, 64.0));      int f1  = int(floor(fs_a.w / 64.0));
        int f2  = int(mod(fs_b.x, 64.0));      int f3  = int(floor(fs_b.x / 64.0));
        int f4  = int(mod(fs_b.y, 64.0));      int f5  = int(floor(fs_b.y / 64.0));
        int f6  = int(mod(fs_b.z, 64.0));      int f7  = int(floor(fs_b.z / 64.0));
        int f8  = int(mod(fs_b.w, 64.0));      int f9  = int(floor(fs_b.w / 64.0));
        int f10 = int(mod(fs_c.x, 64.0));      int f11 = int(floor(fs_c.x / 64.0));
        int f12 = int(mod(fs_c.y, 64.0));      int f13 = int(floor(fs_c.y / 64.0));
        int f14 = int(mod(fs_c.z, 64.0));      int f15 = int(floor(fs_c.z / 64.0));

        c = (rgbSrc(f0, x) - rgbSrc(f1, x)) * rgbSrc(f2, x) + rgbSrc(f3, x);
        x.comb = c;
        float a1 = (alphaSrc(f4, x) - alphaSrc(f5, x)) * alphaSrc(f6, x) + alphaSrc(f7, x);
        x.combA = a1;
        aTest = a1;
        if ((flags & 4) != 0) {
            c = (rgbSrc(f8, x) - rgbSrc(f9, x)) * rgbSrc(f10, x) + rgbSrc(f11, x);
            a = (alphaSrc(f12, x) - alphaSrc(f13, x)) * alphaSrc(f14, x) + alphaSrc(f15, x);
        } else {
            a = a1;
        }
    }

    /* DEC-130: the far clip plane, per fragment. The backend turns depth
     * clamping on (bt_init: the game's F3DEX2.NoN microcode has no near
     * clipping, and GLideN64 runs it with GL_DEPTH_CLAMP), which also stops
     * GL's far clipping; GLideN64 keeps the far plane with gl_ClipDistance[0]
     * = w - z on the unfolded clip z (glsl_CombinerProgramBuilderCommon.cpp
     * :163-166). clip z and w are linear in object space, so their
     * perspective-correct interpolants give the exact z/w here. The small
     * margin keeps draws placed exactly on the far plane (z == w at every
     * vertex) from flickering on interpolation error. It sits here, after
     * the texture reads, so no sample runs in a discarded neighbourhood. */
    if (v_clipZ - v_clipW > 1e-5 * abs(v_clipW)) {
        discard;
    }

    // N64 alpha compare (G_E2001E01): discard below the reference.
    if (fs_a.y > 0.0 && clamp(aTest, 0.0, 1.0) * 255.0 < fs_a.y) {
        discard;
    }

    // F3DEX2 feeds clamped z/w fog factor through shade alpha; its legacy
    // blender mixes fog RGB with the combiner input (GLideN64 shader builder).
    if (f3FogColor.a > 0.5) {
        c = mix(c, f3FogColor.rgb, x.shade.a);
    }

    // Legacy bt_fog near/far path remains available for other callers.
    if ((flags & 2) != 0 && fog.a > 0.5) {
        float f = clamp((v_clipW - fogNF.x) / max(fogNF.y - fogNF.x, 0.0001), 0.0, 1.0);
        c = mix(c, fog.rgb, f);
    }

    frag_color = vec4(c, a);
}
@end

@program uber vs fs
