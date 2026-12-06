# Renderer Phase 0: project plan

- **Lead:** plans, reviews and merges.
- **Workers:** CustomCode subagents, the cheapest model first.
- **Source:** `RENDERER-PLAN.md` (findings, sections 2-8).
- **Decision:** `WASM-PLAN.md`, "Decision 2026-12-05".

## Goal

Build the foundations for the native renderer (option 4):

- `bt_gfx`, a small C renderer API, with a sokol_gfx backend.
- A decoder for the F3DEX2 subset (`gbi_decode`).
- N64 texture decoders (`texdec`).
- An asset reader (`btasset`).
- A model viewer that draws Banjo-Tooie models through all of the above. It draws natively (headless, to PNG) and in the browser.

The viewer is the test harness for every later phase. Phase A starts when Phase 0 is done. In Phase A, the decoder replaces GLideN64 in the web port.

## Rules for every task

1. The code repository is `C:\Users\wardy\source\banjo-tooie-wt\bt-render`.
   - In WSL, it is `/mnt/c/Users/wardy/source/banjo-tooie-wt/bt-render`.
   - It is a separate git repository, with the branch `main`. Do not push.
   - Each task works in its own git worktree, never in the shared checkout: `git -C C:/Users/wardy/source/banjo-tooie-wt/bt-render worktree add C:/Users/wardy/source/banjo-tooie-wt/bt-render-t<N> -b t<N>-<name> main`.
   - Do all edits, builds and commits in the worktree.
   - The lead merges into `main` in `bt-render-main`.
   - Since 2026-12-05, the fork holds the renderer under `renderer/` as plain files (commit 7f96207e, T1-T6, one squashed commit).
   - The owner decided on 2026-12-05: no git subtree, and no bt-render history.
   - After each merge to bt-render `main`, copy the changed files into `renderer/` as one squashed commit on `decomp`. Then push `decomp:master` to fork.
2. Game data stays in WSL under `/home/ward/source/`.
   - The ROM is `/home/ward/source/bt-bench/workers/gate/decompressed.us.z64`. Read it there. Do not copy it.
   - Write extracted assets, decoded textures, rendered PNGs and logs only to `/home/ward/source/bt-bench/tmp/render/<task>/`.
   - Do not commit game data. The tests in the repository use synthetic data. If a test needs the ROM, it takes the ROM path as an argument.
3. All builds run in WSL. Each WSL command has this form: `wsl -d Ubuntu --exec /bin/bash -c "<command>"`.
   - The command must not contain `$`, `$(` or a heredoc.
   - For longer scripts, write the script with your file tools into the `scripts/` folder of the repository or into your Scratchpad.
   - Then run the script with `bash <path>`.
4. Toolchains (verified 2026-12-05):
   - gcc 15.2, cmake 4.2 and Python 3 with zlib and PIL, all in WSL.
   - Emscripten at `/home/ward/source/bt-bench/wasm/emsdk`. To activate it, run `source /home/ward/source/bt-bench/wasm/emsdk/emsdk_env.sh` inside a script.
   - The zlib headers exist. The GL and EGL headers do not exist. The runtime libraries exist (`libEGL.so.1`, `libGL.so.1`).
   - Vendor the Khronos headers into `third_party/`.
   - There is no sudo. Do not install packages.
5. Do not launch a browser or headless Chromium. Check web builds only with `curl`. The owner looks at the pages.
6. A web server must listen only on 127.0.0.1. Port 8093 is for the model viewer.
7. Library code is C99. `bt_gfx.h` and game-facing code do not use C++.
8. Do not use `git stash`. Do not use `sudo`.
   - Do not touch the decomp repository `C:\Users\wardy\source\banjo-tooie` or other worktrees.
   - The only exception: you can read `RENDERER-PLAN.md`, `RENDERER-PHASE0.md`, `include/` and `src/`.
9. Do not use `/tmp`. Put scratch files in your Scratchpad or in `/home/ward/source/bt-bench/tmp/render/<task>/`.
10. Label every guess as a guess. Report each acceptance criterion as met, not met or not checked. Give the command output as evidence.

## Repository layout (fixed by task T1)

