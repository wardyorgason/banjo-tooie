/*
 * modelbin: ModelBin header parser and geo-layout walker (task T7). C99.
 *
 * Layout facts come from docs/notes/geo-layout.md in the decomp repo:
 *   - every geo command starts with an s32 id at +0x0 and an s32 offset to
 *     the next command at +0x4 (relative to this command); 0 ends the chain;
 *   - the walk starts at asset + be32(asset + 0x04);
 *   - child offsets are signed and relative to the command that holds them;
 *   - DL n starts at asset + be32(asset + 0x0C) + 8 + 8*n.
 *
 * The header offsets are those of RENDERER-PLAN.md section 2.2.
 */
#ifndef BTREND_MODELBIN_H
#define BTREND_MODELBIN_H

#include <stdint.h>
#include <stddef.h>

#define MB_MAGIC 0x0000000Bu

/* ModelBin header fields (byte offsets in the asset). */
#define MB_OFF_GEO   0x04
#define MB_OFF_TEX   0x08
#define MB_OFF_FLAGS 0x0A
#define MB_OFF_DL    0x0C
#define MB_OFF_VTX   0x10

typedef struct {
    const uint8_t *asset;   /* the decompressed asset, big-endian */
    size_t size;
    uint32_t geo;           /* geo layout offset */
    uint32_t dl;            /* display-list block offset */
    uint32_t vtx;           /* vertex setup offset */
    uint32_t tex;           /* texture setup offset */
    uint16_t flags;         /* ModelBin+0x0A */
    int32_t dlCount;        /* command count at dl + 0 */
    int32_t texCount;       /* u16 at tex + 4 */
    uint32_t texBase;       /* tex + 8 + texCount*8: segment 2 base */
    /* Added by T7: the decompressed ROM image, for data the asset does not
     * describe (the game's mip-setup template display lists). Optional. */
    const uint8_t *romImage;
    size_t romSize;
} MbModel;

/* Parse the header. Returns 0, or -1 with a message in err. */
int mb_parse(const uint8_t *asset, size_t size, MbModel *m,
             char *err, size_t errlen);

/* Byte offset of DL index n in the asset, or 0 when it is out of range. */
uint32_t mb_dl_offset(const MbModel *m, int index);

/* Visitor: called once for each DL that the walk reaches, in walk order. */
typedef struct {
    void *user;
    void (*dl)(void *user, int index);
    /* Added by T7: geo command 0x10 (mip-setup DL select). `mode` is its s32 at
     * +0x8: 1 selects the DL at template+0x68, 2 the one at template+0
     * (func_800DCEC8). The game emits that DL at this point in the walk. */
    void (*mip)(void *user, int mode);
} MbVisitor;

/* Walk the geo layout. Returns 0, or -1 with a message in err. */
int mb_walk(const MbModel *m, const MbVisitor *v,
            int *visitedCount, char *err, size_t errlen);

/* DEC-129: external textures. When the texture header's flags (u16 at
 * tex + 6) have 0x100, the entries' offset fields are texture asset ids
 * minus MB_EXT_TEX_BASE and the model file holds no texture data: the game
 * (dbtex_entrypoint_0) allocates header + entries + dataSize, copies the
 * header, and loads each asset (offset + 0x1EF6) back to back after the
 * entries; segment 2 points there. Writes up to maxIds ids to ids and returns
 * the entry count, or 0 when the model has no external textures. */
#define MB_EXT_TEX_FLAG 0x0100u
#define MB_EXT_TEX_BASE 0x1EF6
int mb_ext_texture_ids(const MbModel *m, int *ids, int maxIds);

#endif /* BTREND_MODELBIN_H */
