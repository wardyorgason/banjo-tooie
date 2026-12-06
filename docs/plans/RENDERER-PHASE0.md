# Renderer Phase 0: project plan

Owner: the lead (planning, review, merge). Workers: CustomCode subagents, cheapest model first.
Source: `RENDERER-PLAN.md` (findings, sections 2-8). Decision: `WASM-PLAN.md`, "Decision 2026-12-05".

## Goal

Build the foundations for the native renderer (option 4):

- `bt_gfx`, a small C renderer API, with a sokol_gfx backend.
- An F3DEX2-subset decoder (`gbi_decode`).
- N64 texture decoders (`texdec`).
- An asset reader (`btasset`).
- A model viewer that draws Banjo-Tooie models through all of the above, natively (headless, to PNG) and in the browser.

The viewer is the test harness for every later phase. Phase A (the decoder replaces GLideN64 in the web port) starts when Phase 0 is done.

## Rules for every task

1. The code repo is `C:\Users\wardy\source\banjo-tooie-wt\bt-render`. In WSL it is `/mnt/c/Users/wardy/source/banjo-tooie-wt/bt-render`. It is its own git repo, branch `main`. Do not push.
   - Each task works in its own git worktree, never in the shared checkout: `git -C C:/Users/wardy/source/banjo-tooie-wt/bt-render worktree add C:/Users/wardy/source/banjo-tooie-wt/bt-render-t<N> -b t<N>-<name> main`.
   - Do all edits, builds and commits there.
   - The lead merges into `main` in `bt-render-main`.
   - Since 2026-12-05 the fork carries the renderer under `renderer/` as plain files (commit 7f96207e, T1-T6, one squashed commit). Ward 2026-12-05: no git subtree, no bt-render history. After each merge to bt-render `main`, copy the changed files into `renderer/` as one squashed commit on `decomp`, then push `decomp:master` to fork.
2. Game data stays in WSL under `/home/ward/source/`.
   - The ROM is `/home/ward/source/bt-bench/workers/gate/decompressed.us.z64`. Read it there; never copy it.
   - Write extracted assets, decoded textures, rendered PNGs and logs only to `/home/ward/source/bt-bench/tmp/render/<task>/`.
   - Never commit game data. Tests in the repo use synthetic data. Tests that need the ROM take its path as an argument.
3. Build in WSL. Run each WSL command as `wsl -d Ubuntu --exec /bin/bash -c "<command>"`.
   - The command must not contain `$`, `$(` or a heredoc.
   - For longer scripts: write the script with your file tools into the repo's `scripts/` folder or your Scratchpad, then run it with `bash <path>`.
4. Toolchains (verified 2026-12-05):
   - gcc 15.2, cmake 4.2 and Python 3 with zlib and PIL, all in WSL.
   - Emscripten at `/home/ward/source/bt-bench/wasm/emsdk` (activate it with `source /home/ward/source/bt-bench/wasm/emsdk/emsdk_env.sh` inside a script).
   - zlib headers exist. GL and EGL headers do not; the runtime libraries do (`libEGL.so.1`, `libGL.so.1`). Vendor the Khronos headers into `third_party/`.
   - There is no sudo: do not install packages.
5. Never launch a browser or headless Chromium. Check web builds with `curl` only. Ward views pages himself.
6. A web server must listen on 127.0.0.1 only. Port 8093 is for the model viewer.
7. C99 for library code. No C++ in `bt_gfx.h` or in game-facing code.
8. Never `git stash`. Never use `sudo`. Do not touch the decomp repo `C:\Users\wardy\source\banjo-tooie` or other worktrees, except to read `RENDERER-PLAN.md`, `RENDERER-PHASE0.md`, `include/` and `src/`.
9. Never use `/tmp`. Scratch files go in your Scratchpad or `/home/ward/source/bt-bench/tmp/render/<task>/`.
10. Label every guess as a guess. Report each acceptance criterion as met, not met or not checked, with the command output as evidence.

## Repo layout (fixed by task T1)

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

These are contracts. A task may add functions. It may not change these without the lead's approval.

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

