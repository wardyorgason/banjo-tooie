/* Phase C: a BTMESH file made drawable (one GPU mesh, one material per record). C99. */
#ifndef BTREND_BTMESH_RESIDENT_H
#define BTREND_BTMESH_RESIDENT_H

#include <stddef.h>
#include <stdint.h>

#include "bt_gfx.h"
#include "btmesh.h"
#include "material.h"

typedef struct {
    uint32_t assetId;
    BtMesh mesh;              /* submesh g = material record g */
    BtMaterialDesc *mats;     /* materialCount entries, owned */
    int *groupTri;            /* triangles per submesh, owned */
    int materialCount;
} BtMeshResident;

/* Builds r from file. Textures decode from the file's embedded source asset
 * through cache. Returns 0; 1 when the file has no triangles (r->mesh.id==0,
 * nothing allocated); -1 with a message in err. Optional hooks for the
 * viewer's debug dumps may be NULL. */
int btmesh_resident_build(const BtMeshFile *file, BtTexCache *cache, BtMeshResident *r,
                          void (*onKey)(void *u, int g, const BtMatKey *k, int tris),
                          void (*onVert)(void *u, int g, int j, const BtVertex *v),
                          void *u, char *err, size_t errlen);
void btmesh_resident_free(BtMeshResident *r);   /* destroys the mesh, frees arrays */

#endif /* BTREND_BTMESH_RESIDENT_H */
