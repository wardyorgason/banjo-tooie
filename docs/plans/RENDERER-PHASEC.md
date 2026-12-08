# Renderer Phase C: project plan

- **Lead:** plans, reviews and merges.
- **Workers:** CustomCode subagents on cheap models. Each task has exact steps and numeric checks.
- **Source:** `RENDERER-PLAN.md`, section 8, "Phase C", and sections 2.2-2.5 (the ModelBin format and the converter).
- **Decision:** the owner started phase C on 2026-12-08, in parallel with phase B and the bug fixes.

## Goal

Draw the static models from converted meshes (BTMESH), not from the game's display lists. The game keeps its geo-layout walk, its LOD, its sort and its frustum tests in C.

- A host replacement changes each "load DL n" geo command.
- The replacement writes a marker before the original `G_DL`.
- The frame path draws the converted mesh at the marker and skips the `G_DL`.
- If the frame path has no mesh for the marker, it ignores the marker and decodes the `G_DL` as before.

Thus GLideN64 sees a `G_NOOP` and the original `G_DL`. Its output does not change.

## Rules for every task

1. The rules of `RENDERER-PHASEB.md` ("Rules for every task") apply.
2. Do the renderer work in the bt-render repository, and the harness work in `projects/wasm-port`.
3. Write converted meshes only under `/home/ward/source/`, and do not commit them.
4. Use the switch `BT_PHASEC=1` in Node and `?phasec=1` on the page for the phase C path, which stays off until step C6.

## Facts from the investigation

These facts have file:line evidence in the findings report of 2026-12-08.

- Three geo commands load a model display list: `0x03` (`func_800DD024`), `0x07` (`func_800DD1C0`) and `0x11` (`func_800DD65C`). See `src/core2/1EB5E70.c:409-419`, `:467-469` and `:593-613`.
- Each one writes `gSPDisplayList(&D_8012C960->dl[n])`. `D_8012C960` points to ModelBin+`0x0C`.
- The skinning command `0x05` also loads display lists. Phase D does it.
- `func_800DE498` writes the model matrix before the geo walk (`1EB5E70.c:1319-1335`). Thus at the marker, the decoder already has the model matrix on its stack.
- The geo commands do not get the asset ID. Step C2 finds a way to get it.
- `bt_convert` puts all the display lists of an asset into one BTMESH. It groups the triangles by material. It keeps no map from a display list to its submeshes (`tools/bt_convert.c:54-77`, `src/btmesh_build.c:129-145`).
- The BTMESH material records come from viewer defaults, not from the state at run time (`tools/bt_convert.c:64`).
- `BtRecKind` has no mesh kind (`include/bt_record.h:12-18`).
- The web port loads no BTMESH files. It loads the texture pack through `manifest.json` into `/texpack` (`web/index.html:585-629`, `harness/web_pre.js:19-40`).

## The design

### The marker

The mesh marker uses the phase B marker (`G_NOOP` with low byte `0x42`) and the record ring. A new record kind `BT_REC_MESH` holds these values:

- `a[0]`: the asset ID.
- `a[1]`: the display-list index `n`.
- `a[2]`: the geo command opcode (`0x03`, `0x07` or `0x11`).
- `rgba`: 0.

### The frame path

When `cb_command` reads a `BT_REC_MESH` marker:

1. Find the mesh for the asset ID in the mesh cache.
2. If the cache has no mesh, or the mesh has no entry for `n`, do nothing. The decoder then decodes the next `G_DL` as before.
3. Else flush the batched triangles (`frame_geom_flush`).
4. Draw the submeshes of `n` with the current modelview and projection of the decoder.
5. Tell the decoder to skip the next `G_DL` (`gbi_skip_next_dl`).

### Per-DL submeshes (BTMESH version 3)

Version 3 adds a table. For each display-list index, the table gives the first submesh and the submesh count. The builder groups the triangles by display list first, then by material. The reader also reads version 2 files, which have no table.

### The asset ID

Step C2 found that the game keeps a table of loaded assets, `D_8012B800[136]` at `0x8012B800` (`include/core2/1EAF950.h:31-45`). The count is the `s16` at `0x8012BE62`. Each entry has 12 bytes:

- `+0x4`: the ModelBin address.
- `+0x8`: the asset ID in bits 18-31.

`func_800DE498` sets `D_8012C960` to the ModelBin address plus the word at ModelBin+`0x0C` (`1EB5E70.c:1197-1198`). Thus the host replacement finds the asset ID as follows:

1. Read `D_8012C960`.
2. For each table entry, read the ModelBin address `m` at `+0x4`.
3. If `m` plus the word at `m+0x0C` equals `D_8012C960`, use the asset ID of that entry.
4. If no entry agrees, write no marker. The original `G_DL` then draws.

The game updates this table when the defragmenter moves an asset (`1EAF950.c:297-334`). If C6 shows entries that do not agree, wrap `asset_load` and the free function `func_800D56C4` with `--wrap`, as the port wraps `osGetCount_recomp`.

