/*
 * test_frame_material: the A5 material cache (RENDERER-PHASEA.md, task A5).
 *
 * Opens the same headless EGL context as tests/test_gfx_render.c, then checks:
 *   1  the same decoder state gives a cache hit (one BtMaterial, one create);
 *   2  a changed texture address, combiner or render mode gives a new material;
 *   3  a CI4 texture with a TLUT decodes to the same pixels from a big-endian
 *      image and from a word-swapped (recomp layout) image;
 *   4  the cache limit: past it the least recently used entry is evicted, the
 *      table stays at the limit, and an evicted state rebuilds on the next use;
 *   5  a texture address outside RDRAM gives an untextured material with
 *      texSize 0,0 and counts an error (the A5 edge case);
 *   6  DEC-92: more than 600 distinct materials through the frame cache do not
 *      exhaust the backend's 512-material table: eviction destroys the slot
 *      and bt_material_create reuses it, so no draw falls back.
 *   7  DEC-118: the cut-out rule. ALPHA_CVG_SEL without CVG_X_ALPHA (the
 *      0x0C192078 this test's state uses) is not a cut-out mode, and the
 *      material built from it is an opaque one; both bits (0x0C193078) cut
 *      out at alphaRef 0x20, as GLideN64 does.
 *   8  DEC-123: the COPY and FILL cycle types replace the G_SETCOMBINE words
 *      (Combiner.cpp:279-286) and every state carrying them is BT_CC_CUSTOM,
 *      while any other cycle keeps its named combiner.
 *   9  DEC-123: a TEXRECT resolves the image for its own tile through
 *      material_resolve_tile - address from the load tile that shares the
 *      render tile's TMEM, format and sampled window from the rect's tile -
 *      and reports no-image when that rule finds no source.
 *  10  DEC-123: G_CYC_COPY's rectangle: dsdx/4 and an inclusive lower-right
 *      corner (gDP.cpp:886-891), both absent from the other cycle types.
 *  11  DEC-125: the depth-clear fill rule: a FILL-cycle rectangle whose fill
 *      word is 0xfffcfffc clears depth instead of painting colour.
 *
 * The texture data is synthetic. Nothing here reads a ROM.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>

#include "sokol_gl_backend.h"

#define EGL_EGLEXT_PROTOTYPES
#include <EGL/egl.h>
#include <EGL/eglplatform.h>

#include "bt_gfx.h"
#include "gbi_decode.h"
#include "material.h"
#include "texdec.h"
#include "frame_internal.h"

#define RAM_SIZE 16384
#define SCENE_W  64
#define SCENE_H  64

static uint8_t ram[RAM_SIZE];
static int failures;

static void check(int ok, const char *name)
{
    printf("  %-62s %s\n", name, ok ? "ok" : "FAIL");
    if (!ok) {
        failures++;
    }
}

/* --------------------------------------------------------------- RAM write --- */

/* Write n bytes at a byte offset. Big-endian stores bytes in order; the
 * word-swapped layout stores byte a at ram[(a) ^ 3], as gbi_decode.h says. */
static void put_bytes(unsigned off, const uint8_t *src, unsigned n, int swapped)
{
    unsigned i;
    for (i = 0; i < n; i++) {
        ram[swapped ? ((off + i) ^ 3u) : (off + i)] = src[i];
    }
}

