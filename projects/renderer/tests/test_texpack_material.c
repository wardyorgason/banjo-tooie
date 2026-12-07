/*
 * test_texpack_material: DEC-107, the material texture path with a pack.
 *
 * Opens the same headless EGL context as tests/test_gfx_render.c, then drives
 * material_get_texture_reason with two synthetic textures in an in-memory
 * GbiMemory (an RGBA16 and a CI4 with a palette) and a pack directory the test
 * itself writes (manifest.json + PNGs, in the ctest working directory):
 *
 *   key match   the pack row is keyed by bt_texkey_compute's value for the
 *               synthetic bytes; the lookup hits, so the renderer computes the
 *               same key the export writes.
 *   CI bypass   the CI4 texture's pack hit returns no palette texture at all
 *               (pal.id == 0): the index + palette upload is skipped and the
 *               replacement went up as RGBA8. The replacement PNG is half
 *               transparent, the original is fully opaque, so the cut-out mask
 *               tells the two apart without a texture-dimension query.
 *   miss        a texture whose key is not in the pack decodes as it always
 *               did: a CI miss still gets its palette (pal.id != 0).
 *   fallback    with the pack freed, the hit key decodes normally again.
 *
 * The pure loader tests (bad PNG logging, counters, manifest parsing) are in
 * tests/test_texpack.c and need no GL.
 */
#include "material.h"
#include "texdec.h"
#include "texkey.h"
#include "texpack.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include "sokol_gl_backend.h"

#define EGL_EGLEXT_PROTOTYPES
#include <EGL/egl.h>
#include <EGL/eglplatform.h>

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#define SCENE_W 64
#define SCENE_H 64

static int g_failures;
static int g_checks;

static int check(int ok, const char *what)
{
    ++g_checks;
    if (!ok) {
        ++g_failures;
        printf("FAIL %s\n", what);
    }
    return ok;
}