Opcodes, F3DEX2: G_VTX, G_TRI1, G_TRI2, G_QUAD, G_DL (call and branch), G_ENDDL, G_MTX (push, load, mul, projection), G_POPMTX, G_GEOMETRYMODE, G_TEXTURE, G_MOVEWORD (segment, fog, numlights; others reported), G_MOVEMEM (viewport, lights, lookat), G_SETOTHERMODE_H/L, G_RDPPIPESYNC/LOADSYNC/TILESYNC/FULLSYNC, G_SETTIMG, G_SETTILE, G_LOADBLOCK, G_LOADTILE, G_LOADTLUT, G_SETTILESIZE, G_SETCOMBINE, G_SETPRIMCOLOR, G_SETENVCOLOR, G_SETFOGCOLOR, G_SETBLENDCOLOR, G_SETFILLCOLOR, G_SETCIMG, G_SETZIMG, G_SETSCISSOR, G_TEXRECT, G_TEXRECTFLIP, G_FILLRECT, G_CULLDL, G_BRANCH_Z, G_NOOP, G_RDPHALF_1/2. Anything else goes to `unknown`.

### `include/bt_gfx.h`

As `RENDERER-PLAN.md` section 7.2, with these fixes:

- Give each handle its own typedef: `typedef struct { uint32_t id; } BtTex;`, the same for `BtMesh`, `BtTarget` and `BtMaterial`. An id of 0 means none.
- Add `int bt_init(const BtInitDesc *d); void bt_shutdown(void);`. `BtInitDesc` has width, height and a `void *context` for the backend.
- Add `int bt_read_screen_rgba8(void *out, int w, int h);` for tests.
- `BtCombiner` gets the 8 model combiners of `RENDERER-PLAN.md` section 4.1 by name, plus `BT_CC_CUSTOM` with the two raw combine words in `BtMaterialDesc`.

## Tasks

| Task | What | Depends on | First model | Turns | Status |
|---|---|---|---|---|---|
| T1 | Scaffold, vendoring, headless GL spike, web build | — | DeepSeek | 80 | done, merged ($0.25) |
| T2 | `texdec` with unit tests | T1 | DeepSeek | 50 | done, merged ($0.04) |
| T3 | `btasset` and the `bt_asset` CLI | T1 | DeepSeek | 50 | done, merged ($0.27; verified by Luna $0.06). Correct counts: 3,593 empty, 1,145 models. The plan's 3,594 counted a header word, and its 1,115 missed 30 models. |
| T4 | Recomp host-call findings (investigation only) | — | DeepSeek | 60 | done: `notes/recomp-host-calls.md` |
| T5 | `gbi_decode`, plus a census over all models | T1, T3 | GPT-6 Luna, then MiMo | 120 | done, merged (12c02f0). Decoder totals equal the survey: 499,797 triangles. Luna about $1.20, MiMo $0.06; Ling verified. |
| T6 | `bt_gfx` sokol backend and the uber-shader | T1, T2 | MiMo-V2.6-Flash | 120 | done, merged. First run $0.59, no build; fresh run $0.20 finished it; Ling verified (12/12 pixel checks, web build ok). |
| T7 | Model viewer: native PNG and web page | T2, T3, T5, T6 | MiMo-V2.6-Flash | 120 | running (session 1ce4b389) |

Model rotation (Ward 2026-12-05): each new task takes the next model in turn: DeepSeek, MiMo, Luna, Ling. Rework stays on the task's first model. If a model fails a task twice, run it on the next model in the rotation. Skip Ling if it keeps failing. Every run is reviewed by the lead and rated.

Concurrency: the machine has room for 1–2 subagents while emulator runs go on. Run T1 alone. Then T2, T3 and T4. Then T5 and T6. Then T7.

### T1 Scaffold

- Create the repo and the layout above. Commit the interface headers exactly as written here; `bt_gfx.h` follows the fixes above.
- Vendor sokol (`sokol_gfx.h`, `sokol_log.h`) from github.com/floooh/sokol at a pinned commit. Write the commit hash in `third_party/README.md`.
- Vendor `stb_image_write.h`, and the Khronos `EGL/egl.h`, `EGL/eglplatform.h`, `KHR/khrplatform.h` and `GL/glcorearb.h` from the Khronos registry. Record the source URLs.
- Add a script that fetches the `sokol-shdc` binary for Linux from github.com/floooh/sokol-tools-bin into `tools/bin/`. Do not commit `tools/bin/`.
- Native smoke test `bt_smoke`: open a surfaceless or pbuffer EGL context on Mesa (link `libEGL.so.1` and `libGL.so.1` by full soname), and set up sokol_gfx on it. Clear to (32, 64, 128) and draw one coloured triangle with a shader from sokol-shdc. Read the pixels back and write a PNG.
- Web smoke test: the same program built with emcmake, WebGL2, as `web/smoke.html`. `scripts/serve.py` serves `web/` and the build output on 127.0.0.1.
- Acceptance:
  - `bash scripts/build.sh native` succeeds.
  - `build/native/bt_smoke /home/ward/source/bt-bench/tmp/render/t1/smoke.png` writes a 320x240 PNG. The corner pixel is (32, 64, 128) and the centre pixel is the triangle colour; print both.
  - `bash scripts/build.sh web` makes `bt_smoke.js` and `bt_smoke.wasm`.
  - `curl` gets 200 for the page, the `.js` and the `.wasm`, with COOP and COEP headers.
  - `git ls-files` shows no binaries and no game data.
  - Edge case: when EGL can't start, `bt_smoke` exits non-zero with a clear message, not a crash.

