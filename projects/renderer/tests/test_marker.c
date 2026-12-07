/* Marker command and record ring tests (renderer phase B0). */
#include "bt_frame.h"
#include "bt_record.h"

#include <stdio.h>
#include <string.h>

#define RAM_SIZE 4096
#define DL_ADDR 0x80000080u

static uint8_t ram[RAM_SIZE];
static int failures;
static int draws[8];
static int drawCount;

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
    p[2] = (uint8_t)(x >> 8); p[3] = (uint8_t)x;
}

static void put32_swapped(uint8_t *p, uint32_t x)
{
    p[0] = (uint8_t)x; p[1] = (uint8_t)(x >> 8);
    p[2] = (uint8_t)(x >> 16); p[3] = (uint8_t)(x >> 24);
}

static void command(unsigned at, uint32_t w0, uint32_t w1, int swapped)
{
    if (swapped) {
        put32_swapped(ram + at, w0);
        put32_swapped(ram + at + 4, w1);
    } else {
        put32_be(ram + at, w0);
        put32_be(ram + at + 4, w1);
    }
}

static void draw_hook(const BtRecord *record)
{
    if (drawCount < (int)(sizeof(draws) / sizeof(draws[0])))
        draws[drawCount] = record->a[0];
    drawCount++;
}

static void setup_frame(int swapped)
{
    BtFrameDesc desc;
    memset(ram, 0, sizeof(ram));
    memset(&desc, 0, sizeof(desc));
    desc.rdram = ram;
    desc.rdramSize = sizeof(ram);
    desc.wordSwapped = swapped;
    desc.width = 320;
    desc.height = 240;
    check(bt_frame_init(&desc) == 0, "bt_frame_init");
}

static BtRecord record_with_id(int id)
{
    BtRecord r;
    memset(&r, 0, sizeof(r));
    r.kind = BT_REC_FILL;
    r.a[0] = id;
    return r;
}

static void test_order_and_bare_noop(void)
{
    BtFrameStats stats;
    BtRecord r;
    uint32_t markers[3];
    int i;

    bt_record_reset();
    drawCount = 0;
    bt_record_set_draw_hook(draw_hook);
    for (i = 0; i < 3; i++) {
        r = record_with_id(10 + i);
        markers[i] = bt_record_push(&r);
        check(markers[i] != 0, "push returns marker");
    }

    setup_frame(0);
    command(128, 0x00000042u, markers[0], 0);
    command(136, 0x00000000u, 0x12345678u, 0); /* bare G_NOOP */
    command(144, 0x00000042u, markers[1], 0);
    command(152, 0x00000042u, markers[2], 0);
    command(160, 0xDF000000u, 0, 0);
    check(bt_frame_draw_task(DL_ADDR, &stats) == 0, "marker list decodes");
    check(drawCount == 3, "three markers draw three records");
    check(draws[0] == 10 && draws[1] == 11 && draws[2] == 12,
          "marker draws preserve display-list order");
    check(bt_record_errors() == 0, "bare G_NOOP causes no error");
    check(stats.unknownOps == 0, "marker list has no unknown opcodes");
    bt_frame_shutdown();

    /* Same marker sequence in recomp's word-swapped RDRAM layout. */
    drawCount = 0;
    setup_frame(1);
    command(128, 0x00000042u, markers[2], 1);
    command(136, 0xDF000000u, 0, 1);
    check(bt_frame_draw_task(DL_ADDR, &stats) == 0, "word-swapped marker list decodes");
    check(drawCount == 1 && draws[0] == 12 && stats.unknownOps == 0,
          "word-swapped marker dispatch");
    bt_frame_shutdown();
}

static void test_invalid_and_overwritten_markers(void)
{
    BtFrameStats stats;
    BtRecord r;
    uint32_t stale;
    uint32_t bad = (1u << 16) | 100000u;
    unsigned i;

    bt_record_reset();
    drawCount = 0;
    bt_record_set_draw_hook(draw_hook);
    r = record_with_id(99);
    stale = bt_record_push(&r);

    setup_frame(0);
    command(128, 0x00000042u, bad, 0);
    command(136, 0xDF000000u, 0, 0);
    check(bt_frame_draw_task(DL_ADDR, &stats) == 0, "out-of-range marker list decodes");
    check(bt_record_errors() == 1 && drawCount == 0,
          "slot 100000 increments one error and draws nothing");
    check(stats.unknownOps == 0, "invalid marker is not an unknown opcode");
    bt_frame_shutdown();

    for (i = 0; i < BT_REC_MAX; i++) {
        r = record_with_id((int)i);
        check(bt_record_push(&r) != 0, "ring push succeeds");
    }
    check(bt_record_count() == BT_REC_MAX, "ring count is capped at capacity");
    check(bt_record_errors() == 1, "ring pushes do not add errors");

    setup_frame(0);
    command(128, 0x00000042u, stale, 0);
    command(136, 0xDF000000u, 0, 0);
    check(bt_frame_draw_task(DL_ADDR, &stats) == 0, "overwritten marker list decodes");
    check(bt_record_errors() == 2 && drawCount == 0,
          "overwritten marker adds one error and draws nothing");
    check(stats.unknownOps == 0, "overwritten marker is not an unknown opcode");
    bt_frame_shutdown();
}

int main(void)
{
    test_order_and_bare_noop();
    test_invalid_and_overwritten_markers();
    if (failures) {
        fprintf(stderr, "%d tests failed\n", failures);
        return 1;
    }
    printf("test_marker: 0 errors, all checks passed\n");
    return 0;
}
