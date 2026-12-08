/*
 * test_frame_texcache: DEC-130, the frame texture cache in a long session.
 *
 * The live page draws thousands of frames with one bt_frame context. Each new
 * texture address or content adds an entry to the frame's texture cache
 * (FrameCtx.textures, BT_MAT_MAX_TEXTURES entries). Before the fix the cache
 * never shrank: after 256 textures every new texture was refused and its draw
 * was untextured (text as white boxes on the page). bt_replay of one capture
 * never got there.
 *
 * Checks:
 *   1  400 tasks, each with a texture of new content at one address: every
 *      material that is created samples a decoded texture, no texture is
 *      dropped, and the cache was purged at least once.
 *   2  a draw queued before a purge keeps its texture: the purge replays the
 *      queued draws before it destroys the textures, so a red quad queued in
 *      the task before the purge is red on the screen.
 *
 * The texture data is synthetic. Nothing here reads a ROM.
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
#include "gbi_decode.h"
#include "material.h"
#include "frame_internal.h"

#define RAM_SIZE 16384
#define SCENE_W  64
#define SCENE_H  64
#define DL_ADDR  0x80000080u
#define TEX_ADDR 0x80000100u

static uint8_t ram[RAM_SIZE];
static int failures;

static void check(int ok, const char *name)
{
    printf("  %-62s %s\n", name, ok ? "ok" : "FAIL");
    if (!ok) {
        failures++;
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
        fprintf(stderr, "test_frame_texcache: EGL display failed\n");
        return -1;
    }
    if (!eglChooseConfig(e->dpy, cfg_attribs, &cfg, 1, &n_cfg) || n_cfg < 1 ||
        !eglBindAPI(EGL_OPENGL_API)) {
        fprintf(stderr, "test_frame_texcache: EGL config failed\n");
        return -1;
    }
    e->ctx = eglCreateContext(e->dpy, cfg, EGL_NO_CONTEXT, ctx_attribs);
    e->surf = eglCreatePbufferSurface(e->dpy, cfg, pb_attribs);
    if (e->ctx == EGL_NO_CONTEXT || e->surf == EGL_NO_SURFACE ||
        !eglMakeCurrent(e->dpy, e->surf, e->surf, e->ctx)) {
        fprintf(stderr, "test_frame_texcache: EGL context failed\n");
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

/* ------------------------------------------------------------------- data --- */

/* A 4x4 RGBA16 texture of one texel value, big-endian, at TEX_ADDR. */
static void write_texture(uint16_t texel)
{
    unsigned i, off = TEX_ADDR - 0x80000000u;

    for (i = 0; i < 16; i++) {
        ram[off + i * 2] = (uint8_t)(texel >> 8);
        ram[off + i * 2 + 1] = (uint8_t)texel;
    }
}

/* The state of a COPY-cycle TEXRECT over the texture: the combiner is TEXEL0
 * (material_rect_combine), so the quad shows the texel colour. */
static void rect_state(GbiState *st)
{
    memset(st, 0, sizeof(*st));
    st->texOn = 1;
    st->texTile = 0;
    st->tile[0].fmt = 0;      /* RGBA */
    st->tile[0].siz = 2;      /* 16-bit */
    st->tile[0].lrs = (4 - 1) << 2;
    st->tile[0].lrt = (4 - 1) << 2;
    st->texImageAddr[0] = TEX_ADDR;
    st->texImagePhys[0] = TEX_ADDR;
    st->combine[0] = 0xFC129804u;
    st->combine[1] = 0x3F15FFFFu;
    st->othermodeL = 0x0C192078u;
    st->othermodeH = (0x00982C00u & ~(3u << 20)) | (2u << 20);   /* COPY */
}

/* One task: ENDDL only, so bt_frame_draw_task runs its task start (and the
 * DEC-130 trim) and decodes nothing. */
static int run_task(void)
{
    BtFrameStats st;

    memset(&st, 0, sizeof(st));
    return bt_frame_draw_task(DL_ADDR, &st);
}

/* ------------------------------------------------------------------- main --- */

