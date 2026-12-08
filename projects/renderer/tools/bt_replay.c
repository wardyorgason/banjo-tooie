/*
 * bt_replay: run a web-port RDRAM capture through bt_frame, natively. C99.
 *
 *   bt_replay <capture_dir> <out.png> [WxH] [--scale N]
 *
 * capture_dir holds events.bin and rdram_<n>.bin. events.bin is a
 * little-endian uint32 stream: type 1 is followed by 16 OSTask words and a
 * snapshot index (word 12 is the display-list address); type 2 is followed by
 * the VI count and 14 ViRegs words.
 *
 * DEC-100: --scale N (or BT_SCALE=N, 1..3) renders at N times the N64
 * resolution internally. The PNG is still WxH: the screen readback box-filters
 * the scaled target back to N64 pixels, so the A6 compare needs no change.
 *
 * Every type-1 task is replayed in order. The screen is captured after each
 * task writing the colour image selected by the last VI origin; the last such
 * task is shown. If no task matches, a warning is printed and the last task is
 * shown. The tasks are the census's tasks (A1 walked all of them).
 *
 * Prints one line:
 *   tasks= commands= tris= texrects= fillrects= errors= nonblack=
 *   mixedMtxTris= (DEC-85: triangles whose three vertices carry different
 *   load-time matrix indices; vertex 0's matrix is drawn) badMtxTris= (vertex
 *   0's index out of range: the live matrix is drawn and errors counts it)
 *
 * DEC-130 debug switches for "the page differs from bt_replay" questions:
 *   BT_REPLAY_WEB=1      replay in the page's order (btweb_render.cpp): each
 *                        VI ends the frame (bt_frame_end_frame + bt_frame_end)
 *                        and the next task opens a new one (bt_frame_begin).
 *   BT_NO_READBACK=1     every colour-image readback fails, as on the web.
 *   BT_REPLAY_FULLRES=<png under OUT_BASE>  with a scale above 1, also write
 *                        the scaled screen target at full size (what the
 *                        page's canvas shows) before the box-filtered PNG.
 *   A -DBT_NATIVE_GLES3=ON build runs the GLES3 backend and glsl300es shader.
 *
 * Output goes only under /home/ward/source/bt-bench/tmp/render/t7/a3.
 */
#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200112L   /* setenv */
#endif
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
#include "bt_record.h"
#include "frame_internal.h"
#include "texpack.h"
#include "replay_events.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#define OUT_BASE "/home/ward/source/bt-bench/tmp/render/t7/a3"
#define RDRAM_SIZE (8u * 1024u * 1024u)

static int g_w = 320;
static int g_h = 240;
static int g_scale = 1;          /* DEC-100: internal resolution scale */

/* ------------------------------------------------------------- EGL setup --- */

#define EGL_PLATFORM_SURFACELESS_MESA 0x31DD

typedef EGLDisplay (*PFNEGLGETPLATFORMDISPLAYPROC_LOCAL)(EGLenum, void *, const EGLAttrib *);

typedef struct {
    EGLDisplay dpy;
    EGLContext ctx;
    EGLSurface surf;
} EglCtx;

