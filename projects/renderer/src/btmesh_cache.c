/* Phase C: converted meshes by asset id, loaded from a folder. C99. */
#include "btmesh_cache.h"

#include <ctype.h>
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BTMESH_CACHE_MAX_ID 8192u

static BtMeshFile *g_mesh[BTMESH_CACHE_MAX_ID];   /* NULL = no mesh for that id */

/* Returns the asset id when name is "<digits>.btm", else -1. Names with
 * leading zeros or an empty digit run are not names (asset ids are written
 * bare by bt_convert). */
static int btmesh_cache_name_id(const char *name)
{
    size_t len, i;
    unsigned long v = 0;
    const char *dot;
    if (!name || !*name) return -1;
    dot = strchr(name, '.');
    if (!dot || strcmp(dot, ".btm") != 0) return -1;
    len = (size_t)(dot - name);
    if (len == 0 || len > 10) return -1;
    for (i = 0; i < len; i++) {
        if (!isdigit((unsigned char)name[i])) return -1;
        v = v * 10u + (unsigned long)(name[i] - '0');
        if (v >= 8192UL) return -1;             /* ids fit below 8192 anyway */
    }
    if (len > 1 && name[0] == '0') return -1;   /* refuse leading zeros */
    return (int)v;
}

int btmesh_cache_load_dir(const char *dir)
{
    DIR *d;
    struct dirent *ent;
    int loaded = 0;

    if (!dir) return 0;
    d = opendir(dir);
    if (!d) return 0;
    while ((ent = readdir(d)) != NULL) {
        int id = btmesh_cache_name_id(ent->d_name);
        BtMeshFile *m;
        char path[1024];
        char err[128];
        if (id < 0) continue;
        snprintf(path, sizeof(path), "%s/%s", dir, ent->d_name);
        m = (BtMeshFile *)calloc(1, sizeof(*m));
        if (!m) continue;
        if (btmesh_load(path, m, err, sizeof(err)) != 0) {
            free(m);                            /* bad file: skip it */
            continue;
        }
        if (g_mesh[id]) {                       /* a later entry replaces it */
            btmesh_free(g_mesh[id]);
            free(g_mesh[id]);
        }
        g_mesh[id] = m;
        loaded++;
    }
    closedir(d);
    return loaded;
}

const BtMeshFile *btmesh_cache_get(uint32_t assetId)
{
    if (assetId >= BTMESH_CACHE_MAX_ID) return NULL;
    return g_mesh[assetId];
}

void btmesh_cache_clear(void)
{
    uint32_t i;
    for (i = 0; i < BTMESH_CACHE_MAX_ID; i++) {
        if (g_mesh[i]) {
            btmesh_free(g_mesh[i]);
            free(g_mesh[i]);
            g_mesh[i] = NULL;
        }
    }
}
/* Phase C test hook: puts a mesh in the cache; the cache owns it. The struct's
 * contents move into the cache and *owned is cleared. Returns 1, or 0 for a
 * NULL mesh, an id of BTMESH_CACHE_MAX_ID or more, or no memory. */
int btmesh_cache_put(uint32_t id, BtMeshFile *owned)
{
    BtMeshFile *m;

    if (!owned || id >= BTMESH_CACHE_MAX_ID) return 0;
    m = (BtMeshFile *)calloc(1, sizeof(*m));
    if (!m) return 0;
    *m = *owned;
    memset(owned, 0, sizeof(*owned));
    if (g_mesh[id]) {
        btmesh_free(g_mesh[id]);
        free(g_mesh[id]);
    }
    g_mesh[id] = m;
    return 1;
}
