#include "btmesh.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HEADER_SIZE 44u
#define VERTEX_SIZE 24u
#define MATERIAL_SIZE 100u
#define DL_ENTRY_SIZE 12u
#define MAX_DL_ENTRIES 65536u
#define MAX_FILE_SIZE (512u * 1024u * 1024u)

static void seterr(char *err, size_t n, const char *s)
{
    if (err && n) snprintf(err, n, "%s", s);
}
static uint32_t rd32(const uint8_t *p)
{
    return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24;
}
static uint64_t rd64(const uint8_t *p)
{
    return (uint64_t)rd32(p) | (uint64_t)rd32(p + 4) << 32;
}
static void wr32(uint8_t *p, uint32_t v)
{
    p[0]=(uint8_t)v; p[1]=(uint8_t)(v>>8); p[2]=(uint8_t)(v>>16); p[3]=(uint8_t)(v>>24);
}
static void wr64(uint8_t *p, uint64_t v)
{
    wr32(p,(uint32_t)v); wr32(p+4,(uint32_t)(v>>32));
}
static float rdf32(const uint8_t *p)
{
    uint32_t bits=rd32(p); float value; memcpy(&value,&bits,sizeof(value)); return value;
}
static void wrf32(uint8_t *p, float value)
{
    uint32_t bits; memcpy(&bits,&value,sizeof(bits)); wr32(p,bits);
}
static int readn(FILE *f, uint8_t *p, size_t n) { return n == 0 || fread(p,1,n,f)==n; }
static int writen(FILE *f, const uint8_t *p, size_t n) { return n == 0 || fwrite(p,1,n,f)==n; }
void btmesh_free(BtMeshFile *m)
{
    if (!m) return;
    free(m->vertices); free(m->indices); free(m->materials); free(m->geoData); free(m->dls);
    memset(m,0,sizeof(*m));
}
int btmesh_load(const char *path, BtMeshFile *m, char *err, size_t errlen)
{
    FILE *f; uint8_t h[HEADER_SIZE], b[VERTEX_SIZE]; uint32_t i; uint64_t total;
    BtMeshFile out; uint32_t ver;
    if (!path || !m) { seterr(err,errlen,"invalid argument"); return -1; }
    memset(m,0,sizeof(*m));
    memset(&out,0,sizeof(out));
    f=fopen(path,"rb"); if (!f) { seterr(err,errlen,"cannot open mesh file"); return -1; }
    if (!readn(f,h,sizeof(h)) || memcmp(h,BTMESH_MAGIC,8)!=0) { seterr(err,errlen,"bad mesh header or magic"); goto fail; }
    ver=rd32(h+8);
    if (ver!=2u && ver!=BTMESH_VERSION) { seterr(err,errlen,"unsupported mesh version"); goto fail; }
    if (rd32(h+12)!=HEADER_SIZE) { seterr(err,errlen,"invalid mesh header size"); goto fail; }
    if (ver==2u) {
        /* v2 reserved word 40 and had no table. */
        if (rd32(h+40)!=0) { seterr(err,errlen,"invalid reserved field"); goto fail; }
        out.dlCount=0;
    } else {
        if (rd32(h+40)>MAX_DL_ENTRIES) { seterr(err,errlen,"display-list table too large"); goto fail; }
        out.dlCount=rd32(h+40);
    }
    out.assetId=rd32(h+16); out.vertexCount=rd32(h+20); out.indexCount=rd32(h+24);
    out.materialCount=rd32(h+28); out.geoDataSize=rd32(h+32);out.geoOffset=rd32(h+36);
    total=HEADER_SIZE+(uint64_t)out.vertexCount*VERTEX_SIZE+(uint64_t)out.indexCount*4+
          (uint64_t)out.materialCount*MATERIAL_SIZE+out.geoDataSize+
          (uint64_t)out.dlCount*DL_ENTRY_SIZE;
    if (total>MAX_FILE_SIZE || total<HEADER_SIZE || out.vertexCount>UINT32_MAX/ VERTEX_SIZE ||
        out.indexCount>UINT32_MAX/4 || out.materialCount>UINT32_MAX/MATERIAL_SIZE) {
        seterr(err,errlen,"mesh counts exceed limits"); goto fail;
    }
    out.vertices=(BtMeshFileVertex*)calloc(out.vertexCount,sizeof(*out.vertices));
    out.indices=(uint32_t*)calloc(out.indexCount,sizeof(*out.indices));
    out.materials=(BtMeshFileMaterial*)calloc(out.materialCount,sizeof(*out.materials));
    out.geoData=(uint8_t*)malloc(out.geoDataSize);
    if(out.dlCount) out.dls=(BtMeshDlEntry*)calloc(out.dlCount,sizeof(*out.dls));
    if ((out.vertexCount&&!out.vertices)||(out.indexCount&&!out.indices)||
        (out.materialCount&&!out.materials)||(out.geoDataSize&&!out.geoData)||
        (out.dlCount&&!out.dls)) {
        seterr(err,errlen,"out of memory"); goto fail;
    }
    for(i=0;i<out.vertexCount;i++) {
        BtMeshFileVertex *v=&out.vertices[i]; uint16_t p16;
        if(!readn(f,b,sizeof(b))) { seterr(err,errlen,"truncated vertex data"); goto fail; }
        p16=(uint16_t)(b[0]|(uint16_t)b[1]<<8); memcpy(&v->position[0],&p16,2);
        p16=(uint16_t)(b[2]|(uint16_t)b[3]<<8); memcpy(&v->position[1],&p16,2);
        p16=(uint16_t)(b[4]|(uint16_t)b[5]<<8); memcpy(&v->position[2],&p16,2);
        v->uv[0]=rdf32(b+6); v->uv[1]=rdf32(b+10); memcpy(v->rgbaOrNormal,b+14,4);
        v->matrixIndex=(uint16_t)(b[18]|(uint16_t)b[19]<<8);
        if (rd32(b+20)!=0) { seterr(err,errlen,"invalid vertex reserved bytes"); goto fail; }
    }
    for(i=0;i<out.indexCount;i++) { uint8_t q[4]; if(!readn(f,q,4)){seterr(err,errlen,"truncated index data");goto fail;} out.indices[i]=rd32(q); if(out.indices[i]>=out.vertexCount){seterr(err,errlen,"index outside vertex array");goto fail;} }
    for(i=0;i<out.materialCount;i++) {
        uint8_t q[MATERIAL_SIZE]; BtMeshFileMaterial *a=&out.materials[i];
        if(!readn(f,q,sizeof(q))){seterr(err,errlen,"truncated material table");goto fail;}
        a->firstIndex=rd32(q); a->indexCount=rd32(q+4); a->combine[0]=rd32(q+8); a->combine[1]=rd32(q+12);
        a->othermodeH=rd32(q+16); a->othermodeL=rd32(q+20); a->geometryMode=rd32(q+24); a->textureKey=rd64(q+28);
        a->wrapS=q[36]; a->wrapT=q[37]; a->renderClass=q[38]; a->flags=q[39];
        a->fmt=q[40];a->siz=q[41];a->palette=q[42];a->tlutMode=q[43];a->fallbackTile=q[44];a->cms=q[45];a->cmt=q[46];a->texOn=q[47];
        a->texAddr=rd32(q+48);a->tlutAddr=rd32(q+52);a->tlutCount=(uint16_t)(q[56]|(uint16_t)q[57]<<8);
        a->uls=(uint16_t)(q[58]|(uint16_t)q[59]<<8);a->ult=(uint16_t)(q[60]|(uint16_t)q[61]<<8);a->lrs=(uint16_t)(q[62]|(uint16_t)q[63]<<8);a->lrt=(uint16_t)(q[64]|(uint16_t)q[65]<<8);
        a->texScaleS=(uint16_t)(q[66]|(uint16_t)q[67]<<8);a->texScaleT=(uint16_t)(q[68]|(uint16_t)q[69]<<8);
        memcpy(a->prim,q+70,4);memcpy(a->env,q+74,4);memcpy(a->blend,q+78,4);a->texAddrRaw=(int32_t)rd32(q+82);a->tlutAddrRaw=(int32_t)rd32(q+86);a->texScaleS32=rd32(q+90);a->texScaleT32=rd32(q+94);
        if ((uint64_t)a->firstIndex+a->indexCount>out.indexCount || a->indexCount%3) { seterr(err,errlen,"invalid material index range");goto fail; }
    }
    if(!readn(f,out.geoData,out.geoDataSize)) { seterr(err,errlen,"truncated geo data");goto fail; }
    for(i=0;i<out.dlCount;i++) {
        uint8_t q[DL_ENTRY_SIZE]; BtMeshDlEntry *e=&out.dls[i];
        if(!readn(f,q,sizeof(q))) { seterr(err,errlen,"truncated display-list table");goto fail; }
        e->dlIndex=(int32_t)rd32(q); e->firstSubmesh=rd32(q+4); e->submeshCount=rd32(q+8);
        if((uint64_t)e->firstSubmesh+e->submeshCount>out.materialCount) {
            seterr(err,errlen,"display-list entry exceeds material table");goto fail;
        }
    }
    if(fgetc(f)!=EOF) { seterr(err,errlen,"trailing bytes after mesh data");goto fail; }
    fclose(f); btmesh_free(m); *m=out; return 0;
fail:
    fclose(f); btmesh_free(&out); return -1;
}
int btmesh_write(const char *path, const BtMeshFile *m, char *err, size_t errlen)
{
    FILE *f; uint8_t h[HEADER_SIZE],b[VERTEX_SIZE]; uint32_t i;
    if(!path||!m){seterr(err,errlen,"invalid argument");return -1;}
    if(m->dlCount>MAX_DL_ENTRIES||(m->dlCount&&!m->dls)){seterr(err,errlen,"display-list table too large");return -1;}
    f=fopen(path,"wb"); if(!f){seterr(err,errlen,"cannot create mesh file");return -1;}
    memset(h,0,sizeof(h)); memcpy(h,BTMESH_MAGIC,8); wr32(h+8,BTMESH_VERSION); wr32(h+12,HEADER_SIZE);
    wr32(h+16,m->assetId);wr32(h+20,m->vertexCount);wr32(h+24,m->indexCount);wr32(h+28,m->materialCount);wr32(h+32,m->geoDataSize);wr32(h+36,m->geoOffset);
    wr32(h+40,m->dlCount);
    if(!writen(f,h,sizeof(h))) goto ioerr;
    for(i=0;i<m->vertexCount;i++) {
        const BtMeshFileVertex *v=&m->vertices[i]; uint16_t p16;
        memset(b,0,sizeof(b));
        memcpy(&p16,&v->position[0],2); b[0]=(uint8_t)p16;b[1]=(uint8_t)(p16>>8);
        memcpy(&p16,&v->position[1],2); b[2]=(uint8_t)p16;b[3]=(uint8_t)(p16>>8);
        memcpy(&p16,&v->position[2],2); b[4]=(uint8_t)p16;b[5]=(uint8_t)(p16>>8);
        wrf32(b+6,v->uv[0]);wrf32(b+10,v->uv[1]);memcpy(b+14,v->rgbaOrNormal,4);
        b[18]=(uint8_t)v->matrixIndex;b[19]=(uint8_t)(v->matrixIndex>>8);
        if(!writen(f,b,sizeof(b)))goto ioerr;
    }
    for(i=0;i<m->indexCount;i++){uint8_t q[4];wr32(q,m->indices[i]);if(!writen(f,q,4))goto ioerr;}
    for(i=0;i<m->materialCount;i++){
        const BtMeshFileMaterial *a=&m->materials[i];uint8_t q[MATERIAL_SIZE];memset(q,0,sizeof(q));
        wr32(q,a->firstIndex);wr32(q+4,a->indexCount);wr32(q+8,a->combine[0]);wr32(q+12,a->combine[1]);
        wr32(q+16,a->othermodeH);wr32(q+20,a->othermodeL);wr32(q+24,a->geometryMode);wr64(q+28,a->textureKey);
        q[36]=a->wrapS;q[37]=a->wrapT;q[38]=a->renderClass;q[39]=a->flags;
        q[40]=a->fmt;q[41]=a->siz;q[42]=a->palette;q[43]=a->tlutMode;q[44]=a->fallbackTile;q[45]=a->cms;q[46]=a->cmt;q[47]=a->texOn;
        wr32(q+48,a->texAddr);wr32(q+52,a->tlutAddr);q[56]=(uint8_t)a->tlutCount;q[57]=(uint8_t)(a->tlutCount>>8);
        q[58]=(uint8_t)a->uls;q[59]=(uint8_t)(a->uls>>8);q[60]=(uint8_t)a->ult;q[61]=(uint8_t)(a->ult>>8);q[62]=(uint8_t)a->lrs;q[63]=(uint8_t)(a->lrs>>8);q[64]=(uint8_t)a->lrt;q[65]=(uint8_t)(a->lrt>>8);
        q[66]=(uint8_t)a->texScaleS;q[67]=(uint8_t)(a->texScaleS>>8);q[68]=(uint8_t)a->texScaleT;q[69]=(uint8_t)(a->texScaleT>>8);
        memcpy(q+70,a->prim,4);memcpy(q+74,a->env,4);memcpy(q+78,a->blend,4);wr32(q+82,(uint32_t)a->texAddrRaw);wr32(q+86,(uint32_t)a->tlutAddrRaw);wr32(q+90,a->texScaleS32);wr32(q+94,a->texScaleT32);
        if(!writen(f,q,sizeof(q)))goto ioerr;
    }
    if(!writen(f,m->geoData,m->geoDataSize))goto ioerr;
    for(i=0;i<m->dlCount;i++){uint8_t q[DL_ENTRY_SIZE];wr32(q,(uint32_t)m->dls[i].dlIndex);wr32(q+4,m->dls[i].firstSubmesh);wr32(q+8,m->dls[i].submeshCount);if(!writen(f,q,sizeof(q)))goto ioerr;}
    if(fclose(f)!=0){seterr(err,errlen,"failed writing mesh data");return -1;}
    return 0;
ioerr:
    fclose(f);seterr(err,errlen,"failed writing mesh data");return -1;
}

int btmesh_dl_range(const BtMeshFile *m, int dlIndex, int *firstSubmesh, int *count)
{
    uint32_t lo = 0, hi;
    if (firstSubmesh) *firstSubmesh = 0;
    if (count) *count = 0;
    if (m == NULL || m->dls == NULL) return 0;
    hi = m->dlCount;
    while (lo < hi) {                     /* binary search of m->dls by dlIndex */
        uint32_t mid = lo + (hi - lo) / 2;
        if (m->dls[mid].dlIndex < dlIndex) lo = mid + 1;
        else hi = mid;
    }
    if (lo < m->dlCount && m->dls[lo].dlIndex == dlIndex) {
        if (firstSubmesh) *firstSubmesh = (int)m->dls[lo].firstSubmesh;
        if (count) *count = (int)m->dls[lo].submeshCount;
        return 1;
    }
    return 0;
}
