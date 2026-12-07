/*
 * texpack: load replacement (upscaled) textures from a pack folder (DEC-107).
 *
 * A pack is what bt_texdump writes and DEC-89's upscaler keeps:
 *
 *   <dir>/manifest.json   {"textures":[{"key":"f2c3263ce08be1c4","w":128,
 *                                       "h":128,"file":"tex/....png",...}]}
 *   <dir>/tex/             one PNG replacement per key
 *
 * `key` is bt_texkey_format of the key both bt_texdump and the renderer
 * compute through bt_texkey_compute (texkey.h), so a lookup can only hit the
 * texture the PNG was exported from.
 *
 *   int  bt_texpack_load(const char *dir);   parse the manifest (0 = ok)
 *   void bt_texpack_free(void);              drop it
 *   const char *bt_texpack_error(void);      why the last load failed
 *   int  bt_texpack_lookup(uint64_t key, const BtTexpackPng *pngOut);
 *
 * The PNGs decode lazily, the first time a key is looked up (the manifest is
 * only a few hundred KiB; the PNGs are the payload). The decodes are cached
 * until bt_texpack_free, so a texture that reaches two texture paths (or two
 * frames) decodes once.
 *
 * Nothing here touches the GPU: the caller uploads the pixels, so a miss and a
 * bad PNG both stay on the normal decode path. A pack entry whose PNG is
 * missing or corrupt falls back to the original texture and logs once per key.
 *
 * Counters (hits, misses, bad entries) are what the gate reports the hit ratio
 * from; with no pack loaded they all stay 0 and nothing else changes.
 *
 * Standalone C99, testable without a display.
 */
#ifndef BTREND_TEXPACK_H
#define BTREND_TEXPACK_H

#include <stdint.h>
#include <stddef.h>

/* One decoded replacement, RGBA8, row-major, top row first. `w`/`h` are the
 * PNG's pixel size (what gets uploaded); the caller keeps the N64 tile's w/h
 * for UV maths so wrap/mask/shift behave exactly as before. */
typedef struct {
    int w, h;
    const uint8_t *rgba;   /* w*h*4 bytes, owned by the pack */
} BtTexpackPng;

typedef struct {
    int entries;    /* rows in manifest.json */
    long hits;      /* lookups answered from the pack */
    long misses;    /* lookups with no entry (a miss renders as before) */
    long decoded;   /* PNGs decoded */
    long badPng;    /* entries whose PNG was missing or corrupt (once each) */
} BtTexpackStats;

/* Parse <dir>/manifest.json. Returns 0 on success, -1 on failure with
 * bt_texpack_error() set; an already-loaded pack is freed first, so a failed
 * load leaves nothing loaded. A pack whose entries duplicate keys keeps the
 * first row, as the export never writes two. */
int bt_texpack_load(const char *dir);

/* Drop the loaded pack and every decoded PNG. Safe to call unloaded. */
void bt_texpack_free(void);

/* The reason the last bt_texpack_load failed ("" when it did not). Valid
 * until the next load. */
const char *bt_texpack_error(void);

/* Is a pack loaded with at least one entry? The texture paths check this
 * before they read source bytes for a key, so with no pack loaded nothing is
 * read, computed or counted differently than without DEC-107. */
int bt_texpack_active(void);

/* Look a texture's key up. Returns 1 on a hit and fills *pngOut; 0 on a miss
 * (counted). A pack entry whose PNG is missing or corrupt counts as a miss,
 * logs once, and stays logged: the original texture is used. No pack loaded is
 * always 0 and does not count a miss. */
int bt_texpack_lookup(uint64_t key, BtTexpackPng *pngOut);

/* Totals for the counter line. */
BtTexpackStats bt_texpack_stats(void);

/* Forget the decoded PNGs but keep the manifest (test hook). */
void bt_texpack_drop_decodes(void);

#endif /* BTREND_TEXPACK_H */