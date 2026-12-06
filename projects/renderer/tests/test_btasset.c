/*
 * test_btasset: synthetic ROM images for src/btasset.c.
 *
 * No game data is used. The images are built here, at the real table and data
 * offsets (0x5188 and 0x12B24), so the offsets in btasset.c are exercised.
 *
 * Image 1 has three entries:
 *   id 0: stored (flags bit 0 clear), 8 bytes, no header;
 *   id 1: raw deflate behind the 2-byte header, 21 bytes in, 17 out;
 *   id 2: empty (size 0).
 * Image 2 puts one CIC-6105 encrypted entry at id 0x9f5 (the first type-10
 * asset in the retail ROM); gldbDll derives its key from 0x9f5 - 0x955.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#include "btasset.h"

#define TABLE_ROM 0x5188u
#define DATA_ROM 0x12B24u
#define COUNT 0x3666

static int failures;

static void check(int cond, const char *what)
{
    if (!cond) {
        printf("FAIL: %s\n", what);
        failures++;
    }
}

static void put32(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)(v >> 24);
    p[1] = (uint8_t)(v >> 16);
    p[2] = (uint8_t)(v >> 8);
    p[3] = (uint8_t)v;
}

static void put_word(uint8_t *img, int id, uint32_t v)
{
    put32(img + TABLE_ROM + (size_t)id * 4, v);
}

/* 8 stored bytes. */
static const uint8_t STORED[8] = { 'S', 'T', 'O', 'R', 'E', 'D', '!', '!' };

/* Raw deflate of "\0\0\0\x0b" "bt-asset-test" (17 bytes), in 21 bytes. */
static const uint8_t DEFLATE[21] = {
    0x00, 0x02, 0x63, 0x60, 0x60, 0xe0, 0x4e, 0x2a, 0xd1, 0x4d, 0x2c,
    0x2e, 0x4e, 0x2d, 0xd1, 0x2d, 0x49, 0x2d, 0x2e, 0x01, 0x00,
};
static const uint8_t DEFLATE_OUT[17] = {
    0x00, 0x00, 0x00, 0x0b, 'b', 't', '-', 'a', 's', 's',
    'e', 't', '-', 't', 'e', 's', 't',
};

/* CIC-6105 encrypted entry for id 0x9f5: 2-byte header + 16-byte stream. */
static const uint8_t CIC[18] = {
    0xd3, 0x70, 0x7c, 0xff, 0xf1, 0x91, 0x35, 0x37, 0xb5,
    0x2f, 0xd4, 0xb7, 0xb4, 0xd7, 0x99, 0x5c, 0x1e, 0x9f,
};
static const uint8_t CIC_OUT[14] = {
    0x00, 0x00, 0x00, 0x0b, 'c', 'i', 'c', '-', 's', 'e', 'c', 'r', 'e', 't',
};

static const char *PATHS[2] = {
    "test_btasset_rom.bin",
    "test_btasset_cic.bin",
};

static int write_image(const char *path, const uint8_t *img, size_t n)
{
    FILE *f = fopen(path, "wb");
    size_t w;

    if (f == NULL)
        return -1;
    w = fwrite(img, 1, n, f);
    fclose(f);
    return w == n ? 0 : -1;
}

