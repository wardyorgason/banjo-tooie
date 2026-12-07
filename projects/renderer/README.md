# bt-render

The Banjo-Tooie modern renderer (Phase 0). See `decomp-work/RENDERER-PHASE0.md`
and `decomp-work/RENDERER-PLAN.md` in the decomp repo for the full plan.

This is task T1: the scaffold. It contains:

- the interface headers (`include/`) exactly as the plan specifies,
- the vendored third-party headers (`third_party/`),
- the native and web build (`CMakeLists.txt`, `scripts/build.sh`),
- `bt_smoke`, a headless GL smoke test that renders one triangle offscreen and
  writes a 320x240 PNG (native), and the same on WebGL2 (`web/smoke.html`),
- `scripts/serve.py`, a 127.0.0.1-only static server with COOP/COEP headers.

The decoder, asset reader and `bt_gfx` backend are later tasks (T2-T7); this
repo only declares their interfaces.

## Build

Everything runs in WSL Ubuntu. Commands must not contain `$`, `$(` or a
heredoc when invoked as `wsl -d Ubuntu --exec /bin/bash -c "..."`; write a
script instead.

```sh
bash scripts/fetch_shdc.sh          # downloads sokol-shdc into tools/bin/ (gitignored)
bash scripts/build.sh native        # -> build/native/bt_smoke
./build/native/bt_smoke /home/ward/source/bt-bench/tmp/render/t1/smoke.png
bash scripts/build.sh web           # -> build/web/bt_smoke.{js,wasm}
python3 scripts/serve.py --port 8093
```

Check the web build with `bash scripts/check_web.sh` (starts the server on
port 8099, curls the page, `.js` and `.wasm`, then stops the server).

## Build notes

Operational facts learned while building T1. Later tasks should not need to
rediscover these.

### GL headers in WSL

WSL has `libEGL.so.1` and `libGL.so.1` but no GL/EGL headers and no `.so`
symlinks (no sudo, so nothing can be installed). The headers are vendored in
`third_party/`: `EGL/egl.h`, `EGL/eglplatform.h`, `KHR/khrplatform.h`,
`GL/glcorearb.h`.

`src/sokol_gl_backend.h` is the one place that sets up the includes. Every
file that includes `sokol_gfx.h` includes that header first:

```c
#include "sokol_gl_backend.h"   /* selects the backend and pulls in GL headers */
#include "sokol_gfx.h"
```

It does, on native:

```c
#define GL_GLEXT_PROTOTYPES 1
#include <GL/glcorearb.h>
#define SOKOL_EXTERNAL_GL_LOADER 1
#define SOKOL_GLCORE
```

and on Emscripten just `#define SOKOL_GLES3`. `SOKOL_EXTERNAL_GL_LOADER`
stops sokol from `#include <GL/gl.h>`, which does not exist here.

`SOKOL_IMPL` may only be compiled once. It lives in `src/sokol_impl.c`; every
other translation unit includes `sokol_gfx.h` without it, or the build fails
with "redefinition of sg_gl_query_*".

Link the GL/EGL libraries by their full soname, since there is no `libGL.so`
symlink:

```cmake
target_link_libraries(bt_smoke PRIVATE
    "/usr/lib/x86_64-linux-gnu/libEGL.so.1"
    "/usr/lib/x86_64-linux-gnu/libGL.so.1" m)
```

### EGL surfaceless setup (native)

There is no window system, so open EGL on the Mesa surfaceless platform and
render to an FBO (a pbuffer is only there to make the context current):

- `eglGetProcAddress("eglGetPlatformDisplayEXT")` then
  `eglGetPlatformDisplayEXT(EGL_PLATFORM_SURFACELESS_MESA /* 0x31DD */, NULL, NULL)`.
- `eglInitialize`, `eglChooseConfig` with `EGL_SURFACE_TYPE=EGL_PBUFFER_BIT`,
  `EGL_RENDERABLE_TYPE=EGL_OPENGL_BIT`, RGBA8 + depth 24.
- `eglBindAPI(EGL_OPENGL_API)`, then a 3.3 core context
  (`EGL_CONTEXT_OPENGL_PROFILE_MASK = EGL_CONTEXT_OPENGL_CORE_PROFILE_BIT`).
- `eglCreatePbufferSurface` + `eglMakeCurrent`.

`bt_smoke` honours `$EGL_PLATFORM` (`surfaceless|gbm|device`) and exits
non-zero with a clear message for an unknown value, so the failure path can be
tested with `EGL_PLATFORM=nonexistent`.

### Offscreen render + RGBA8 readback

Do **not** read the pbuffer's default framebuffer: it is single-buffered and
what `glReadPixels` returns is not reliable. Instead, render into an offscreen
sokol image and read that texture through our own FBO. `src/gl_readback.{h,c}`
does this:

