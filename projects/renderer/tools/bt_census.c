#include "btasset.h"
#include "gbi_decode.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define CENSUS_PATH "/home/ward/source/bt-bench/tmp/render/t5/census.jsonl"
#define SYNTHETIC_RAM (1024u * 1024u)

static const int excluded[30] = {
    1652, 1697, 1727, 1802, 1894, 1975, 1986, 1992, 2006, 2059,
    2072, 2074, 2136, 2164, 2197, 2230, 2236, 2307, 2313, 2317,
    2339, 2389, 2436, 2438, 2456, 2460, 2467, 7475, 7609, 7612
};

typedef struct {
    uint32_t first;
    uint32_t second;
    int model;
} Combiner;

static uint64_t linearOps[256];
static uint64_t linearOps1115[256];
static uint64_t decoderOps[256];
static uint64_t decoderOps1115[256];
static uint64_t linearTriangles;
static uint64_t linearTriangles1115;
static uint64_t decoderTriangles;
static uint64_t decoderTriangles1115;
static uint64_t linearVertices;
static uint64_t linearVertices1115;
static uint64_t decoderVertices;
static uint64_t decoderVertices1115;
static Combiner combiners[128];
static int combinerCount;
static GbiState materialTuples[4096];
static int tupleModels[4096];
static int tupleCount;
static int currentModel;
static int currentIncluded;
static FILE *censusFile;
static int underflowModels;
static int underflowExamples[3];

static uint32_t be32(const uint8_t *p)
{
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) |
           ((uint32_t)p[2] << 8) | p[3];
}

static int16_t be16s(const uint8_t *p)
{
    return (int16_t)(((unsigned)p[0] << 8) | p[1]);
}

static int is_excluded(int id)
{
    int i;
    for (i = 0; i < 30; i++) {
        if (excluded[i] == id) return 1;
    }
    return 0;
}

static int same_tuple(const GbiState *a, const GbiState *b)
{
    return a->combine[0] == b->combine[0] &&
           a->combine[1] == b->combine[1] &&
           a->othermodeH == b->othermodeH &&
           a->othermodeL == b->othermodeL &&
           a->geometryMode == b->geometryMode &&
           a->texOn == b->texOn &&
           a->texTile == b->texTile &&
           a->texLevels == b->texLevels &&
           memcmp(a->tile, b->tile, sizeof a->tile) == 0 &&
           memcmp(a->texImageAddr, b->texImageAddr, sizeof a->texImageAddr) == 0;
}

static void on_triangle(void *user, const GbiVtx vertices[3], const GbiState *state)
{
    int i;
    unsigned tile;
    (void)user;
    (void)vertices;

    decoderTriangles++;
    if (currentIncluded) decoderTriangles1115++;

    for (i = 0; i < combinerCount; i++) {
        if (combiners[i].first == state->combine[0] &&
            combiners[i].second == state->combine[1]) break;
    }
    if (i == combinerCount && combinerCount < 128) {
        combiners[i].first = state->combine[0];
        combiners[i].second = state->combine[1];
        combiners[i].model = currentModel;
        combinerCount++;
    }

    for (i = 0; i < tupleCount; i++) {
        if (same_tuple(&materialTuples[i], state)) break;
    }
    if (i < tupleCount || tupleCount >= 4096) return;
    materialTuples[i] = *state;
    tupleModels[i] = currentModel;
    tupleCount++;
    tile = state->texTile & 7;
    fprintf(censusFile,
            "{\"combine\":[\"%08x\",\"%08x\"],\"othermodeH\":\"%08x\",\"othermodeL\":\"%08x\",\"geometryMode\":\"%08x\",\"tile\":%u,\"textureAddress\":\"%08x\",\"format\":%u,\"size\":%u,\"model\":%d}\n",
            state->combine[0], state->combine[1], state->othermodeH,
            state->othermodeL, state->geometryMode, tile,
            state->texImageAddr[tile], state->tile[tile].fmt,
            state->tile[tile].siz, currentModel);
}

static int count_linear(const uint8_t *asset, size_t size, int32_t dlOffset,
                        int commandCount, int included)
{
    uint64_t end;
    int command;

    if (dlOffset < 0 || commandCount < 0) return -1;
    end = (uint64_t)(uint32_t)dlOffset + 8u + (uint64_t)(unsigned)commandCount * 8u;
    if (end > size) return -1;

    for (command = 0; command < commandCount; command++) {
        const uint8_t *bytes = asset + dlOffset + 8 + (size_t)command * 8;
        uint32_t w0 = be32(bytes);
        unsigned opcode = w0 >> 24;

        linearOps[opcode]++;
        if (included) linearOps1115[opcode]++;
        if (opcode == 0x01) {
            uint64_t count = (w0 >> 12) & 0xff;
            linearVertices += count;
            if (included) linearVertices1115 += count;
        } else if (opcode == 0x05) {
            linearTriangles++;
            if (included) linearTriangles1115++;
        } else if (opcode == 0x06) {
            linearTriangles += 2;
            if (included) linearTriangles1115 += 2;
        } else if (opcode == 0x07) {
            linearTriangles += 2;
            if (included) linearTriangles1115 += 2;
        }
    }
    return 0;
}

