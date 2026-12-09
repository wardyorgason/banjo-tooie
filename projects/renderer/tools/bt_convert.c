/* Offline ModelBin to BTMESH converter (C99). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#ifndef _WIN32
#include <sys/stat.h>
#include <sys/types.h>
#endif

#include "btasset.h"
#include "btmesh.h"
#include "btmesh_build.h"
#include "gbi_decode.h"
#include "material.h"
#include "modelbin.h"

#define SYNTHETIC_RAM (1024u * 1024u)
#define MAX_DLS 4096
#define MAX_TRIS 300000
#define OUT_ROOT "/home/ward/source/bt-bench/tmp/render/"
#define MIP_ROM_BASE 0x7E226710u
#define MIP_FLAG2 0x80122DF0u
#define MIP_FLAG80 0x80122EB0u
#define MIP_FLAG100 0x80122F70u

typedef struct { int id[MAX_DLS], mip[MAX_DLS], count, currentMip, overflow; } DlList;
/* One decoded triangle: its vertices, a copy of the material state and the DL it came from. */
typedef struct { GbiVtx v[3]; GbiState s; int dl; } Tri;
typedef struct { Tri *items; size_t count, cap; int failed; int curDl; } Collect;
static void seterr(char *e,size_t n,const char *s){if(e&&n)snprintf(e,n,"%s",s);}
static void on_dl(void *u,int i){DlList *d=(DlList*)u;if(d->count>=MAX_DLS){d->overflow=1;return;}d->id[d->count]=i;d->mip[d->count]=d->currentMip;d->count++;}
static void on_mip(void *u,int mode){((DlList*)u)->currentMip=mode;}
static void on_tri(void *u,const GbiVtx v[3],const GbiState *s){Collect*c=(Collect*)u;Tri*t;if(c->count>=MAX_TRIS){c->failed=1;return;}if(c->count==c->cap){size_t cap=c->cap?c->cap*2:1024;Tri*p;if(cap>MAX_TRIS)cap=MAX_TRIS;p=(Tri*)realloc(c->items,cap*sizeof(*p));if(!p){c->failed=1;return;}c->items=p;c->cap=cap;}t=&c->items[c->count++];memcpy(t->v,v,sizeof(t->v));t->s=*s;t->dl=c->curDl;}
static void putbe32(uint8_t*p,uint32_t v){p[0]=(uint8_t)(v>>24);p[1]=(uint8_t)(v>>16);p[2]=(uint8_t)(v>>8);p[3]=(uint8_t)v;}
static int run_mip(uint8_t*ram,size_t at,size_t ramSize,const uint8_t*rom,size_t romSize,uint32_t addr,int mode,GbiDecoder*dec,const GbiMemory*mem){uint32_t off;size_t n=0;if(!rom||addr<MIP_ROM_BASE)return -1;addr+=(mode==1?0x68u:0u);off=addr-MIP_ROM_BASE;while((size_t)off+n+8<=romSize){if(rom[off+n]==0xdf){n+=8;break;}n+=8;}if(!n||n>0x400||at+n+8>ramSize)return -1;memcpy(ram+at,rom+off,n);return gbi_run(dec,mem,(uint32_t)at,NULL);}

