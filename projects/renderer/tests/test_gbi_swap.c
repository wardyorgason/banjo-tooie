/* test_gbi_swap: the same display list in a big-endian image and in the
 * recomp word-swapped layout must decode to the same triangles and state.
 *
 * Also: an address outside the image reads as 0, and a display list that
 * reaches outside it makes the decoder record an error.
 */
#include "gbi_decode.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define RAM_SIZE 4096

static uint8_t ram[RAM_SIZE];
static int failures, tris;
static GbiVtx received[3];
static GbiState receivedState;

static void put32_be(uint8_t *p, uint32_t x)
{
    p[0] = (uint8_t)(x >> 24); p[1] = (uint8_t)(x >> 16);
    p[2] = (uint8_t)(x >> 8);  p[3] = (uint8_t)x;
}

static void put32_swapped(uint8_t *p, uint32_t x)
{
    /* recomp layout: each 32-bit word is native little-endian */
    p[0] = (uint8_t)x;         p[1] = (uint8_t)(x >> 8);
    p[2] = (uint8_t)(x >> 16); p[3] = (uint8_t)(x >> 24);
}

/* Write a 32-bit value in the layout chosen by swapped. */
static void w32(uint8_t *buf, unsigned at, uint32_t x, int swapped)
{
    if (swapped) {
        put32_swapped(buf + at, x);
    } else {
        put32_be(buf + at, x);
    }
}

/* Write a command, in the layout chosen by swapped. */
static void cmd(uint8_t *buf, unsigned at, uint32_t x, uint32_t y, int swapped)
{
    w32(buf, at, x, swapped);
    w32(buf, at + 4, y, swapped);
}

static void check(int ok, const char *name)
{
    if (!ok) {
        fprintf(stderr, "FAIL: %s\n", name);
        failures++;
    }
}

static void triangle(void *u, const GbiVtx v[3], const GbiState *s)
{
    (void)u;
    memcpy(received, v, sizeof received);
    receivedState = *s;
    tris++;
}

/* Build the synthetic list in ram[] in the chosen layout: three vertices with
 * distinct positions and colours, a triangle, a matrix load, material state. */
static void build(int swapped)
{
    unsigned at;
    int i;

    memset(ram, 0, sizeof ram);
    /* vertices at 0: 16 bytes each, big-endian fields */
    {
        static const int16_t pos[3][3] = { { 11, 12, 13 }, { -21, 22, 23 }, { 31, -32, 33 } };
        for (i = 0; i < 3; i++) {
            uint8_t *v = ram + (size_t)i * 16;
            w32(v, 0, (uint32_t)(uint16_t)pos[i][0] << 16 | (uint16_t)pos[i][1], swapped);
            w32(v, 4, (uint32_t)(uint16_t)pos[i][2] << 16 | (uint16_t)0, swapped);
            w32(v, 8, (uint32_t)0x0100u << 16 | 0x0002u, swapped);          /* st = (256, 2) */
            w32(v, 12, (uint32_t)(0x10 + i) << 24 | 0x203040u | 0xFFu, swapped); /* rgba */
        }
    }
    /* a 4x4 S15.16 matrix at 512: identity with translation (2,3,4) */
    for (i = 0; i < 16; i++) {
        uint32_t hi = 0, lo = 0;
        if (i % 5 == 0) lo = 65536;
        if (i == 3) lo = 2 * 65536;
        if (i == 7) lo = 3 * 65536;
        if (i == 11) lo = 4 * 65536;
        w32(ram, 512 + (unsigned)(i / 4) * 8 + (unsigned)(i % 4) * 2, hi, swapped);
        w32(ram, 512 + 32 + (unsigned)(i / 4) * 8 + (unsigned)(i % 4) * 2, lo, swapped);
    }
    at = 128;
    cmd(ram, at, 0x01003006u, 0u, swapped);        at += 8;   /* VTX 3, first 0 */
    cmd(ram, at, 0xDA000002u, 512u, swapped);      at += 8;   /* gsSPMatrix(..., G_MTX_MODELVIEW|G_MTX_LOAD|G_MTX_PUSH): flags ^ G_MTX_PUSH */
    cmd(ram, at, 0xFC129804u, 0x3F15FFFFu, swapped); at += 8; /* SETCOMBINE */
    cmd(ram, at, 0xE300010Au, 0x00100000u, swapped); at += 8; /* OTHERMODE_H cycle 2 */
    cmd(ram, at, 0xE200001Cu, 0x0C192078u, swapped); at += 8; /* OTHERMODE_L render mode */
    cmd(ram, at, 0x05000204u, 0u, swapped); at += 8; /* gsSP1Triangle(0,1,2,0), F3DEX2 indices*2 in w0 */
    cmd(ram, at, 0xDF000000u, 0u, swapped);        at += 8;   /* ENDDL */
}