### T2 texdec

- Implement `texdec.h`. Follow the N64 formats exactly:
  - RGBA16 is 5551.
  - IA4 is 3-bit intensity and 1-bit alpha.
  - CI4 uses the high nibble first.
  - Expand to 8 bits by bit replication. For example, 5-bit to 8-bit is `(v << 3) | (v >> 2)`.
- Tests in `tests/test_texdec.c`: a hand-built synthetic case for each format, with expected RGBA8 values computed independently in the test. Include odd widths for 4-bit formats, a CI4 test with a 16-entry palette, CI8 with 256 entries, and the IA16 TLUT mode.
- Acceptance:
  - `ctest` (or `build/native/test_texdec`) passes.
  - Edge case: `srcSize` smaller than needed returns -1 and writes nothing.

### T3 btasset

- Find the asset table and data base in the build map. They are `D_8011B900` and `assets_ROM_START + 0xD9A4`, from `src/core2/1EAED30.c:196-260,354` in the decomp. The decompressed ROM is `/home/ward/source/bt-bench/workers/gate/decompressed.us.z64`. Find the map with `find /home/ward/source/bt-bench/workers/gate/build -name '*.map'`.
- Entry word: `offset << 6 | flags << 4 | type`. Compressed entries use raw deflate after a 2-byte header. Some are stored uncompressed; find out how they are marked from `1EAED30.c`. Use zlib (`inflateInit2` with -15). For the web build, use Emscripten's zlib port.
- CLI `bt_asset <rom> list` prints one line per entry: id, type, flags, offset, compressed size, decompressed size. `bt_asset <rom> extract <id> <outfile>` extracts one entry.
- Acceptance:
  - The count is 0x3666.
  - Per-type counts match `RENDERER-PLAN.md` section 2.1: type 0 1,145; type 6 1,231; type 3 7,270; 3,594 empty.
  - 1,115 type-0 assets start with the word 0x0000000B.
  - Every non-empty entry decompresses without error. Print the failure count, which must be 0.
  - Edge case: an id out of range returns NULL.

### T4 Recomp host calls (investigation only, permission mode plan)

