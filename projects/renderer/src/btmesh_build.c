/* btmesh_build: decoded triangles to a BTMESH file (see btmesh_build.h). */
#include "btmesh_build.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "material.h"

static void seterr(char *e, size_t n, const char *s)
{
    if (e && n) {
        snprintf(e, n, "%s", s);
    }
}

/* The viewer's group_equal (tools/bt_view.c). A draw with no usable tile
 * matches any group whose key is untextured, whatever its combiner or
 * geometry mode; that is what the gbi path draws, so the file must group the
 * same way or the two paths diverge. */
static int key_eq(const BtMatKey *g, const GbiState *st)
{
    int tile, src, fb;

    if (!material_resolve_tile(st, &tile, &src, &fb)) {
        return g->texOn == 0;
    }
    return g->combine[0] == st->combine[0] &&
           g->combine[1] == st->combine[1] &&
           g->omH == st->othermodeH &&
           g->omL == st->othermodeL &&
           g->geomode == st->geometryMode &&
           g->texOn == st->texOn &&
           g->tile == tile &&
           g->fallbackTile == fb &&
           g->fmt == st->tile[src].fmt &&
           g->siz == st->tile[src].siz &&
           g->palette == st->tile[src].palette &&
           g->texAddr == st->texImageAddr[src] &&
           g->tlutAddr == st->tlutAddr &&
           g->tlutCount == st->tlutCount &&
           g->tlutMode == (int)((st->othermodeH >> 14) & 3) &&
           g->uls == st->tile[tile].uls &&
           g->ult == st->tile[tile].ult &&
           g->lrs == st->tile[tile].lrs &&
           g->lrt == st->tile[tile].lrt &&
           g->cms == st->tile[tile].cms &&
           g->cmt == st->tile[tile].cmt &&
           g->texScaleS == st->texScaleS &&
           g->texScaleT == st->texScaleT &&
           memcmp(g->prim, st->prim, 4) == 0 &&
           memcmp(g->env, st->env, 4) == 0 &&
           memcmp(g->blend, st->blend, 4) == 0;
}

/* The viewer's fill_group (tools/bt_view.c). Also records the resolved
 * addresses the file stores so the render path can decode the same texture. */
static void fill_key(BtMatKey *k, uint32_t *texPhys, uint32_t *tlutPhys,
                     const GbiState *st)
{
    int tile, src, fb;
    int ok = material_resolve_tile(st, &tile, &src, &fb);

    memset(k, 0, sizeof(*k));
    k->combine[0] = st->combine[0];
    k->combine[1] = st->combine[1];
    k->omH = st->othermodeH;
    k->omL = st->othermodeL;
    k->geomode = st->geometryMode;
    k->texOn = st->texOn;
    k->tile = tile;
    k->fallbackTile = fb;
    k->texScaleS = st->texScaleS;
    k->texScaleT = st->texScaleT;
    if (ok) {
        k->fmt = st->tile[src].fmt;
        k->siz = st->tile[src].siz;
        k->palette = st->tile[src].palette;
        k->texAddr = st->texImageAddr[src];
        k->uls = st->tile[tile].uls;
        k->ult = st->tile[tile].ult;
        k->lrs = st->tile[tile].lrs;
        k->lrt = st->tile[tile].lrt;
        k->cms = st->tile[tile].cms;
        k->cmt = st->tile[tile].cmt;
    } else {
        k->texOn = 0;   /* no usable tile: draw untextured */
    }
    k->tlutAddr = st->tlutAddr;
    k->tlutCount = st->tlutCount;
    k->tlutMode = (int)((st->othermodeH >> 14) & 3);
    k->primDepth = st->primDepth;
    memcpy(k->prim, st->prim, 4);
    memcpy(k->env, st->env, 4);
    memcpy(k->blend, st->blend, 4);
    *texPhys = ok ? st->texImagePhys[src] : 0;
    *tlutPhys = st->tlutPhys;
}

typedef struct {
    BtMatKey key;
    int dlIndex;
    uint32_t texPhys, tlutPhys;
    uint32_t first, count;
} BuildGroup;