static int convert_one(BtAssetRom*rom,int id,const char*outdir,uint64_t*totals,char*err,size_t errlen)
{
    uint8_t*asset=NULL,*ram=NULL;size_t size=0,romSize=0;const uint8_t*romBytes;
    MbModel model;DlList dls;Collect c;GbiDecoder*dec=NULL;GbiMemory mem;GbiCallbacks cb;
    MbVisitor vis;BtMeshFile mesh;BtMeshTri*tris=NULL;size_t i;char path[1024];int rc=-1;

    memset(&dls,0,sizeof(dls));memset(&c,0,sizeof(c));memset(&mesh,0,sizeof(mesh));
    asset=bta_load(rom,id,&size);if(!asset){seterr(err,errlen,"asset decompression failed");goto done;}
    if(mb_parse(asset,size,&model,err,errlen)!=0)goto done;
    romBytes=bta_rom_bytes(rom,&romSize);model.romImage=romBytes;model.romSize=romSize;
    ram=(uint8_t*)calloc(1,size+SYNTHETIC_RAM);dec=gbi_create();
    if(!ram||!dec){seterr(err,errlen,"out of memory");goto done;}
    memcpy(ram,asset,size);
    memset(&mem,0,sizeof(mem));mem.ram=ram;mem.ramSize=(uint32_t)(size+SYNTHETIC_RAM);
    mem.segment[1]=model.vtx+0x18;mem.segment[2]=model.texBase;mem.segment[3]=(uint32_t)size;
    mem.segment[6]=(uint32_t)size;mem.segment[7]=(uint32_t)size;
    memset(&vis,0,sizeof(vis));vis.user=&dls;vis.dl=on_dl;vis.mip=on_mip;
    if(mb_walk(&model,&vis,NULL,err,errlen)!=0)goto done;
    if(dls.overflow){seterr(err,errlen,"display-list count limit exceeded");goto done;}
    memset(&cb,0,sizeof(cb));cb.user=&c;cb.tri=on_tri;
    for(i=0;i<(size_t)dls.count;i++){
        uint32_t start=mb_dl_offset(&model,dls.id[i]),mipAddr=0;
        size_t p,seedAt=size+SYNTHETIC_RAM-64,mipAt=seedAt-0x400;
        size_t prior;
        if(!start){seterr(err,errlen,"display-list index out of range");goto done;}
        /* Decode each DL index once: a repeat would re-append its triangles. */
        for(prior=0;prior<i;prior++) if(dls.id[prior]==dls.id[i]) break;
        if(prior<i) continue;
        for(p=size;p+8<=size+SYNTHETIC_RAM;p+=8)ram[p]=0xdf;
        gbi_reset(dec);
        /* Guess: viewer defaults are used because the runtime caller owns this state. */
        putbe32(ram+seedAt,0xfa000000);putbe32(ram+seedAt+4,0xffffffff);putbe32(ram+seedAt+8,0xfb000000);
        putbe32(ram+seedAt+12,0xffffffff);putbe32(ram+seedAt+16,0xf9000000);putbe32(ram+seedAt+20,0x00000080);
        putbe32(ram+seedAt+24,0xe300010a);putbe32(ram+seedAt+28,0x00100000);putbe32(ram+seedAt+32,0xe200001c);
        putbe32(ram+seedAt+36,0x0c192078);putbe32(ram+seedAt+40,0xdf000000);putbe32(ram+seedAt+44,0);
        if(gbi_run(dec,&mem,(uint32_t)seedAt,NULL)<0){seterr(err,errlen,"failed to seed GBI defaults");goto done;}
        if(model.flags&2)mipAddr=MIP_FLAG2;else if(model.flags&0x80)mipAddr=MIP_FLAG80;else if(model.flags&0x100)mipAddr=MIP_FLAG100;
        if(mipAddr&&run_mip(ram,mipAt,size+SYNTHETIC_RAM,romBytes,romSize,mipAddr,dls.mip[i]?dls.mip[i]:2,dec,&mem)!=0){seterr(err,errlen,"mip template decode failed");goto done;}
        c.curDl=dls.id[i];
        if(gbi_run(dec,&mem,start,&cb)<0||c.failed){seterr(err,errlen,c.failed?"triangle limit or allocation failure":"display-list decode failed");goto done;}
    }
    tris=(BtMeshTri*)calloc(c.count?c.count:1,sizeof(*tris));
    if(!tris){seterr(err,errlen,"out of memory");goto done;}
    for(i=0;i<c.count;i++){memcpy(tris[i].v,c.items[i].v,sizeof(tris[i].v));tris[i].state=&c.items[i].s;tris[i].dlIndex=c.items[i].dl;}
    if(btmesh_build(tris,c.count,(uint32_t)id,asset,size,model.geo,&mesh,err,errlen)!=0)goto done;
    snprintf(path,sizeof(path),"%s/%d.btm",outdir,id);
    if(btmesh_write(path,&mesh,err,errlen)!=0)goto done;
    totals[0]++;totals[1]+=mesh.vertexCount;totals[2]+=mesh.indexCount;totals[3]+=mesh.materialCount;rc=0;
done:free(asset);free(ram);free(c.items);free(tris);gbi_destroy(dec);btmesh_free(&mesh);return rc;
}
static int valid_out(const char*p){size_t n=strlen(OUT_ROOT);return strncmp(p,OUT_ROOT,n)==0&&p[n]!='\0';}
static int ensure_outdir(const char*p){
#ifndef _WIN32
    char tmp[1024];size_t i,n=strlen(p);if(n>=sizeof(tmp))return -1;memcpy(tmp,p,n+1);
    for(i=1;i<=n;i++)if(tmp[i]=='/'||tmp[i]==0){char c=tmp[i];tmp[i]=0;if(mkdir(tmp,0755)!=0){struct stat st;if(stat(tmp,&st)!=0||!S_ISDIR(st.st_mode))return -1;}tmp[i]=c;}
#else
    (void)p;
#endif
    return 0;
}
int main(int argc,char**argv){BtAssetRom*rom;const char*path,*out;int only=-1,i,fail=0;uint64_t totals[4]={0};char err[256];
    if(argc!=4){fprintf(stderr,"usage: bt_convert <rom> <outdir> <assetId|all>\n");return 2;}
    path=argv[1];out=argv[2];
    if(!valid_out(out)){fprintf(stderr,"bt_convert: output must be below %s\n",OUT_ROOT);return 2;}
    if(ensure_outdir(out)!=0){fprintf(stderr,"bt_convert: cannot create output directory\n");return 2;}
    if(strcmp(argv[3],"all")!=0){char*e;long v=strtol(argv[3],&e,0);if(*e||v<0||v>INT32_MAX)return 2;only=(int)v;}
    rom=bta_open(path);if(!rom){fprintf(stderr,"bt_convert: cannot open ROM\n");return 2;}
    for(i=0;i<bta_count(rom);i++){
        int type=-1;uint32_t comp=0;
        if(only>=0&&i!=only)continue;
        if(bta_info(rom,i,&type,NULL,NULL,&comp)!=0||type!=0||comp==0)continue;
        err[0]=0;
        if(convert_one(rom,i,out,totals,err,sizeof(err))!=0){fail++;printf("failed asset=%d reason=%s\n",i,err[0]?err:"unknown");}
    }
    printf("models=%llu vertices=%llu indices=%llu materials=%llu failed=%d\n",
           (unsigned long long)totals[0],(unsigned long long)totals[1],
           (unsigned long long)totals[2],(unsigned long long)totals[3],fail);
    bta_close(rom);return fail?1:0;
}