static void add_decoder_counts(const GbiDecoder *decoder, int included)
{
    int opcode;
    uint64_t vertices = gbi_vertex_load_count(decoder);

    decoderVertices += vertices;
    if (included) decoderVertices1115 += vertices;
    for (opcode = 0; opcode < 256; opcode++) {
        uint64_t count = gbi_opcode_count(decoder, (uint8_t)opcode);
        decoderOps[opcode] += count;
        if (included) decoderOps1115[opcode] += count;
    }
}

/* Draw one list: gbi_reset, then gbi_run from its first command to its G_ENDDL. */
static int run_one_list(GbiDecoder *decoder, GbiMemory *memory,
                        const GbiCallbacks *callbacks, uint32_t start,
                        int modelId, int included, uint32_t *underflows)
{
    currentModel = modelId;
    currentIncluded = included;
    gbi_reset(decoder);
    if (gbi_run(decoder, memory, start, callbacks) < 0) return -1;
    *underflows += gbi_matrix_underflows(decoder);
    add_decoder_counts(decoder, included);
    return 0;
}

/*
 * The display-list block holds many lists back to back. The first command is a
 * list start, and so is every command right after a G_ENDDL; walk linearly and
 * run the decoder once per list, so every list is drawn exactly once.
 */
static int run_model_lists(GbiDecoder *decoder, GbiMemory *memory,
                           const GbiCallbacks *callbacks, const uint8_t *asset,
                           int32_t dlOffset, int commandCount, int modelId,
                           int included, uint32_t *underflows)
{
    int command;
    int listStart = 0;

    *underflows = 0;
    for (command = 0; command < commandCount; command++) {
        const uint8_t *bytes = asset + dlOffset + 8 + (size_t)command * 8;
        uint32_t w0 = be32(bytes);

        if ((w0 >> 24) != 0xDF) continue;
        if (run_one_list(decoder, memory, callbacks,
                         (uint32_t)(dlOffset + 8 + (size_t)listStart * 8),
                         modelId, included, underflows) < 0) {
            return -1;
        }
        listStart = command + 1;
    }

    if (listStart < commandCount) {
        if (run_one_list(decoder, memory, callbacks,
                         (uint32_t)(dlOffset + 8 + (size_t)listStart * 8),
                         modelId, included, underflows) < 0) {
            return -1;
        }
    }
    return 0;
}

