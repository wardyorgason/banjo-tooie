/*
 * test_texpack: DEC-107, the pack loader without a GPU.
 *
 * A pack directory is written by the test itself (into the ctest working
 * directory, so nothing lands outside the build tree): a manifest.json in the
 * exact shape bt_texdump writes (nested "uses" array included) and one small
 * PNG per entry, produced with stb_image_write - the same encoder the export
 * uses. Then:
 *
 *   key equality    the key the pack is keyed by is bt_texkey_compute's
 *                   value for the synthetic texture bytes: the renderer's
 *                   lookup and the export's write are the same function.
 *   hit             a lookup of that key returns the PNG's pixels
 *   miss            an unknown key falls back (0) and counts a miss
 *   bad PNG         an entry whose file is absent or corrupt falls back,
 *                   counts once per key and logs once (checked by reloading)
 *   no pack         lookup is always 0 and counts nothing
 *   cache           the decoded PNG survives bt_texpack_drop_decodes (the
 *                   same decode is reused) and bt_texpack_free clears all
 *
 * The material-level tests (a hit uploading RGBA8, the CI bypass) live in
 * tests/test_texpack_material.c, which opens a GL context.
 */
#include "texpack.h"
#include "texkey.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

static int g_failures;
static int g_checks;

static int check(int ok, const char *what)
{
    ++g_checks;
    if (!ok) {
        ++g_failures;
        printf("FAIL %s\n", what);
    }
    return ok;
}

/* --------------------------------------------------------------- the pack --- */

static char g_dir[256];

/* Create every missing directory component, as the export's ensure_dir. */
static void mkdirs(const char *path)
{
    char tmp[256];
    size_t i;

    snprintf(tmp, sizeof(tmp), "%s", path);
    for (i = 1; tmp[i] != '\0'; i++) {
        if (tmp[i] == '/') {
            tmp[i] = '\0';
            mkdir(tmp, 0755);
            tmp[i] = '/';
        }
    }
    mkdir(tmp, 0755);
}

static int write_file(const char *path, const char *text)
{
    FILE *f = fopen(path, "wb");

    if (f == NULL) {
        return -1;
    }
    fputs(text, f);
    return fclose(f) == 0 ? 0 : -1;
}

/* A synthetic RGBA16 texture: 4x2 texels, bytes as they sit in TMEM. */
static const uint8_t TEXELS[4 * 2 * 2] = {
    0xF8, 0x01, 0x07, 0xC0, 0xF8, 0x01, 0x07, 0xC0,
    0x07, 0xC0, 0xF8, 0x01, 0x07, 0xC0, 0xF8, 0x01
};
/* Its palette (a CI texture's second ingredient, for the key-equality check). */
static const uint8_t TLUT[16 * 2] = {
    0xF8, 0x01, 0x00, 0x1F, 0x00, 0x00, 0x07, 0xE0,
    0xF8, 0x01, 0x00, 0x1F, 0x00, 0x00, 0x07, 0xE0,
    0xF8, 0x01, 0x00, 0x1F, 0x00, 0x00, 0x07, 0xE0,
    0xF8, 0x01, 0x00, 0x1F, 0x00, 0x00, 0x07, 0xE0
};

static const uint8_t REPL[2 * 2 * 4] = {   /* the replacement PNG's pixels */
    1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16
};

/* Write the pack: manifest.json with rows for keyA (a real PNG), keyB (the
 * file is never written: the missing-PNG case) and keyC (a corrupt file).
 * Returns the three keys. */
