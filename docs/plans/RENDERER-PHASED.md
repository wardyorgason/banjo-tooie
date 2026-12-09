# Renderer Phase D: project plan

- **Lead:** plans, reviews and merges.
- **Workers:** CustomCode subagents on cheap models. Each task has exact steps and numeric checks.
- **Source:** `RENDERER-PLAN.md`, section 8, "Phase D", and the findings report of 2026-12-08 (phase D investigation).
- **Decision:** the owner asked for phase D on 2026-12-08, in parallel with phase C.

## Goal

Draw the animated models from converted meshes: Banjo, Kazooie, the enemies and the NPCs. Phase C draws only the static models. Phase D adds three things:

- The vertices that the game changes on the CPU each frame.
- The geo commands that load more than one display list.
- The models with a bone palette (flag `0x40`).

## Rules for every task

1. The rules of `RENDERER-PHASEC.md` ("Rules for every task") apply.
2. Use the switch `BT_PHASEC=1` in Node and the phase C setting on the page.

## Facts from the investigation

- No geo tree in the retail ROM has the command `0x05` (`docs/notes/geo-layout.md:331`). Thus phase D does not do `0x05`.
- The geo trees use these commands that load display lists: `0x03`, `0x11`, `0x16` (684 uses) and `0x18` (1,977 uses).
- The bone command `0x02` (`func_800DCF48`, `src/core2/1EB5E70.c:392-407`) pushes the bone matrix with `G_MTX` before its child commands. Thus at a mesh marker inside a bone, the decoder already has the bone matrix.
- `0x16` (`func_800DDB38`, `1EB5E70.c:738-751`) and `0x18` (`func_800DD998`, `1EB5E70.c:682`) write a `G_DL`, then a `G_MTX`, for each entry of a list.
- Each model instance has a vertex buffer, `p->unk1C` (`1EB5E70.c:1074`). The game sets it as segment 1 (`1EB5E70.c:1225`).
- These functions write that buffer on the CPU before the display list draws:
  - `dbanim` writes the positions from the bone matrices (`1EB5E70.c:1300-1306`, `src/overlays/db/anim.c:19-133`).
  - `dbmorph` adds weighted changes to positions, UVs and colours (`src/overlays/db/morph.c:93-251`).
  - The component lighting writes the colour bytes `0xC` to `0xE` (`src/overlays/db/light.c:68-157`).
  - `func_8010F070` writes the two `s16` at `+0x8` and `+0xA` of each vertex (`src/core2/1EE8860.c:45-93`).
- Flag `0x40` models put a palette of `bones + 1` fixed-point matrices in segment 5 (`1EB5E70.c:1323-1330`, `func_800AE598` at `src/core2/1E875C0.c:290-293`). Their display lists select a bone with a `G_MTX` from segment 5.
- The game sets segments 9 to 15 for each frame from the animated-texture counters (`1EB5E70.c:1227-1233`, `src/core2/1EB52C0.c:23-32`).
- The converter sets segment 1 to the vertex array of the asset (`tools/bt_convert.c:52`). It sets segment 5 to 0 (`tools/bt_convert.c:53`).

## The design

### One rule for all CPU vertex changes

All the CPU writers change the same buffer, the instance vertex buffer in segment 1. The GPU reads that buffer when it draws. Thus phase D does not copy each writer. It does these steps:

1. The converter records, for each mesh vertex, the index of its source vertex in the segment 1 array.
2. The mesh marker also holds the RDRAM address of the instance vertex buffer.
3. At the marker, the frame path reads the source vertices from RDRAM.
4. The frame path writes the changed positions, colours and UVs into the resident mesh with `bt_mesh_update_vertices`.

The decoder reads RDRAM at the same time as it does now. Thus it sees the same vertex data that GLideN64 sees.

### The marker

The phase C record `BT_REC_MESH` gets one more value:

- `a[3]`: the RDRAM address of the instance vertex buffer, or 0 when the model has no CPU vertex changes.

### More geo commands

