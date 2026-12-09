/*
 * btmesh_build: turn decoded display-list triangles into a BTMESH file
 * (DEC-94). C99.
 *
 * The grouping is the viewer's, field for field (tools/bt_view.c group_equal
 * and fill_group): a triangle joins an existing group only when the whole
 * BtMatKey matches, and a draw with no resolvable tile joins any untextured
 * group whatever its combiner. The converter and the tests share this code so
 * the two render paths cannot drift apart.
 */
#ifndef BTREND_BTMESH_BUILD_H
#define BTREND_BTMESH_BUILD_H

#include <stddef.h>
#include <stdint.h>

#include "btmesh.h"
#include "gbi_decode.h"

/* One decoded triangle: the three vertices as the decoder delivered them and
 * the material state in force. `state` is read, not kept. */
typedef struct {
    GbiVtx v[3];
    const GbiState *state;
    int dlIndex;            /* the display-list index the triangle came from; -1 when unknown */
} BtMeshTri;

/* Build a mesh from `triCount` decoded triangles. The vertex stream is one
 * record per triangle corner in group order; each corner's matrixIndex is the
 * decoder's load-time matrix index (skinning is recorded, not animated).
 * `sourceAsset`/`sourceSize` are embedded verbatim as the geo-layout section
 * (v2 keeps the source asset for texture decoding) and `geoOffset` is recorded
 * in the header. On success `out` owns its arrays; release with btmesh_free.
 * Returns 0, or -1 with a message in err. */
int btmesh_build(const BtMeshTri *tris, size_t triCount, uint32_t assetId,
                 const uint8_t *sourceAsset, size_t sourceSize,
                 uint32_t geoOffset, BtMeshFile *out, char *err, size_t errlen);

#endif /* BTREND_BTMESH_BUILD_H */
