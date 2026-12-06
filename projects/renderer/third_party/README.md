# third_party

Vendored, unmodified upstream headers. Do not edit them here.

| File | Source | Pinned revision |
|---|---|---|
| `sokol_gfx.h` | https://github.com/floooh/sokol | commit `53d67d8a17025a75110f77acc805bfbba05e8e80` |
| `sokol_log.h` | https://github.com/floooh/sokol | commit `53d67d8a17025a75110f77acc805bfbba05e8e80` |
| `stb/stb_image_write.h` | https://github.com/nothings/stb (master, v1.19) | fetched 2026-12-05 |
| `EGL/egl.h` | https://registry.khronos.org/EGL/api/EGL/egl.h | fetched 2026-12-05 |
| `EGL/eglplatform.h` | https://registry.khronos.org/EGL/api/EGL/eglplatform.h | fetched 2026-12-05 |
| `KHR/khrplatform.h` | https://registry.khronos.org/EGL/api/KHR/khrplatform.h | fetched 2026-12-05 |
| `GL/glcorearb.h` | https://registry.khronos.org/OpenGL/api/GL/glcorearb.h | fetched 2026-12-05 |

sokol is pinned at commit `53d67d8a17025a75110f77acc805bfbba05e8e80` ("Merge pull request #1669 ... sokol_gfx.h gl: remove hot-path framebuffer completeness checks", 2026-12-03).

The `sokol-shdc` compiler binary is not vendored. `scripts/fetch_shdc.sh` downloads it
from https://github.com/floooh/sokol-tools-bin (branch `master`, path `bin/linux/sokol-shdc`)
into `tools/bin/`, which is gitignored.