- `0x11`: write the marker after the calls to `func_8010F070` and the `D_8012CEC4` callback, then the `G_DL`.
- `0x16` and `0x18`: write one marker before each `G_DL` of the list. The `G_MTX` stays between the entries.

### Bone palettes (flag `0x40`)

1. The converter puts a known palette in segment 5. It records the bone of each vertex as the segment 5 offset divided by 64.
2. The marker of a flag `0x40` model holds the RDRAM address of the palette.
3. The frame path reads the palette and gives each vertex the matrix of its bone.

## Tasks

| Step | What | Depends on | Size guess |
|---|---|---|---|
| D0 | Interfaces and stubs, with tests that compile | C6 | 150 lines |
| D1 | Converter: BTMESH version 4, source vertex index and bone | D0 | 200 lines |
| D2 | Host replacements of `0x11`, `0x16` and `0x18`, and the buffer address | D0 | 250 lines |
| D3 | Frame path: vertex streaming at the marker | D1, D2 | 250 lines |
| D4 | Bone palettes (flag `0x40`) | D3 | 250 lines |
| D5 | Animated textures (segments 9 to 15) | D3 | 200 lines |
| D6 | A6 gate | D4, D5 | 40 lines |

Run D1 and D2 together after D0. Run D4 and D5 together after D3.

## Steps

### D0 Interfaces and stubs

- `include/btmesh.h`: add `uint16_t srcIndex` and `uint8_t bone` to `BtMeshFileVertex`. Set `BTMESH_VERSION` to 4. Version 2 and 3 files still load, with `srcIndex` set to `0xFFFF`.
- `include/bt_record.h`: write in a comment that `BT_REC_MESH` uses `a[3]` for the buffer address.
- `src/frame_geom.c`: add a stub `frame_geom_mesh_stream(...)` that does nothing.

Done when:

- The native build and the web build compile.
- `ctest --test-dir build/native` shows 0 failures.
- A6 gives the same numbers as before.

### D1 Converter version 4

1. At each `G_VTX` from segment 1, set `srcIndex` of each loaded vertex to `(address - segment1) / 16 + i`.
2. Put a known palette address in segment 5.
3. At each `G_MTX` from segment 5, keep the bone `offset / 64` for the next vertices.

Done when:

- For each model, the triangle count of version 4 equals the count of version 3.
- Each vertex from segment 1 has a `srcIndex` below the vertex count of the asset.
- For each flag `0x40` model, each `bone` is below the palette size.

### D2 Host replacements

1. Replace `func_800DD65C`, `func_800DDB38` and `func_800DD998`, as `harness/phaseb.cpp` replaces the fills.
2. Write the marker as "More geo commands" says.
3. Put `p->unk1C` in `a[3]` when the model has CPU vertex changes.

Done when:

- In Node with `BT_PHASEC=1`, the count of mesh markers is above 0 for each of the 3 commands.
- With the phase C switch off, the display lists do not change.

### D3 Vertex streaming

1. At a marker with `a[3]` set, read each source vertex from RDRAM.
2. Write the changed vertices with `bt_mesh_update_vertices`.

Done when:

- A test with a synthetic buffer gives the same positions, colours and UVs as the `G_VTX` path.
- In Node, the count of streamed vertices for each frame equals the vertex count of the drawn submeshes.

### D4 Bone palettes

Done when:

- A synthetic test with a 3-bone palette gives the same positions as the `G_MTX` path.
- On the A6 scenes, the count of triangles with mixed matrices is 0.

### D5 Animated textures

Done when the texture slot of each draw agrees with the value of `func_800DB9FC` for each of the 7 slots.

### D6 A6 gate

Compare the phase D picture with the phase A picture on the A6 scenes. Make the change the default when the A6 numbers are equal or better.

## Not in phase D

- The command `0x05`. It is not in a retail geo tree.
- `func_80800000_trangler`. Nobody has read its assembly yet.

## Risks

- **Guess:** some models change the vertex count of a buffer at run time. D3 then reads past the buffer. D3 checks each `srcIndex` against the buffer size.
- **Guess:** the segment 5 detection in D1 can miss a bone that a display list selects with a matrix multiply. D4 measures the triangles with mixed matrices.
