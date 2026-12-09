/* Phase C: converted meshes by asset id, loaded from a folder. C99. */
#ifndef BTREND_BTMESH_CACHE_H
#define BTREND_BTMESH_CACHE_H
#include <stdint.h>
#include "btmesh.h"
/* Loads every <assetId>.btm file in dir. Returns the count loaded. */
int btmesh_cache_load_dir(const char *dir);
/* The mesh for assetId, or NULL when there is none. */
const BtMeshFile *btmesh_cache_get(uint32_t assetId);
/* Frees every mesh in the cache. */
void btmesh_cache_clear(void);
/* Phase C test hook: puts a mesh in the cache; the cache owns it. */
int btmesh_cache_put(uint32_t id, BtMeshFile *owned);
#endif