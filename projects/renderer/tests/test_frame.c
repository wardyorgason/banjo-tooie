/* test_frame: bt_frame_draw_task on a synthetic display list (task A2).
 *
 * The list has one triangle, one FILLRECT, one TEXRECT, one SETCIMG and one
 * SETZIMG. The stats must count each of them. Also runs the same list from a
 * word-swapped image and gets the same counts.
 */
#include "bt_frame.h"
#include "frame_internal.h"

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
    cmd(ram, at, 0xFF100000u, 0x003DE240u, swapped);     at += 8; /* SETCIMG, 16-bit, 512 wide */
    cmd(ram, at, 0xFE000000u, 0x00300000u, swapped);     at += 8; /* SETZIMG */
    cmd(ram, at, 0x05000000u, 0x00000204u, swapped);     at += 8; /* TRI1 (0,1,2) */
    /* FILLRECT (0,0)-(16,16): the 10-bit fields are PIXELS, not 10.2
     * (gbi.h:4320-4327, gDPFillRectangle stores lrx unshifted). */
    cmd(ram, at, 0xF6040040u, 0x00000000u, swapped);     at += 8;
    cmd(ram, at, 0xE4000000u, 0x00200000u, swapped);     at += 8; /* TEXRECT 0,0..32,32 */
    cmd(ram, at, 0xE1000000u, 0x00000000u, swapped);     at += 8; /* RDPHALF_1 */
    cmd(ram, at, 0xF1000000u, 0x00000000u, swapped);     at += 8; /* RDPHALF_2 */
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
    check(st.commands == 7, "seven fetched commands; TEXRECT halfwords are skipped");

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

    {
        FrameCtx f;
        int x, y, w, h;
        GbiState st;
        memset(&f, 0, sizeof f);
        f.width = 320; f.height = 240;
        memset(&st, 0, sizeof st);
        st.othermodeH = 3u << 20;
        check(frame_rdp_rect_bounds(&f, 4, 8, 20, 24, 1, &x, &y, &w, &h) &&
              x == 4 && y == 8 && w == 17 && h == 17,
              "fill/copy bounds include lower-right edge");
        st.othermodeH = 1u << 20;
        check(frame_rdp_rect_bounds(&f, 4, 8, 20, 24, 0, &x, &y, &w, &h) &&
              x == 4 && y == 8 && w == 16 && h == 16,
              "1/2-cycle bounds exclude lower-right edge");
        frame_rdp_scissor(&f, 8, 8, 32, 32);
        check(frame_rdp_rect_bounds(&f, 0, 0, 80, 80, 0, &x, &y, &w, &h) &&
              x == 2 && y == 2 && w == 6 && h == 6,
              "scissor clips rectangle bounds");
        check(!frame_rdp_rect_bounds(&f, 0, 0, 1, 1, 0, &x, &y, &w, &h),
              "rectangle outside scissor has empty bounds");
        check(!frame_rdp_rect_bounds(&f, 40, 40, 20, 20, 0, &x, &y, &w, &h),
              "inverted rectangle has empty bounds");
    }

    /* DEC-86: an 8-bit colour image read back writes exactly width*rows bytes,
     * one per pixel, the R channel (GLideN64 _RGBAtoR8: the byte unchanged). */
    {
        static uint8_t copy[4096];
        uint8_t rgba[8 * 4 * 4];
        FrameCtx f;
        int x, y, changed = 0, bad = 0, ok;

        memset(copy, 0xFF, sizeof copy);
        for (y = 0; y < 4; y++) for (x = 0; x < 8; x++) {
            uint8_t *p = rgba + ((size_t)y * 8 + x) * 4u;
            p[0] = (uint8_t)(y * 8 + x);   /* R varies per pixel */
            p[1] = 0x55;
            p[2] = 0xAA;
            p[3] = 0xFF;
        }
        memset(&f, 0, sizeof f);
        f.rdramCopy = copy;
        f.mem.ram = copy;
        f.mem.ramBase = 0x80000000u;
        f.mem.ramSize = sizeof copy;
        f.mem.wordSwapped = 0;
        frame_rdp_write_rgba(&f, 0x00000100u, 8, 4, rgba, 1);
        for (y = 0; y < (int)sizeof copy; y++) {
            if (copy[y] != 0xFF) {
                changed++;
                if (y < 0x100 || y >= 0x100 + 32 || copy[y] != (uint8_t)(y - 0x100)) {
                    bad++;
                }
            }
        }
        check(changed == 32, "8-bit readback writes exactly width*rows bytes");
        check(bad == 0 && changed == 32, "8-bit bytes are the R channel at pixel i");
        /* 16-bit stays 2 bytes/pixel: same call with siz=2 writes 64 bytes. */
        memset(copy, 0xFF, sizeof copy);
        frame_rdp_write_rgba(&f, 0x00000100u, 8, 4, rgba, 2);
        ok = 1;
        for (y = 0x100; y < 0x100 + 64; y++) {
            if (copy[y] == 0xFF) ok = 0;
        }
        check(ok, "16-bit readback still writes 2 bytes per pixel");
    }

    /* DEC-86 edge case: a readback whose range crosses the end of RDRAM writes
     * nothing at or past ramSize (a guard region past ramSize stays intact). */
    {
        static uint8_t copy[512];
        uint8_t rgba[16 * 10 * 4];
        FrameCtx f;
        int i, past = 0;

        memset(copy, 0xAB, sizeof copy);
        memset(rgba, 0x77, sizeof rgba);
        memset(&f, 0, sizeof f);
        f.rdramCopy = copy;
        f.mem.ram = copy;
        f.mem.ramBase = 0x80000000u;
        f.mem.ramSize = 100;      /* the image (32 + 160 bytes) crosses it */
        f.mem.wordSwapped = 0;
        frame_rdp_write_rgba(&f, 0x00000020u, 16, 10, rgba, 1);
        for (i = 100; i < (int)sizeof copy; i++) {
            if (copy[i] != 0xAB) past++;
        }
        check(past == 0, "no write past ramSize when the readback crosses it");
        check(copy[32] == 0x77 && copy[99] == 0x77,
              "bytes before ramSize are written");
    }

    /* DEC-95: a FILLRECT (0,0)-(303,227) covers the whole 304x228 frame. Its
     * 10-bit fields are pixels (gbi.h:4320-4327), so the old >>2 shrank it to
     * 76x57 and the frame was never cleared. */
    {
        FrameCtx f;
        GbiState st;
        int x, y, w, h;

        memset(&f, 0, sizeof f);
        f.width = 304;
        f.height = 228;
        memset(&st, 0, sizeof st);
        st.othermodeH = 3u << 20;        /* G_CYC_FILL: the last edge counts */
        check(frame_rdp_rect_bounds(&f, 0, 0, 303, 227, 1, &x, &y, &w, &h) &&
              x == 0 && y == 0 && w == 304 && h == 228,
              "DEC-95 FILLRECT (0,0)-(303,227) covers all 304x228");
        /* The 10-bit FILLRECT word from the title screen, decoded by hand. */
        {
            uint32_t w0 = 0xF6000000u | (303u << 14) | (227u << 2);
            int ulx = (int)((0u >> 14) & 0x3ff), uly = (int)((0u >> 2) & 0x3ff);
            int lrx = (int)((w0 >> 14) & 0x3ff), lry = (int)((w0 >> 2) & 0x3ff);

            check(ulx == 0 && uly == 0 && lrx == 303 && lry == 227,
                  "DEC-95 FILLRECT word decodes to pixel coordinates");
            check(frame_rdp_rect_bounds(&f, ulx, uly, lrx, lry, 1, &x, &y, &w, &h) &&
                  w == 304 && h == 228,
                  "DEC-95 decoded word covers the frame");
        }

        /* The fill word is a texel in the image format, expanded like
         * GLideN64 gDPGetFillColor (gDP.cpp:268-282). */
        {
            uint8_t c[4];

            frame_rdp_fill_color(0x00010001u, 2, c);   /* black 5551 */
            check(c[0] == 0 && c[1] == 0 && c[2] == 0 && c[3] == 255,
                  "DEC-95 black 5551 clear expands to opaque black");
            frame_rdp_fill_color(0xF801F801u, 2, c);   /* red 5551 */
            check(c[0] == 255 && c[1] == 0 && c[2] == 0 && c[3] == 255,
                  "DEC-95 5551 fill word expands to opaque red");
            frame_rdp_fill_color(0xFFFFFFFFu, 2, c);
            check(c[0] == 255 && c[1] == 255 && c[2] == 255 && c[3] == 255,
                  "DEC-95 white 5551 clear expands to opaque white");
            frame_rdp_fill_color(0x00010001u, 1, c);   /* 8-bit image: same 5551 */
            check(c[3] == 255, "DEC-95 8-bit image also expands 5551");
            frame_rdp_fill_color(0x10203040u, 3, c);   /* 32-bit: RGBA8 bytes */
            check(c[0] == 0x10 && c[1] == 0x20 && c[2] == 0x30 && c[3] == 0x40,
                  "DEC-95 32-bit fill word is RGBA8");
        }
    }

    if (failures) {
        fprintf(stderr, "%d tests failed\n", failures);
        return 1;
    }
    puts("test_frame: all checks passed");
    return 0;
}
