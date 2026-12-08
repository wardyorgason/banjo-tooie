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
#include <stdlib.h>
#include <math.h>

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

/* DEC-129: the viewer draws in display-list order. 1893's crate front is a
 * wall (group 0), a ghost decal over it (group 1) and slats coplanar with the
 * wall (group 0 again, after the decal). Drawn by material pass the slats
 * merged into the wall's draw and the decal landed last; in display-list
 * order the wall, the decal and the slats are three draws, in that order. */
static void test_draw_runs(void)
{
    const int group[7] = { 0, 0, 1, 0, 2, 2, 0 };
    int first[8], g[7];
    int n;

    n = vs_draw_runs(group, 7, first, g, 7);
    check(n == 5, "7 triangles in 5 runs of one group");
    check(n == 5 && first[0] == 0 && g[0] == 0 && first[1] == 2 && g[1] == 1 &&
              first[2] == 3 && g[2] == 0 && first[3] == 4 && g[3] == 2 &&
              first[4] == 6 && g[4] == 0 && first[5] == 7,
          "runs keep display-list order (group 0 drawn again after the decal)");
    check(vs_draw_runs(group, 7, first, g, 4) == -1,
          "too many runs for the buffer is refused");
    check(vs_draw_runs(group, 0, first, g, 0) == 0 && first[0] == 0,
          "no triangles, no runs");

    /* A later run is drawn nearer, so the slats (run 2) cover the wall
     * (run 0) they are coplanar with; the shift stays small. */
    check(vs_run_depth_bias(0.0f, 5) == 0.0f, "level 0 is not shifted");
    check(vs_run_depth_bias(2.0f, 5) < vs_run_depth_bias(1.0f, 5) &&
              vs_run_depth_bias(1.0f, 5) < 0.0f,
          "a higher level is nearer");
    check(vs_run_depth_bias(1.0f, 5) == -VS_RUN_DEPTH_STEP,
          "one step per level for a small model");
    check(vs_run_depth_bias(99999.0f, 100000) >= -VS_RUN_DEPTH_MAX &&
              vs_run_depth_bias(99999.0f, 100000) <
                  vs_run_depth_bias(99998.0f, 100000),
          "many runs: total shift capped, order kept");

    /* The rule: othermode L's ZMODE (bits 10-11), and for ZMODE_OPA whether
     * the material was drawn before (1893's slats) or not (2466's overlay). */
    check(vs_run_rule(0x0C192078u, 1) == VS_RUN_NEARER,
          "ZMODE_OPA, material drawn again: nearer (1893 slats)");
    check(vs_run_rule(0x0C192078u, 0) == VS_RUN_BEHIND,
          "ZMODE_OPA, a material's first run: behind (2466 overlay)");
    check(vs_run_rule(0x0C1849D8u, 1) == VS_RUN_BEHIND, "ZMODE_XLU: behind");
    check(vs_run_rule(0x0C184DD8u, 0) == VS_RUN_SAME, "ZMODE_DEC: same level");

    /* Levels: run 0 the wall quad, run 1 the same quad again (a variant,
     * corners in another order), run 2 a slat coplanar with the wall (OPA),
     * run 3 a translucent sheet coplanar with it (XLU), run 4 another
     * opaque slat. */
    {
        const int16_t pos[10 * 9] = {
            -240, 0, 200,  240, 0, 200,  -240, 300, 200,
            -240, 300, 200,  240, 0, 200,  240, 300, 200,
            240, 0, 200,  -240, 300, 200,  -240, 0, 200,
            240, 300, 200,  -240, 300, 200,  240, 0, 200,
            -106, 0, 200,  -10, 0, 200,  -106, 300, 200,
            -106, 300, 200,  -10, 0, 200,  -10, 300, 200,
            -200, 0, 200,  200, 0, 200,  -200, 100, 200,
            -200, 100, 200,  200, 0, 200,  200, 100, 200,
            10, 0, 200,  106, 0, 200,  10, 300, 200,
            10, 300, 200,  106, 0, 200,  106, 300, 200,
        };
        const int rf[6] = { 0, 2, 4, 6, 8, 10 };
        const int rule[5] = { VS_RUN_NEARER, VS_RUN_NEARER, VS_RUN_NEARER,
                              VS_RUN_BEHIND, VS_RUN_NEARER };
        float level[5] = { -1, -1, -1, -1, -1 };

        check(vs_run_levels(pos, rf, rule, 5, level) == 0, "levels computed");
        check(level[0] == 0.0f && level[1] == 0.0f,
              "a run repeating earlier faces keeps their level (first draw wins)");
        check(level[2] > level[0],
              "an opaque coplanar face drawn later is nearer (1893 slats)");
        check(level[3] < level[2] && level[3] > level[0],
              "a translucent face drawn later stays behind the top level");
        check(level[4] > level[2], "the next opaque face is nearer again");
    }
}

