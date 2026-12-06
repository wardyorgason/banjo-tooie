/*
 * sokol_gl_backend.h: the GL include recipe shared by every file that includes
 * sokol_gfx.h on this project.
 *
 * There are no GL or EGL headers in WSL, so we vendor the Khronos headers in
 * third_party/ and tell sokol_gfx.h to use them instead of <GL/gl.h>.
 * Include this header *before* sokol_gfx.h.
 */
#ifndef BTREND_SOKOL_GL_BACKEND_H
#define BTREND_SOKOL_GL_BACKEND_H

#ifdef __EMSCRIPTEN__
#define SOKOL_GLES3
#else
#define GL_GLEXT_PROTOTYPES 1
#include <GL/glcorearb.h>
#define SOKOL_EXTERNAL_GL_LOADER 1
#define SOKOL_GLCORE
#endif

#endif /* BTREND_SOKOL_GL_BACKEND_H */
