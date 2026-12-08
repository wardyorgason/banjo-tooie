# BTMESH binary format, version 3

All integer fields and floating-point bit patterns are little-endian. Multi-byte
fields are serialized individually; files do not depend on host struct padding.
The format has no framebuffer dimensions or source/replacement texture-size
assumption. UV coordinates are normalised per source tile, so consumers may
bind a replacement texture of another size.

## Header (44 bytes)

| Offset | Type | Meaning |
|---:|---|---|
| 0 | 8 bytes | Magic `BTMESH\0\0` |
| 8 | u32 | Format version, currently 3 |
| 12 | u32 | Header size, 44 |
| 16 | u32 | Source asset ID |
| 20 | u32 | Vertex count |
| 24 | u32 | Index count |
| 28 | u32 | Material count |
| 32 | u32 | Preserved source model bytes count |
| 36 | u32 | Geo-layout offset within the preserved source bytes |
| 40 | u32 | Display-list entry count (0 when there is no table) |

Records follow in this order: vertices, u32 indices, materials, then opaque geo
bytes, then the display-list table (v3 only; nothing follows it). No offsets are
needed because sections have fixed record sizes and are ordered. Current loader
limit: 512 MiB total file size, 65536 display-list entries.

## Display-list entry (12 bytes, version 3)

| Offset | Type | Meaning |
|---:|---|---|
| 0 | i32 | Display-list index |
| 4 | u32 | First submesh (material) index |
| 8 | u32 | Submesh count |

Entries are sorted by display-list index. Each entry names one run of
submeshes: the groups (materials) of that display list, which sit together
because the converter sees one list's triangles together. `firstSubmesh +
submeshCount` must not exceed the material count. A triangle with an unknown
display-list index gets no entry. Consumers use `btmesh_dl_range` to look up
the submeshes to draw for a display-list index.

Version 2 files are still accepted: their header word 40 is zero, they carry no
table, and they load with `dlCount` 0.

## Vertex record (24 bytes)

| Offset | Type | Meaning |
|---:|---|---|
| 0 | 3 × i16 | Object-space position |
| 6 | 2 × f32 | Normalised UV; texture origin/scale are encoded in values |
| 14 | 4 × u8 | Colour or source normal plus alpha |
| 18 | u16 | Load-time matrix index (recorded, not animated in this phase) |
| 20 | 4 bytes | Reserved, zero |

UV is `S10.5 / 32 / tileWidth` (and likewise for T), multiplied by the
captured G_TEXTURE scale. Tile dimensions are derived from the display-list
tile bounds; they are not fixed in the file.

## Index record (4 bytes)

A u32 vertex index. Material ranges must be triangle-aligned, in bounds, and
all indices must reference an existing vertex.

## Material record (100 bytes)

| Offset | Type | Meaning |
|---:|---|---|
| 0 | u32 | First index |
| 4 | u32 | Index count |
| 8 | 2 × u32 | Raw combiner words |
| 16 | u32 | Othermode H |
| 20 | u32 | Othermode L |
| 24 | u32 | Geometry mode |
| 28 | u64 | Texture key placeholder; zero until bt_texkey integration |
| 36 | u8 | Wrap S encoding |
| 37 | u8 | Wrap T encoding |
| 38 | u8 | Render-class encoding |
| 39 | u8 | Flags (bit 0: textured) |
| 40 | 8 × u8 | Format, size, palette, TLUT mode, fallback flag, wrap S/T and texture enable |
| 48 | 2 × u32 | Resolved texture and TLUT addresses |
| 56 | u16 | TLUT entry count |
| 58 | 4 × u16 | Tile bounds (ULS, ULT, LRS, LRT), 10.2 texels |
| 66 | 2 × u16 | G_TEXTURE S/T scales |
| 70 | 4 × u8 | Primitive colour |
| 74 | 4 × u8 | Environment colour |
| 78 | 4 × u8 | Blend colour |
| 82 | 2 × i32 | Raw texture and TLUT addresses |
| 90 | 2 × u32 | Complete S/T texture scales |

## Geo-layout data

Known limitation: v3 (like v2) carries the source asset for texture decoding; a later version stores textures by bt_texkey. The render-from-BTMESH path obtains geometry only from the vertex/index records and material render state only from material records; it reads the embedded source asset only to decode textures and validate the asset ID/ModelBin header. `geoOffset` points to the preserved source geo-layout bytes within the asset. The BTMESH renderer does not interpret embedded display-list or vertex geometry.

## Grouping

Triangles are grouped exactly as the viewer's display-list path groups them
(`tools/bt_view.c`, `group_equal`/`fill_group`; the shared code is
`src/btmesh_build.c`). A triangle joins a group only when the whole material
key matches. A draw whose tile cannot be resolved joins any untextured group
regardless of its combiner or geometry mode. The two paths must group
identically or they draw the same triangles in a different order with
different coverage; a mismatch here was the cause of 17 models rendering
differently from the display-list path before the converter shared the
viewer's grouping.

## Empty models

Fourteen type-0 assets in the retail ROM walk a geo layout whose display lists
draw nothing (no `G_TRI1`/`G_TRI2`/`G_TRI4` reaches the decoder). Their BTMESH
files have `vertexCount`, `indexCount` and `materialCount` all zero and carry
only the embedded source bytes. Ids: 1599, 1987, 2239, 2276-2284, 2477, 7575.
Both render paths treat them the same way: no draw, no PNG. A reader must
accept a zero-geometry file (the arrays are empty, `geoDataSize` is not) and
must not treat it as corrupt.

## Versioning and validation

Readers must reject unknown versions, bad magic/header sizes, oversized counts,
truncated or trailing data, invalid material ranges, display-list entries past
the material table, non-triangle index counts, reserved vertex bytes, and
out-of-range indices. Incompatible changes require a new version. Version 3
carries the full per-material render state needed to re-draw a model without
decoding its display lists, plus the per-display-list submesh table; it still
embeds the source asset for texture decoding (see the limitation above) and does
not yet provide a bt_gfx replay adapter.