```
bt-render/
  CMakeLists.txt           native (gcc) and web (emcmake) from one file
  scripts/build.sh         build.sh native|web [Debug|Release]
  scripts/serve.py         127.0.0.1 static server with COOP/COEP headers
  third_party/             sokol (pinned commit), Khronos EGL/GL/KHR headers, stb_image_write.h
  include/bt_gfx.h         renderer API (T1 copies it from this plan)
  include/texdec.h         texture decoders
  include/btasset.h        ROM asset table and inflate
  include/gbi_decode.h     F3DEX2 subset decoder
  src/gfx_sokol.c          bt_gfx backend
  src/texdec.c
  src/btasset.c
  src/gbi_decode.c
  src/modelbin.c           ModelBin parser and geo-layout walk (viewer only, for now)
  shaders/uber.glsl        sokol-shdc source
  tools/                   viewer CLI, census CLI, asset CLI
  tests/                   unit tests, synthetic data only
  web/                     viewer page
```

## Interfaces

These interfaces are contracts. A task can add functions. A task must not change these interfaces without the approval of the lead.

### `include/texdec.h`

```c
/* Decode N64 texture data in RDRAM (big-endian) order to RGBA8, row-major, top row first. */
typedef enum { TD_RGBA16, TD_RGBA32, TD_CI4, TD_CI8, TD_IA4, TD_IA8, TD_IA16, TD_I4, TD_I8 } TdFormat;
/* tlut: 16 or 256 big-endian RGBA16 (or IA16 when tlutIA != 0) entries; NULL for non-CI formats. */
int td_decode(TdFormat fmt, int width, int height, const uint8_t *src, size_t srcSize,
              const uint8_t *tlut, int tlutIA, uint8_t *outRGBA8);
/* Index-only decode for CI4/CI8 (one byte per texel), for palette-animated textures. */
int td_decode_index(TdFormat fmt, int width, int height, const uint8_t *src, size_t srcSize, uint8_t *outIndex);
/* Convert one big-endian RGBA16 or IA16 palette to RGBA8 (n entries). */
void td_palette_rgba8(const uint8_t *tlut, int n, int tlutIA, uint8_t *outRGBA8);
size_t td_size_bytes(TdFormat fmt, int width, int height);
```

### `include/btasset.h`

```c
typedef struct BtAssetRom BtAssetRom;
BtAssetRom *bta_open(const char *romPath);           /* the decompressed ROM */
void        bta_close(BtAssetRom *r);
int         bta_count(const BtAssetRom *r);
/* type: 4-bit type, flags: 2-bit flags, compSize: 0 for empty entries */
int         bta_info(const BtAssetRom *r, int id, int *type, int *flags, uint32_t *romOffset, uint32_t *compSize);
/* Returns a malloc'd, decompressed, big-endian buffer; *size set. NULL on error or empty entry. */
uint8_t    *bta_load(const BtAssetRom *r, int id, size_t *size);
```

### `include/gbi_decode.h`

