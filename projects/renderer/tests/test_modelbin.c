/*
 * test_modelbin: the T7 geo-layout walker on a synthetic asset.
 *
 * The asset below is hand-built big-endian bytes, not game data. It holds one
 * of each structure the walker must handle:
 *
 *   0x100  0x0D  box frustum test, child at +0x40, next at +0x18
 *   0x140    ... 0x03 load DL index 3, next at +0x10
 *   0x150    ... 0x11 load DL index 4, next 0 (chain end)
 *   0x118  0x0C  selector, 2 entries, entry 0 at +0x50, entry 1 at +0x70
 *   0x168    ... 0x03 load DL index 7, next 0
 *   0x188    ... 0x03 load DL index 9 (must NOT be visited: first entry only)
 *   0x130  0x18  multi-DL list at +0x8: 5, 6, 0
 *
 * The expected visit order is written literally below. It follows the game's
 * pre-order: a command's own display lists first, then its children, then the
 * next command in the chain.
 */
#include <stdio.h>
#include <string.h>
#include <stdint.h>

#include "modelbin.h"

#define ASSET_SIZE 0x400

static int g_failures;

static void put32(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)(v >> 24);
    p[1] = (uint8_t)(v >> 16);
    p[2] = (uint8_t)(v >> 8);
    p[3] = (uint8_t)v;
}

static void put16(uint8_t *p, uint16_t v)
{
    p[0] = (uint8_t)(v >> 8);
    p[1] = (uint8_t)v;
}

static void cmd(uint8_t *a, uint32_t at, uint32_t id, uint32_t next)
{
    put32(a + at, id);
    put32(a + at + 4, next);
}

static void build_asset(uint8_t *a)
{
    int i;

    memset(a, 0, ASSET_SIZE);
    /* ModelBin header. */
    put32(a + 0x00, MB_MAGIC);
    put32(a + 0x04, 0x100);   /* geo layout */
    put16(a + 0x08, 0);       /* texture setup: none */
    put16(a + 0x0A, 0);       /* flags */
    put32(a + 0x0C, 0x200);   /* display-list block */
    put32(a + 0x10, 0x300);   /* vertex setup */

    /* Display-list block: 16 dummy G commands. */
    put32(a + 0x200, 16);
    for (i = 0; i < 16; i++) {
        put32(a + 0x208 + (uint32_t)i * 8, 0xDF000000u);   /* G_ENDDL */
    }

    /* 0x100: box frustum test, child at +0x40, next at +0x18. */
    cmd(a, 0x100, 0x0D, 0x18);
    put16(a + 0x100 + 0x14, 0x40);

    /* 0x118: selector, two entries, first entry only. */
    cmd(a, 0x118, 0x0C, 0x18);
    put16(a + 0x118 + 0x08, 2);      /* entry count */
    put16(a + 0x118 + 0x0A, 1);      /* state index */
    put32(a + 0x118 + 0x0C, 0x50);   /* entry 0 -> 0x168 */
    put32(a + 0x118 + 0x10, 0x70);   /* entry 1 -> 0x188 */

    /* 0x130: multi-DL, list at +0x8, next 0 (ends the chain). */
    cmd(a, 0x130, 0x18, 0);
    put16(a + 0x130 + 0x08, 5);
    put16(a + 0x130 + 0x0A, 6);
    put16(a + 0x130 + 0x0C, 0);

    /* 0x140: child of 0x0D, load DL 3, next at +0x10. */
    cmd(a, 0x140, 0x03, 0x10);
    put16(a + 0x140 + 0x08, 3);

    /* 0x150: load DL 4, index at +0x8, next 0. */
    cmd(a, 0x150, 0x11, 0);
    put16(a + 0x150 + 0x08, 4);

    /* 0x168: selector entry 0 target, load DL 7, next 0. */
    cmd(a, 0x168, 0x03, 0);
    put16(a + 0x168 + 0x08, 7);

    /* 0x188: selector entry 1 target (must not be visited). */
    cmd(a, 0x188, 0x03, 0);
    put16(a + 0x188 + 0x08, 9);
}