int main(int argc, char **argv)
{
    BtAssetRom *rom;
    GbiDecoder *decoder;
    GbiCallbacks callbacks;
    int id;
    int modelCount = 0;
    int failed = 0;

    if (argc != 2) {
        fprintf(stderr, "usage: bt_census <rom>\n");
        return 2;
    }
    rom = bta_open(argv[1]);
    if (!rom) {
        fprintf(stderr, "cannot open ROM\n");
        return 2;
    }
    (void)system("mkdir -p /home/ward/source/bt-bench/tmp/render/t5");
    censusFile = fopen(CENSUS_PATH, "w");
    if (!censusFile) {
        fprintf(stderr, "cannot write census.jsonl\n");
        bta_close(rom);
        return 2;
    }
    decoder = gbi_create();
    if (!decoder) {
        fclose(censusFile);
        bta_close(rom);
        return 2;
    }
    memset(&callbacks, 0, sizeof callbacks);
    callbacks.tri = on_triangle;

    for (id = 0; id < bta_count(rom); id++) {
        int type;
        int flags;
        int included;
        size_t size = 0;
        uint8_t *asset;
        uint8_t *ram;
        int32_t textureOffset;
        int32_t dlOffset;
        int32_t vertexOffset;
        int16_t textureCount;
        int commandCount;
        GbiMemory memory;
        uint32_t underflows;
        int result;

        if (bta_info(rom, id, &type, &flags, NULL, NULL) != 0 || type != 0) continue;
        asset = bta_load(rom, id, &size);
        if (!asset) continue;
        if (size < 0x20 || be32(asset) != 11) {
            free(asset);
            continue;
        }
        modelCount++;
        included = !is_excluded(id);
        textureOffset = be16s(asset + 8);
        dlOffset = (int32_t)be32(asset + 12);
        vertexOffset = (int32_t)be32(asset + 16);
        if (dlOffset < 0 || (uint64_t)(uint32_t)dlOffset + 8 > size ||
            vertexOffset < 0 || (uint64_t)(uint32_t)vertexOffset + 0x18 > size) {
            failed++;
            free(asset);
            continue;
        }
        commandCount = (int32_t)be32(asset + dlOffset);
        if (commandCount < 0 || commandCount > 100000 ||
            count_linear(asset, size, dlOffset, commandCount, included) != 0) {
            failed++;
            free(asset);
            continue;
        }
        if (size > UINT32_MAX - SYNTHETIC_RAM) {
            failed++;
            free(asset);
            continue;
        }
        ram = (uint8_t *)calloc(1, size + SYNTHETIC_RAM);
        if (!ram) {
            failed++;
            free(asset);
            continue;
        }
        memcpy(ram, asset, size);
        {
            size_t pos;
            for (pos = size; pos + 8 <= size + SYNTHETIC_RAM; pos += 8) {
                ram[pos] = 0xdf;
            }
        }

        memset(&memory, 0, sizeof memory);
        memory.ram = ram;
        memory.ramSize = (uint32_t)(size + SYNTHETIC_RAM);
        memory.segment[1] = (uint32_t)(vertexOffset + 0x18);
        memory.segment[2] = 0;
        if (textureOffset > 0 && (uint64_t)(uint32_t)textureOffset + 8 <= size) {
            textureCount = be16s(asset + textureOffset + 4);
            if (textureCount >= 0 && textureCount < 4096) {
                memory.segment[2] = (uint32_t)(textureOffset + 8 + textureCount * 8);
            }
        }
        /* Material, texture, and cull calls target inert end-of-list stubs. */
        memory.segment[3] = (uint32_t)size;
        memory.segment[6] = (uint32_t)size;
        memory.segment[7] = (uint32_t)size;

        result = run_model_lists(decoder, &memory, &callbacks, asset, dlOffset,
                                 commandCount, id, included, &underflows);
        if (underflows != 0) {
            if (underflowModels < 3) underflowExamples[underflowModels] = id;
            underflowModels++;
        }
        if (result < 0) failed++;
        free(ram);
        free(asset);
    }

    for (id = 0; id < combinerCount; id++) {
        fprintf(censusFile, "{\"combiner\":[\"%08x\",\"%08x\"],\"model\":%d}\n",
                combiners[id].first, combiners[id].second, combiners[id].model);
    }
    fclose(censusFile);
    gbi_destroy(decoder);
    bta_close(rom);

    printf("models=%d failed=%d matrix_underflow_models=%d examples=%d,%d,%d\n",
           modelCount, failed, underflowModels, underflowExamples[0],
           underflowExamples[1], underflowExamples[2]);
    printf("all models: triangles linear=%llu decoder=%llu; vertices linear=%llu decoder=%llu\n",
           (unsigned long long)linearTriangles, (unsigned long long)decoderTriangles,
           (unsigned long long)linearVertices, (unsigned long long)decoderVertices);
    printf("1115 models: triangles linear=%llu decoder=%llu; vertices linear=%llu decoder=%llu\n",
           (unsigned long long)linearTriangles1115, (unsigned long long)decoderTriangles1115,
           (unsigned long long)linearVertices1115, (unsigned long long)decoderVertices1115);
    puts("all-model opcode counts linear/decoder:");
    for (id = 0; id < 256; id++) {
        if (linearOps[id] || decoderOps[id]) {
            printf("opcode_%02X=%llu/%llu%s", id,
                   (unsigned long long)linearOps[id],
                   (unsigned long long)decoderOps[id],
                   (id % 4 == 3) ? "\n" : " ");
        }
    }
    puts("");
    puts("1115-model opcode counts linear/decoder:");
    for (id = 0; id < 256; id++) {
        if (linearOps1115[id] || decoderOps1115[id]) {
            printf("opcode_%02X=%llu/%llu%s", id,
                   (unsigned long long)linearOps1115[id],
                   (unsigned long long)decoderOps1115[id],
                   (id % 4 == 3) ? "\n" : " ");
        }
    }
    puts("");
    puts("note: opcode_DF is higher in the decoder because every G_DL call into the");
    puts("      segment 3/6/7 stubs runs one extra G_ENDDL, which the block scan cannot see");
    printf("distinct combiners=%d (census file: %s)\n", combinerCount, CENSUS_PATH);
    puts("note: the 00000000/00000000 pair comes from lists with no G_SETCOMBINE of");
    puts("      their own (state is reset per list); model blocks contain only the 8 plan combiners");
    for (id = 0; id < combinerCount; id++) {
        printf("combiner %08x %08x model=%d\n", combiners[id].first,
               combiners[id].second, combiners[id].model);
    }
    return failed ? 1 : 0;
}