```c
/* RAM image: big-endian bytes, the address space the display list sees. */
typedef struct {
    const uint8_t *ram; uint32_t ramBase; uint32_t ramSize;  /* KSEG0 base, e.g. 0x80000000 */
    uint32_t segment[16];                                    /* physical/virtual base per segment */
} GbiMemory;

typedef struct {               /* one vertex, after the vertex cache */
    int16_t pos[3];            /* object space, as loaded */
    int16_t st[2];             /* S10.5 texture coords, as loaded */
    uint8_t rgba[4];           /* colour, or normal xyz + alpha when lighting is on */
    uint16_t mtx;              /* index into the decoder's matrix table at load time */
} GbiVtx;

typedef struct {               /* material state at the time of a draw */
    uint32_t combine[2];       /* G_SETCOMBINE words */
    uint32_t othermodeH, othermodeL, geometryMode;
    uint8_t prim[4], env[4], fog[4], blend[4], fill[4];
    uint8_t primLodFrac;
    struct { uint8_t fmt, siz, line, cms, cmt, maskS, maskT, shiftS, shiftT, palette;
             uint16_t tmem, uls, ult, lrs, lrt; } tile[8];
    uint32_t texImageAddr[8];  /* RDRAM address each tile's data was loaded from (0 if unknown) */
    uint32_t tlutAddr; uint16_t tlutCount;
    uint8_t texOn, texTile, texLevels; uint16_t texScaleS, texScaleT;
} GbiState;

typedef struct {
    void *user;
    void (*tri)(void *user, const GbiVtx v[3], const GbiState *st);
    void (*texrect)(void *user, int ulx, int uly, int lrx, int lry, int tile,
                    int s, int t, int dsdx, int dtdy, int flip, const GbiState *st); /* 10.2 coords */
    void (*fillrect)(void *user, int ulx, int uly, int lrx, int lry, const GbiState *st);
    void (*setcimg)(void *user, uint32_t addr, int fmt, int siz, int width);
    void (*setzimg)(void *user, uint32_t addr);
    void (*scissor)(void *user, int ulx, int uly, int lrx, int lry);
    void (*viewport)(void *user, const int16_t vscale[4], const int16_t vtrans[4]);
    void (*unknown)(void *user, uint32_t w0, uint32_t w1);  /* opcode not handled */
} GbiCallbacks;

typedef struct GbiDecoder GbiDecoder;
GbiDecoder *gbi_create(void);
void        gbi_destroy(GbiDecoder *d);
void        gbi_reset(GbiDecoder *d);            /* matrices, vertex cache, state */
/* Run one display list. Returns 0, or a negative error (bad address, stack overflow, step limit). */
int         gbi_run(GbiDecoder *d, const GbiMemory *mem, uint32_t dlAddr, const GbiCallbacks *cb);
/* Matrix table: every G_MTX load appends the resulting modelview (float 4x4, column-major). */
int          gbi_matrix_count(const GbiDecoder *d);
const float *gbi_matrix(const GbiDecoder *d, int index);
const float *gbi_projection(const GbiDecoder *d);
```

The decoder handles these F3DEX2 opcodes:

- G_VTX, G_TRI1, G_TRI2, G_QUAD
- G_DL (call and branch), G_ENDDL
- G_MTX (push, load, mul, projection), G_POPMTX
- G_GEOMETRYMODE, G_TEXTURE
- G_MOVEWORD (segment, fog, numlights; it reports the others)
- G_MOVEMEM (viewport, lights, lookat)
- G_SETOTHERMODE_H/L
- G_RDPPIPESYNC/LOADSYNC/TILESYNC/FULLSYNC
- G_SETTIMG, G_SETTILE, G_LOADBLOCK, G_LOADTILE, G_LOADTLUT, G_SETTILESIZE
- G_SETCOMBINE, G_SETPRIMCOLOR, G_SETENVCOLOR, G_SETFOGCOLOR, G_SETBLENDCOLOR, G_SETFILLCOLOR
- G_SETCIMG, G_SETZIMG, G_SETSCISSOR
- G_TEXRECT, G_TEXRECTFLIP, G_FILLRECT
- G_CULLDL, G_BRANCH_Z, G_NOOP, G_RDPHALF_1/2

The decoder sends all other opcodes to `unknown`.

### `include/bt_gfx.h`

Use `RENDERER-PLAN.md` section 7.2, with these fixes:

- Give each handle its own typedef: `typedef struct { uint32_t id; } BtTex;`. Do the same for `BtMesh`, `BtTarget` and `BtMaterial`. An id of 0 means none.
- Add `int bt_init(const BtInitDesc *d); void bt_shutdown(void);`. `BtInitDesc` has the width, the height and a `void *context` for the backend.
- Add `int bt_read_screen_rgba8(void *out, int w, int h);` for tests.
- `BtCombiner` gets the 8 model combiners of `RENDERER-PLAN.md` section 4.1 by name. It also gets `BT_CC_CUSTOM`, with the two raw combine words in `BtMaterialDesc`.

## Tasks