int main(void)
{
    EglCtx egl;
    BtInitDesc init;
    BtFrameDesc desc;
    FrameCtx *f;
    GbiState st;
    BtMatCacheStats s0, s1;
    int texSize[2];
    int i, allLive = 1;

    if (egl_open(&egl) != 0) {
        return 3;
    }
    memset(&init, 0, sizeof(init));
    init.width = SCENE_W;
    init.height = SCENE_H;
    if (bt_init(&init) != 0) {
        fprintf(stderr, "test_frame_texcache: bt_init failed\n");
        egl_close(&egl);
        return 3;
    }

    memset(ram, 0, sizeof(ram));
    ram[DL_ADDR - 0x80000000u] = 0xDF;      /* G_ENDDL, big-endian */
    memset(&desc, 0, sizeof(desc));
    desc.rdram = ram;
    desc.rdramSize = sizeof(ram);
    desc.wordSwapped = 0;
    desc.width = SCENE_W;
    desc.height = SCENE_H;
    check(bt_frame_init(&desc) == 0, "bt_frame_init");
    f = frame_ctx();

    /* --- 1: 400 textures of new content at one address --------------------- */
    frame_material_cache_stats(f, &s0);
    for (i = 0; i < 400; i++) {
        BtMaterial m;

        write_texture((uint16_t)(0x0001u + (unsigned)i * 2u));   /* opaque, new content */
        bt_frame_begin(SCENE_W, SCENE_H, 0);
        if (run_task() != 0) {
            allLive = 0;
        }
        rect_state(&st);
        m = frame_material_get_texrect(f, &st, 0, texSize, NULL, NULL);
        if (m.id == 0) {
            allLive = 0;
        }
        bt_frame_end();
    }
    frame_material_cache_stats(f, &s1);
    printf("  created=%u textured=%u purges=%u textures=%d dropped=%d\n",
           s1.created - s0.created, s1.textured - s0.textured, s1.purges,
           f->textures.texCount, f->textures.droppedTextures);
    check(allLive, "1 every task ran and every draw got a material");
    check(s1.created - s0.created == 400, "1 400 materials were created");
    check(s1.textured - s0.textured == 400,
          "1 all 400 materials sample a decoded texture");
    check(f->textures.droppedTextures == 0, "1 no texture was dropped");
    check(s1.purges > 0, "1 the texture cache was purged");
    check(f->textures.texCount < BT_MAT_MAX_TEXTURES,
          "1 the texture cache stays below its limit");

    /* --- 2: a draw queued before a purge keeps its texture ----------------- */
    {
        uint8_t px[SCENE_W * SCENE_H * 4];
        const uint8_t white[4] = { 255, 255, 255, 255 };
        const uint8_t *c;
        BtMaterial red;
        uint32_t purges0;
        int guard = 0;

        /* Fill the cache with other textures until one more reaches the
         * purge mark (FRAME_TEX_PURGE_MARK). */
        while (f->textures.texCount < FRAME_TEX_PURGE_MARK - 1 && guard < 1000) {
            write_texture((uint16_t)(0x1001u + (unsigned)guard * 2u));
            bt_frame_begin(SCENE_W, SCENE_H, 0);
            (void)run_task();
            rect_state(&st);
            (void)frame_material_get_texrect(f, &st, 0, texSize, NULL, NULL);
            bt_frame_end();
            guard++;
        }
        check(f->textures.texCount == FRAME_TEX_PURGE_MARK - 1,
              "2 the cache is one texture below the purge mark");

        write_texture(0xF801u);                 /* opaque red */
        bt_frame_begin(SCENE_W, SCENE_H, 0);
        bt_clear((const uint8_t[4]){ 0, 0, 0, 255 }, 1, 1);
        (void)run_task();
        rect_state(&st);
        red = frame_material_get_texrect(f, &st, 0, texSize, NULL, NULL);
        bt_draw_material_quad(red, 0, 0, SCENE_W, SCENE_H, 0, 0, 1, 1, white);
        purges0 = (frame_material_cache_stats(f, &s1), s1.purges);
        (void)run_task();                       /* the next task purges */
        frame_material_cache_stats(f, &s1);
        bt_frame_end();
        check(s1.purges == purges0 + 1, "2 the next task start purged the cache");
        check(bt_read_screen_rgba8(px, SCENE_W, SCENE_H) == 0, "2 screen read back");
        c = px + ((size_t)(SCENE_H / 2) * SCENE_W + SCENE_W / 2) * 4;
        printf("  centre pixel %u,%u,%u\n", c[0], c[1], c[2]);
        check(c[0] > 200 && c[1] < 40 && c[2] < 40,
              "2 the quad queued before the purge is drawn red");
    }

    bt_frame_shutdown();
    bt_shutdown();
    egl_close(&egl);

    if (failures) {
        fprintf(stderr, "test_frame_texcache: %d failure(s)\n", failures);
        return 1;
    }
    puts("test_frame_texcache: all checks passed");
    return 0;
}