- Question: how does recompiled game code call a host C function, and how can a host function replace a recompiled one? This matters for later phases, where game functions call `bt_gfx` directly.
- Read N64Recomp (`/home/ward/source/bt-bench/wasm/n64recomp-native` source, or its upstream path named in `WASM-PLAN.md`), N64ModernRuntime (`/home/ward/source/bt-bench/wasm/runtime`), the harness `/home/ward/source/bt-bench/wasm/game/stubs.cpp` (it already overrides functions such as `func_8001DE64`), and `C:\Users\wardy\source\BanjoRecomp\patches\`.
- Deliverable: `decomp-work/notes/recomp-host-calls.md` in the decomp repo's main folder, as the only file written there. It covers each mechanism, with file:line evidence and a minimal example, and how to pass pointers to game RAM.

### T5 gbi_decode

- Implement `gbi_decode.h` for F3DEX2, using the opcode list above.
  - 32-entry vertex cache. Matrix stack of depth 10. Segment table.
  - Follow G_DL into segments 3, 6 and 7.
  - Track TMEM loads well enough that each tile knows its source RDRAM address and format. LOADBLOCK, LOADTILE and LOADTLUT are the load patterns in use.
- `gbi_run` must never read outside `mem`. A bad address returns an error; it never crashes.
- Census tool `bt_census <rom>`:
  - For every model asset, place it in a RAM image, set segments 1 and 2 as `RENDERER-PLAN.md` section 2.2 says, set segments 3, 6 and 7 to an empty DL, and run every DL the geo layout reaches.
  - Count triangles, vertices and opcodes, and write one JSON line per distinct material tuple to `/home/ward/source/bt-bench/tmp/render/t5/census.jsonl`.
  - The scripts `models.py` and `opc.py` in `/home/ward/source/bt-bench/tmp/render-plan/` show the model layout. Read them.
- Acceptance:
  - Unit tests with hand-built display lists: vertex load and triangles, matrix push and pop, a G_DL call and branch, a texture load, and a bad address.
  - The census over all 1,115 models runs with 0 errors. Its triangle count is within 1% of 499,797, and its opcode counts match `RENDERER-PLAN.md` section 2.2. Explain any difference.
  - It reports exactly the 8 combiners of section 4.1.

### T6 bt_gfx backend

- Implement `bt_gfx.h` on sokol_gfx.
  - One uber-shader in `shaders/uber.glsl`, built with sokol-shdc for `glsl410:glsl300es:wgsl`.
  - The shader implements the 8 combiners of `RENDERER-PLAN.md` section 4.1 and the cycle-2 forms in its 4.1 notes, plus fog, alpha compare and the blend modes.
  - Bone palette: at most 64 matrices.
- Native test `test_gfx_render` draws a synthetic scene into a 320x240 target:
  - an opaque textured quad (RGBA8),
  - a CI4 quad with a palette texture,
  - an alpha-test quad,
  - a translucent quad,
  - a fogged quad,
  - a quad drawn with 2 bones.

  Then it reads back with `bt_read_screen_rgba8`, checks fixed pixels against expected values (tolerance 2), and writes `/home/ward/source/bt-bench/tmp/render/t6/scene.png`.
- Acceptance:
  - The test passes.
  - The web build compiles.
  - Edge case: drawing with a destroyed or zero handle is ignored and logged once, with no crash.

### T7 Model viewer

- `modelbin.c` parses ModelBin (`RENDERER-PLAN.md` section 2.2) and walks the geo layout.
  - Handle commands 0x03, 0x07, 0x11 (draw), 0x0D, 0x0E and 0x0F (draw all children), 0x0C and 0x08 (first child), 0x02 (identity bone for now), and 0x05 (draw both DLs with the current matrix).
  - Feed the DLs through `gbi_decode`. Turn the triangles into a `BtMesh` per model, grouped by material, and textures through `texdec`. Then draw with `bt_gfx`, auto-framing the camera on the bounding box.
- Native CLI `bt_view <rom> <assetId|all> <outdir>`:
  - Writes `<id>.png` at 320x240.
  - With `all`, it also writes a contact sheet of the first 64 models, and a summary: models drawn, failed, and empty images.
- Web page `web/viewer.html` with a model list and orbit controls. It loads the ROM from a local path given to `serve.py --rom <path>`; the ROM never leaves WSL.
- Acceptance:
  - `bt_view` over all models: failures under 2%, every failure listed with its reason.
  - At least 90% of PNGs non-empty. Non-empty means more than 2% of pixels differ from the clear colour.
  - The contact sheet is written.
  - `curl` checks on the web page pass.
  - The lead and Ward check the contact sheet by eye.

## Review checklist (lead)

- Diff limited to the task's files.
- No game data, binaries or secrets in git (`git ls-files`, `git show --stat`).
- The acceptance commands run by the lead, with output matching the report.
- The interfaces are unchanged, or the changes were approved.
- Merge the task branch into `main` with `--no-ff`. Rate the run.

## Risks

1. Headless GL in WSL. If EGL on Mesa (llvmpipe or d3d12) fails, the fallback is OSMesa. It is not installed and sudo is not allowed, so the fallback would be a pure-software path for tests only. T1 tells us early.
2. sokol-shdc binary download. If GitHub release fetching fails, shaders must be written by hand per backend: GLSL 330, GLSL ES 300 and WGSL.
3. Cheap models on a 120-turn decoder task. Split T5 into T5a (core decoder and unit tests) and T5b (TMEM tracking and the census) if the first run stalls.
4. Big-endian data everywhere. Every reader must byte-swap. Tests must include values with the high byte set.
5. The asset formats are guesses in places (`RENDERER-PLAN.md` section 9, items 7 and 8). T3 and T5 report what they find.