| Task | What | Depends on | First model | Turns | Status |
|---|---|---|---|---|---|
| T1 | Scaffold, vendoring, headless GL spike, web build | — | DeepSeek | 80 | done, merged ($0.25) |
| T2 | `texdec` with unit tests | T1 | DeepSeek | 50 | done, merged ($0.04) |
| T3 | `btasset` and the `bt_asset` CLI | T1 | DeepSeek | 50 | done, merged ($0.27; verified by Luna $0.06). Correct counts: 3,593 empty, 1,145 models. The plan's 3,594 counted a header word, and its 1,115 missed 30 models. |
| T4 | Recomp host-call findings (investigation only) | — | DeepSeek | 60 | done: `notes/recomp-host-calls.md` |
| T5 | `gbi_decode`, plus a census over all models | T1, T3 | GPT-6 Luna, then MiMo | 120 | done, merged (12c02f0). Decoder totals equal the survey: 499,797 triangles. Luna about $1.20, MiMo $0.06; Ling verified. |
| T6 | `bt_gfx` sokol backend and the uber-shader | T1, T2 | MiMo-V2.6-Flash | 120 | done, merged. First run $0.59, no build; fresh run $0.20 finished it; Ling verified (12/12 pixel checks, web build ok). |
| T7 | Model viewer: native PNG and web page | T2, T3, T5, T6 | MiMo, then DeepSeek | 120 | done, merged (57b85c6). Two MiMo runs wrote no files. DeepSeek: 1,145 of 1,145 models draw, 96% are not empty; about $0.91. Ling verified. The run also fixed T5 (triangle indexes) and T6 (slot reuse). |

Model rotation (the owner, 2026-12-05):

- Each new task takes the next model in turn: DeepSeek, MiMo, Luna, Ling.
- Rework stays on the first model of the task.
- If a model fails a task two times, run the task on the next model in the rotation.
- If Ling continues to fail, skip Ling.
- The lead reviews and rates every run.

Concurrency: the machine has room for 1–2 subagents while emulator runs continue.

1. Run T1 alone.
2. Then run T2, T3 and T4.
3. Then run T5 and T6.
4. Then run T7.

### T1 Scaffold

- Create the repository and the layout above.
- Commit the interface headers exactly as this plan gives them. `bt_gfx.h` includes the fixes above.
- Vendor sokol (`sokol_gfx.h`, `sokol_log.h`) from github.com/floooh/sokol at a pinned commit. Write the commit hash in `third_party/README.md`.
- Vendor `stb_image_write.h` and these Khronos headers from the Khronos registry: `EGL/egl.h`, `EGL/eglplatform.h`, `KHR/khrplatform.h` and `GL/glcorearb.h`. Record the source URLs.
- Add a script that downloads the `sokol-shdc` binary for Linux from github.com/floooh/sokol-tools-bin into `tools/bin/`. Do not commit `tools/bin/`.
- Native smoke test `bt_smoke`:
  1. Open a surfaceless or pbuffer EGL context on Mesa.
  2. Link `libEGL.so.1` and `libGL.so.1` by full soname.
  3. Configure sokol_gfx on the context.
  4. Clear to (32, 64, 128).
  5. Draw one coloured triangle with a shader from sokol-shdc.
  6. Read the pixels.
  7. Write a PNG.
- Web smoke test: the same program, built with emcmake, WebGL2, as `web/smoke.html`. `scripts/serve.py` serves `web/` and the build output on 127.0.0.1.
- Acceptance:
  - `bash scripts/build.sh native` succeeds.
  - `build/native/bt_smoke /home/ward/source/bt-bench/tmp/render/t1/smoke.png` writes a 320x240 PNG. The corner pixel is (32, 64, 128). The centre pixel is the triangle colour. Print both.
  - `bash scripts/build.sh web` makes `bt_smoke.js` and `bt_smoke.wasm`.
  - `curl` gets 200 for the page, the `.js` and the `.wasm`, with COOP and COEP headers.
  - `git ls-files` shows no binaries and no game data.
  - Edge case: if EGL cannot start, `bt_smoke` exits non-zero with a clear message. It does not crash.

### T2 texdec

- Implement `texdec.h`. Follow the N64 formats exactly:
  - RGBA16 is 5551.
  - IA4 is 3-bit intensity and 1-bit alpha.
  - CI4 uses the high nibble first.
  - Expand to 8 bits by bit replication. For example, 5-bit to 8-bit is `(v << 3) | (v >> 2)`.
