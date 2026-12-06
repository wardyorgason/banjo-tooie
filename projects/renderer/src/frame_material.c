/*
 * frame_material: the material cache (task A5 stub). C99.
 *
 * A5 owns this file: GbiState -> BtMatKey -> cached BtTex and BtMaterialDesc,
 * using src/material.c. In A2 it fills the tile size for UV scaling and
 * returns no material (id 0); A5 adds the cache and the BtMaterial.
 */
#include "frame_internal.h"

#include <string.h>

BtMaterial frame_material_get(FrameCtx *f, const GbiState *st, int texSize[2])
{
    int tile = 0, fallback = 0;

    (void)f;
    texSize[0] = 0;
    texSize[1] = 0;
    if (!st || !st->texOn) {
        return (BtMaterial){ 0 };
    }
    if (!material_resolve_tile(st, &tile, &fallback)) {
        return (BtMaterial){ 0 };
    }
    if (st->texImageAddr[tile] == 0) {
        return (BtMaterial){ 0 };
    }
    texSize[0] = material_texel_dim(st->tile[tile].uls, st->tile[tile].lrs);
    texSize[1] = material_texel_dim(st->tile[tile].ult, st->tile[tile].lrt);
    return (BtMaterial){ 0 };
}
