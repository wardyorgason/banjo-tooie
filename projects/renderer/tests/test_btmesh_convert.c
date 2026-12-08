/*
 * DEC-94: a hand-built display list through the decoder and btmesh_build,
 * written to a file and read back through btmesh_load.
 *
 * The list is the smallest interesting one: G_SETCOMBINE, one G_VTX loading
 * three vertices, one G_TRI1. The check is that the file records one material
 * with the combiner and geometry mode the list set, three vertices with the
 * positions the list loaded, and a three-index range.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "btmesh.h"
#include "btmesh_build.h"
#include "gbi_decode.h"

static uint8_t ram[4096];
static int failures;

#define CHECK(x, msg) do { \
    if (!(x)) { printf("FAIL %s\n", msg); failures++; } \
    else printf("PASS %s\n", msg); \
} while (0)

static void put32(unsigned a, uint32_t x)
{
    ram[a] = (uint8_t)(x >> 24);
    ram[a + 1] = (uint8_t)(x >> 16);
    ram[a + 2] = (uint8_t)(x >> 8);
    ram[a + 3] = (uint8_t)x;
}

static void cmd(unsigned a, uint32_t w0, uint32_t w1)
{
    put32(a, w0);
    put32(a + 4, w1);
}

/* Three vertices, 16 bytes each, at ram[0]: pos, pad, st, rgba. */
static void vtx(unsigned at, int x, int y, int z, int s, int t)
{
    ram[at + 0] = (uint8_t)(x >> 8); ram[at + 1] = (uint8_t)x;
    ram[at + 2] = (uint8_t)(y >> 8); ram[at + 3] = (uint8_t)y;
    ram[at + 4] = (uint8_t)(z >> 8); ram[at + 5] = (uint8_t)z;
    ram[at + 6] = 0; ram[at + 7] = 0;
    ram[at + 8] = (uint8_t)(s >> 8); ram[at + 9] = (uint8_t)s;
    ram[at + 10] = (uint8_t)(t >> 8); ram[at + 11] = (uint8_t)t;
    ram[at + 12] = 0x40; ram[at + 13] = 0x80;
    ram[at + 14] = 0xC0; ram[at + 15] = 0x20;
}

/* Decoded triangles, as the builder wants them. */
static BtMeshTri tris[8];
static GbiState states[8];
static size_t triCount;

static void on_tri(void *user, const GbiVtx v[3], const GbiState *st)
{
    (void)user;
    if (triCount >= sizeof(tris) / sizeof(tris[0])) {
        return;
    }
    memcpy(tris[triCount].v, v, sizeof(tris[triCount].v));
    states[triCount] = *st;
    tris[triCount].state = &states[triCount];
    tris[triCount].dlIndex = 0;
    triCount++;
}