- Write the tests in `tests/test_texdec.c`.
  - Write a hand-built synthetic case for each format.
  - The test computes the expected RGBA8 values independently.
  - Include odd widths for 4-bit formats.
  - Include a CI4 test with a 16-entry palette, and CI8 with 256 entries.
  - Include the IA16 TLUT mode.
- Acceptance:
  - `ctest` (or `build/native/test_texdec`) passes.
  - Edge case: if `srcSize` is smaller than necessary, the function returns -1 and writes nothing.

### T3 btasset

- Find the asset table and the data base in the build map.
  - They are `D_8011B900` and `assets_ROM_START + 0xD9A4`, from `src/core2/1EAED30.c:196-260,354` in the decomp.
  - The decompressed ROM is `/home/ward/source/bt-bench/workers/gate/decompressed.us.z64`.
  - Find the map with `find /home/ward/source/bt-bench/workers/gate/build -name '*.map'`.
- The entry word is `offset << 6 | flags << 4 | type`.
- Compressed entries use raw deflate after a 2-byte header. Some entries are stored with no compression. Find in `1EAED30.c` how the game marks them.
- Use zlib (`inflateInit2` with -15). For the web build, use the zlib port of Emscripten.
- CLI:
  - `bt_asset <rom> list` prints one line for each entry: id, type, flags, offset, compressed size, decompressed size.
  - `bt_asset <rom> extract <id> <outfile>` extracts one entry.
- Acceptance:
  - The count is 0x3666.
  - The counts for each type match `RENDERER-PLAN.md` section 2.1: type 0 1,145; type 6 1,231; type 3 7,270; 3,594 empty.
  - 1,115 type-0 assets start with the word 0x0000000B.
  - Every non-empty entry decompresses without error. Print the failure count. It must be 0.
  - Edge case: an id out of range gives NULL.

### T4 Recomp host calls (investigation only, permission mode plan)