static int egl_open(EglCtx *e)
{
    PFNEGLGETPLATFORMDISPLAYPROC_LOCAL getpd =
        (PFNEGLGETPLATFORMDISPLAYPROC_LOCAL)eglGetProcAddress("eglGetPlatformDisplayEXT");
    EGLint major = 0, minor = 0, n_cfg = 0;
#ifdef BT_NATIVE_GLES3
    /* DEC-130: the web page's API, OpenGL ES 3.0 (WebGL2). */
    EGLint cfg_attribs[] = {
        EGL_SURFACE_TYPE, EGL_PBUFFER_BIT,
        EGL_RENDERABLE_TYPE, EGL_OPENGL_ES3_BIT,
        EGL_RED_SIZE, 8, EGL_GREEN_SIZE, 8, EGL_BLUE_SIZE, 8, EGL_ALPHA_SIZE, 8,
        EGL_DEPTH_SIZE, 24, EGL_NONE
    };
    EGLint ctx_attribs[] = {
        EGL_CONTEXT_MAJOR_VERSION, 3, EGL_CONTEXT_MINOR_VERSION, 0, EGL_NONE
    };
    const EGLenum api = EGL_OPENGL_ES_API;
#else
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
    const EGLenum api = EGL_OPENGL_API;
#endif
    EGLint pb_attribs[] = { EGL_WIDTH, g_w, EGL_HEIGHT, g_h, EGL_NONE };
    EGLConfig cfg = NULL;

    e->dpy = EGL_NO_DISPLAY;
    e->ctx = EGL_NO_CONTEXT;
    e->surf = EGL_NO_SURFACE;
    if (!getpd) {
        getpd = (PFNEGLGETPLATFORMDISPLAYPROC_LOCAL)eglGetProcAddress("eglGetPlatformDisplay");
    }
    if (getpd) {
        e->dpy = getpd(EGL_PLATFORM_SURFACELESS_MESA, NULL, NULL);
    }
    if (e->dpy == EGL_NO_DISPLAY) {
        e->dpy = eglGetDisplay(EGL_DEFAULT_DISPLAY);
    }
    if (e->dpy == EGL_NO_DISPLAY) {
        fprintf(stderr, "bt_replay: EGL could not open a display\n");
        return -1;
    }
    if (!eglInitialize(e->dpy, &major, &minor)) {
        fprintf(stderr, "bt_replay: eglInitialize failed\n");
        return -1;
    }
    if (!eglChooseConfig(e->dpy, cfg_attribs, &cfg, 1, &n_cfg) || n_cfg < 1) {
        fprintf(stderr, "bt_replay: eglChooseConfig failed\n");
        return -1;
    }
    if (!eglBindAPI(api)) {
        fprintf(stderr, "bt_replay: eglBindAPI failed\n");
        return -1;
    }
    e->ctx = eglCreateContext(e->dpy, cfg, EGL_NO_CONTEXT, ctx_attribs);
    if (e->ctx == EGL_NO_CONTEXT) {
        fprintf(stderr, "bt_replay: eglCreateContext failed\n");
        return -1;
    }
    e->surf = eglCreatePbufferSurface(e->dpy, cfg, pb_attribs);
    if (e->surf == EGL_NO_SURFACE) {
        fprintf(stderr, "bt_replay: eglCreatePbufferSurface failed\n");
        return -1;
    }
    if (!eglMakeCurrent(e->dpy, e->surf, e->surf, e->ctx)) {
        fprintf(stderr, "bt_replay: eglMakeCurrent failed\n");
        return -1;
    }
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

/* --------------------------------------------------------------- helpers --- */

typedef struct {
    uint32_t dl;
    uint32_t snap;
    uint32_t colorImage;
    uint32_t fbReads;
    uint32_t viOrigin;
    int viFound;
} TaskRec;

static int read_file(const char *path, void *dst, size_t n)
{
    FILE *f = fopen(path, "rb");
    size_t got;

    if (!f) {
        return -1;
    }
    got = fread(dst, 1, n, f);
    fclose(f);
    return got == n ? 0 : -1;
}

/* DEC-111: phase B markers point into the host record ring, which lives in the
 * process that built the display list. A capture saved by the port harness can
 * therefore only be replayed if the ring travels with it. The capture writes
 * records_<snap>.bin next to rdram_<snap>.bin; a capture without one predates
 * the ring save, and the replay then behaves as before (markers error, counts
 * stay as they were). Returns 0, or -1 if the file exists but is unusable. */
static int load_records(const char *dir, uint32_t snap)
{
    char recpath[1024];
    FILE *f;
    long size;
    uint8_t *buf;

    snprintf(recpath, sizeof(recpath), "%s/records_%u.bin", dir, snap);
    f = fopen(recpath, "rb");
    if (!f) {
        return 0;
    }
    fseek(f, 0, SEEK_END);
    size = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (size <= 0) {
        fclose(f);
        fprintf(stderr, "bt_replay: cannot read %s\n", recpath);
        return -1;
    }
    buf = (uint8_t *)malloc((size_t)size);
    if (!buf || fread(buf, 1, (size_t)size, f) != (size_t)size ||
        bt_record_import(buf, (size_t)size) != 0) {
        fprintf(stderr, "bt_replay: bad record ring in %s\n", recpath);
        free(buf);
        fclose(f);
        return -1;
    }
    free(buf);
    fclose(f);
    return 0;
}

/* events.bin is little-endian uint32 words; the host may be either. */
static uint32_t le32(const uint8_t *p)
{
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

/* DEC-130: BT_REPLAY_WARM=<dir>[:<dir>...] replays other captures first, in
 * the page's frame order (each VI ends the frame), and throws their pictures
 * away. The captured frame is then drawn with the caches a long live session
 * has: the page runs for thousands of frames, while a plain replay starts with
 * empty material and texture caches. Returns 0, or -1 on a read error. */
static int warm_capture(const char *dir, uint8_t *rdram, int *tasksOut)
{
    char path[1024];
    uint8_t *ev;
    long size;
    size_t pos = 0;
    FILE *f;
    int open = 0;

    snprintf(path, sizeof(path), "%s/events.bin", dir);
    f = fopen(path, "rb");
    if (!f) {
        fprintf(stderr, "bt_replay: BT_REPLAY_WARM: cannot open %s\n", path);
        return -1;
    }
    fseek(f, 0, SEEK_END);
    size = ftell(f);
    fseek(f, 0, SEEK_SET);
    ev = size > 0 ? (uint8_t *)malloc((size_t)size) : NULL;
    if (!ev || fread(ev, 1, (size_t)size, f) != (size_t)size) {
        fclose(f);
        free(ev);
        fprintf(stderr, "bt_replay: BT_REPLAY_WARM: cannot read %s\n", path);
        return -1;
    }
    fclose(f);
    while (pos + 4 <= (size_t)size) {
        uint32_t type = le32(ev + pos);

        pos += 4;
        if (type == 1) {
            uint32_t snap, dl, kind;
            BtFrameStats st;

            if (pos + 68 > (size_t)size) break;
            kind = le32(ev + pos);
            dl = le32(ev + pos + 12 * 4);
            snap = le32(ev + pos + 64);
            pos += 68;
            if (kind != 1) continue;
            snprintf(path, sizeof(path), "%s/rdram_%u.bin", dir, (unsigned)snap);
            if (read_file(path, rdram, RDRAM_SIZE) != 0 ||
                load_records(dir, snap) != 0) {
                fprintf(stderr, "bt_replay: BT_REPLAY_WARM: cannot read %s\n", path);
                free(ev);
                if (open) bt_frame_end();
                return -1;
            }
            if (!open) {
                bt_frame_begin(g_w, g_h, 0);
                open = 1;
            }
            memset(&st, 0, sizeof(st));
            (void)bt_frame_draw_task(dl, &st);
            (*tasksOut)++;
        } else if (type == 2) {
            if (pos + 4 + 14 * 4 > (size_t)size) break;
            if (open) {
                bt_frame_set_vi_origin(le32(ev + pos + 4 + 1 * 4));
                bt_frame_end_frame();
                bt_frame_end();
                open = 0;
            }
            pos += 4 + 14 * 4;
        } else {
            break;
        }
    }
    if (open) {
        bt_frame_end_frame();
        bt_frame_end();
    }
    free(ev);
    return 0;
}

static int count_nonblack(const uint8_t *px, int w, int h)
{
    int i, n = 0;

    for (i = 0; i < w * h; i++) {
        const uint8_t *p = px + (size_t)i * 4;

        if (p[0] > 2 || p[1] > 2 || p[2] > 2) {
            n++;
        }
    }
    return n;
}

/* ------------------------------------------------------------------ main --- */

int main(int argc, char **argv)
{
    char path[1024];
    uint8_t *events = NULL;
    long evSize;
    FILE *ef;
    uint8_t *rdram = NULL;
    TaskRec *tasks = NULL;
    int nTasks = 0, capTasks = 0;
    BtFrameDesc desc;
    BtFrameStats total;
    BtInitDesc init;
    EglCtx egl;
    uint8_t *pixels;
    size_t pos;
    int i, rc = 0;
    uint32_t viOrigin = 0;
    uint32_t matFallbacks = 0;
    int viFound = 0, showTask = -1, viEvent = 0;
    int replayFrom = 0;
    int replayTask = -1;
    int webOpen = 1;
    int replayEnd = 0;     /* DEC-130: tasks drawn = those before the last VI */

    if (argc < 3 || argc > 5) {
        fprintf(stderr, "usage: bt_replay <capture_dir> <out.png> [WxH] [--scale N]\n");
        return 2;
    }
    {
        int argi;
        for (argi = 3; argi < argc; argi++) {
            if (strcmp(argv[argi], "--scale") == 0 && argi + 1 < argc) {
                g_scale = atoi(argv[++argi]);
                if (g_scale < 1 || g_scale > 3) {
                    fprintf(stderr, "bt_replay: --scale must be 1..3\n");
                    return 2;
                }
            } else {
                int w = 0, h = 0;

                if (sscanf(argv[argi], "%dx%d", &w, &h) != 2 || w < 16 || h < 16 ||
                    w > 4096 || h > 4096) {
                    fprintf(stderr, "bt_replay: '%s' is not a WxH size (16..4096)\n",
                            argv[argi]);
                    return 2;
                }
                g_w = w;
                g_h = h;
            }
        }
    }
    /* BT_SCALE=N overrides/sets the scale when --scale is absent (A6 harness). */
    if (getenv("BT_SCALE")) {
        g_scale = atoi(getenv("BT_SCALE"));
        if (g_scale < 1 || g_scale > 3) {
            fprintf(stderr, "bt_replay: BT_SCALE must be 1..3\n");
            return 2;
        }
    }
    if (strncmp(argv[2], OUT_BASE, strlen(OUT_BASE)) != 0) {
        fprintf(stderr, "bt_replay: out.png must be under %s\n", OUT_BASE);
        return 2;
    }
    /* DEC-107: a replacement (upscaled) texture pack. A pack that will not
     * load is reported and ignored: the replay draws the originals. */
    {
        const char *pack = getenv("BT_TEXPACK");

        if (pack != NULL && pack[0] != '\0' && bt_texpack_load(pack) != 0) {
            fprintf(stderr, "bt_replay: BT_TEXPACK: %s (drawing originals)\n",
                    bt_texpack_error());
        }
    }

    snprintf(path, sizeof(path), "%s/events.bin", argv[1]);
    ef = fopen(path, "rb");
    if (!ef) {
        fprintf(stderr, "bt_replay: cannot open %s\n", path);
        return 1;
    }
    fseek(ef, 0, SEEK_END);
    evSize = ftell(ef);
    fseek(ef, 0, SEEK_SET);
    if (evSize <= 0) {
        fclose(ef);
        fprintf(stderr, "bt_replay: %s is empty\n", path);
        return 1;
    }
    events = (uint8_t *)malloc((size_t)evSize);
    if (!events || fread(events, 1, (size_t)evSize, ef) != (size_t)evSize) {
        fclose(ef);
        free(events);
        fprintf(stderr, "bt_replay: cannot read %s\n", path);
        return 1;
    }
    fclose(ef);

    /* Walk the event stream: keep every type-1 task, in order. */
    pos = 0;
    while (pos + 4 <= (size_t)evSize) {
        uint32_t type = le32(events + pos);

        pos += 4;
        if (type == 1) {
            uint32_t f[16];
            uint32_t snap;

            if (pos + 68 > (size_t)evSize) {
                break;
            }
            for (i = 0; i < 16; i++) {
                f[i] = le32(events + pos + (size_t)i * 4);
            }
            snap = le32(events + pos + 64);
            pos += 68;
            if (f[0] != 1) {
                continue;       /* graphics tasks only */
            }
            if (nTasks == capTasks) {
                int cap = capTasks ? capTasks * 2 : 16;
                TaskRec *p = (TaskRec *)realloc(tasks, (size_t)cap * sizeof(TaskRec));

                if (!p) {
                    free(tasks);
                    free(events);
                    fprintf(stderr, "bt_replay: out of memory\n");
                    return 1;
                }
                tasks = p;
                capTasks = cap;
            }
            tasks[nTasks].dl = f[12];
            tasks[nTasks].snap = snap;
            tasks[nTasks].colorImage = 0;
            tasks[nTasks].fbReads = 0;
            tasks[nTasks].viOrigin = 0;
            tasks[nTasks].viFound = 0;
            nTasks++;
        } else if (type == 2) {
            uint32_t viCount;

            if (pos + 4 + 14 * 4 > (size_t)evSize) {
                break;
            }
            viCount = le32(events + pos);
            viOrigin = le32(events + pos + 4 + 1 * 4);
            viFound = 1;
            viEvent = (int)viCount;
            /* A VI event after a graphics task is its presentation boundary.
             * Multiple VI updates before the next task leave the latest origin
             * on that task. */
            if (nTasks > 0) {
                tasks[nTasks - 1].viOrigin = viOrigin;
                tasks[nTasks - 1].viFound = 1;
            }
            pos += 4 + 14 * 4;
        } else {
            fprintf(stderr, "bt_replay: bad event type %u at byte %lu\n",
                    (unsigned)type, (unsigned long)(pos - 4));
            free(tasks);
            free(events);
            return 1;
        }
    }
    /* DEC-130: draw only the tasks up to the last VI event, the frame
     * GLideN64 presents at that VI (replay_events.h). BT_REPLAY_TRAILING=1
     * draws the trailing tasks too (the old behaviour). */
    {
        int all = 0;

        replayEnd = replay_tasks_to_vi(events, (size_t)evSize, &all);
        if (all != nTasks || replayEnd <= 0 ||
            (getenv("BT_REPLAY_TRAILING") &&
             strcmp(getenv("BT_REPLAY_TRAILING"), "1") == 0)) {
            replayEnd = nTasks;
        }
        /* The DEC-127 overlay guess (frame_rdp.c) keeps the last presented
         * scene when the VI buffer got no triangles since that present. Once
         * the trailing tasks are dropped, the VI buffer is exactly such a
         * buffer - drawn two tasks back and shown as it is - and the guess
         * swapped in the other buffer (play cap_11000/11600/12200). Turn it
         * off for this replay unless the caller set it. */
        if (replayEnd < nTasks) {
            setenv("BT_RDP_OVERLAY_GUESS", "0", 0);
        }
    }
    free(events);
    if (nTasks == 0) {
        free(tasks);
        fprintf(stderr, "bt_replay: %s has no graphics tasks\n", argv[1]);
        return 1;
    }

    rdram = (uint8_t *)malloc(RDRAM_SIZE);
    pixels = (uint8_t *)malloc((size_t)g_w * g_h * 4);
    if (!rdram || !pixels) {
        free(rdram);
        free(pixels);
        free(tasks);
        fprintf(stderr, "bt_replay: out of memory\n");
        return 1;
    }

    if (egl_open(&egl) != 0) {
        egl_close(&egl);
        rc = 4;
        goto cleanup;
    }
    memset(&init, 0, sizeof(init));
    init.width = g_w;
    init.height = g_h;
    init.scale = g_scale;             /* DEC-100 */
    if (bt_init(&init) != 0) {
        fprintf(stderr, "bt_replay: bt_init failed\n");
        egl_close(&egl);
        rc = 5;
        goto cleanup;
    }

    memset(&desc, 0, sizeof(desc));
    desc.rdram = rdram;
    desc.rdramSize = RDRAM_SIZE;
    desc.wordSwapped = 1;
    desc.width = g_w;
    desc.height = g_h;
    desc.scale = g_scale;             /* DEC-100 */
    if (bt_frame_init(&desc) != 0) {
        fprintf(stderr, "bt_replay: bt_frame_init failed\n");
        bt_shutdown();
        egl_close(&egl);
        rc = 5;
        goto cleanup;
    }

    if (getenv("BT_REPLAY_WARM") && getenv("BT_REPLAY_WARM")[0] != '\0') {
        char list[4096];
        char *dir, *save = NULL;
        int warmTasks = 0, warmCaps = 0;

        snprintf(list, sizeof(list), "%s", getenv("BT_REPLAY_WARM"));
        for (dir = strtok_r(list, ":", &save); dir; dir = strtok_r(NULL, ":", &save)) {
            if (warm_capture(dir, rdram, &warmTasks) != 0) {
                bt_frame_shutdown();
                bt_shutdown();
                egl_close(&egl);
                rc = 1;
                goto cleanup;
            }
            warmCaps++;
        }
        printf("warm captures=%d tasks=%d\n", warmCaps, warmTasks);
    }

    bt_frame_begin(g_w, g_h, 0);
    bt_clear((const uint8_t[4]){ 0, 0, 0, 255 }, 1, 1);

    memset(&total, 0, sizeof(total));
    if (getenv("BT_REPLAY_FROM")) {
        char *end = NULL;
        long requested = strtol(getenv("BT_REPLAY_FROM"), &end, 10);
        if (end && *end == '\0' && requested >= 0 && requested < nTasks) {
            replayFrom = (int)requested;
        } else {
            fprintf(stderr, "bt_replay: BT_REPLAY_FROM must be a zero-based task index in [0,%d)\n", nTasks);
            bt_frame_shutdown();
            bt_shutdown();
            egl_close(&egl);
            rc = 2;
            goto cleanup;
        }
    }
    if (getenv("BT_REPLAY_TASK")) {
        char *end = NULL;
        long requested = strtol(getenv("BT_REPLAY_TASK"), &end, 10);
        if (end && *end == '\0' && requested >= 0 && requested < nTasks) {
            replayTask = (int)requested;
        } else {
            fprintf(stderr, "bt_replay: BT_REPLAY_TASK must be a zero-based task index in [0,%d)\n", nTasks);
            bt_frame_shutdown();
            bt_shutdown();
            egl_close(&egl);
            rc = 2;
            goto cleanup;
        }
    }
    for (i = 0; i < nTasks; i++) {
        BtFrameStats st;

        if (i < replayFrom || (replayTask >= 0 && i != replayTask)) continue;
        if (replayTask < 0 && i >= replayEnd) break;   /* DEC-130 */
        snprintf(path, sizeof(path), "%s/rdram_%u.bin", argv[1], (unsigned)tasks[i].snap);
        if (read_file(path, rdram, RDRAM_SIZE) != 0) {
            fprintf(stderr, "bt_replay: cannot read %s\n", path);
            bt_frame_shutdown();
            bt_shutdown();
            egl_close(&egl);
            rc = 1;
            goto cleanup;
        }
        if (load_records(argv[1], tasks[i].snap) != 0) {
            bt_frame_shutdown();
            bt_shutdown();
            egl_close(&egl);
            rc = 1;
            goto cleanup;
        }
        if (getenv("BT_REPLAY_WEB") && !webOpen) {
            bt_frame_begin(g_w, g_h, 0);
            webOpen = 1;
        }
        memset(&st, 0, sizeof(st));
        /* Keep every task's deferred draw commands in the same frame: tasks
         * can contribute different pieces of the VI image. */
        if (bt_frame_draw_task(tasks[i].dl, &st) != 0) {
            fprintf(stderr, "bt_replay: task %d: bad display list 0x%08X\n",
                    i, (unsigned)tasks[i].dl);
            bt_frame_shutdown();
            bt_shutdown();
            egl_close(&egl);
            rc = 1;
            goto cleanup;
        }
        total.tasks += st.tasks;
        total.commands += st.commands;
        total.tris += st.tris;
        total.texrects += st.texrects;
        total.fillrects += st.fillrects;
        total.hostFills += st.hostFills;
        total.targetBinds += st.targetBinds;
        total.unknownOps += st.unknownOps;
        total.errors += st.errors;
        total.mixedMtxTris += st.mixedMtxTris;
        total.badMtxTris += st.badMtxTris;
        total.fbReads += st.fbReads;
        total.litTris += st.litTris;
        total.fogTris += st.fogTris;
        total.movememLights += st.movememLights;
        total.numLights = st.numLights;
        total.fogMul = st.fogMul;
        total.fogOff = st.fogOff;
        memcpy(total.fogColor, st.fogColor, sizeof(total.fogColor));
        matFallbacks += st.matFallbacks;
        tasks[i].colorImage = st.lastColorImage;
        tasks[i].fbReads = st.fbReads;

        if (getenv("BT_FB_TRACE"))
            fprintf(stderr, "FBSTAT capture_task=%d reads=%u tris=%u texrects=%u "
                    "fillrects=%u cmds=%u lastimg=0x%08X\n",
                    i, st.fbReads, st.tris, st.texrects, st.fillrects,
                    st.commands, (unsigned)st.lastColorImage);
        if (tasks[i].viFound && tasks[i].viOrigin >= 0x260u &&
            tasks[i].colorImage == tasks[i].viOrigin - 0x260u) {
            showTask = i; /* last matching SETCIMG task wins */
        }
        /* Replay this task's recorded VI boundary, not the final event's VI. */
        if (tasks[i].viFound && getenv("BT_REPLAY_WEB")) {
            /* Debug: the page's order (btweb_render.cpp update_screen). */
            bt_frame_set_vi_origin(tasks[i].viOrigin);
            bt_frame_end_frame();
            bt_frame_end();
            webOpen = 0;
        } else if (tasks[i].viFound) {
            bt_frame_set_vi_origin(tasks[i].viOrigin);
            bt_frame_present_task();
        }
    }
    /* DEC-95: present the way GLideN64 does - the drawn target whose range
     * contains VI_ORIGIN, else RDRAM at that address (FrameBuffer.cpp:700-707,
     * :1499). BT_REPLAY_PRESENT=last presents the last drawn screen target
     * instead, kept only for the A6 comparison. */
    if (viFound &&
        !(getenv("BT_REPLAY_PRESENT") &&
          strcmp(getenv("BT_REPLAY_PRESENT"), "last") == 0))
        bt_frame_set_vi_origin(viOrigin);
    if (webOpen)
        bt_frame_end_frame();
    bt_target_bind((BtTarget){ 0 });
    bt_frame_end();
    if (showTask < 0) {
        if (getenv("BT_FB_TRACE"))
            fprintf(stderr, "bt_replay: no task colour image is the VI buffer 0x%08X; presenting from RDRAM\n",
                    (unsigned)(viOrigin >= 0x260u ? viOrigin - 0x260u : 0));
        showTask = replayEnd - 1;
    }
    if (getenv("BT_REPLAY_FULLRES") && g_scale > 1 &&
        strncmp(getenv("BT_REPLAY_FULLRES"), OUT_BASE, strlen(OUT_BASE)) == 0) {
        /* DEC-130: also write the scaled screen target at full size. */
        uint8_t *full = (uint8_t *)malloc((size_t)g_w * g_h * 4 * g_scale * g_scale);
        if (full && bt_read_screen_rgba8(full, g_w * g_scale, g_h * g_scale) == 0)
            stbi_write_png(getenv("BT_REPLAY_FULLRES"), g_w * g_scale, g_h * g_scale, 4,
                           full, g_w * g_scale * 4);
        free(full);
    }
    if (bt_read_screen_rgba8(pixels, g_w, g_h) != 0) {
        fprintf(stderr, "bt_replay: readback failed after task %d\n", showTask);
        bt_frame_shutdown();
        bt_shutdown();
        egl_close(&egl);
        rc = 6;
        goto cleanup;
    }
    if (!stbi_write_png(argv[2], g_w, g_h, 4, pixels, g_w * 4)) {
        fprintf(stderr, "bt_replay: PNG write failed for %s\n", argv[2]);
        rc = 6;
    }

    printf("shown_task=%d colorImage=0x%08X VI=%u VI_origin=0x%08X\n",
           showTask, (unsigned)tasks[showTask].colorImage, (unsigned)viEvent,
           (unsigned)viOrigin);
    /* DEC-112: hostFills are the fills drawn from records_<snap>.bin markers
     * (0 for a capture without phase B), recordErrors the markers the ring
     * could not serve. */
    printf("tasks=%u commands=%u tris=%u texrects=%u fillrects=%u hostFills=%u errors=%u nonblack=%d fbReads=%u recordErrors=%u\n",
           total.tasks, total.commands, total.tris, total.texrects, total.fillrects,
           total.hostFills, total.errors, count_nonblack(pixels, g_w, g_h),
           total.fbReads, (unsigned)bt_record_errors());
    printf("mixedMtxTris=%u badMtxTris=%u matFallbacks=%u\n", total.mixedMtxTris,
           total.badMtxTris, matFallbacks);
    printf("litTris=%u fogTris=%u movememLights=%u numLight=%u fogMulOff=%d,%d fogColor=%u,%u,%u,%u\n",
           total.litTris, total.fogTris, total.movememLights, total.numLights,
           total.fogMul, total.fogOff, total.fogColor[0], total.fogColor[1],
           total.fogColor[2], total.fogColor[3]);
    {
        BtMatCacheStats cs;

        frame_material_cache_stats(frame_ctx(), &cs);
        printf("matCache entries=%d limit=%d created=%u textured=%u evicted=%u overflow=%u errors=%u untextured=%u\n",
               cs.entries, cs.limit, cs.created, cs.textured, cs.evicted, cs.overflow,
               cs.errors, cs.untextured);
        printf("texCache textures=%d limit=%d dropped=%d purges=%u\n",
               frame_ctx()->textures.texCount, BT_MAT_MAX_TEXTURES,
               frame_ctx()->textures.droppedTextures, cs.purges);
    }
    /* DEC-107: the pack's hit ratio, only when one was loaded (with no pack
     * this line does not appear and A6's output is byte-identical to before). */
    if (bt_texpack_active()) {
        BtTexpackStats ts = bt_texpack_stats();

        printf("texpack entries=%d hits=%ld misses=%ld decoded=%ld bad-png=%ld\n",
               ts.entries, ts.hits, ts.misses, ts.decoded, ts.badPng);
    }

    /* DEC-92: the opt-in (BT_MODE_CENSUS=1) per-tuple draw table, sorted by
     * draws. Silent when the variable is not set. */
    frame_material_census_dump(stdout);

    /* DEC-123: the opt-in (BT_TEXRECT_CENSUS=1) TEXRECT census: the counts per
     * material reason and one raw line per rect. Silent without it. */
    frame_material_texrect_census_dump(stdout);
    /* DEC-124: the opt-in (BT_STRETCH_TRACE=1) stretched-draw totals; the
     * per-draw STRETCH lines go to stderr as they happen. */
    frame_material_stretch_dump(stdout);

    bt_frame_shutdown();
    bt_shutdown();
    egl_close(&egl);

cleanup:
    free(tasks);
    free(pixels);
    free(rdram);
    return rc;
}