int btmesh_build(const BtMeshTri *tris, size_t triCount, uint32_t assetId,
                 const uint8_t *sourceAsset, size_t sourceSize,
                 uint32_t geoOffset, BtMeshFile *out, char *err, size_t errlen)
{
    BuildGroup *groups = NULL;
    int *groupOf = NULL;
    size_t ng = 0, i, g;
    uint32_t at = 0;

    if (out == NULL) {
        seterr(err, errlen, "invalid argument");
        return -1;
    }
    memset(out, 0, sizeof(*out));
    groups = (BuildGroup *)calloc(triCount ? triCount : 1, sizeof(*groups));
    groupOf = (int *)calloc(triCount ? triCount : 1, sizeof(*groupOf));
    if (groups == NULL || groupOf == NULL) {
        seterr(err, errlen, "out of memory");
        free(groups);
        free(groupOf);
        return -1;
    }

    for (i = 0; i < triCount; i++) {
        const GbiState *st = tris[i].state;
        if (st == NULL) {
            seterr(err, errlen, "triangle without state");
            goto fail;
        }
        for (g = 0; g < ng; g++) {
            if (groups[g].dlIndex == tris[i].dlIndex && key_eq(&groups[g].key, st)) {
                break;
            }
        }
        if (g == ng) {
            fill_key(&groups[g].key, &groups[g].texPhys, &groups[g].tlutPhys, st);
            groups[g].dlIndex = tris[i].dlIndex;
            groups[g].first = (uint32_t)(i * 3);
            ng++;
        }
        groups[g].count += 3;
        groupOf[i] = (int)g;
    }

    out->assetId = assetId;
    out->vertexCount = (uint32_t)(triCount * 3);
    out->indexCount = out->vertexCount;
    out->materialCount = (uint32_t)ng;
    out->geoOffset = geoOffset;
    out->geoDataSize = (uint32_t)sourceSize;
    out->vertices = (BtMeshFileVertex *)calloc(out->vertexCount ? out->vertexCount : 1,
                                               sizeof(*out->vertices));
    out->indices = (uint32_t *)calloc(out->indexCount ? out->indexCount : 1,
                                      sizeof(*out->indices));
    out->materials = (BtMeshFileMaterial *)calloc(ng ? ng : 1, sizeof(*out->materials));
    out->geoData = (uint8_t *)malloc(sourceSize ? sourceSize : 1);
    if (out->vertices == NULL || out->indices == NULL || out->materials == NULL ||
        out->geoData == NULL) {
        seterr(err, errlen, "out of memory");
        goto fail;
    }
    if (sourceSize > 0) {
        memcpy(out->geoData, sourceAsset, sourceSize);
    }

    for (g = 0; g < ng; g++) {
        BtMeshFileMaterial *m = &out->materials[g];
        const BtMatKey *k = &groups[g].key;
        int tw = material_texel_dim(k->uls, k->lrs);
        int th = material_texel_dim(k->ult, k->lrt);
        int alphaRef, blender;

        m->firstIndex = at;
        m->indexCount = groups[g].count;
        m->combine[0] = k->combine[0];
        m->combine[1] = k->combine[1];
        m->othermodeH = k->omH;
        m->othermodeL = k->omL;
        m->geometryMode = k->geomode;
        m->textureKey = 0;
        m->wrapS = (uint8_t)k->cms;
        m->wrapT = (uint8_t)k->cmt;
        m->fmt = (uint8_t)k->fmt;
        m->siz = (uint8_t)k->siz;
        m->palette = (uint8_t)k->palette;
        m->tlutMode = (uint8_t)k->tlutMode;
        m->fallbackTile = (uint8_t)k->fallbackTile;
        m->cms = (uint8_t)k->cms;
        m->cmt = (uint8_t)k->cmt;
        m->texOn = (uint8_t)(k->texOn ? 1 : 0);
        m->texAddr = groups[g].texPhys;
        m->tlutAddr = groups[g].tlutPhys;
        m->texAddrRaw = (int32_t)k->texAddr;
        m->tlutAddrRaw = (int32_t)k->tlutAddr;
        m->tlutCount = (uint16_t)k->tlutCount;
        m->uls = (uint16_t)k->uls;
        m->ult = (uint16_t)k->ult;
        m->lrs = (uint16_t)k->lrs;
        m->lrt = (uint16_t)k->lrt;
        m->texScaleS = (uint16_t)k->texScaleS;
        m->texScaleT = (uint16_t)k->texScaleT;
        m->texScaleSHi = (uint8_t)(k->texScaleS >> 16);
        m->texScaleTHi = (uint8_t)(k->texScaleT >> 16);
        m->texScaleS32 = (uint32_t)k->texScaleS;
        m->texScaleT32 = (uint32_t)k->texScaleT;
        memcpy(m->prim, k->prim, 4);
        memcpy(m->env, k->env, 4);
        memcpy(m->blend, k->blend, 4);
        m->renderClass = (uint8_t)material_render_class(k, &alphaRef, &blender);
        m->flags = (uint8_t)(k->texOn ? 1 : 0);

        for (i = 0; i < triCount; i++) {
            int c;
            if (groupOf[i] != (int)g) {
                continue;
            }
            for (c = 0; c < 3; c++) {
                const GbiVtx *in = &tris[i].v[c];
                BtMeshFileVertex *v = &out->vertices[at];
                v->position[0] = in->pos[0];
                v->position[1] = in->pos[1];
                v->position[2] = in->pos[2];
                v->uv[0] = (float)in->st[0] * (k->texScaleS ? k->texScaleS : 65536) /
                           (65536.0f * 32.0f * (float)tw);
                v->uv[1] = (float)in->st[1] * (k->texScaleT ? k->texScaleT : 65536) /
                           (65536.0f * 32.0f * (float)th);
                memcpy(v->rgbaOrNormal, in->rgba, 4);
                v->matrixIndex = in->mtx;
                out->indices[at] = at;
                at++;
            }
        }
    }

    /* Per-DL table: the groups of one display list sit together because its
     * triangles arrive together, so one run of groups is one entry. Triangles
     * with dlIndex -1 get no entry. Entries are sorted by dlIndex for the
     * loader's bounds check and btmesh_dl_range's binary search. */
    if (ng > 0) {
        size_t n = 0, e;
        out->dls = (BtMeshDlEntry *)calloc(ng, sizeof(*out->dls));
        if (out->dls == NULL) {
            seterr(err, errlen, "out of memory");
            goto fail;
        }
        for (g = 0; g < ng; g++) {
            if (groups[g].dlIndex < 0) continue;
            if (n > 0 && out->dls[n - 1].dlIndex == groups[g].dlIndex) {
                out->dls[n - 1].submeshCount++;
                continue;
            }
            out->dls[n].dlIndex = groups[g].dlIndex;
            out->dls[n].firstSubmesh = (uint32_t)g;
            out->dls[n].submeshCount = 1;
            n++;
        }
        for (e = 1; e < n; e++) {           /* insertion sort by dlIndex */
            BtMeshDlEntry tmp = out->dls[e];
            size_t j = e;
            while (j > 0 && out->dls[j - 1].dlIndex > tmp.dlIndex) {
                out->dls[j] = out->dls[j - 1];
                j--;
            }
            out->dls[j] = tmp;
        }
        for (e = 1; e < n; e++) {           /* merge runs that share a dlIndex */
            if (out->dls[e].dlIndex == out->dls[e - 1].dlIndex) {
                out->dls[e - 1].submeshCount += out->dls[e].submeshCount;
                memmove(&out->dls[e], &out->dls[e + 1], (n - e - 1) * sizeof(*out->dls));
                n--;
                e--;
            }
        }
        out->dlCount = (uint32_t)n;
        if (n == 0) { free(out->dls); out->dls = NULL; }
    }

    free(groups);
    free(groupOf);
    return 0;

fail:
    free(groups);
    free(groupOf);
    btmesh_free(out);
    return -1;
}
