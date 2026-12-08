#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "btmesh_resident.h"
#include "gbi_decode.h"
#include "modelbin.h"

#define G_LIGHTING 0x00020000u

static void seterr(char *err, size_t errlen, const char *message)
{
    if (err != NULL && errlen != 0) {
        snprintf(err, errlen, "%s", message);
    }
}

int btmesh_resident_build(const BtMeshFile *file, BtTexCache *cache,
                          BtMeshResident *r,
                          void (*onKey)(void *u, int g, const BtMatKey *k, int tris),
                          void (*onVert)(void *u, int g, int j, const BtVertex *v),
                          void *u, char *err, size_t errlen)
{
    GbiMemory mem;
    BtMatSource source;
    BtVertex *vertices = NULL;
    uint16_t *indices = NULL;
    uint16_t *first = NULL;
    BtMaterial *subMat = NULL;
    int g, k;

    if (r == NULL) {
        seterr(err, errlen, "null resident output");
        return -1;
    }
    memset(r, 0, sizeof(*r));
    if (file == NULL || cache == NULL) {
        seterr(err, errlen, "null BTMESH input or texture cache");
        return -1;
    }
    r->assetId = file->assetId;
    if (file->vertexCount == 0 || file->indexCount == 0 || file->materialCount == 0) {
        return 1;
    }
    if (file->vertices == NULL || file->indices == NULL || file->materials == NULL ||
        file->geoData == NULL || file->geoOffset > file->geoDataSize) {
        seterr(err, errlen, "invalid source asset or mesh arrays in BTMESH");
        return -1;
    }
    {
        MbModel model;
        if (mb_parse(file->geoData, file->geoDataSize, &model, err, errlen) != 0) {
            return -1;
        }

        /* The embedded asset is only a texture-data source. Mesh records provide
         * every position, index and draw material. */
        memset(&mem, 0, sizeof(mem));
        mem.ram = model.asset;
        mem.ramSize = (uint32_t)model.size;
        source.mem = &mem;
        source.segBase = model.texBase;
        source.dataSize = (uint32_t)model.size;
        source.addrMode = BT_MAT_ADDR_SEG2;
    }

    vertices = (BtVertex *)calloc(file->vertexCount ? file->vertexCount : 1, sizeof(*vertices));
    indices = (uint16_t *)calloc(file->indexCount ? file->indexCount : 1, sizeof(*indices));
    first = (uint16_t *)calloc((size_t)file->materialCount + 1, sizeof(*first));
    subMat = (BtMaterial *)calloc(file->materialCount ? file->materialCount : 1, sizeof(*subMat));
    r->mats = (BtMaterialDesc *)calloc(file->materialCount ? file->materialCount : 1, sizeof(*r->mats));
    r->groupTri = (int *)calloc(file->materialCount ? file->materialCount : 1, sizeof(*r->groupTri));
    if (vertices == NULL || indices == NULL || first == NULL || subMat == NULL ||
        r->mats == NULL || r->groupTri == NULL) {
        seterr(err, errlen, "out of memory");
        goto fail;
    }

    for (k = 0; k < (int)file->vertexCount; k++) {
        const BtMeshFileVertex *in = &file->vertices[k];
        BtVertex *v = &vertices[k];
        v->pos[0] = in->position[0];
        v->pos[1] = in->position[1];
        v->pos[2] = in->position[2];
        /* Keep stored vertex alpha, matching the GBI path. */
        memcpy(v->rgbaOrNormal, in->rgbaOrNormal, 4);
    }
    for (k = 0; k < (int)file->indexCount; k++) {
        if (file->indices[k] > 65535) {
            seterr(err, errlen, "mesh index exceeds renderer capacity");
            goto fail;
        }
        indices[k] = (uint16_t)file->indices[k];
    }

    for (g = 0; g < (int)file->materialCount; g++) {
        const BtMeshFileMaterial *m = &file->materials[g];
        BtMatKey key;
        BtTex tex;
        BtTex pal;
        int cutmask = 0;
        int tw = material_texel_dim(m->uls, m->lrs);
        int th = material_texel_dim(m->ult, m->lrt);
        int j;

        memset(&key, 0, sizeof(key));
        key.combine[0] = m->combine[0];
        key.combine[1] = m->combine[1];
        key.omH = m->othermodeH;
        key.omL = m->othermodeL;
        key.geomode = m->geometryMode;
        key.texOn = m->texOn;
        key.fmt = m->fmt;
        key.siz = m->siz;
        key.palette = m->palette;
        key.tlutMode = m->tlutMode;
        key.texAddr = (uint32_t)m->texAddrRaw;
        key.tlutAddr = (uint32_t)m->tlutAddrRaw;
        key.tlutCount = m->tlutCount;
        key.uls = m->uls;
        key.ult = m->ult;
        key.lrs = m->lrs;
        key.lrt = m->lrt;
        key.texScaleS = (int)m->texScaleS32;
        key.texScaleT = (int)m->texScaleT32;
        key.cms = m->cms;
        key.cmt = m->cmt;
        key.fallbackTile = m->fallbackTile;
        memcpy(key.prim, m->prim, 4);
        memcpy(key.env, m->env, 4);
        memcpy(key.blend, m->blend, 4);
        tex = material_get_texture(cache, &source, &key, &pal, &cutmask);
        material_build(&r->mats[g], &key, tex, pal, cutmask);
        r->groupTri[g] = (int)m->indexCount / 3;
        first[g] = (uint16_t)m->firstIndex;
        if (onKey != NULL) {
            onKey(u, g, &key, r->groupTri[g]);
        }
        for (j = 0; j < (int)m->indexCount; j++) {
            uint32_t vi = file->indices[m->firstIndex + (uint32_t)j];
            const BtMeshFileVertex *src = &file->vertices[vi];
            BtVertex *dst = &vertices[vi];
            if (m->geometryMode & G_LIGHTING) {
                dst->rgbaOrNormal[0] = 255;
                dst->rgbaOrNormal[1] = 255;
                dst->rgbaOrNormal[2] = 255;
            }
            dst->uv[0] = (int16_t)(src->uv[0] * 32.0f * tw * 65536.0f /
                                   (m->texScaleS32 ? m->texScaleS32 : 65536));
            dst->uv[1] = (int16_t)(src->uv[1] * 32.0f * th * 65536.0f /
                                   (m->texScaleT32 ? m->texScaleT32 : 65536));
            if (onVert != NULL) {
                onVert(u, g, j, dst);
            }
        }
    }
    first[file->materialCount] = (uint16_t)file->indexCount;
    r->mesh = bt_mesh_create(vertices, (int)file->vertexCount, indices,
                             (int)file->indexCount, first, subMat,
                             (int)file->materialCount);
    if (r->mesh.id == 0) {
        seterr(err, errlen, "mesh creation failed");
        goto fail;
    }
    r->materialCount = (int)file->materialCount;
    free(vertices);
    free(indices);
    free(first);
    free(subMat);
    return 0;

fail:
    free(vertices);
    free(indices);
    free(first);
    free(subMat);
    btmesh_resident_free(r);
    return -1;
}

void btmesh_resident_free(BtMeshResident *r)
{
    if (r == NULL) {
        return;
    }
    if (r->mesh.id != 0) {
        bt_mesh_destroy(r->mesh);
    }
    free(r->mats);
    free(r->groupTri);
    memset(r, 0, sizeof(*r));
}