typedef struct {
    int indices[64];
    int count;
} Visit;

static void on_dl(void *user, int index)
{
    Visit *v = (Visit *)user;

    if (v->count < 64) {
        v->indices[v->count] = index;
    }
    v->count++;
}

static void check_parse(void)
{
    uint8_t a[ASSET_SIZE];
    MbModel m;
    char err[128];
    int rc;

    build_asset(a);
    memset(&m, 0, sizeof(m));
    err[0] = '\0';
    rc = mb_parse(a, ASSET_SIZE, &m, err, sizeof(err));
    printf("CHECK parse synthetic model: rc=%d err=\"%s\" %s\n",
           rc, err, rc == 0 ? "PASS" : "FAIL");
    if (rc != 0) {
        g_failures++;
        return;
    }
    printf("CHECK header: geo=%u dl=%u vtx=%u tex=%u dlCount=%d %s\n",
           m.geo, m.dl, m.vtx, m.tex, m.dlCount,
           (m.geo == 0x100 && m.dl == 0x200 && m.vtx == 0x300 &&
            m.tex == 0 && m.dlCount == 16) ? "PASS" : "FAIL");
    if (!(m.geo == 0x100 && m.dl == 0x200 && m.vtx == 0x300 &&
          m.tex == 0 && m.dlCount == 16)) {
        g_failures++;
    }

    /* DL index 0 is at dl + 8, index 3 at dl + 8 + 24. */
    printf("CHECK dl offsets: 0=%u 3=%u %s\n", mb_dl_offset(&m, 0),
           mb_dl_offset(&m, 3),
           (mb_dl_offset(&m, 0) == 0x208 && mb_dl_offset(&m, 3) == 0x220)
               ? "PASS" : "FAIL");
    if (!(mb_dl_offset(&m, 0) == 0x208 && mb_dl_offset(&m, 3) == 0x220)) {
        g_failures++;
    }

    /* Index 16 is past the block: the block holds 16 commands, so index 16
     * would land at 0x208 + 128 = 0x288, which is still inside the asset but
     * past the block. The walker only rejects what leaves the asset; the
     * viewer checks the block size. Check the asset bound instead. */
    printf("CHECK dl offset past the asset: %u (want 0) %s\n",
           mb_dl_offset(&m, 40000),
           mb_dl_offset(&m, 40000) == 0 ? "PASS" : "FAIL");
    if (mb_dl_offset(&m, 40000) != 0) {
        g_failures++;
    }

    /* A wrong magic is rejected. */
    put32(a + 0x00, 0x12345678);
    err[0] = '\0';
    rc = mb_parse(a, ASSET_SIZE, &m, err, sizeof(err));
    printf("CHECK parse wrong magic: rc=%d err=\"%s\" %s\n",
           rc, err, (rc != 0 && err[0] != '\0') ? "PASS" : "FAIL");
    if (!(rc != 0 && err[0] != '\0')) {
        g_failures++;
    }
}

static void check_walk(void)
{
    static const int expected[] = { 3, 4, 7, 5, 6 };
    uint8_t a[ASSET_SIZE];
    MbModel m;
    MbVisitor v;
    Visit visit;
    char err[128];
    int rc;
    int i;
    int ok;

    build_asset(a);
    if (mb_parse(a, ASSET_SIZE, &m, err, sizeof(err)) != 0) {
        printf("FAIL walk setup: %s\n", err);
        g_failures++;
        return;
    }
    memset(&visit, 0, sizeof(visit));
    memset(&v, 0, sizeof(v));
    v.user = &visit;
    v.dl = on_dl;
    err[0] = '\0';
    rc = mb_walk(&m, &v, NULL, err, sizeof(err));

    printf("CHECK walk: rc=%d err=\"%s\" visited=%d order=",
           rc, err, visit.count);
    for (i = 0; i < visit.count; i++) {
        printf("%d%s", visit.indices[i], i + 1 < visit.count ? "," : "\n");
    }

    ok = rc == 0 && visit.count == 5;
    for (i = 0; ok && i < 5; i++) {
        if (visit.indices[i] != expected[i]) {
            ok = 0;
        }
    }
    printf("CHECK walk order 3,4,7,5,6 %s\n", ok ? "PASS" : "FAIL");
    if (!ok) {
        g_failures++;
    }
}