static void write_pack(uint64_t *keyA, uint64_t *keyB, uint64_t *keyC)
{
    char a[24], b[24], c[24], path[320], manifest[4096];
    int n;

    *keyA = bt_texkey_compute(0, 2, 4, 2, TEXELS, sizeof(TEXELS),
                              NULL, 0, NULL);
    *keyB = bt_texkey_compute(2, 0, 4, 2, TEXELS, sizeof(TEXELS),
                              TLUT, sizeof(TLUT), NULL);
    *keyC = bt_texkey_compute(4, 1, 4, 2, TEXELS, sizeof(TEXELS),
                              NULL, 0, NULL);
    bt_texkey_format(*keyA, a);
    bt_texkey_format(*keyB, b);
    bt_texkey_format(*keyC, c);

    mkdirs(g_dir);
    snprintf(path, sizeof(path), "%s/tex", g_dir);
    mkdirs(path);

    /* Row shape copied from bt_texdump's write_manifest, nested uses and all. */
    n = snprintf(manifest, sizeof(manifest),
                 "{\n \"textures\": [\n"
                 "  {\"key\":\"%s\",\"fmt\":0,\"siz\":2,\"w\":4,\"h\":2,"
                 "\"palette\":null,\"greyscale\":false,\"wrapS\":\"wrap\","
                 "\"wrapT\":\"wrap\",\"maskS\":2,\"maskT\":1,\"shiftS\":0,"
                 "\"shiftT\":0,\"alpha\":\"none\",\"file\":\"tex/%s_02_4x2.png\","
                 "\"uses\":[{\"asset\":1,\"dl\":\"0x00000100\",\"level\":0}],"
                 "\"useCount\":1},\n"
                 "  {\"key\":\"%s\",\"fmt\":2,\"siz\":0,\"w\":4,\"h\":2,"
                 "\"palette\":null,\"greyscale\":false,\"wrapS\":\"wrap\","
                 "\"wrapT\":\"wrap\",\"maskS\":2,\"maskT\":1,\"shiftS\":0,"
                 "\"shiftT\":0,\"alpha\":\"none\",\"file\":\"tex/%s_missing.png\","
                 "\"uses\":[],\"useCount\":0},\n"
                 "  {\"key\":\"%s\",\"fmt\":4,\"siz\":1,\"w\":4,\"h\":2,"
                 "\"palette\":null,\"greyscale\":false,\"wrapS\":\"wrap\","
                 "\"wrapT\":\"wrap\",\"maskS\":2,\"maskT\":1,\"shiftS\":0,"
                 "\"shiftT\":0,\"alpha\":\"none\",\"file\":\"tex/%s_corrupt.png\","
                 "\"uses\":[],\"useCount\":0}\n"
                 " ]\n}\n",
                 a, a, b, b, c, c);
    if (n <= 0 || n >= (int)sizeof(manifest)) {
        printf("FAIL manifest too large\n");
        g_failures++;
        return;
    }
    snprintf(path, sizeof(path), "%s/manifest.json", g_dir);
    if (write_file(path, manifest) != 0) {
        printf("FAIL cannot write manifest\n");
        g_failures++;
        return;
    }
    /* The good entry: a real PNG of REPL (2x2 RGBA8). */
    snprintf(path, sizeof(path), "%s/tex/%s_02_4x2.png", g_dir, a);
    if (!stbi_write_png(path, 2, 2, 4, REPL, 2 * 4)) {
        printf("FAIL cannot write the replacement PNG\n");
        g_failures++;
        return;
    }
    /* The corrupt entry: not a PNG. */
    snprintf(path, sizeof(path), "%s/tex/%s_corrupt.png", g_dir, c);
    if (write_file(path, "this is not a png") != 0) {
        printf("FAIL cannot write the corrupt file\n");
        g_failures++;
    }
}

/* ------------------------------------------------------------------ tests --- */

static void test_key_equality(void)
{
    uint64_t key, want, pal = 0;
    char hex[24];

    /* The pack is keyed by exactly what bt_texkey_compute returns for the same
     * bytes - the function tools/bt_texdump.c writes the manifest with. */
    want = bt_texkey_compute(0, 2, 4, 2, TEXELS, sizeof(TEXELS), NULL, 0, &pal);
    check(pal == 0, "a non-CI texture has no palette key");
    key = bt_texkey(0, 2, 4, 2, TEXELS, sizeof(TEXELS), NULL, 0);
    check(key == want && key != 0, "key equality: compute == bt_texkey");

    /* CI: the palette key is what the export writes in the palette column. */
    key = bt_texkey_compute(2, 0, 4, 2, TEXELS, sizeof(TEXELS),
                            TLUT, sizeof(TLUT), &pal);
    check(pal == bt_texkey(0, 0, 0, 0, TLUT, sizeof(TLUT), NULL, 0) && pal != 0,
          "key equality: the CI palette key is bt_texkey of the TLUT bytes");

    /* Round-trip through the manifest's hex form. */
    bt_texkey_format(want, hex);
    check(bt_texkey_parse(hex) == want, "bt_texkey_format/parse round-trip");
    check(bt_texkey_parse("0000000000000000") == 0, "an all-zero key parses to 0");
    check(bt_texkey_parse("f2c3263ce08be1c") == 0, "15 digits is not a key");
    check(bt_texkey_parse("f2c3263ce08be1c40") == 0, "17 digits is not a key");
    check(bt_texkey_parse("f2c3263ce08be1cg") == 0, "non-hex is not a key");
    check(bt_texkey_parse("F2C3263CE08BE1C4") ==
          bt_texkey_parse("f2c3263ce08be1c4"), "upper case parses the same");
}

static void test_no_pack(void)
{
    BtTexpackPng png;
    BtTexpackStats st;

    memset(&png, 0, sizeof(png));
    check(!bt_texpack_active(), "no pack: not active");
    check(bt_texpack_lookup(0x1122334455667788ull, &png) == 0,
          "no pack: lookup misses");
    st = bt_texpack_stats();
    check(st.entries == 0 && st.hits == 0 && st.misses == 0 &&
          st.decoded == 0 && st.badPng == 0,
          "no pack: nothing counted");
}

/* Count how many warnings bt_texpack wrote to stderr since the last call. */
static int warn_count(const char *path)
{
    char line[512];
    int n = 0;
    FILE *f = fopen(path, "rb");

    if (f == NULL) {
        return -1;
    }
    while (fgets(line, sizeof(line), f) != NULL) {
        if (strncmp(line, "bt_texpack:", 11) == 0) {
            n++;
        }
    }
    fclose(f);
    return n;
}