/* --------------------------------------------------------------- EGL setup --- */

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
    if (getpd) {
        e->dpy = getpd(EGL_PLATFORM_SURFACELESS_MESA, NULL, NULL);
    }
    if (e->dpy == EGL_NO_DISPLAY) {
        e->dpy = eglGetDisplay(EGL_DEFAULT_DISPLAY);
    }
    if (e->dpy == EGL_NO_DISPLAY || !eglInitialize(e->dpy, &major, &minor)) {
        fprintf(stderr, "test_frame_material: EGL display failed\n");
        return -1;
    }
    if (!eglChooseConfig(e->dpy, cfg_attribs, &cfg, 1, &n_cfg) || n_cfg < 1 ||
        !eglBindAPI(EGL_OPENGL_API)) {
        fprintf(stderr, "test_frame_material: EGL config failed\n");
        return -1;
    }
    e->ctx = eglCreateContext(e->dpy, cfg, EGL_NO_CONTEXT, ctx_attribs);
    e->surf = eglCreatePbufferSurface(e->dpy, cfg, pb_attribs);
    if (e->ctx == EGL_NO_CONTEXT || e->surf == EGL_NO_SURFACE ||
        !eglMakeCurrent(e->dpy, e->surf, e->surf, e->ctx)) {
        fprintf(stderr, "test_frame_material: EGL context failed\n");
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

/* --------------------------------------------------------------- textures --- */

/* A 4x4 RGBA16 texture: red, then green, then blue, then white rows. */
static void write_rgba16(unsigned off, int swapped)
{
    static const uint16_t texels[16] = {
        0xF801, 0xF801, 0xF801, 0xF801,   /* red */
        0x07C1, 0x07C1, 0x07C1, 0x07C1,   /* green */
        0x003F, 0x003F, 0x003F, 0x003F,   /* blue */
        0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,   /* white */
    };
    uint8_t bytes[32];
    int i;
    for (i = 0; i < 16; i++) {
        bytes[i * 2] = (uint8_t)(texels[i] >> 8);
        bytes[i * 2 + 1] = (uint8_t)texels[i];
    }
    put_bytes(off, bytes, 32, swapped);
}

/* A 4x4 CI4 texture (16 nibbles = 8 bytes) and its 16-entry RGBA16 palette. */
static void write_ci4(unsigned off, unsigned palOff, int swapped)
{
    static const uint8_t nibbles[16] = { 0, 1, 2, 3, 4, 5, 6, 7,
                                         8, 9, 10, 11, 12, 13, 14, 15 };
    static const uint16_t pal[16] = {
        0xF801, 0x07C1, 0x003F, 0xFFFF,   /* red green blue white */
        0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
        0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
        0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
    };
    uint8_t t[8], p[32];
    int i;
    for (i = 0; i < 8; i++) {
        t[i] = (uint8_t)((nibbles[i * 2] << 4) | nibbles[i * 2 + 1]);
    }
    for (i = 0; i < 16; i++) {
        p[i * 2] = (uint8_t)(pal[i] >> 8);
        p[i * 2 + 1] = (uint8_t)pal[i];
    }
    put_bytes(off, t, 8, swapped);
    put_bytes(palOff, p, 32, swapped);
}

/* Build the GbiState a draw would see: one textured tile at texAddr. */
static void base_state(GbiState *st, uint32_t texAddr)
{
    memset(st, 0, sizeof(*st));
    st->texOn = 1;
    st->texTile = 0;
    st->tile[0].fmt = 0;      /* RGBA */
    st->tile[0].siz = 2;      /* 16-bit */
    st->tile[0].cms = 0;
    st->tile[0].cmt = 0;
    st->tile[0].uls = 0;
    st->tile[0].ult = 0;
    st->tile[0].lrs = (4 - 1) << 2;
    st->tile[0].lrt = (4 - 1) << 2;
    st->texImageAddr[0] = texAddr;
    st->texImagePhys[0] = texAddr;   /* A5: the frame path reads the resolved address */
    st->tlutPhys = 0;
    st->combine[0] = 0xFC129804u;   /* BT_CC_TEX_PRIM_ENV */
    st->combine[1] = 0x3F15FFFFu;
    st->othermodeL = 0x0C192078u;   /* Z_CMP|Z_UPD|ALPHA_CVG_SEL, no CVG_X_ALPHA */
    st->othermodeH = 0x00982C00u;
    st->blend[0] = 0; st->blend[1] = 0; st->blend[2] = 0; st->blend[3] = 0x80;
}

/* Draw one textured quad and read the screen back. Returns 0 on success. */
static int draw_quad_pixels(BtTex tex, BtTex pal, uint8_t *out)
{
    bt_frame_begin(SCENE_W, SCENE_H, 0);
    bt_clear((const uint8_t[4]){ 0, 0, 0, 255 }, 1, 1);
    bt_draw_quad(tex, pal, 0, 0, SCENE_W, SCENE_H, 0, 0, 1, 1,
                 (const uint8_t[4]){ 255, 255, 255, 255 }, BT_BLEND_OPAQUE);
    bt_frame_end();
    return bt_read_screen_rgba8(out, SCENE_W, SCENE_H);
}

/* ------------------------------------------------------------------- main --- */

int main(void)
{
    EglCtx egl;
    BtInitDesc init;
    BtFrameDesc desc;
    FrameCtx *f;
    GbiState st;
    BtMaterial a, b;
    int texSize[2];
    BtMatCacheStats cs;

    if (egl_open(&egl) != 0) {
        return 3;
    }
    memset(&init, 0, sizeof(init));
    init.width = SCENE_W;
    init.height = SCENE_H;
    if (bt_init(&init) != 0) {
        fprintf(stderr, "test_frame_material: bt_init failed\n");
        egl_close(&egl);
        return 3;
    }

    /* Big-endian image: texture at 0x100, palette at 0x200, a second texture
     * at 0x300, and more textures for the limit test. */
    memset(ram, 0, sizeof(ram));
    write_rgba16(0x100, 0);
    write_ci4(0x180, 0x200, 0);
    write_rgba16(0x300, 0);
    {
        unsigned off;
        for (off = 0x400; off < 0x400 + 0x40 * 8; off += 0x40) {
            write_rgba16(off, 0);
        }
    }

    memset(&desc, 0, sizeof(desc));
    desc.rdram = ram;
    desc.rdramSize = sizeof(ram);
    desc.wordSwapped = 0;
    desc.width = SCENE_W;
    desc.height = SCENE_H;
    check(bt_frame_init(&desc) == 0, "bt_frame_init (big-endian)");
    f = frame_ctx();
    check(f != NULL && f->initialised, "frame context is live");

    /* --- 1: a cache hit ---------------------------------------------------- */
    base_state(&st, 0x80000100u);
    a = frame_material_get(f, &st, texSize);
    check(a.id != 0, "1 material created for a textured draw");
    check(texSize[0] == 4 && texSize[1] == 4, "1 texSize is the 4x4 tile");
    b = frame_material_get(f, &st, texSize);
    frame_material_cache_stats(f, &cs);
    check(b.id == a.id, "1 the same state returns the same handle");
    check(cs.hits == 1 && cs.created == 1 && cs.misses == 1,
          "1 one miss, one hit, one create");

    /* --- 2: key changes give new materials --------------------------------- */
    base_state(&st, 0x80000300u);   /* different texture address */
    b = frame_material_get(f, &st, texSize);
    check(b.id != 0 && b.id != a.id, "2 a changed texture address is a new material");

    base_state(&st, 0x80000100u);
    st.combine[0] = 0xFC62FE04u;    /* BT_CC_SHADE_PRIM_ENV */
    st.combine[1] = 0x3F15F9FFu;
    b = frame_material_get(f, &st, texSize);
    check(b.id != 0 && b.id != a.id, "2 a changed combiner is a new material");

    base_state(&st, 0x80000100u);
    st.othermodeL = 0x0C184240u;    /* FORCE_BL alpha blend: translucent */
    b = frame_material_get(f, &st, texSize);
    check(b.id != 0 && b.id != a.id, "2 a changed render mode is a new material");
    frame_material_cache_stats(f, &cs);
    check(cs.created == 4 && cs.entries == 4, "2 four materials, four entries");

    /* --- 5: a texture address outside RDRAM ------------------------------- */
    {
        uint32_t errsBefore = f->stats.errors;
        BtMatCacheStats s0, s1;
        frame_material_cache_stats(f, &s0);
        base_state(&st, 0x80800000u);   /* 8 MiB into a 16 KiB image */
        b = frame_material_get(f, &st, texSize);
        frame_material_cache_stats(f, &s1);
        check(b.id != 0, "5 out-of-RDRAM texture still returns a material (untextured)");
        check(texSize[0] == 0 && texSize[1] == 0, "5 texSize is 0,0");
        check(s1.errors == s0.errors + 1, "5 one cache error counted");
        check(f->stats.errors == errsBefore + 1, "5 one frame error counted");
        check(s1.untextured == s0.untextured + 1, "5 counted as an untextured draw");
    }

    /* TEXRECT samples its tile independently of the RSP G_TEXTURE enable bit.
     * This state mirrors cap_15800: SETTIMG/LOADTILE populated tile 0, while
     * G_TEXTURE is clear when the TEXRECT callback reaches frame_material. */
    base_state(&st, 0x80000100u);
    st.texOn = 0;
    b = frame_material_get(f, &st, texSize);
    check(b.id != 0 && texSize[0] == 0 && texSize[1] == 0,
          "ordinary draw remains untextured when G_TEXTURE is disabled");
    b = frame_material_get_texrect(f, &st, 0, texSize, NULL, NULL);
    check(b.id != 0, "TEXRECT creates a material when G_TEXTURE is disabled");
    check(texSize[0] == 4 && texSize[1] == 4,
          "TEXRECT gets sampled tile dimensions when G_TEXTURE is disabled");

    /* DEC-116: a TEXRECT never culls, whatever the RSP geometry mode says.
     * GLideN64 disables CULL_FACE for every textured rect
     * (GraphicsDrawer.cpp:1326, :1342); cap_15800's TEXRECT task inherits
     * G_CULL_BACK from the geometry task and drew nothing while bt honoured it. */
    {
        BtMaterial ordinary, rect;

        base_state(&st, 0x80000100u);
        st.geometryMode |= 0x00000400u;         /* G_CULL_BACK */
        st.texOn = 0;
        ordinary = frame_material_get(f, &st, texSize);
        check(frame_material_cull(ordinary) == 2,
              "an ordinary draw keeps G_CULL_BACK");
        rect = frame_material_get_texrect(f, &st, 0, texSize, NULL, NULL);
        check(frame_material_cull(rect) == 0,
              "a TEXRECT material never culls (DEC-116)");
        st.geometryMode = (st.geometryMode & ~0x00000400u) | 0x00000200u;
        rect = frame_material_get_texrect(f, &st, 0, texSize, NULL, NULL);
        check(frame_material_cull(rect) == 0,
              "a TEXRECT material never culls with G_CULL_FRONT either");
    }

    /* --- 3: CI4 decodes the same from big-endian and word-swapped RAM ------ */
    {
        static uint8_t swapped[RAM_SIZE];
        uint8_t be[SCENE_W * SCENE_H * 4], sw[SCENE_W * SCENE_H * 4];
        BtTex texBe, texSw, palBe, palSw;
        BtTexCache cacheBe, cacheSw;
        BtMatSource srcBe, srcSw;
        GbiMemory memBe, memSw;
        BtMatKey key;
        uint32_t hashBe, hashSw;
        int cutBe = 0, cutSw = 0;
        unsigned i;

        /* The same logical bytes in the recomp word order: byte a at ram[a^3]. */
        for (i = 0; i < RAM_SIZE; i++) {
            swapped[i ^ 3u] = ram[i];
        }

        memset(&cacheBe, 0, sizeof(cacheBe));
        memset(&cacheSw, 0, sizeof(cacheSw));

        memset(&memBe, 0, sizeof(memBe));
        memBe.ram = ram;
        memBe.ramBase = 0x80000000u;
        memBe.ramSize = sizeof(ram);
        memBe.wordSwapped = 0;
        memset(&srcBe, 0, sizeof(srcBe));
        srcBe.mem = &memBe;
        srcBe.dataSize = sizeof(ram);
        srcBe.addrMode = BT_MAT_ADDR_ABSOLUTE;

        memset(&memSw, 0, sizeof(memSw));
        memSw.ram = swapped;
        memSw.ramBase = 0x80000000u;
        memSw.ramSize = sizeof(swapped);
        memSw.wordSwapped = 1;
        memset(&srcSw, 0, sizeof(srcSw));
        srcSw.mem = &memSw;
        srcSw.dataSize = sizeof(swapped);
        srcSw.addrMode = BT_MAT_ADDR_ABSOLUTE;

        memset(&key, 0, sizeof(key));
        key.texOn = 1;
        key.fmt = 2;               /* CI */
        key.siz = 0;               /* CI4 */
        key.texAddr = 0x80000180u;
        key.tlutAddr = 0x80000200u;
        key.tlutCount = 16;
        key.tlutMode = 2;          /* G_TT_RGBA16 */
        key.uls = 0; key.ult = 0;
        key.lrs = (4 - 1) << 2;
        key.lrt = (4 - 1) << 2;

        hashBe = material_texture_hash(&srcBe, &key);
        hashSw = material_texture_hash(&srcSw, &key);
        check(hashBe != 0 && hashBe == hashSw,
              "3 the CI4 source hash is equal for big-endian and word-swapped");

        texBe = material_get_texture(&cacheBe, &srcBe, &key, &palBe, &cutBe);
        texSw = material_get_texture(&cacheSw, &srcSw, &key, &palSw, &cutSw);
        check(texBe.id != 0 && texSw.id != 0 && palBe.id != 0 && palSw.id != 0,
              "3 both CI4 textures and palettes decoded");
        check(cutBe == cutSw, "3 the cut-out masks agree");

        if (texBe.id && texSw.id && draw_quad_pixels(texBe, palBe, be) == 0 &&
            draw_quad_pixels(texSw, palSw, sw) == 0) {
            check(memcmp(be, sw, sizeof(be)) == 0,
                  "3 the CI4 quad renders identically from both RAM layouts");
        } else {
            check(0, "3 the CI4 quads rendered");
        }

        /* The same bytes through texdec, for a direct comparison. */
        {
            uint8_t idxBe[16], idxSw[16], palRGBA[256 * 4];
            uint8_t srcBytesBe[8], srcBytesSw[8], tlutBe[32], tlutSw[32];
            check(gbi_read_bytes(&memBe, 0x80000180u, srcBytesBe, 8) == 0 &&
                  gbi_read_bytes(&memSw, 0x80000180u, srcBytesSw, 8) == 0 &&
                  memcmp(srcBytesBe, srcBytesSw, 8) == 0,
                  "3 gbi_read_bytes gives the same CI4 texels");
            check(gbi_read_bytes(&memBe, 0x80000200u, tlutBe, 32) == 0 &&
                  gbi_read_bytes(&memSw, 0x80000200u, tlutSw, 32) == 0 &&
                  memcmp(tlutBe, tlutSw, 32) == 0,
                  "3 gbi_read_bytes gives the same palette");
            check(td_decode_index(TD_CI4, 4, 4, srcBytesBe, 8, idxBe) == 0 &&
                  td_decode_index(TD_CI4, 4, 4, srcBytesSw, 8, idxSw) == 0 &&
                  memcmp(idxBe, idxSw, 16) == 0,
                  "3 td_decode_index gives the same CI4 indices");
            td_palette_rgba8(tlutBe, 16, 0, palRGBA);
            check(palRGBA[0] == 255 && palRGBA[1] == 0 && palRGBA[2] == 0 &&
                  palRGBA[3] == 255,
                  "3 the palette decodes to red for entry 0");
        }
    }

    /* --- 4: the cache limit ------------------------------------------------ */
    {
        BtMatCacheStats s0, s1;
        BtMaterial first, again;
        unsigned off;
        int i;

        frame_material_reset(f);
        frame_material_set_limit(f, 4);
        frame_material_cache_stats(f, &s0);
        check(s0.limit == 4 && s0.entries == 0, "4 the limit is set and the table is empty");

        /* Ten distinct texture addresses: 0x100 and 0x300 are the two RGBA16
         * textures; 0x400 + k*0x40 are eight more. */
        base_state(&st, 0x80000100u);
        first = frame_material_get(f, &st, texSize);
        for (i = 0, off = 0x400; i < 8; i++, off += 0x40) {
            base_state(&st, 0x80000000u + off);
            frame_material_get(f, &st, texSize);
        }
        frame_material_cache_stats(f, &s1);
        check(s1.entries == 4, "4 the table holds at most 4 entries");
        check(s1.evicted == 5, "4 five entries were evicted");
        check(s1.created == 9, "4 nine materials were created");
        check(s1.hits == 0 && s1.misses == 9, "4 every lookup missed");

        /* The first state was evicted: it rebuilds (DEC-92: into a reused
         * backend slot, so the handle may repeat - what matters is that it is
         * live and the cache did not grow). */
        base_state(&st, 0x80000100u);
        again = frame_material_get(f, &st, texSize);
        frame_material_cache_stats(f, &s1);
        check(again.id != 0, "4 an evicted state rebuilds with a live material");
        check(s1.misses == 10 && s1.entries == 4, "4 ten misses, still 4 entries");

        /* A state that is still in the table is a hit. */
        again = frame_material_get(f, &st, texSize);
        frame_material_cache_stats(f, &s1);
        check(s1.hits == 1 && s1.misses == 10, "4 a live state is a hit");
    }

    /* --- 6: DEC-92, more than 600 distinct materials ---------------------- */
    {
        BtMatCacheStats s0, s1;
        uint32_t fallbacks0;
        int i, live = 1;

        frame_material_reset(f);
        frame_material_cache_stats(f, &s0);
        fallbacks0 = f->stats.matFallbacks;
        /* Distinct combiner words make distinct keys: 700 materials, well past
         * the backend's 512 slots. */
        for (i = 0; i < 700; i++) {
            base_state(&st, 0x80000100u);
            st.combine[0] = 0xFC120000u | (uint32_t)i;
            st.combine[1] = 0x3F15FFFFu;
            if (frame_material_get(f, &st, texSize).id == 0) {
                live = 0;
            }
        }
        frame_material_cache_stats(f, &s1);
        check(live, "6 every one of 700 materials was created");
        check(s1.created == 700, "6 700 materials created through the cache");
        /* 700 creates into a 512-slot backend: eviction must have run, and
         * the slot it freed must have been reusable (else create would have
         * been rejected and matFallbacks would have risen). */
        check(s1.evicted > 0, "6 eviction ran past the backend's 512 slots");
        check(f->stats.matFallbacks == fallbacks0,
              "6 no draw fell back to the default material");
        check(s1.overflow == s0.overflow, "6 no material-create overflow");
    }

    /* --- 7: DEC-118, the cut-out rule --------------------------------------
     * base_state's 0x0C192078 has ALPHA_CVG_SEL but not CVG_X_ALPHA. GLideN64
     * discards only when CVG_X_ALPHA is set (glsl_CombinerProgramBuilder.cpp:
     * 290, "if (uCvgXAlpha != 0 && alpha2 < 0.125) discard"), at 0.125, so this
     * mode must not be a cut-out. The frame path runs base_state through the
     * material_build the cache builds its entries with, so this checks what
     * 2170/2190's own render mode produces. */
    {
        BtMatKey key;
        BtMaterialDesc d;
        BtTex tex = { 0 }, pal = { 0 };
        int ref = -1, bl = -1;

        base_state(&st, 0x80000100u);
        memset(&key, 0, sizeof(key));
        key.combine[0] = st.combine[0];
        key.combine[1] = st.combine[1];
        key.omH = st.othermodeH;
        key.omL = st.othermodeL;
        key.geomode = st.geometryMode;
        memcpy(key.blend, st.blend, sizeof(key.blend));

        check(material_render_class(&key, &ref, &bl) != RM_CUTOUT,
              "7 0x0C192078 (ALPHA_CVG_SEL, no CVG_X_ALPHA) is not cut-out");
        check(ref == 0, "7 the 0x0C192078 class carries no alpha reference");
        material_build(&d, &key, tex, pal, 0);
        check(d.blend == BT_BLEND_OPAQUE && d.alphaRef == 0,
              "7 0x0C192078 builds an opaque material (whole texture drawn)");

        key.omL = 0x0C193078u;      /* the same mode with CVG_X_ALPHA set */
        ref = -1; bl = -1;
        check(material_render_class(&key, &ref, &bl) == RM_CUTOUT,
              "7 0x0C193078 (CVG_X_ALPHA|ALPHA_CVG_SEL) is cut-out");
        check(ref == 0, "7 the 0x0C193078 class cuts at the 0.125 default");
        /* material_class_for demotes a cut-out class whose texture has no holes
         * (cutoutMask 0) to opaque; a surface that needs the cut-out has one. */
        material_build(&d, &key, tex, pal, 1);
        check(d.blend == BT_BLEND_ALPHATEST && d.alphaRef == 0x20,
              "7 0x0C193078 builds an alpha test at 0x20 (0.125)");
    }

    /* 8 DEC-125: GLideN64's depth-clear fill. A FILL-cycle rectangle whose
     * fill word is DepthClearColor (0xfffcfffc, RSP.cpp:234) clears the depth
     * buffer and skips the colour draw (gDP.cpp:33-36, :797-835), even when
     * the colour image is not the z image. Any other word, and any other
     * cycle, is an ordinary fill. */
    {
        check(frame_rdp_fill_is_depth_clear(0xFFFCFFFCu, 3),
              "8 FILL 0xFFFCFFFC is GLideN64's depth clear");
        check(!frame_rdp_fill_is_depth_clear(0xFFFCFFFCu, 1),
              "8 0xFFFCFFFC outside the FILL cycle is a colour fill");
        check(!frame_rdp_fill_is_depth_clear(0x00010001u, 3),
              "8 the intro's black FILL 0x00010001 is a colour fill");
        check(!frame_rdp_fill_is_depth_clear(0xFFFEFFFEu, 3),
              "8 the white FILL 0xFFFEFFFE is a colour fill");
    }

    /* --- 8: DEC-123, the COPY/FILL combiner override ------------------------
     * GLideN64 CombinerInfo::update (Combiner.cpp:279-286) replaces the mux
     * for G_CYC_COPY with (0,0,0,TEXEL0) and for G_CYC_FILL with (0,0,0,SHADE)
     * on every draw, whatever G_SETCOMBINE said last. material_combiner must
     * therefore report BT_CC_CUSTOM for both cycle types, and the words the
     * frame path stores in the key must be material_rect_combine's, so two
     * states that differ only in their stale G_SETCOMBINE words share one
     * material in COPY/FILL and differ in a normal cycle. */
    {
        BtMatKey k;
        BtCombiner named;
        uint32_t words[2];
        BtMaterial fillA, fillB, one, two, plain;

        memset(&k, 0, sizeof(k));
        k.combine[0] = 0xFC129804u;    /* BT_CC_TEX_PRIM_ENV */
        k.combine[1] = 0x3F15FFFFu;
        k.omH = 0x00880000u;           /* cycle type 0 (1CYCLE, bits 21:20) */
        check(material_combiner(&k) == BT_CC_TEX_PRIM_ENV,
              "8 a named pair in 1CYCLE keeps its named combiner");
        k.omH = 0x00A80000u;           /* cycle type 2 (COPY) */
        check(material_combiner(&k) == BT_CC_CUSTOM,
              "8 COPY replaces the combiner with BT_CC_CUSTOM");
        k.omH = 0x00B80000u;           /* cycle type 3 (FILL) */
        check(material_combiner(&k) == BT_CC_CUSTOM,
              "8 FILL replaces the combiner with BT_CC_CUSTOM");
        k.omH = 0x00980000u;           /* cycle type 1 (2CYCLE) */
        named = material_combiner(&k);
        check(named == BT_CC_TEX_PRIM_ENV,
              "8 a named pair in 2CYCLE keeps its named combiner");
        k.omH = 0x00880000u;
        k.combine[0] = 0x12345678u;
        k.combine[1] = 0x9ABCDEF0u;
        check(material_combiner(&k) == BT_CC_CUSTOM,
              "8 an unknown pair stays BT_CC_CUSTOM in 1CYCLE");

        check(material_rect_combine(2u, words) == 1 &&
              words[0] == 0x00000006u && words[1] == 0x073C83F9u,
              "8 COPY's words are (C-C)*C+TEXEL0 (see material.c)");
        check(material_rect_combine(3u, words) == 1 &&
              words[0] == 0x00000006u && words[1] == 0x079E09FCu,
              "8 FILL's words are (C-C)*C+SHADE (see material.c)");
        check(material_rect_combine(0u, words) == 0 &&
              words[0] == 0 && words[1] == 0,
              "8 any other cycle type keeps the G_SETCOMBINE words");

        /* Through the frame path: in FILL the stale pair is not part of the
         * key, so two states differing only in that pair share one material.
         * (No frame_material_reset here: it drops entries without freeing
         * their backend slots, and the earlier blocks' materials still live.) */
        base_state(&st, 0x80000100u);
        st.othermodeH = (st.othermodeH & ~(3u << 20)) | (3u << 20);  /* FILL */
        fillA = frame_material_get(f, &st, texSize);
        st.combine[0] = 0x12345678u;
        st.combine[1] = 0x9ABCDEF0u;
        fillB = frame_material_get(f, &st, texSize);
        check(fillA.id != 0 && fillA.id == fillB.id,
              "8 in FILL two different G_SETCOMBINE pairs give one material");

        base_state(&st, 0x80000100u);
        st.combine[0] = 0x12345678u;
        st.combine[1] = 0x9ABCDEF0u;
        plain = frame_material_get(f, &st, texSize);
        check(plain.id != 0 && plain.id != fillA.id,
              "8 the same pair in 1CYCLE is a different material");

        base_state(&st, 0x80000100u);
        st.othermodeH = (st.othermodeH & ~(3u << 20)) | (2u << 20);  /* COPY */
        one = frame_material_get(f, &st, texSize);
        st.combine[0] = 0x12345678u;
        st.combine[1] = 0x9ABCDEF0u;
        two = frame_material_get(f, &st, texSize);
        check(one.id != 0 && one.id == two.id,
              "8 in COPY two different G_SETCOMBINE pairs give one material");
        check(one.id != fillA.id,
              "8 COPY and FILL are different materials from each other");
    }

    /* --- 9: DEC-123, the rect resolves its own tile ------------------------- */
    {
        const char *reason = "?";
        uint32_t addr = 0;
        BtMaterial m;

        /* (a) render tile 2 has no address of its own: the image lives on the
         * load tile that shares its TMEM (the game's SETTILE/LOADTILE pair),
         * and the sampled window is the render tile's. */
        memset(&st, 0, sizeof(st));
        st.combine[0] = 0xFC129804u;
        st.combine[1] = 0x3F15FFFFu;
        st.othermodeL = 0x0C192078u;
        st.othermodeH = 0x00982C00u;
        st.tile[2].fmt = 0;                    /* RGBA16 render tile */
        st.tile[2].siz = 2;
        st.tile[2].tmem = 0x100;
        st.tile[2].lrs = (4 - 1) << 2;
        st.tile[2].lrt = (4 - 1) << 2;
        st.tile[5].fmt = 0;                    /* load tile, same TMEM, same fmt */
        st.tile[5].siz = 2;
        st.tile[5].tmem = 0x100;
        st.tile[5].lrs = (4 - 1) << 2;
        st.tile[5].lrt = (4 - 1) << 2;
        st.loadKind[5] = 2;                    /* G_LOADTILE */
        st.texImageAddr[5] = 0x80000100u;
        st.texImagePhys[5] = 0x80000100u;
        m = frame_material_get_texrect(f, &st, 2, texSize, &reason, &addr);
        check(m.id != 0, "9a a rect on a render tile with only a load tile draws");
        check(addr == 0x80000100u,
              "9a the image address comes from the load tile (resolve rule)");
        check(strcmp(reason, "ok") == 0, "9a the material reason is ok");
        check(texSize[0] == 4 && texSize[1] == 4,
              "9a the sampled window is the render tile's 4x4");

        /* (b) the rect's tile is not the RSP's texture tile: texSize and the
         * format must come from the rect's tile, not from texTile. */
        memset(&st, 0, sizeof(st));
        st.combine[0] = 0xFC129804u;
        st.combine[1] = 0x3F15FFFFu;
        st.othermodeL = 0x0C192078u;
        st.othermodeH = 0x00982C00u;
        st.texOn = 1;
        st.texTile = 0;                        /* RSP texture tile (cleared) */
        st.tile[0].fmt = 0;
        st.tile[0].siz = 2;
        st.tile[0].lrs = (4 - 1) << 2;
        st.tile[0].lrt = (4 - 1) << 2;
        st.tile[3].fmt = 0;                    /* the rect's own 8x8 tile */
        st.tile[3].siz = 2;
        st.tile[3].lrs = (8 - 1) << 2;
        st.tile[3].lrt = (8 - 1) << 2;
        st.texImageAddr[3] = 0x80000100u;
        st.texImagePhys[3] = 0x80000100u;
        m = frame_material_get_texrect(f, &st, 3, texSize, &reason, &addr);
        check(m.id != 0 && addr == 0x80000100u,
              "9b a rect on its own tile resolves that tile's image");
        check(texSize[0] == 8 && texSize[1] == 8,
              "9b texSize is the rect tile's 8x8, not texTile's 4x4");

        /* (c) no tile anywhere has an address: the rect draws nothing and the
         * census calls it no-image. */
        memset(&st, 0, sizeof(st));
        st.combine[0] = 0xFC129804u;
        st.combine[1] = 0x3F15FFFFu;
        st.othermodeL = 0x0C192078u;
        st.othermodeH = 0x00982C00u;
        st.tile[0].fmt = 0;
        st.tile[0].siz = 2;
        st.tile[0].lrs = (4 - 1) << 2;
        st.tile[0].lrt = (4 - 1) << 2;
        addr = 0x1234u;
        m = frame_material_get_texrect(f, &st, 0, texSize, &reason, &addr);
        check(m.id != 0 && addr == 0,
              "9c no image anywhere gives texAddr 0 (nothing drawn)");
        check(strcmp(reason, "no-image") == 0,
              "9c the reason is no-image");
        check(texSize[0] == 0 && texSize[1] == 0, "9c texSize is 0,0");
    }

    /* --- 10: DEC-123, the COPY rectangle ------------------------------------
     * GLideN64 gDP.cpp:886-891: G_CYC_COPY does dsdx /= 4 and adds 1 to both
     * lower-right corners; the other cycle types do neither. The corners reach
     * frame_rdp_texrect_bounds in 10.2 and are floored there first. */
    {
        FrameCtx fr;
        int x, y, w, h;

        check(frame_rdp_texrect_dsdx(1024, 2) == 256,
              "10 COPY samples a quarter of dsdx");
        check(frame_rdp_texrect_dsdx(1024, 0) == 1024 &&
              frame_rdp_texrect_dsdx(1024, 1) == 1024 &&
              frame_rdp_texrect_dsdx(1024, 3) == 1024,
              "10 the other cycle types keep dsdx");
        check(frame_rdp_texrect_dsdx(256, 2) == 64,
              "10 COPY's dsdx scales with any step");

        memset(&fr, 0, sizeof(fr));
        fr.width = 320;
        fr.height = 240;

        check(frame_rdp_texrect_bounds(&fr, 40 * 4, 80 * 4, 160 * 4, 240 * 4,
                                       0, &x, &y, &w, &h) &&
              x == 40 && y == 80 && w == 120 && h == 160,
              "10 a 1CYCLE rect is the corner-to-corner box");
        check(frame_rdp_texrect_bounds(&fr, 40 * 4, 80 * 4, 160 * 4, 240 * 4,
                                       2, &x, &y, &w, &h) &&
              x == 40 && y == 80 && w == 121 && h == 160,
              "10 a COPY rect includes its lower-right edge (clipped here)");
        check(frame_rdp_texrect_bounds(&fr, 40 * 4, 80 * 4, 160 * 4, 81 * 4,
                                       3, &x, &y, &w, &h) &&
              x == 40 && y == 80 && w == 120 && h == 1,
              "10 a FILL rect keeps its one-pixel height");
        check(frame_rdp_texrect_bounds(&fr, 40 * 4, 80 * 4, 160 * 4, 81 * 4,
                                       2, &x, &y, &w, &h) &&
              x == 40 && y == 80 && w == 121 && h == 2,
              "10 a COPY rect one row tall grows to two (inclusive edge)");
        check(frame_rdp_texrect_bounds(&fr, 300 * 4, 200 * 4, 400 * 4, 300 * 4,
                                       2, &x, &y, &w, &h) &&
              x == 300 && y == 200 && w == 20 && h == 40,
              "10 COPY's +1 is still clipped to the target");
    }

    /* --- 11: DEC-128, the title screen's copyright glyphs -------------------
     * (a) bt_draw_material_quad shows uv0 .. uv0 + 32 * (uv1 - uv0), so a
     *     TEXRECT over its whole 10x14 texture must pass a span of 1/32, not
     *     1 (that drew 32 copies of each glyph).
     * (b) a G_LOADTILE window of a wider image is read one IMAGE row per texel
     *     row (GLideN64 gDPLoadTile, gDP.cpp:571-582): a 2x2 IA8 window of a
     *     4-wide image, opaque texels at columns 0-1 and clear ones at 2-3,
     *     has no clear texel; read packed, its second row would be the clear
     *     columns 2-3 of row 0.
     * (c) G_SETTIMG stamps tile 0 too, so the frame path must still find the
     *     G_LOADTILE on tile 7 and apply its origin (uls 2, ult 1). */
    {
        float u0, v0, u1, v1;
        const int size[2] = { 10, 14 };

        frame_rdp_texrect_quad_uv(0.0f, 0.0f, 10.0f, 14.0f, size,
                                  &u0, &v0, &u1, &v1);
        check(u0 == 0.0f && v0 == 0.0f &&
              fabsf(u1 - 1.0f / 32.0f) < 1e-6f && fabsf(v1 - 1.0f / 32.0f) < 1e-6f,
              "11a a whole-texture TEXRECT passes a 1/32 uv span");
        frame_rdp_texrect_quad_uv(2.0f, 7.0f, 7.0f, 14.0f, size,
                                  &u0, &v0, &u1, &v1);
        check(fabsf(u0 - 0.2f) < 1e-6f && fabsf(v0 - 0.5f) < 1e-6f &&
              fabsf(u1 - (0.2f + 0.5f / 32.0f)) < 1e-6f &&
              fabsf(v1 - (0.5f + 0.5f / 32.0f)) < 1e-6f,
              "11a the offset stays normalised, only the span is 1/32");
    }
    {
        static const uint8_t img[8] = { 0xFF, 0xFF, 0x00, 0x00,
                                        0xFF, 0xFF, 0x00, 0x00 };
        GbiMemory mem;
        BtMatSource src;
        BtMatKey key;
        int below = -1, total = -1;

        put_bytes(0x3000u, img, sizeof(img), 0);
        memset(&mem, 0, sizeof(mem));
        mem.ram = ram;
        mem.ramBase = 0x80000000u;
        mem.ramSize = sizeof(ram);
        memset(&src, 0, sizeof(src));
        src.mem = &mem;
        src.dataSize = sizeof(ram);
        src.addrMode = BT_MAT_ADDR_ABSOLUTE;
        memset(&key, 0, sizeof(key));
        key.texOn = 1;
        key.fmt = 3;               /* IA */
        key.siz = 1;               /* 8b */
        key.texAddr = 0x80003000u;
        key.lrs = (2 - 1) << 2;
        key.lrt = (2 - 1) << 2;
        key.rowBytes = 4;
        check(material_texture_alpha_stats(&src, &key, 128, &below, &total) == 0 &&
              total == 4 && below == 0,
              "11b a strided IA8 window reads image rows (no clear texel)");
        key.rowBytes = 0;
        check(material_texture_alpha_stats(&src, &key, 128, &below, &total) == 0 &&
              total == 4 && below == 2,
              "11b packed rows (rowBytes 0) keep the old back-to-back read");
    }
    {
        const char *reason = "?";
        uint32_t addr = 0;
        BtMaterial m;

        memset(&st, 0, sizeof(st));
        st.combine[0] = 0xFC119623u;
        st.combine[1] = 0xFF2FFFFFu;
        st.othermodeL = 0x00504A40u;
        st.othermodeH = 0x00800C00u;
        st.imageWidth = 16;
        st.imageSize = 1;
        st.tile[0].fmt = 3;                    /* IA8 render tile, 10x14 */
        st.tile[0].siz = 1;
        st.tile[0].line = 2;
        st.tile[0].lrs = (10 - 1) << 2;
        st.tile[0].lrt = (14 - 1) << 2;
        st.texImageAddr[0] = 0x80003000u;      /* G_SETTIMG's stamp */
        st.texImagePhys[0] = 0x80003000u;
        st.tile[7] = st.tile[0];               /* the G_LOADTILE tile */
        st.tile[7].uls = 2 << 2;
        st.tile[7].ult = 1 << 2;
        st.loadKind[7] = 2;
        st.texImageAddr[7] = 0x80003000u;
        st.texImagePhys[7] = 0x80003000u;
        m = frame_material_get_texrect(f, &st, 0, texSize, &reason, &addr);
        check(m.id != 0 && addr == 0x80003000u + 16u + 2u,
              "11c the LOADTILE on tile 7 gives the rect its origin row/column");

        /* --- 12: DEC-130, the intro's fading dialogue line --------------
         * The glyph is loaded through tile 7 to TMEM 0 (as in 11c), then an
         * I8 fade mask is set and loaded through tile 7 to TMEM 0x100 for
         * TEXEL1. G_SETTIMG's tile-0 stamp now names the MASK, but the rect
         * on tile 0 must sample what TMEM 0 holds: the glyph window at
         * 0x80003000 + 1 row (16 bytes) + 2 columns. Before the fix it took
         * the stamp, 0x80004000, and the line drew as grey bars. */
        st.texImageAddr[0] = 0x80004000u;      /* stamp of the LAST G_SETTIMG */
        st.texImagePhys[0] = 0x80004000u;
        st.texImageAddr[7] = 0x80004000u;      /* tile 7's last load: the mask */
        st.texImagePhys[7] = 0x80004000u;
        st.tile[7].tmem = 0x100;
        st.tile[7].uls = 0;
        st.tile[7].ult = 0;
        st.tile[1] = st.tile[0];               /* TEXEL1: the I8 mask */
        st.tile[1].fmt = 4;
        st.tile[1].tmem = 0x100;
        memset(st.tmemLoad, 0, sizeof(st.tmemLoad));
        st.tmemLoad[0].addr = st.tmemLoad[0].phys = 0x80003000u;
        st.tmemLoad[0].tmem = 0;
        st.tmemLoad[0].words = 28;             /* 14 rows of line 2 */
        st.tmemLoad[0].uls = 2 << 2;
        st.tmemLoad[0].ult = 1 << 2;
        st.tmemLoad[0].imageWidth = 16;
        st.tmemLoad[0].imageSize = 1;
        st.tmemLoad[0].kind = 2;
        st.tmemLoad[0].line = 2;
        st.tmemLoad[1].addr = st.tmemLoad[1].phys = 0x80004000u;
        st.tmemLoad[1].tmem = 0x100;
        st.tmemLoad[1].words = 32;
        st.tmemLoad[1].imageWidth = 32;
        st.tmemLoad[1].imageSize = 1;
        st.tmemLoad[1].kind = 2;
        st.tmemLoad[1].line = 4;
        addr = 0;
        m = frame_material_get_texrect(f, &st, 0, texSize, &reason, &addr);
        check(m.id != 0 && addr == 0x80003000u + 16u + 2u,
              "12 the rect samples its TMEM's load, not G_SETTIMG's stamp");
    }

    bt_frame_shutdown();
    bt_shutdown();
    egl_close(&egl);

    if (failures) {
        fprintf(stderr, "test_frame_material: %d failure(s)\n", failures);
        return 1;
    }
    puts("test_frame_material: all checks passed");
    return 0;
}
