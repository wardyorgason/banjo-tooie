# Texture export (DEC-88)

`bt_texdump <rom> <outdir>` walks every model asset in the ROM and writes one
PNG per unique texture, keyed so the renderer can find the replacement later.
Static: nothing is rendered, nothing is simulated, and the walk needs no GPU.

    build/native/bt_texdump <rom> <outdir>

Output goes only under `<outdir>` (the tool refuses a path outside
`/home/ward/source/bt-bench/tmp/render/texdump`).

## The key

    uint64_t bt_texkey(fmt, siz, w, h,
                       const uint8_t *texels, size_t n,
                       const uint8_t *tlut, size_t tlutN);   /* src/texkey.c */

`fmt` and `siz` are the RDP's own tile format and size numbers (0/0 = CI4,
2/1 = CI8, 0/2 = RGBA16, 4/1 = I8, ...), `w` and `h` the texel dimensions.
FNV-1a 64 (offset basis 14695981039346656037, prime 1099511628211) over a
length-prefixed stream:

    key = FNV1a64( fmt, siz, le16(w), le16(h),
                   le64(n) || texels[0..n) || le64(tlutN) || tlut[0..tlutN) )

The 6-byte prefix is hashed first, then the same length-prefixed stream as
before: `le64` is the count as 8 little-endian bytes. For every non-CI format
`tlut` and `tlutN` are 0 and only the texels and their length are hashed.

The key sees what the asset stores, and nothing else: not the decoded RGBA, not
an address, not the decode or the cache. Format, size, width and height are
part of the key, so two textures with the same bytes but a different format or
shape (an I4 against an IA4, a 64x32 against a 32x64) are two keys: a
replacement can never land on the wrong one. The renderer computes the key the
same way at load time from the bytes and tile it reads for a texture and swaps
in the replacement.

`bt_texkey_format(key, buf)` writes 16 lower-case hex digits (buf needs 17).

## File naming

    <outdir>/tex/<key>_<fmt><siz>_<w>x<h>.png

`fmt` and `siz` are the RDP's own numbers (2/1 = CI8, 0/0 = CI4, 0/2 = RGBA16,
4/1 = I8, 3/2 = IA16, ...), and `w`/`h` are the texel dimensions of the load.
`<key>` is the 16-digit hex form above. One file per key.

## Manifest

`<outdir>/manifest.json`, one row per key in first-export order (so two runs
write identical bytes), fields:

| field | meaning |
| --- | --- |
| `key` | 16 hex digits, the lookup key (above) |
| `fmt`, `siz` | RDP format and size numbers |
| `w`, `h` | texel dimensions of this load |
| `palette` | key of the raw TLUT bytes for CI, else `null` |
| `greyscale` | true for I/IA: the combiner tints it at run time |
| `wrapS`, `wrapT` | `wrap`, `mirror` or `clamp` (the tile's cms/cmt) |
| `maskS`, `maskT` | tile mask per axis (how many texels the mask covers) |
| `shiftS`, `shiftT` | tile shift per axis (0.16 fixed-point) |
| `alpha` | `none` (every texel opaque), `binary` (only 0 and full), `full` |
| `file` | the PNG, relative to `<outdir>` |
| `uses` | `asset` id, `dl` byte offset in the model, `level` (mip template level: 0 none, 1 or 2) |
| `useCount` | how many loads in all matched this key (`uses` holds up to 16) |

`wrapS`/`wrapT` and `alpha` are what an upscaler needs: pad by wrap on axes
that tile, and re-threshold alpha only when it was on/off to start with.

## The census

Printed on stdout at the end, two lines:

    bt_texdump: models=... walked=... walk-failed=... loads=... exported=...
                duplicates-merged=... ci-pairs=... ci-palettes=...
                texrects=... setcimgs=... skipped=...
    bt_texdump: skipped by reason: no-tile-size=... unresolved-segment=...
                unknown-format=... over-tmem=... missing-tlut=... short-read=...
                decode-failed=... png-write-failed=...

`models` are type-0 assets with magic 0xB, `walked` the ones whose geo layout
and display lists ran, `loads` the texture loads seen (G_LOADBLOCK/G_LOADTILE),
`exported` the unique keys written, `duplicates-merged` the pairings that
repeated a key, `ci-pairs` the unique (CI texels, palette) keys and
`ci-palettes` the unique palettes those used. `texrects` (G_TEXRECT) and
`setcimgs` (G_SETCIMG) are draws this tool does not export; they are counted,
not walked. Every load is accounted for exactly once: `loads = exported +
duplicates-merged + skipped`.

## What is not covered

- Textures drawn at run time: frame-buffer effects (`G_SETCIMG`), which are
  counted as `setcimgs` but never exported, and `G_TEXRECT` draws of a texture
  that no load brought in, counted as `texrects`.
- Non-model assets: HUD and font sprites, if the game stores them outside the
  model display lists. Only type-0 assets with magic 0xB are walked.
- Loads that could not be resolved are skipped and counted by reason (the
  `skipped by reason:` line), never guessed at.

## Guesses

- GUESS: a load's bytes are its render tile's width x height at the source
  tile's format and size, so texel bytes = `w*h*bpp` (this matches how
  `src/material.c` sizes a texture for a draw).
- GUESS: a load whose geometry was never SETTILESIZE'd has no size to export;
  it is counted as `no-tile-size`, never guessed at.
- GUESS (inherited from tools/bt_view.c): the mip template's ROM base
  `0x7E226710` and which geo 0x10 mode selects which variant.

## The test

    ctest --test-dir build/native -R texdump --output-on-failure

`tests/test_texdump.c` uses synthetic bytes only: key stability and change on
one texel or one palette byte, the same CI texels under two palettes giving two
keys, I8 decoding grey with alpha 255 and class `none`, an IA texture with
0/255 alpha classifying `binary`, `full` for intermediate alpha, the format map
refusing pairs the RDP cannot hold, and short sources refused without writing.