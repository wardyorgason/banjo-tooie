/* Phase C: btmesh_cache loads <assetId>.btm files from a folder. C99. */
#include "btmesh.h"
#include "btmesh_cache.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef _WIN32
#include <unistd.h>   /* mkdtemp */
#endif

static int failures;
#define CHECK(x, msg) do { if (!(x)) { printf("FAIL %s\n", msg); failures++; } else printf("PASS %s\n", msg); } while (0)

static void write_tiny_mesh(const char *path, uint32_t assetId)
{
    BtMeshFile src;
    char err[128];
    memset(&src, 0, sizeof(src));
    src.assetId = assetId;
    src.vertexCount = 3;
    src.indexCount = 3;
    src.materialCount = 1;
    src.geoDataSize = 3;
    src.vertices = (BtMeshFileVertex *)calloc(3, sizeof(*src.vertices));
    src.indices = (uint32_t *)calloc(3, sizeof(*src.indices));
    src.materials = (BtMeshFileMaterial *)calloc(1, sizeof(*src.materials));
    src.geoData = (uint8_t *)malloc(3);
    if (!src.vertices || !src.indices || !src.materials || !src.geoData) {
        fprintf(stderr, "test_btmesh_cache: allocation failed\n");
        exit(1);
    }
    src.vertices[0].position[0] = -3;
    src.vertices[1].position[1] = 4;
    src.vertices[2].position[2] = 9;
    src.indices[0] = 0; src.indices[1] = 1; src.indices[2] = 2;
    src.materials[0].firstIndex = 0;
    src.materials[0].indexCount = 3;
    src.geoData[0] = 1; src.geoData[1] = 2; src.geoData[2] = 3;
    if (btmesh_write(path, &src, err, sizeof(err)) != 0) {
        fprintf(stderr, "test_btmesh_cache: write %s failed: %s\n", path, err);
        exit(1);
    }
    btmesh_free(&src);
}

int main(void)
{
    const char *envBase = getenv("TMPDIR");
    char tmpl[1024];
    char dir[1024], path7[1024], path12[1024], pathJunk[1024];
    FILE *f;
    const BtMeshFile *m;

    /* Scratch under TMPDIR when set, else the build folder (the cwd) -
     * never /tmp. */
    if (envBase && *envBase)
        snprintf(tmpl, sizeof(tmpl), "%s/btmesh_cacheXXXXXX", envBase);
    else
        snprintf(tmpl, sizeof(tmpl), "btmesh_cacheXXXXXX");
    if (!mkdtemp(tmpl)) {
        printf("FAIL mkdtemp scratch folder\n");
        return 1;
    }
    snprintf(dir, sizeof(dir), "%s", tmpl);
    snprintf(path7, sizeof(path7), "%s/7.btm", dir);
    snprintf(path12, sizeof(path12), "%s/12.btm", dir);
    snprintf(pathJunk, sizeof(pathJunk), "%s/junk.txt", dir);

    write_tiny_mesh(path7, 7);
    write_tiny_mesh(path12, 12);
    f = fopen(pathJunk, "w");
    if (f) { fputs("not a mesh\n", f); fclose(f); }
    CHECK(f != NULL, "create junk.txt decoy");

    CHECK(btmesh_cache_load_dir(dir) == 2, "load_dir returns 2 for two meshes");
    m = btmesh_cache_get(7);
    CHECK(m != NULL && m->assetId == 7, "get(7) returns the id-7 mesh");
    m = btmesh_cache_get(12);
    CHECK(m != NULL && m->assetId == 12, "get(12) returns the id-12 mesh");
    CHECK(btmesh_cache_get(8) == NULL, "get(8) is NULL (junk ignored, no mesh)");
    CHECK(btmesh_cache_get(9000) == NULL, "get(9000) is NULL (out of range)");
    CHECK(btmesh_cache_get(8192) == NULL, "get(8192) is NULL (boundary)");

    btmesh_cache_clear();
    CHECK(btmesh_cache_get(7) == NULL, "after clear get(7) is NULL");
    CHECK(btmesh_cache_get(12) == NULL, "after clear get(12) is NULL");

    CHECK(btmesh_cache_load_dir("/no/such/folder") == 0, "load_dir of missing folder returns 0");
    CHECK(btmesh_cache_load_dir(NULL) == 0, "load_dir(NULL) returns 0");

    remove(path7);
    remove(path12);
    remove(pathJunk);
    rmdir(dir);

    printf("test_btmesh_cache: %d failure(s)\n", failures);
    return failures ? 1 : 0;
}