1. Two `sg_image`s (RGBA8 colour, `SG_PIXELFORMAT_DEPTH`) with
   `.usage.color_attachment` / `.usage.depth_stencil_attachment`, plus
   attachment views and a texture view.
2. `bt_gl_target_begin()` starts an offscreen `sg_pass` with those views and a
   clear colour.
3. `bt_gl_target_read()` gets the colour image's GL texture name with
   `sg_gl_query_image_info()`, attaches it to a fresh FBO, binds that as
   `GL_READ_FRAMEBUFFER`, `glReadPixels` bottom-up, flips the rows (top row
   first), and calls `sg_reset_state_cache()` because GL state was changed
   behind sokol's back. This is the path `bt_read_screen_rgba8` will use.

Note: a pipeline drawn into a pass with a depth image must set
`.depth.pixel_format = SG_PIXELFORMAT_DEPTH`, or sokol's validation layer
panics.

### sokol-shdc shader syntax

`shaders/smoke.glsl` is annotated GLSL for sokol-shdc. Points that cost time:

- Uniform blocks need `layout(binding=0)` and use `mat4`, not `float4x4`.
- Each `@vs`/`@fs` block ends with `@end`; the `@program` line comes last.
- Generate with `-f sokol_impl` (impl behind `SOKOL_SHDC_IMPL`) and a target
  list: `glsl410` for native GLCORE, `glsl300es` for WebGL2/GLES3.

The generated header gives `ATTR_<prog>_<name>`, `UB_<block>` and a
`<prog>_shader_desc(backend)` function.

### Web build

`bash scripts/build.sh web` sources the Emscripten environment, runs
`emcmake cmake`, and links with `-sMIN_WEBGL_VERSION=2 -sMAX_WEBGL_VERSION=2`.
Output is `build/web/bt_smoke.js` + `.wasm`. `web/smoke.html` loads the `.js`
and calls `bt_smoke_init` after `Module.onRuntimeInitialized`.
`scripts/serve.py` serves the repo root (page at `/web/smoke.html`, script at
`/build/web/bt_smoke.js`) on 127.0.0.1 only, with COOP/COEP.

CMake 4.2 warns that it cannot build Emscripten shared libraries; that is
harmless for this executable-only project.

## Model oracle (DEC-113)

The model oracle measures one model against GLideN64. It renders a model
twice and compares the two pictures by numbers, with no images to look at.

- Side A is GLideN64's native replay.
- Side B is `bt_replay`, the project's own renderer.

`tools/bt_view.c` makes the capture. `--capture <dir>` writes one model's draw
as a web-port capture, `events.bin` plus `rdram_0.bin`. Both replays read that
capture.

    build/native/bt_view <rom> <id> <outdir> --capture <capdir>

The capture holds an F3DEX2 display list. The model's microcode string says
`fifo 2.08`, and GLideN64 reads that as F3DEX2. The list sets the standard N64
viewport, `{640, 480, 511, 0}` for scale and translate, and loads an
orthographic projection with a look-at modelview.

The modelview uses row vectors. The N64 computes `view = (x,y,z,1) . MV`, so
the translation of the look-at belongs in row 3. A transpose puts it in the
last column, which both readers ignore, and the model leaves the screen.

### Run the oracle

    bash tools/model_oracle.sh [id ...]

With no ids the script runs the ten named models and 20 controls. It takes the
controls evenly from the model ids that `bt_view --list-models` prints. The
script writes each result under
`/home/ward/source/bt-bench/tmp/render/t7/a3/model-oracle`:

- `cap_<id>/` is the capture.
- `A/<id>.png` is the side-A frame.
- `B/<id>.png` is the side-B frame.
- `log/<id>.log` holds both runs' output.
- `table.txt` is the table that `tools/model_oracle_compare.py` writes.

`bt_view <rom> --list-models x` prints every type-0 model id, one per line. It
needs no GPU.

### Read the table

The table has one row for each id:

- `A model%` and `B model%` give the share of the picture that is not the
  background fill. The script measures side A inside its VI picture rect, and
  side B over the whole 320x240 image.
- `mean` is the mean absolute RGB difference at 304x228, the best of the four
  flips.
- `%>16` is the share of pixels more than 16 apart.
- `A tiles` and `B tex (replay/view)` give the texture counts. Side A reports
  none, so its cell is `-`. The side-B cell is `replay/view`: the materials
  `bt_replay` created whose texture decoded (`matCache ... textured=`, not
  every material it created), and `bt_view`'s own texture count.
- `status` is `ok`, `differs` or `no reference`. `differs` means `mean` is
  more than 20 or the two shares are more than 1.5x apart. `no reference`
  means side A drew nothing usable, and the cell gives the reason.

A share below 2 % on both sides is too small for the ratio test, so the status
then depends on `mean` alone.