/* DEC-129: a multi-DL list whose first entry is display list 0 still draws
 * it (the game's 0x16/0x18 handlers are do-while loops, func_800DDB38 and
 * func_800DD998); the 0 only ends the list after the first entry. Model
 * 1745's root 0x18 list starts with 0, its torso. */
static void check_walk_leading_zero(void)
{
    static const int expected[] = { 3, 4, 7, 0, 6 };
    uint8_t a[ASSET_SIZE];
    MbModel m;
    MbVisitor v;
    Visit visit;
    char err[128];
    int rc, i, ok;

    build_asset(a);
    put16(a + 0x130 + 0x08, 0);   /* list: 0, 6, 0 */
    if (mb_parse(a, ASSET_SIZE, &m, err, sizeof(err)) != 0) {
        printf("FAIL leading-zero setup: %s\n", err);
        g_failures++;
        return;
    }
    memset(&visit, 0, sizeof(visit));
    memset(&v, 0, sizeof(v));
    v.user = &visit;
    v.dl = on_dl;
    rc = mb_walk(&m, &v, NULL, err, sizeof(err));
    ok = rc == 0 && visit.count == 5;
    for (i = 0; ok && i < 5; i++) {
        if (visit.indices[i] != expected[i]) {
            ok = 0;
        }
    }
    printf("CHECK multi-DL list starting with DL 0 visits 3,4,7,0,6 "
           "(visited=%d) %s\n", visit.count, ok ? "PASS" : "FAIL");
    if (!ok) {
        g_failures++;
    }
}

/* DEC-129: external textures. With the texture header's 0x100 flag the
 * entries' offset fields are texture asset ids minus 0x1EF6 (dbtex). */
static void check_ext_textures(void)
{
    uint8_t a[ASSET_SIZE];
    MbModel m;
    char err[128];
    int ids[4];
    int n, ok;

    build_asset(a);
    put16(a + 0x08, 0x3A0);              /* texture setup at 0x3A0 */
    put32(a + 0x3A0, 0x820);             /* data size */
    put16(a + 0x3A4, 2);                 /* count */
    put16(a + 0x3A6, 0x0100);            /* external */
    put32(a + 0x3A8, 392);  put16(a + 0x3AC, 1);
    put32(a + 0x3B0, 191);  put16(a + 0x3B4, 1);
    if (mb_parse(a, ASSET_SIZE, &m, err, sizeof(err)) != 0) {
        printf("FAIL ext-tex setup: %s\n", err);
        g_failures++;
        return;
    }
    n = mb_ext_texture_ids(&m, ids, 4);
    ok = n == 2 && ids[0] == 392 + 0x1EF6 && ids[1] == 191 + 0x1EF6;
    printf("CHECK external texture ids n=%d %s\n", n, ok ? "PASS" : "FAIL");
    if (!ok) {
        g_failures++;
    }
    put16(a + 0x3A6, 0);                 /* inline textures */
    mb_parse(a, ASSET_SIZE, &m, err, sizeof(err));
    n = mb_ext_texture_ids(&m, ids, 4);
    printf("CHECK inline textures report none n=%d %s\n", n,
           n == 0 ? "PASS" : "FAIL");
    if (n != 0) {
        g_failures++;
    }
}

int main(void)
{
    check_ext_textures();
    check_parse();
    check_walk();
    check_walk_leading_zero();
    printf("test_modelbin: %d failure(s)\n", g_failures);
    return g_failures == 0 ? 0 : 1;
}
