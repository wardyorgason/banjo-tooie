/* test_view_state: DEC-129 -- the model viewer's preamble must leave the RDP
 * in the state the game draws models in.
 *
 * The model display lists never set the texture filter; the game's RDP state
 * cache sets G_TF_BILERP before models draw (1EC0F10.c:149). The viewer's
 * preamble used to leave othermode H's filter field at 0 = G_TF_POINT, so
 * material.c marked every viewer draw point-filtered and models 1724 and 1768
 * showed blocky, nearest-sampled texels.
 *
 * The checks decode the preamble through gbi_decode and read the state the
 * decoder ends with:
 *   1. the texture filter (othermode H bits 12-13) is G_TF_BILERP (2), so
 *      material.c's pointFilter rule (== 0) does not fire;
 *   2. the cycle type (bits 20-21) is still G_CYC_2CYCLE (1);
 *   3. the colours and the default render mode are unchanged.
 */
#include <stdio.h>
#include <stdint.h>
#include <string.h>

#include "gbi_decode.h"
#include "view_state.h"

static int failures;

static void check(int ok, const char *name)
{
    printf("  %-62s %s\n", name, ok ? "ok" : "FAIL");
    if (!ok) {
        failures++;
    }
}

typedef struct {
    GbiState last;
    int seen;
} Probe;

static void on_command(void *user, uint8_t opcode, uint32_t w0, uint32_t w1,
                       const GbiState *st)
{
    Probe *p = (Probe *)user;

    (void)opcode;
    (void)w0;
    (void)w1;
    p->last = *st;
    p->seen++;
}

static uint8_t ram[0x1000];

/* DEC-129: the viewer keeps the vertex alpha (1859's beam tip 0x00, lamp
 * 0x99), lit or not. */
static void test_mesh_vertex(void)
{
    GbiVtx gv;
    BtVertex v;

    memset(&gv, 0, sizeof(gv));
    gv.pos[0] = 43; gv.pos[1] = 25; gv.pos[2] = 74;
    gv.st[0] = 2016; gv.st[1] = 1570;
    gv.rgba[0] = 0xFF; gv.rgba[1] = 0xFF; gv.rgba[2] = 0xFF; gv.rgba[3] = 0x00;
    vs_mesh_vertex(&gv, 0, &v);
    check(v.rgbaOrNormal[3] == 0x00, "an unlit vertex keeps alpha 0x00 (1859 beam tip)");
    check(v.pos[0] == 43 && v.uv[1] == 1570 && v.rgbaOrNormal[0] == 0xFF,
          "position, st and colour are copied");
    gv.rgba[0] = 0x10; gv.rgba[3] = 0x99;
    vs_mesh_vertex(&gv, 1, &v);
    check(v.rgbaOrNormal[3] == 0x99 && v.rgbaOrNormal[0] == 255,
          "a lit vertex is white with its own alpha 0x99");
}

int main(void)
{
    GbiDecoder *dec = gbi_create();
    GbiMemory mem;
    GbiCallbacks cb;
    Probe probe;
    size_t n;

    printf("test_view_state:\n");
    test_mesh_vertex();
    memset(ram, 0, sizeof(ram));
    n = vs_seed_dl(ram + 0x100, 64);
    check(n > 0 && n <= 64, "preamble fits the viewer's 64-byte seed slot");
    check(vs_seed_dl(ram, 8) == 0, "a too-small buffer is refused");

    memset(&mem, 0, sizeof(mem));
    mem.ram = ram;
    mem.ramSize = sizeof(ram);
    memset(&cb, 0, sizeof(cb));
    memset(&probe, 0, sizeof(probe));
    cb.user = &probe;
    cb.command = on_command;
    check(dec != NULL && gbi_run(dec, &mem, 0x100, &cb) == 0,
          "preamble decodes");
    check(probe.seen > 0, "decoder reported the preamble's commands");

    check(((probe.last.othermodeH >> 12) & 3u) == 2u,
          "texture filter is G_TF_BILERP (was G_TF_POINT)");
    check(((probe.last.othermodeH >> 20) & 3u) == 1u,
          "cycle type is G_CYC_2CYCLE");
    check((probe.last.geometryMode & 1u) != 0u,
          "geometry mode has G_ZBUFFER (depth test on, as in the game)");
    check(probe.last.othermodeL == 0x0C192078u,
          "default render mode is the normal z-buffered entry");

    /* DEC-129: the segment-3 render-mode block is copied out of the ROM
     * image at D_8011C830 - VS_ROM_BASE, only when it starts with a 29-bit
     * G_SETOTHERMODE_L. A synthetic image (not game data) stands in. */
    {
        static uint8_t rom[0x1EF6120 + VS_RM_BLOCK_SIZE];
        static uint8_t out[VS_RM_BLOCK_SIZE];
        const size_t off = (size_t)(VS_RM_BLOCK - VS_ROM_BASE);

        check(off == 0x1EF6120u, "render-mode block is at ROM 0x1EF6120");
        memset(rom, 0, sizeof(rom));
        check(vs_render_modes(rom, sizeof(rom), out, sizeof(out)) == 0,
              "a ROM without the block is refused");
        rom[off] = 0xE2; rom[off + 1] = 0x00; rom[off + 2] = 0x00;
        rom[off + 3] = 0x1C;
        rom[off + 0x84] = 0x0C; rom[off + 0x85] = 0x18;
        rom[off + 0x86] = 0x42; rom[off + 0x87] = 0x70;
        check(vs_render_modes(rom, sizeof(rom), out, sizeof(out)) ==
                  VS_RM_BLOCK_SIZE &&
              memcmp(out, rom + off, VS_RM_BLOCK_SIZE) == 0,
              "the block is copied whole");
        check(vs_render_modes(rom, sizeof(rom) - 1, out, sizeof(out)) == 0,
              "a short ROM is refused");
        check(vs_render_modes(rom, sizeof(rom), out, 16) == 0,
              "a small output buffer is refused");
    }

    gbi_destroy(dec);
    if (failures) {
        printf("test_view_state: %d FAILED\n", failures);
        return 1;
    }
    printf("test_view_state: all passed\n");
    return 0;
}
