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
#ifdef BT_NATIVE_GLES3
/* DEC-130: a native build on the web page's backend (sokol GLES3, the
 * glsl300es shader) inside an EGL OpenGL ES 3 context, so bt_replay can show
 * what the WebGL2 path draws (cmake -DBT_NATIVE_GLES3=ON). */
#define SOKOL_GLES3
#else
#define SOKOL_GLCORE
#endif
#endif

#endif /* BTREND_SOKOL_GL_BACKEND_H */