static GbiMemory memory(void)
{
    GbiMemory m;
    memset(&m, 0, sizeof m);
    m.ram = ram;
    m.ramBase = 0x80000000u;   /* KSEG0 image, as the port passes it */
    m.ramSize = sizeof ram;
    return m;
}

int main(void)
{
    GbiDecoder *d = gbi_create();
    GbiVtx beVtx[3];
    GbiState beState;
    GbiMemory m;
    int r;

    check(d != NULL, "create");
    if (!d) return 1;

    /* big-endian pass */
    build(0);
    m = memory();
    m.wordSwapped = 0;
    memset(received, 0, sizeof received);
    memset(&receivedState, 0, sizeof receivedState);
    tris = 0;
    gbi_reset(d);
    r = gbi_run(d, &m, 0x80000080u, (GbiCallbacks *)&(GbiCallbacks){ .tri = triangle });
    check(r == 0, "big-endian run");
    check(tris == 1, "big-endian one triangle");
    memcpy(beVtx, received, sizeof beVtx);
    beState = receivedState;

    /* word-swapped pass over the byte-swapped copy of the same image */
    build(1);
    m = memory();
    m.wordSwapped = 1;
    memset(received, 0, sizeof received);
    memset(&receivedState, 0, sizeof receivedState);
    tris = 0;
    gbi_reset(d);
    r = gbi_run(d, &m, 0x80000080u, (GbiCallbacks *)&(GbiCallbacks){ .tri = triangle });
    check(r == 0, "word-swapped run");
    check(tris == 1, "word-swapped one triangle");
    check(memcmp(beVtx, received, sizeof beVtx) == 0,
          "word-swapped vertices equal big-endian vertices");
    check(memcmp(&beState, &receivedState, sizeof beState) == 0,
          "word-swapped state equals big-endian state");
    check(received[0].pos[0] == 11 && received[1].pos[0] == -21 &&
          received[2].pos[0] == 31, "vertex positions decoded");

    /* Direct accessor checks: 0x80000000 + offset, big-endian value. */
    build(1);
    m = memory();
    m.wordSwapped = 1;
    check(gbi_read32(&m, 0x80000000u + 128u) == 0x01003006u, "gbi_read32 word-swapped");
    check(gbi_read16(&m, 0x80000000u + 130u) == 0x3006u, "gbi_read16 word-swapped");
    check(gbi_read8(&m, 0x80000000u + 131u) == 0x06u, "gbi_read8 word-swapped");
    build(0);
    m = memory();
    m.wordSwapped = 0;
    check(gbi_read32(&m, 0x80000000u + 128u) == 0x01003006u, "gbi_read32 big-endian");
    check(gbi_read16(&m, 0x80000000u + 130u) == 0x3006u, "gbi_read16 big-endian");
    check(gbi_read8(&m, 0x80000000u + 131u) == 0x06u, "gbi_read8 big-endian");

    /* Out of range: the read returns 0, and a list that reaches outside the
     * image makes the decoder record an error. */
    check(gbi_read32(&m, 0x80000000u + RAM_SIZE) == 0, "out-of-range gbi_read32 is 0");
    check(gbi_read32(&m, 0x80000000u + RAM_SIZE + 4000u) == 0, "far out-of-range gbi_read32 is 0");
    check(gbi_read8(&m, 0x80000000u + RAM_SIZE) == 0, "out-of-range gbi_read8 is 0");
    memset(ram, 0, sizeof ram);   /* all NOOP, no ENDDL: the walk runs off the image */
    m = memory();
    m.wordSwapped = 0;
    gbi_reset(d);
    r = gbi_run(d, &m, 0x80000000u, NULL);
    check(r < 0, "run off the image returns an error");
    check(gbi_last_error(d) == r && r < 0, "decoder records the error");
    check(gbi_error_count(d) == 1, "decoder counts one error");

    gbi_destroy(d);
    if (failures) {
        fprintf(stderr, "%d tests failed\n", failures);
        return 1;
    }
    puts("test_gbi_swap: all checks passed");
    return 0;
}