static void test_three_entries(void)
{
    const size_t imgSize = DATA_ROM + 32;
    uint8_t *img = (uint8_t *)calloc(1, imgSize);
    BtAssetRom *r;
    int type, flags;
    uint32_t off, comp;
    uint8_t *p;
    size_t n;

    check(img != NULL, "alloc image 1");
    if (img == NULL)
        return;

    /* entry word = offset << 6 | flags << 4 | type */
    put_word(img, 0, (0u << 6) | (0u << 4) | 0u);   /* stored, type 0 */
    put_word(img, 1, (8u << 6) | (1u << 4) | 0u);   /* deflate, type 0 */
    put_word(img, 2, (29u << 6) | (2u << 4) | 6u);  /* empty, type 6 */
    put_word(img, 3, (29u << 6));                   /* terminator */

    memcpy(img + DATA_ROM, STORED, sizeof STORED);
    memcpy(img + DATA_ROM + 8, DEFLATE, sizeof DEFLATE);

    check(write_image(PATHS[0], img, imgSize) == 0, "write image 1");
    free(img);

    r = bta_open(PATHS[0]);
    check(r != NULL, "bta_open image 1");
    if (r == NULL)
        return;

    check(bta_count(r) == COUNT, "bta_count is 0x3666");

    /* id 0: stored */
    type = flags = -1;
    off = comp = 0;
    check(bta_info(r, 0, &type, &flags, &off, &comp) == 0, "bta_info(0)");
    check(type == 0 && flags == 0, "bta_info(0) type/flags");
    check(off == DATA_ROM && comp == 8, "bta_info(0) offset/size");
    n = 0;
    p = bta_load(r, 0, &n);
    check(p != NULL && n == sizeof STORED, "bta_load(0) size");
    check(p != NULL && memcmp(p, STORED, sizeof STORED) == 0, "bta_load(0) bytes");
    free(p);

    /* id 1: deflate behind the 2-byte header */
    type = flags = -1;
    off = comp = 0;
    check(bta_info(r, 1, &type, &flags, &off, &comp) == 0, "bta_info(1)");
    check(type == 0 && flags == 1, "bta_info(1) type/flags");
    check(off == DATA_ROM + 8 && comp == sizeof DEFLATE,
          "bta_info(1) offset/size");
    n = 0;
    p = bta_load(r, 1, &n);
    check(p != NULL && n == sizeof DEFLATE_OUT, "bta_load(1) size");
    check(p != NULL && memcmp(p, DEFLATE_OUT, sizeof DEFLATE_OUT) == 0,
          "bta_load(1) bytes");
    free(p);

    /* id 2: empty */
    type = flags = -1;
    off = comp = 0xFFFFFFFFu;
    check(bta_info(r, 2, &type, &flags, &off, &comp) == 0, "bta_info(2)");
    check(type == 6 && flags == 2 && comp == 0, "bta_info(2) type/flags/size");
    n = 12345;
    p = bta_load(r, 2, &n);
    check(p == NULL, "bta_load(2) empty is NULL");
    check(n == 0, "bta_load(2) clears size");

    /* out of range */
    n = 999;
    check(bta_load(r, -1, &n) == NULL, "bta_load(-1) is NULL");
    check(bta_load(r, COUNT, &n) == NULL, "bta_load(0x3666) is NULL");
    check(bta_info(r, -1, NULL, NULL, NULL, NULL) == -1, "bta_info(-1)");
    check(bta_info(r, COUNT, NULL, NULL, NULL, NULL) == -1, "bta_info(0x3666)");
    check(n == 0, "failed loads leave size 0");

    bta_close(r);
    remove(PATHS[0]);
}

static void test_cic_entry(void)
{
    const size_t imgSize = DATA_ROM + sizeof CIC + 16;
    uint8_t *img = (uint8_t *)calloc(1, imgSize);
    BtAssetRom *r;
    uint8_t *p;
    size_t n = 0;

    check(img != NULL, "alloc image 2");
    if (img == NULL)
        return;

    put_word(img, 0x9f4, (0u << 6) | (0u << 4) | 0u);   /* empty */
    put_word(img, 0x9f5, (0u << 6) | (0u << 4) | 0xAu); /* CIC, type 10 */
    put_word(img, 0x9f6, ((uint32_t)sizeof CIC << 6));
    memcpy(img + DATA_ROM, CIC, sizeof CIC);

    check(write_image(PATHS[1], img, imgSize) == 0, "write image 2");
    free(img);

    r = bta_open(PATHS[1]);
    check(r != NULL, "bta_open image 2");
    if (r != NULL) {
        p = bta_load(r, 0x9f5, &n);
        check(p != NULL && n == sizeof CIC_OUT, "bta_load(0x9f5) size");
        check(p != NULL && memcmp(p, CIC_OUT, sizeof CIC_OUT) == 0,
              "bta_load(0x9f5) bytes");
        free(p);
        bta_close(r);
    }
    remove(PATHS[1]);
}

static void test_open_errors(void)
{
    check(bta_open("no-such-file-here.z64") == NULL, "bta_open missing file");
    check(bta_open(NULL) == NULL, "bta_open NULL path");
    bta_close(NULL); /* must not crash */
    check(bta_count(NULL) == 0, "bta_count(NULL)");
    check(bta_load(NULL, 0, NULL) == NULL, "bta_load(NULL)");
}

int main(void)
{
    test_three_entries();
    test_cic_entry();
    test_open_errors();
    if (failures != 0) {
        printf("test_btasset: %d failure(s)\n", failures);
        return 1;
    }
    printf("test_btasset: all checks passed\n");
    return 0;
}