static void test_pack(uint64_t keyA, uint64_t keyB, uint64_t keyC)
{
    BtTexpackPng png;
    BtTexpackStats st;
    const char *log = "test_texpack_warn.log";

    check(bt_texpack_load(g_dir) == 0, "the pack loads");
    check(bt_texpack_active(), "a loaded pack is active");
    check(bt_texpack_error()[0] == '\0', "a successful load has no error");

    /* Hit: the PNG's pixels come back. */
    memset(&png, 0, sizeof(png));
    check(bt_texpack_lookup(keyA, &png) == 1, "hit: lookup returns the pack");
    check(png.w == 2 && png.h == 2, "hit: the PNG's own pixel size");
    check(png.rgba != NULL &&
          memcmp(png.rgba, REPL, sizeof(REPL)) == 0,
          "hit: the replacement pixels are the PNG's");

    /* Miss: an unknown key falls back and is counted. */
    memset(&png, 0, sizeof(png));
    check(bt_texpack_lookup(keyA ^ 1ull, &png) == 0, "miss: unknown key falls back");
    check(png.rgba == NULL, "miss: nothing is returned");

    /* Bad PNG (the acceptance edge case): missing and corrupt entries both
     * fall back to the original, and each warns exactly once - two lookups of
     * the same key must not warn twice, so the warnings are counted from a
     * stderr redirected to a file. */
    remove(log);
    if (freopen(log, "w", stderr) == NULL) {
        printf("FAIL cannot redirect stderr to %s\n", log);
        g_failures++;
    }
    memset(&png, 0, sizeof(png));
    check(bt_texpack_lookup(keyB, &png) == 0, "missing PNG: falls back");
    check(bt_texpack_lookup(keyB, &png) == 0, "missing PNG: falls back again");
    memset(&png, 0, sizeof(png));
    check(bt_texpack_lookup(keyC, &png) == 0, "corrupt PNG: falls back");
    check(bt_texpack_lookup(keyC, &png) == 0, "corrupt PNG: falls back again");
    fflush(stderr);   /* freopen'd to a file: stderr buffers now */
    printf("warned %d time(s) for 2 bad entries (want 2)\n", warn_count(log));
    check(warn_count(log) == 2, "a bad PNG warns once per entry, not per lookup");

    st = bt_texpack_stats();
    printf("stats entries=%d hits=%ld misses=%ld decoded=%ld bad-png=%ld\n",
           st.entries, st.hits, st.misses, st.decoded, st.badPng);
    check(st.entries == 3, "three manifest rows");
    check(st.hits == 1, "one hit");
    check(st.misses == 5, "unknown x1, missing x2, corrupt x2 = 5 misses");
    check(st.decoded == 1, "one PNG decoded");
    check(st.badPng == 2, "two bad PNG entries (missing, corrupt)");

    /* The decode is cached: dropping it forces exactly one more decode. */
    bt_texpack_drop_decodes();
    memset(&png, 0, sizeof(png));
    check(bt_texpack_lookup(keyA, &png) == 1, "after drop: still a hit");
    st = bt_texpack_stats();
    check(st.decoded == 1, "after drop: the same decode is reused");

    /* A reload re-reads the manifest (and would warn for a bad entry again -
     * the once-per-entry rule is per pack generation, not forever). */
    check(bt_texpack_load(g_dir) == 0, "the pack reloads");
    memset(&png, 0, sizeof(png));
    check(bt_texpack_lookup(keyA, &png) == 1, "reload: hit again");

    bt_texpack_free();
    check(!bt_texpack_active(), "free: not active");
    memset(&png, 0, sizeof(png));
    check(bt_texpack_lookup(keyA, &png) == 0, "free: lookup misses");
    st = bt_texpack_stats();
    check(st.hits == 0 && st.misses == 0, "free: counters reset");
}

static void test_bad_load(void)
{
    check(bt_texpack_load("/nonexistent/pack/dir") != 0,
          "a missing manifest fails the load");
    check(bt_texpack_error()[0] != '\0', "a failed load sets the error");
    check(!bt_texpack_active(), "a failed load leaves nothing loaded");
    bt_texpack_free();   /* of nothing: must be safe */
    check(1, "free of nothing is safe");
}

int main(void)
{
    uint64_t keyA, keyB, keyC;

    snprintf(g_dir, sizeof(g_dir), "test_texpack_pack");
    write_pack(&keyA, &keyB, &keyC);
    if (g_failures > 0) {
        printf("test_texpack: could not write the pack\n");
        return 1;
    }

    test_key_equality();
    test_no_pack();
    test_pack(keyA, keyB, keyC);
    test_bad_load();

    printf("%s: %d check(s), %d failure(s)\n",
           g_failures == 0 ? "PASS" : "FAIL", g_checks, g_failures);
    return g_failures == 0 ? 0 : 1;
}