/* DEC-129: texgen st follow the viewer's camera. A normal pointing at the
 * camera is (0,0,1) in eye space whatever the orbit angle, so with the LookAt
 * axes along eye x and y it must map to the centre of the environment map,
 * st = (16384, 16384), at every angle; a normal along the camera's up maps to
 * the top. Before the fix the st ignored the view (computed in object space),
 * so they moved with the angle instead. The view is built as bt_view's
 * look-at builds it (column-major, eye on dir). */
static void look_at_dir(float az, float el, float v[16])
{
    float d[3], s[3], u[3], len;

    az *= 3.14159265f / 180.0f;
    el *= 3.14159265f / 180.0f;
    d[0] = cosf(el) * cosf(az); d[1] = sinf(el); d[2] = cosf(el) * sinf(az);
    /* f = -d; s = f x up (up = y); u = s x f */
    s[0] = d[2]; s[1] = 0.0f; s[2] = -d[0];
    len = sqrtf(s[0] * s[0] + s[2] * s[2]);
    s[0] /= len; s[2] /= len;
    u[0] = -(s[1] * d[2] - s[2] * d[1]);
    u[1] = -(s[2] * d[0] - s[0] * d[2]);
    u[2] = -(s[0] * d[1] - s[1] * d[0]);
    memset(v, 0, 16 * sizeof(float));
    v[0] = s[0]; v[4] = s[1]; v[8] = s[2];
    v[1] = u[0]; v[5] = u[1]; v[9] = u[2];
    v[2] = d[0]; v[6] = d[1]; v[10] = d[2];
    v[12] = 5.0f; v[13] = -7.0f; v[14] = -900.0f;   /* translation: no effect */
    v[15] = 1.0f;
}

static void test_texgen_view(void)
{
    static const float angles[4][2] = { { 45, 30 }, { 160, -20 }, { -70, 60 }, { 0, 0 } };
    GbiState st;
    int a, okCentre = 1, okUp = 1, oldMoves = 0;

    memset(&st, 0, sizeof(st));
    st.lookatEnable = 1;
    st.lookat[0][0] = 1.0f;   /* S along eye x */
    st.lookat[1][1] = 1.0f;   /* T along eye y */
    for (a = 0; a < 4; a++) {
        float v[16], az = angles[a][0], el = angles[a][1];
        float d[3], up[3];
        GbiVtx gv;
        int16_t out[2], old[2];
        int k;

        look_at_dir(az, el, v);
        az *= 3.14159265f / 180.0f;
        el *= 3.14159265f / 180.0f;
        d[0] = cosf(el) * cosf(az); d[1] = sinf(el); d[2] = cosf(el) * sinf(az);
        up[0] = v[1]; up[1] = v[5]; up[2] = v[9];
        memset(&gv, 0, sizeof(gv));
        for (k = 0; k < 3; k++) gv.rgba[k] = (uint8_t)(int8_t)lrintf(d[k] * 127.0f);
        vs_texgen_view(&st, NULL, v, &gv, out);
        if (abs(out[0] - 16384) > 300 || abs(out[1] - 16384) > 300) okCentre = 0;
        gbi_texgen_st(&st, NULL, &gv, old);
        if (abs(old[0] - 16384) > 300 || abs(old[1] - 16384) > 300) oldMoves++;
        for (k = 0; k < 3; k++) gv.rgba[k] = (uint8_t)(int8_t)lrintf(up[k] * 127.0f);
        vs_texgen_view(&st, NULL, v, &gv, out);
        if (out[1] < 32000 || abs(out[0] - 16384) > 300) okUp = 0;
    }
    check(okCentre, "texgen: a normal facing the camera maps to st centre at 4 angles");
    check(okUp, "texgen: the camera's up maps to the top of the map");
    check(oldMoves >= 3, "texgen: without the view the st moved with the angle (the fault)");

    /* The vertex's modelview applies under the view: with an identity view
     * and a model matrix A turning object -z into eye +x (the decoder keeps
     * A[i][j] at m[i*4+j]; a 90-degree turn about y), the normal (0,0,-1)
     * lies along the S axis: S at the top, T centred. The transposed matrix
     * would put it at the bottom. */
    {
        float ident[16] = { 1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1 };
        float m[16] = { 0,0,-1,0, 0,1,0,0, 1,0,0,0, 0,0,0,1 };
        GbiVtx gv;
        int16_t out[2];

        memset(&gv, 0, sizeof(gv));
        gv.rgba[2] = (uint8_t)(int8_t)-127;
        vs_texgen_view(&st, m, ident, &gv, out);
        check(out[0] > 32000 && abs(out[1] - 16384) < 300,
              "texgen: the vertex's modelview is applied under the view");
    }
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
    test_draw_runs();
    test_texgen_view();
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