- Question: how does recompiled game code call a host C function? How can a host function replace a recompiled function?
- This is important for later phases, where game functions call `bt_gfx` directly.
- Read these sources:
  - N64Recomp (the `/home/ward/source/bt-bench/wasm/n64recomp-native` source, or its upstream path in `WASM-PLAN.md`).
  - N64ModernRuntime (`/home/ward/source/bt-bench/wasm/runtime`).
  - The harness `/home/ward/source/bt-bench/wasm/game/stubs.cpp`. It already overrides functions such as `func_8001DE64`.
  - `C:\Users\wardy\source\BanjoRecomp\patches\`.
- Deliverable: `decomp-work/notes/recomp-host-calls.md` in the main folder of the decomp repository.
  - It is the only file that you write there.
  - It gives each mechanism, with file:line evidence and a minimal example.
  - It tells how to pass pointers to game RAM.

### T5 gbi_decode

- Implement `gbi_decode.h` for F3DEX2. Use the opcode list above.
  - A 32-entry vertex cache. A matrix stack with a depth of 10. A segment table.
  - Follow G_DL into segments 3, 6 and 7.
  - Track the TMEM loads well enough that each tile knows its source RDRAM address and format.
  - LOADBLOCK, LOADTILE and LOADTLUT are the load patterns in use.
- `gbi_run` must not read outside `mem`. For a bad address, it returns an error. It never crashes.
- Census tool `bt_census <rom>`. For every model asset, it does these steps:
  1. Put the asset in a RAM image.
  2. Set segments 1 and 2 as `RENDERER-PLAN.md` section 2.2 tells.
  3. Set segments 3, 6 and 7 to an empty DL.
  4. Run every DL that the geo layout reaches.
  5. Count the triangles, vertices and opcodes.
  6. Write one JSON line for each distinct material tuple to `/home/ward/source/bt-bench/tmp/render/t5/census.jsonl`.
- The scripts `models.py` and `opc.py` in `/home/ward/source/bt-bench/tmp/render-plan/` show the model layout. Read them.
- Acceptance:
  - Unit tests with hand-built display lists for these cases:
    - a vertex load and triangles,
    - a matrix push and pop,
    - a G_DL call and branch,
    - a texture load,
    - a bad address.
  - The census over all 1,115 models runs with 0 errors.
  - Its triangle count is within 1% of 499,797.
  - Its opcode counts match `RENDERER-PLAN.md` section 2.2. Explain each difference.
  - It reports exactly the 8 combiners of section 4.1.

### T6 bt_gfx backend

- Implement `bt_gfx.h` on sokol_gfx.
  - Write one uber-shader in `shaders/uber.glsl`. sokol-shdc builds it for `glsl410:glsl300es:wgsl`.
  - The shader implements the 8 combiners of `RENDERER-PLAN.md` section 4.1 and the cycle-2 forms in the notes of its section 4.1.
  - The shader also implements fog, alpha compare and the blend modes.
  - Bone palette: a maximum of 64 matrices.
- The native test `test_gfx_render` draws a synthetic scene into a 320x240 target:
  - an opaque textured quad (RGBA8),
  - a CI4 quad with a palette texture,
  - an alpha-test quad,
  - a translucent quad,
  - a fogged quad,
  - a quad drawn with 2 bones.

  Then the test reads the target with `bt_read_screen_rgba8`. It checks fixed pixels against expected values (tolerance 2). It writes `/home/ward/source/bt-bench/tmp/render/t6/scene.png`.
- Acceptance:
  - The test passes.
  - The web build compiles.
  - Edge case: if a draw uses a destroyed or zero handle, the backend ignores the draw and logs it one time. It does not crash.

### T7 Model viewer

- `modelbin.c` parses ModelBin (`RENDERER-PLAN.md` section 2.2) and walks the geo layout. It handles these commands:

  | Commands | Action |
  |---|---|
  | 0x03, 0x07, 0x11 | draw |
  | 0x0D, 0x0E, 0x0F | draw all children |
  | 0x0C, 0x08 | first child |
  | 0x02 | identity bone for now |
  | 0x05 | draw both DLs with the current matrix |

- Then the viewer does these steps:
  1. Send the DLs through `gbi_decode`.
  2. Change the triangles into one `BtMesh` for each model, in groups by material.
  3. Decode the textures through `texdec`.
  4. Draw with `bt_gfx`.
  5. Frame the camera automatically on the bounding box.
- Native CLI `bt_view <rom> <assetId|all> <outdir>`:
  - It writes `<id>.png` at 320x240.
  - With `all`, it also writes a contact sheet of the first 64 models, and a summary: models drawn, failed, and empty images.
- Web page `web/viewer.html`, with a model list and orbit controls.
  - It loads the ROM from a local path that you give to `serve.py --rom <path>`.
  - The ROM never leaves WSL.
- Acceptance:
  - `bt_view` over all models: failures under 2%. The report lists every failure with its reason.
  - At least 90% of the PNGs are non-empty. Non-empty means that more than 2% of the pixels are different from the clear colour.
  - The contact sheet exists.
  - The `curl` checks on the web page pass.
  - The lead and the owner check the contact sheet by eye.

## Review checklist (lead)

- The difference changes only the files of the task.
- Git has no game data, binaries or secrets (`git ls-files`, `git show --stat`).
- The lead runs the acceptance commands. The output agrees with the report.
- The interfaces did not change, or the lead approved the changes.
- Merge the task branch into `main` with `--no-ff`. Rate the run.

## Risks

1. **Headless GL in WSL.**
   - If EGL on Mesa (llvmpipe or d3d12) fails, the fallback is OSMesa.
   - OSMesa is not installed, and sudo is not permitted. Thus the fallback is then a pure-software path, for tests only.
   - T1 tells us early.
2. **The sokol-shdc binary download.** If the GitHub download fails, we write the shaders by hand. The backends are GLSL 330, GLSL ES 300 and WGSL.
3. **Cheap models on a 120-turn decoder task.** If the first run stalls, split T5 into two tasks. T5a is the core decoder and the unit tests. T5b is TMEM tracking and the census.
4. **Big-endian data everywhere.** Every reader must byte-swap. The tests must include values with the high byte set.
5. **The asset formats are guesses in places** (`RENDERER-PLAN.md` section 9, items 7 and 8). T3 and T5 report what they find.