int main(void)
{
    GbiDecoder *dec = gbi_create();
    GbiMemory mem;
    GbiCallbacks cb;
    BtMeshFile built, loaded;
    char err[200];
    const char *path = "btmesh_convert_test.btm";
    const uint8_t source[4] = { 0xDE, 0xAD, 0xBE, 0xEF };
    int r;

    memset(ram, 0, sizeof(ram));
    memset(&built, 0, sizeof(built));
    memset(&loaded, 0, sizeof(loaded));
    memset(&cb, 0, sizeof(cb));
    triCount = 0;
    if (dec == NULL) {
        printf("FAIL create decoder\n");
        return 1;
    }

    vtx(0, 10, 20, 30, 64, 0);
    vtx(16, -10, 20, 30, 0, 64);
    vtx(32, 0, -20, 30, 64, 64);

    cmd(2048, 0xD9000000u, 0x00000400u);      /* gsSPLoadGeometryMode(G_CULL_BACK) */
    cmd(2056, 0xFC129804u, 0x3F15FFFFu);      /* gsDPSetCombine (tex*prim*env) */
    cmd(2064, 0xD7000001u, 0x80008000u);      /* gsSPTexture(1.0, 1.0, 0, tile 0, on) */
    /* A 32x32 tile: SETTIMG gives tile 0 an image, SETTILESIZE gives it bounds
     * 0..124 in 10.2 fixed point, i.e. 32 texels each way. */
    cmd(2072, 0xFD1002FFu, 0x02000000u);      /* gsDPSetTextureImage(RGBA, 16b, 256) */
    cmd(2080, 0xF5100000u, 0x00000000u);      /* gsDPSetTile(RGBA, 16b, tile 0) */
    cmd(2088, 0xF2000000u, 0x0007C07Cu);      /* gsDPSetTileSize(0, 0, 0, 124, 124) */
    cmd(2096, 0x01003006u, 0x00000000u);      /* gsSPVertex(v, 3, 0) */
    cmd(2104, 0x05000204u, 0x00000000u);      /* gsSP1Triangle(0, 1, 2) */
    cmd(2112, 0xDF000000u, 0x00000000u);      /* gsSPEndDisplayList */

    memset(&mem, 0, sizeof(mem));
    mem.ram = ram;
    mem.ramSize = sizeof(ram);
    cb.tri = on_tri;
    gbi_reset(dec);
    r = gbi_run(dec, &mem, 2048, &cb);
    CHECK(r == 0, "hand-built display list decodes");
    CHECK(triCount == 1, "one triangle reached the callback");

    r = btmesh_build(tris, triCount, 42, source, sizeof(source), 2, &built, err, sizeof(err));
    CHECK(r == 0, "btmesh_build accepts the triangle");
    CHECK(built.vertexCount == 3 && built.indexCount == 3, "three vertices and three indices");
    CHECK(built.materialCount == 1, "one material for one state");
    CHECK(built.dlCount == 1 && built.dls[0].dlIndex == 0 &&
          built.dls[0].firstSubmesh == 0 && built.dls[0].submeshCount == 1,
          "one DL table entry covering the one material");
    CHECK(built.materials[0].combine[0] == 0xFC129804u &&
          built.materials[0].combine[1] == 0x3F15FFFFu,
          "material keeps the SETCOMBINE words");
    CHECK(built.materials[0].firstIndex == 0 && built.materials[0].indexCount == 3,
          "material covers indices 0..2");
    CHECK(built.materials[0].geometryMode == 0x00000400u,
          "material keeps the geometry mode");
    CHECK(built.materials[0].texOn == 1 && built.materials[0].lrs == 124 &&
          built.materials[0].lrt == 124 && built.materials[0].fmt == 0 &&
          built.materials[0].siz == 2,
          "material keeps the texture tile and format");
    CHECK(built.materials[0].texAddrRaw == (int32_t)0x02000000u,
          "material keeps the raw texture address");
    CHECK(built.vertices[0].position[0] == 10 && built.vertices[0].position[1] == 20 &&
          built.vertices[0].position[2] == 30 &&
          built.vertices[1].position[0] == -10 && built.vertices[2].position[1] == -20,
          "vertex positions are the ones the list loaded");
    /* st 64 (2 texels) with G_TEXTURE scale 0.5 over a 32-texel tile:
     * 64 * 32768 / (65536 * 32 * 32) = 1/32. */
    CHECK(built.vertices[0].uv[0] == 0.03125f && built.vertices[0].uv[1] == 0.0f &&
          built.vertices[1].uv[0] == 0.0f && built.vertices[1].uv[1] == 0.03125f,
          "UV is normalised per tile (S10.5 / 32 / tile width)");
    CHECK(built.vertices[0].rgbaOrNormal[0] == 0x40 &&
          built.vertices[0].rgbaOrNormal[3] == 0x20,
          "vertex colour is recorded as decoded");
    CHECK(built.indices[0] == 0 && built.indices[1] == 1 && built.indices[2] == 2,
          "indices reference the three vertices in order");
    CHECK(built.geoDataSize == sizeof(source) && built.geoOffset == 2 &&
          memcmp(built.geoData, source, sizeof(source)) == 0,
          "source bytes and geo offset are embedded");

    r = btmesh_write(path, &built, err, sizeof(err));
    CHECK(r == 0, "mesh file writes");
    r = btmesh_load(path, &loaded, err, sizeof(err));
    CHECK(r == 0, "mesh file loads");
    if (r == 0) {
        CHECK(loaded.assetId == 42 && loaded.vertexCount == 3 && loaded.indexCount == 3 &&
              loaded.materialCount == 1, "loaded header matches");
        CHECK(loaded.dlCount == 1 && loaded.dls[0].dlIndex == 0 &&
              loaded.dls[0].firstSubmesh == 0 && loaded.dls[0].submeshCount == 1,
              "loaded DL table matches");
        CHECK(loaded.materials[0].combine[0] == 0xFC129804u &&
              loaded.materials[0].firstIndex == 0 &&
              loaded.materials[0].indexCount == 3,
              "loaded material matches");
        CHECK(loaded.vertices[2].position[1] == -20 &&
              loaded.indices[2] == 2,
              "loaded geometry matches");
    }

    remove(path);
    btmesh_free(&built);
    btmesh_free(&loaded);
    gbi_destroy(dec);
    printf("test_btmesh_convert: %d failure(s)\n", failures);
    return failures ? 1 : 0;
}