## Tasks

| Step | What | Depends on | Size guess |
|---|---|---|---|
| C0 | Interfaces and stubs, with tests that compile | - | 150 lines |
| C1 | Converter: BTMESH version 3, per-DL table | C0 | 200 lines |
| C2 | Investigation: the asset ID at a geo command | - | findings only |
| C3 | Frame path: draw a mesh at a marker, skip the `G_DL` | C0 | 200 lines |
| C4 | Mesh pack: convert all models, serve and load them | C1 | 150 lines |
| C5 | Host replacements of the three geo commands | C2, C3 | 200 lines |
| C6 | A6 gate and the default | C4, C5 | 40 lines |

Run C1, C2 and C3 together after C0. Run C4 and C5 together after them.

## Steps

### C0 Interfaces and stubs

Add these declarations. Each body is a stub that returns 0 or does nothing.

- `include/bt_record.h`: add `BT_REC_MESH` at the end of `BtRecKind`.
- `include/gbi_decode.h`: `void gbi_skip_next_dl(GbiDecoder *d);`. When set, the decoder skips the next `G_DL` command and clears the flag.
- `include/btmesh.h`: `int btmesh_dl_range(const BtMeshFile *m, int dlIndex, int *firstSubmesh, int *count);`. It returns 0 when the file has no table or no entry.
- `include/btmesh_cache.h` and `src/btmesh_cache.c`:
  - `int btmesh_cache_load_dir(const char *dir);` returns the count of files loaded.
  - `const BtMeshFile *btmesh_cache_get(uint32_t assetId);` returns NULL when there is no mesh.

Done when:

- The native build and the web build compile.
- `ctest --test-dir build/native` shows 0 failures.
- A6 gives the same numbers as before, because C0 changes no pixel.

### C1 Converter: per-DL table

1. Give `btmesh_build` the display-list index of each triangle.
2. Group by display list, then by material.
3. Write the table in version 3.
4. Read version 2 and version 3.

Done when:

- For each type-0 asset, the triangle count of version 3 equals the count of version 2.
- The sum of the table counts equals the submesh count.
- The model oracle gives `models=34 ok=32 differs=1 no-reference=1` or better.

### C2 Investigation: the asset ID

Find how the host can know the asset ID at a geo command. Answer these questions with file:line evidence:

1. Which function loads a model asset, and which function frees it?
2. Can the host wrap them, as `--wrap=osGetCount_recomp` does?
3. Is the address in `D_8012C960` stable while the model draws?

### C3 Frame path

C3 has two parts:

- **C3a:** move the code that makes a BTMESH file drawable out of `view_btm_one` (`tools/bt_view.c`) into `src/btmesh_resident.c`. The viewer output must stay the same, byte for byte.
- **C3b:** draw a resident mesh at a marker with the steps below. The model matrix comes from the same calculation as `frame_geom_tri` (`build_model`). `bt_gfx` keeps a maximum of 256 meshes (`BT_MAX_MESH`), so C3b keeps a small cache of resident meshes and destroys the oldest.

Do these steps in C3b:

1. Fill `gbi_skip_next_dl` in `src/gbi_decode.c`.
2. Add the `BT_REC_MESH` case in `cb_command` (`src/frame.c`), as "The frame path" says.
3. Add a test with a synthetic list of a marker and then a `G_DL`.

The test passes when both of these are true:

- With a mesh in the cache, the test gets the mesh draw and no triangles from the `G_DL`.
- Without a mesh, it gets the triangles from the `G_DL`.

### C4 Mesh pack

1. Run `bt_convert all` into `/home/ward/source/bt-bench/tmp/render/meshpack`.
2. Write a `manifest.json`, as the texture pack does.
3. Load the pack into `/meshpack` on the page and in Node, and call `btmesh_cache_load_dir`.

### C5 Host replacements

1. Replace `func_800DD024`, `func_800DD1C0` and `func_800DD65C`, as `harness/phaseb.cpp` replaces the fills.
2. In each replacement, write the marker and then the original `G_DL`.
3. In the replacement of `func_800DD65C`, keep its vertex callbacks.

### C6 A6 gate and the default

Compare the phase C picture with the phase A picture on the A6 scenes. Make phase C the default when the A6 numbers are equal or better.

## Not in phase C

- Skinned models (geo command `0x05`) and models with flag `0x40`. Phase D does them.
- CPU vertex changes (`dbmorph`, lighting with `func_8010F070`). Phase D does them.

## Risks

- **Fact:** the converter uses viewer defaults for the state that the caller sets, such as segment 3 render modes and the PRIM and ENV colours. A mesh can thus draw with a wrong mode. C3 uses the PRIM and ENV colours of the decoder at the marker. C6 measures the rest.
- **Guess:** some models change their vertices or textures at run time (`RENDERER-PLAN.md`, section 2.3). The converted mesh does not see these changes. C6 finds them, and the toggle keeps them on the display-list path.
