/* Versioned, little-endian offline mesh format. C99. */
#ifndef BTREND_BTMESH_H
#define BTREND_BTMESH_H

#include <stddef.h>
#include <stdint.h>

#define BTMESH_VERSION 3u
#define BTMESH_MAGIC "BTMESH\0\0"

typedef struct {
    int16_t position[3];
    float uv[2];                 /* normalised tile coordinates */
    uint8_t rgbaOrNormal[4];
    uint16_t matrixIndex;        /* G_VTX load-time matrix; not animated yet */
} BtMeshFileVertex;

typedef struct {
    uint32_t firstIndex;
    uint32_t indexCount;
    uint32_t combine[2];
    uint32_t othermodeH;
    uint32_t othermodeL;
    uint32_t geometryMode;
    uint64_t textureKey;         /* reserved for bt_texkey; zero until DEC-88 */
    uint8_t wrapS;
    uint8_t wrapT;
    uint8_t renderClass;
    uint8_t flags;
    uint8_t fmt, siz, palette, tlutMode, fallbackTile, cms, cmt, texOn;
    uint32_t texAddr, tlutAddr;
    uint16_t tlutCount;
    uint16_t uls, ult, lrs, lrt;
    uint16_t texScaleS, texScaleT;
    uint8_t prim[4], env[4], blend[4];
    int32_t texAddrRaw, tlutAddrRaw;
    uint8_t texScaleSHi, texScaleTHi;
    uint32_t texScaleS32, texScaleT32;
} BtMeshFileMaterial;

/* One display list's run of submeshes (materials), sorted by dlIndex. */
typedef struct {
    int32_t dlIndex;
    uint32_t firstSubmesh;
    uint32_t submeshCount;
} BtMeshDlEntry;

typedef struct {
    uint32_t assetId;
    uint32_t vertexCount;
    uint32_t indexCount;
    uint32_t materialCount;
    uint32_t geoDataSize;
    uint32_t geoOffset;
    uint32_t dlCount;           /* entries in dls; 0 when version 2 or no table */
    BtMeshFileVertex *vertices;
    uint32_t *indices;
    BtMeshFileMaterial *materials;
    uint8_t *geoData;
    BtMeshDlEntry *dls;
} BtMeshFile;

/* Owns every allocated array in mesh; safe on a zero-initialised object. */
void btmesh_free(BtMeshFile *mesh);
/* Read/write complete files. Loader validates magic, version, bounds and indices. */
int btmesh_load(const char *path, BtMeshFile *mesh, char *err, size_t errlen);
int btmesh_write(const char *path, const BtMeshFile *mesh, char *err, size_t errlen);

/* Phase C: the submeshes of one display-list index (BTMESH version 3).
 * Returns 1 and sets *firstSubmesh and *count when found; 0 when the file
 * has no table or no entry for dlIndex. */
int btmesh_dl_range(const BtMeshFile *m, int dlIndex, int *firstSubmesh, int *count);

#endif
