/*
 * gl_readback_web.c: the BtGlTarget API for the browser build.
 *
 * DEC-130: the page used to have no readback (bt_gl_target_read returned -1),
 * so effects that draw into an offscreen colour image and then sample it as a
 * texture (the intro's I8 silhouette mask at 0x003AB540) saw stale RDRAM and
 * drew white or untextured shapes. WebGL2 reads an RGBA8 framebuffer attachment
 * with glReadPixels exactly as GLES3 does, so the browser now uses the native
 * code. This file stays because the wasm-port harness
 * (projects/wasm-port/harness/CMakeLists.txt) compiles it by name.
 */
#include "gl_readback.c"
