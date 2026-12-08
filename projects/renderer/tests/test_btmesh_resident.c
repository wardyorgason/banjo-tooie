#include <stdio.h>
#include <stdint.h>
#include <string.h>

#include "sokol_gl_backend.h"
#define EGL_EGLEXT_PROTOTYPES
#include <EGL/egl.h>
#include <EGL/eglplatform.h>

#include "bt_gfx.h"
#include "btmesh_resident.h"

#define EGL_PLATFORM_SURFACELESS_MESA 0x31DD

typedef EGLDisplay (*GetPlatformDisplay)(EGLenum, void *, const EGLAttrib *);
typedef struct { EGLDisplay dpy; EGLContext ctx; EGLSurface surf; } EglCtx;

static EGLDisplay open_display(void)
{
    GetPlatformDisplay get_platform =
        (GetPlatformDisplay)eglGetProcAddress("eglGetPlatformDisplayEXT");
    if (get_platform == NULL) {
        get_platform = (GetPlatformDisplay)eglGetProcAddress("eglGetPlatformDisplay");
    }
    if (get_platform != NULL) {
        EGLDisplay dpy = get_platform(EGL_PLATFORM_SURFACELESS_MESA, NULL, NULL);
        if (dpy != EGL_NO_DISPLAY) return dpy;
    }
    return eglGetDisplay(EGL_DEFAULT_DISPLAY);
}

static int egl_open(EglCtx *e)
{
    EGLint major, minor;
    EGLint cfgAttrs[] = { EGL_SURFACE_TYPE, EGL_PBUFFER_BIT,
        EGL_RENDERABLE_TYPE, EGL_OPENGL_BIT, EGL_RED_SIZE, 8, EGL_GREEN_SIZE, 8,
        EGL_BLUE_SIZE, 8, EGL_ALPHA_SIZE, 8, EGL_DEPTH_SIZE, 24, EGL_NONE };
    EGLint ctxAttrs[] = { EGL_CONTEXT_MAJOR_VERSION, 3, EGL_CONTEXT_MINOR_VERSION, 3,
        EGL_CONTEXT_OPENGL_PROFILE_MASK, EGL_CONTEXT_OPENGL_CORE_PROFILE_BIT, EGL_NONE };
    EGLint pbAttrs[] = { EGL_WIDTH, 16, EGL_HEIGHT, 16, EGL_NONE };
    EGLConfig cfg;
    EGLint count;
    e->dpy = open_display();
    if (e->dpy == EGL_NO_DISPLAY || !eglInitialize(e->dpy, &major, &minor) ||
        !eglChooseConfig(e->dpy, cfgAttrs, &cfg, 1, &count) || count < 1 ||
        !eglBindAPI(EGL_OPENGL_API)) return -1;
    e->ctx = eglCreateContext(e->dpy, cfg, EGL_NO_CONTEXT, ctxAttrs);
    e->surf = eglCreatePbufferSurface(e->dpy, cfg, pbAttrs);
    if (e->ctx == EGL_NO_CONTEXT || e->surf == EGL_NO_SURFACE ||
        !eglMakeCurrent(e->dpy, e->surf, e->surf, e->ctx)) return -1;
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

static void be32(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)(v >> 24); p[1] = (uint8_t)(v >> 16);
    p[2] = (uint8_t)(v >> 8); p[3] = (uint8_t)v;
}

int main(void)
{
    uint8_t asset[0x48] = { 0 };
    BtMeshFile file;
    BtMeshFileVertex verts[3] = { 0 };
    BtMeshFileMaterial mat;
    uint32_t idx[3] = { 0, 1, 2 };
    BtTexCache cache;
    BtMeshResident resident;
    BtInitDesc init;
    EglCtx egl;
    char err[128] = { 0 };
    int failed = 0;
    int rc;

    memset(&egl, 0, sizeof(egl));
    egl.dpy = EGL_NO_DISPLAY; egl.ctx = EGL_NO_CONTEXT; egl.surf = EGL_NO_SURFACE;
    if (egl_open(&egl) != 0) {
        fprintf(stderr, "test_btmesh_resident: EGL setup failed\n");
        egl_close(&egl);
        return 2;
    }
    memset(&init, 0, sizeof(init)); init.width = 16; init.height = 16;
    if (bt_init(&init) != 0) {
        fprintf(stderr, "test_btmesh_resident: bt_init failed\n");
        egl_close(&egl);
        return 2;
    }

    be32(asset, 0x0B); be32(asset + 4, 0x20); be32(asset + 0x0C, 0x28);
    be32(asset + 0x10, 0x30);
    memset(&file, 0, sizeof(file));
    file.assetId = 7; file.vertexCount = 3; file.indexCount = 3;
    file.materialCount = 1; file.geoDataSize = sizeof(asset); file.geoData = asset;
    file.vertices = verts; file.indices = idx; file.materials = &mat;
    memset(&mat, 0, sizeof(mat)); mat.indexCount = 3; mat.texOn = 0;
    memset(&cache, 0, sizeof(cache));
    memset(&resident, 0, sizeof(resident));
    rc = btmesh_resident_build(&file, &cache, &resident, NULL, NULL, NULL,
                               err, sizeof(err));
    printf("build: rc=%d materials=%d groupTri=%d mesh=%u %s\n", rc,
           resident.materialCount, resident.groupTri ? resident.groupTri[0] : -1,
           resident.mesh.id, rc == 0 && resident.materialCount == 1 &&
           resident.groupTri[0] == 1 ? "PASS" : "FAIL");
    if (rc != 0 || resident.materialCount != 1 || resident.groupTri == NULL ||
        resident.groupTri[0] != 1 || resident.mesh.id == 0) failed++;
    btmesh_resident_free(&resident);

    idx[2] = 70000;
    err[0] = '\0';
    rc = btmesh_resident_build(&file, &cache, &resident, NULL, NULL, NULL,
                               err, sizeof(err));
    printf("index-overflow: rc=%d err=%s %s\n", rc, err,
           rc == -1 && err[0] != '\0' ? "PASS" : "FAIL");
    if (rc != -1 || err[0] == '\0') failed++;

    file.vertexCount = 0;
    rc = btmesh_resident_build(&file, &cache, &resident, NULL, NULL, NULL,
                               err, sizeof(err));
    printf("empty: rc=%d mesh=%u arrays=%s %s\n", rc, resident.mesh.id,
           resident.mats == NULL && resident.groupTri == NULL ? "none" : "allocated",
           rc == 1 && resident.mesh.id == 0 && resident.mats == NULL &&
           resident.groupTri == NULL ? "PASS" : "FAIL");
    if (rc != 1 || resident.mesh.id != 0 || resident.mats != NULL ||
        resident.groupTri != NULL) failed++;

    bt_shutdown();
    egl_close(&egl);
    printf("test_btmesh_resident: %d failure(s)\n", failed);
    return failed ? 1 : 0;
}