/* ------------------------------------------------------------- EGL setup --- */
/* Same recipe as tests/test_gfx_render.c. */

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
        fprintf(stderr, "test_texpack_material: EGL display failed\n");
        return -1;
    }
    if (!eglChooseConfig(e->dpy, cfg_attribs, &cfg, 1, &n_cfg) || n_cfg < 1 ||
        !eglBindAPI(EGL_OPENGL_API)) {
        fprintf(stderr, "test_texpack_material: EGL config failed\n");
        return -1;
    }
    e->ctx = eglCreateContext(e->dpy, cfg, EGL_NO_CONTEXT, ctx_attribs);
    e->surf = eglCreatePbufferSurface(e->dpy, cfg, pb_attribs);
    if (e->ctx == EGL_NO_CONTEXT || e->surf == EGL_NO_SURFACE ||
        !eglMakeCurrent(e->dpy, e->surf, e->surf, e->ctx)) {
        fprintf(stderr, "test_texpack_material: EGL context failed\n");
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

/* --------------------------------------------------------- synthetic data --- */

static uint8_t g_ram[0x400];

#define RGBA_OFF  0x080u     /* RGBA16 8x8 texels (128 bytes) */
#define RGBA2_OFF 0x100u     /* a second RGBA16 8x8, not in the pack */
#define CI_OFF    0x280u     /* CI4 8x8 texels (32 bytes) */
#define TLUT_OFF  0x300u     /* 16-entry RGBA16 palette (32 bytes) */

/* The replacement PNG: 16x16, left half opaque magenta, right half fully
 * transparent, so material_texture_is_cutout_mask(=mixed alpha) is 1 while
 * both originals decode to fully opaque (cutout 0). */
#define REPL_W 16
#define REPL_H 16
static uint8_t g_repl[REPL_W * REPL_H * 4];

static void build_ram(void)
{
    int i;

    memset(g_ram, 0, sizeof(g_ram));
    /* RGBA16 8x8 at 0x080: 0xF801 = opaque red everywhere. */
    for (i = 0; i < 8 * 8; i++) {
        g_ram[RGBA_OFF + i * 2 + 0] = 0xF8;
        g_ram[RGBA_OFF + i * 2 + 1] = 0x01;
    }
    /* RGBA16 8x8 at 0x100: 0x07C0 = opaque green (a texture no pack row has). */
    for (i = 0; i < 8 * 8; i++) {
        g_ram[RGBA2_OFF + i * 2 + 0] = 0x07;
        g_ram[RGBA2_OFF + i * 2 + 1] = 0xC0;
    }
    /* CI4 8x8 at 0x280: index 1 everywhere (two per byte). */
    memset(g_ram + CI_OFF, 0x11, 32);
    /* Palette at 0x300: entry 1 = opaque green, the rest opaque red. */
    for (i = 0; i < 16; i++) {
        uint16_t v = (i == 1) ? 0x07C0 : 0xF801;
        g_ram[TLUT_OFF + i * 2 + 0] = (uint8_t)(v >> 8);
        g_ram[TLUT_OFF + i * 2 + 1] = (uint8_t)(v & 0xFF);
    }
    /* The replacement: mixed alpha, so a pack hit is visible in cutout. */
    for (i = 0; i < REPL_W * REPL_H; i++) {
        int x = i % REPL_W;
        g_repl[i * 4 + 0] = 255;
        g_repl[i * 4 + 1] = 0;
        g_repl[i * 4 + 2] = 255;
        g_repl[i * 4 + 3] = (x < REPL_W / 2) ? 255 : 0;
    }
}

static void make_source(BtMatSource *src, GbiMemory *mem)
{
    memset(mem, 0, sizeof(*mem));
    mem->ram = g_ram;
    mem->ramBase = 0;
    mem->ramSize = sizeof(g_ram);
    mem->wordSwapped = 0;
    memset(src, 0, sizeof(*src));
    src->mem = mem;
    src->segBase = 0;
    src->dataSize = sizeof(g_ram);
    src->addrMode = BT_MAT_ADDR_SEG2;
}

/* Fill a 10.2 tile window for an 8x8 texture. */
static void tile8(BtMatKey *k)
{
    k->uls = 0; k->ult = 0;
    k->lrs = (8 - 1) << 2;
    k->lrt = (8 - 1) << 2;
}

/* The keys of the two synthetic textures, computed exactly as the export does. */
static uint64_t key_rgba(uint8_t *tlut, size_t *tlutN)
{
    (void)tlut; (void)tlutN;
    return bt_texkey_compute(0, 2, 8, 8, g_ram + RGBA_OFF, 8 * 8 * 2,
                             NULL, 0, NULL);
}

static uint64_t key_ci(uint8_t *tlut, size_t *tlutN)
{
    *tlutN = 32;
    memcpy(tlut, g_ram + TLUT_OFF, 32);
    return bt_texkey_compute(2, 0, 8, 8, g_ram + CI_OFF, 32,
                             tlut, *tlutN, NULL);
}

/* -------------------------------------------------------------- the pack --- */

static const char *PACK_DIR = "test_texpack_material_pack";

static void mkdirs(const char *path)
{
    char tmp[256];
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

static int write_pack(uint64_t kRgba, uint64_t kCi)
{
    char a[24], b[24], path[320], manifest[2048];
    FILE *f;
    int n;

    bt_texkey_format(kRgba, a);
    bt_texkey_format(kCi, b);
    mkdirs(PACK_DIR);
    snprintf(path, sizeof(path), "%s/tex", PACK_DIR);
    mkdirs(path);

    n = snprintf(manifest, sizeof(manifest),
                 "{\n \"textures\": [\n"
                 "  {\"key\":\"%s\",\"fmt\":0,\"siz\":2,\"w\":8,\"h\":8,"
                 "\"palette\":null,\"file\":\"tex/repl.png\","
                 "\"uses\":[{\"asset\":1,\"dl\":\"0x00000100\",\"level\":0}],"
                 "\"useCount\":1},\n"
                 "  {\"key\":\"%s\",\"fmt\":2,\"siz\":0,\"w\":8,\"h\":8,"
                 "\"palette\":null,\"file\":\"tex/repl.png\","
                 "\"uses\":[],\"useCount\":0}\n"
                 " ]\n}\n", a, b);
    if (n <= 0 || n >= (int)sizeof(manifest)) {
        return -1;
    }
    snprintf(path, sizeof(path), "%s/manifest.json", PACK_DIR);
    f = fopen(path, "wb");
    if (f == NULL) {
        return -1;
    }
    fputs(manifest, f);
    fclose(f);
    snprintf(path, sizeof(path), "%s/tex/repl.png", PACK_DIR);
    if (!stbi_write_png(path, REPL_W, REPL_H, 4, g_repl, REPL_W * 4)) {
        return -1;
    }
    return 0;
}

/* ------------------------------------------------------------------ test --- */

int main(void)
{
    EglCtx egl;
    BtInitDesc init;
    BtMatSource src;
    GbiMemory mem;
    BtTexCache cache;
    BtMatKey k;
    BtTex pal;
    uint8_t tlut[32];
    size_t tlutN = 0;
    uint64_t kRgba, kCi;
    int cut = 0, reason = -1;
    BtTex t1, t2, t3, t1again;
    BtTexpackStats st;

    build_ram();
    make_source(&src, &mem);
    kRgba = key_rgba(NULL, NULL);
    kCi = key_ci(tlut, &tlutN);
    if (kRgba == 0 || kCi == 0 || kRgba == kCi) {
        printf("FAIL synthetic keys are wrong (rgba=%016llx ci=%016llx)\n",
               (unsigned long long)kRgba, (unsigned long long)kCi);
        return 1;
    }
    if (write_pack(kRgba, kCi) != 0) {
        printf("FAIL cannot write the pack\n");
        return 1;
    }

    memset(&egl, 0, sizeof(egl));
    egl.dpy = EGL_NO_DISPLAY;
    egl.ctx = EGL_NO_CONTEXT;
    egl.surf = EGL_NO_SURFACE;
    if (egl_open(&egl) != 0) {
        egl_close(&egl);
        return 2;
    }
    memset(&init, 0, sizeof(init));
    init.width = SCENE_W;
    init.height = SCENE_H;
    if (bt_init(&init) != 0) {
        fprintf(stderr, "test_texpack_material: bt_init failed\n");
        egl_close(&egl);
        return 3;
    }

    check(bt_texpack_load(PACK_DIR) == 0, "the pack loads");

    /* --- RGBA16 key match ------------------------------------------------- */
    memset(&cache, 0, sizeof(cache));
    memset(&k, 0, sizeof(k));
    k.texOn = 1;
    k.fmt = 0;
    k.siz = 2;
    k.texAddr = 0x02000080u;
    tile8(&k);
    reason = -1;
    t1 = material_get_texture_reason(&cache, &src, &k, &pal, &cut, &reason);
    check(reason == BT_TEXREASON_OK && t1.id != 0, "pack hit: RGBA16 decodes ok");
    check(pal.id == 0, "pack hit: RGBA16 has no palette");
    check(cut == 1, "pack hit: the replacement's mixed alpha is the cutout mask");

    /* The second call is served from the texture cache. */
    t1again = material_get_texture_reason(&cache, &src, &k, &pal, &cut, &reason);
    check(t1again.id == t1.id && t1.id != 0, "pack hit: cached on the second call");

    /* (counters: one hit so far - the second call was a cache hit and never
     * reached the pack. The CI key hits next; its own entry decodes the same
     * file separately, so two entries mean two decodes.) */

    /* --- CI4: the palette path is bypassed -------------------------------- */
    memset(&cache, 0, sizeof(cache));
    memset(&k, 0, sizeof(k));
    k.texOn = 1;
    k.fmt = 2;
    k.siz = 0;
    k.texAddr = 0x02000280u;
    k.tlutAddr = 0x02000300u;
    k.tlutCount = 16;
    k.tlutMode = 2;
    tile8(&k);
    reason = -1;
    t2 = material_get_texture_reason(&cache, &src, &k, &pal, &cut, &reason);
    check(reason == BT_TEXREASON_OK && t2.id != 0, "pack hit: CI4 decodes ok");
    check(pal.id == 0, "CI bypass: a pack hit creates no palette texture");
    check(cut == 1, "CI bypass: the replacement's alpha is the mask, not the palette's");
    check(cache.tex[0].pal.id == 0, "CI bypass: the cache entry carries no palette");

    st = bt_texpack_stats();
    printf("stats entries=%d hits=%ld misses=%ld decoded=%ld bad-png=%ld\n",
           st.entries, st.hits, st.misses, st.decoded, st.badPng);
    check(st.entries == 2, "two pack entries");
    check(st.hits == 2, "two hits (RGBA16 + CI4; the repeat was a cache hit)");
    check(st.decoded == 2 && st.misses == 0 && st.badPng == 0,
          "both entries decoded once, nothing missed");

    /* --- miss with the pack loaded: a key no row has ---------------------- */
    memset(&cache, 0, sizeof(cache));
    memset(&k, 0, sizeof(k));
    k.texOn = 1;
    k.fmt = 0;
    k.siz = 2;
    k.texAddr = 0x02000100u;
    tile8(&k);
    reason = -1;
    t3 = material_get_texture_reason(&cache, &src, &k, &pal, &cut, &reason);
    check(reason == BT_TEXREASON_OK && t3.id != 0,
          "miss with a pack loaded: the original still decodes");
    check(cut == 0, "miss with a pack loaded: the original opaque texture");
    st = bt_texpack_stats();
    check(st.misses == 1, "miss with a pack loaded: counted one miss");
    check(st.hits == 2, "miss with a pack loaded: the hits are unchanged");

    /* --- no pack: the CI texture falls back to index + palette ------------- */
    bt_texpack_free();
    memset(&cache, 0, sizeof(cache));
    memset(&k, 0, sizeof(k));
    k.texOn = 1;
    k.fmt = 2;
    k.siz = 0;
    k.texAddr = 0x02000280u;
    k.tlutAddr = 0x02000300u;
    k.tlutCount = 16;
    k.tlutMode = 2;
    tile8(&k);
    reason = -1;
    t3 = material_get_texture_reason(&cache, &src, &k, &pal, &cut, &reason);
    check(reason == BT_TEXREASON_OK && t3.id != 0, "miss/fallback: CI4 still decodes");
    check(pal.id != 0, "miss/fallback: the CI texture gets its palette back");
    check(cut == 0, "miss/fallback: the original (opaque palette) is not a cutout");

    /* --- with no pack: the RGBA16 texture decodes as before ---------------- */
    memset(&cache, 0, sizeof(cache));
    memset(&k, 0, sizeof(k));
    k.texOn = 1;
    k.fmt = 0;
    k.siz = 2;
    k.texAddr = 0x02000080u;
    tile8(&k);
    reason = -1;
    t3 = material_get_texture_reason(&cache, &src, &k, &pal, &cut, &reason);
    check(reason == BT_TEXREASON_OK && t3.id != 0, "no pack: RGBA16 decodes");
    check(cut == 0, "no pack: the original opaque texture is not a cutout");

    printf("%s: %d check(s), %d failure(s)\n",
           g_failures == 0 ? "PASS" : "FAIL", g_checks, g_failures);

    bt_texpack_free();
    bt_shutdown();
    egl_close(&egl);
    return g_failures == 0 ? 0 : 1;
}