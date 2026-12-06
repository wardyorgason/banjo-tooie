/* test_frame: bt_frame_draw_task on a synthetic display list (task A2).
 *
 * The list has one triangle, one FILLRECT, one TEXRECT, one SETCIMG and one
 * SETZIMG. The stats must count each of them. Also runs the same list from a
 * word-swapped image and gets the same counts.
 */
#include "bt_frame.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define RAM_SIZE 4096

static uint8_t ram[RAM_SIZE];
static int failures;

static void check(int ok, const char *name)
{
    if (!ok) {
        fprintf(stderr, "FAIL: %s\n", name);
        failures++;
    }
}

static void put32_be(uint8_t *p, uint32_t x)
{
    p[0] = (uint8_t)(x >> 24); p[1] = (uint8_t)(x >> 16);
    p[2] = (uint8_t)(x >> 8);  p[3] = (uint8_t)x;
}

static void put32_swapped(uint8_t *p, uint32_t x)
{
    p[0] = (uint8_t)x;         p[1] = (uint8_t)(x >> 8);
    p[2] = (uint8_t)(x >> 16); p[3] = (uint8_t)(x >> 24);
}

static void w32(uint8_t *buf, unsigned at, uint32_t x, int swapped)
{
    if (swapped) put32_swapped(buf + at, x); else put32_be(buf + at, x);
}

static void cmd(uint8_t *buf, unsigned at, uint32_t x, uint32_t y, int swapped)
{
    w32(buf, at, x, swapped);
    w32(buf, at + 4, y, swapped);
}

/* Build the synthetic task at 0x80. */
static void build(int swapped)
{
    unsigned at = 128;
    int i;

    memset(ram, 0, sizeof ram);
    /* three vertices at 0 */
    for (i = 0; i < 3; i++) {
        uint8_t *v = ram + (size_t)i * 16;
        w32(v, 0, (uint32_t)(0x0100u + (unsigned)i) << 16 | (uint32_t)(0x0200u + (unsigned)i), swapped);
        w32(v, 4, 0, swapped);
        w32(v, 8, 0, swapped);
        w32(v, 12, 0xFFFFFFFFu, swapped);
    }
    cmd(ram, at, 0x01003006u, 0u, swapped);              at += 8; /* VTX 3 */
    cmd(ram, at, 0xFF100000u, 0x00200000u, swapped);     at += 8; /* SETCIMG, 16-bit, 512 wide */
    cmd(ram, at, 0xFE000000u, 0x00300000u, swapped);     at += 8; /* SETZIMG */
    cmd(ram, at, 0x05000000u, 0x00000204u, swapped);     at += 8; /* TRI1 (0,1,2) */
    cmd(ram, at, 0xF6000000u, 0x00100000u, swapped);     at += 8; /* FILLRECT 0,0..16,16 */
    cmd(ram, at, 0xE4000000u, 0x00200000u, swapped);     at += 8; /* TEXRECT 0,0..32,32 */
    cmd(ram, at, 0xDF000000u, 0u, swapped);              at += 8; /* ENDDL */
}

int main(void)
{
    BtFrameDesc desc;
    BtFrameStats st;
    int rc;

    build(0);
    memset(&desc, 0, sizeof desc);
    desc.rdram = ram;
    desc.rdramSize = sizeof ram;
    desc.wordSwapped = 0;
    desc.width = 320;
    desc.height = 240;
    check(bt_frame_init(&desc) == 0, "bt_frame_init");

    memset(&st, 0, sizeof st);
    rc = bt_frame_draw_task(0x80000080u, &st);
    check(rc == 0, "bt_frame_draw_task succeeds");
    check(st.tasks == 1, "one task");
    check(st.tris == 1, "one triangle");
    check(st.fillrects == 1, "one fillrect");
    check(st.texrects == 1, "one texrect");
    check(st.targetBinds == 1, "one target bind (SETCIMG)");
    check(st.unknownOps == 0, "no unknown opcodes");
    check(st.errors == 0, "no errors");
    check(st.commands == 7, "seven commands");

    bt_frame_end_frame();
    bt_frame_shutdown();

    /* Word-swapped image gives the same counts. */
    build(1);
    memset(&desc, 0, sizeof desc);
    desc.rdram = ram;
    desc.rdramSize = sizeof ram;
    desc.wordSwapped = 1;
    desc.width = 320;
    desc.height = 240;
    check(bt_frame_init(&desc) == 0, "bt_frame_init word-swapped");
    memset(&st, 0, sizeof st);
    rc = bt_frame_draw_task(0x80000080u, &st);
    check(rc == 0, "word-swapped task succeeds");
    check(st.tris == 1 && st.fillrects == 1 && st.texrects == 1 &&
          st.targetBinds == 1, "word-swapped counts equal");
    bt_frame_shutdown();

    /* An unknown opcode is counted and the run continues. */
    build(0);
    w32(ram, 128, 0xE0000000u, 0);   /* an opcode the decoder does not handle */
    memset(&desc, 0, sizeof desc);
    desc.rdram = ram;
    desc.rdramSize = sizeof ram;
    desc.width = 320;
    desc.height = 240;
    check(bt_frame_init(&desc) == 0, "bt_frame_init unknown-op list");
    memset(&st, 0, sizeof st);
    rc = bt_frame_draw_task(0x80000080u, &st);
    check(rc == 0 && st.unknownOps == 1, "unknown opcode counted");
    bt_frame_shutdown();

    if (failures) {
        fprintf(stderr, "%d tests failed\n", failures);
        return 1;
    }
    puts("test_frame: all checks passed");
    return 0;
}
