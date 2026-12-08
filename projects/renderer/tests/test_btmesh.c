#include "btmesh.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int failures;
#define CHECK(x, msg) do { if (!(x)) { printf("FAIL %s\n", msg); failures++; } else printf("PASS %s\n", msg); } while (0)

int main(void)
{
    const char *path="btmesh_test.btm"; BtMeshFile src, loaded, rejected; char err[128]; FILE *f; int ok;
    int first=-1, cnt=-1;
    memset(&src,0,sizeof(src)); memset(&loaded,0,sizeof(loaded)); memset(&rejected,0,sizeof(rejected));
    src.assetId=7; src.vertexCount=3; src.indexCount=3; src.materialCount=1; src.geoDataSize=3;
    src.vertices=(BtMeshFileVertex*)calloc(3,sizeof(*src.vertices)); src.indices=(uint32_t*)calloc(3,sizeof(*src.indices));
    src.materials=(BtMeshFileMaterial*)calloc(1,sizeof(*src.materials)); src.geoData=(uint8_t*)malloc(3);
    if(!src.vertices||!src.indices||!src.materials||!src.geoData){printf("FAIL allocation\n");return 1;}
    src.vertices[0].position[0]=-3; src.vertices[0].uv[0]=0.25f; src.vertices[0].matrixIndex=5;
    src.vertices[1].position[1]=4; src.vertices[2].position[2]=9;
    src.indices[0]=0;src.indices[1]=1;src.indices[2]=2;
    src.materials[0].firstIndex=0;src.materials[0].indexCount=3;src.materials[0].textureKey=0x123456789abcdef0ULL;
    src.materials[0].combine[0]=0xabcdef01;src.materials[0].wrapS=2;src.geoData[0]=1;src.geoData[1]=2;src.geoData[2]=3;
    CHECK(btmesh_write(path,&src,err,sizeof(err))==0,"write synthetic mesh");
    CHECK(btmesh_load(path,&loaded,err,sizeof(err))==0,"load synthetic mesh");
    ok=loaded.assetId==7&&loaded.vertexCount==3&&loaded.indices[2]==2&&loaded.vertices[0].position[0]==-3&&
       loaded.vertices[0].uv[0]==0.25f&&loaded.vertices[0].matrixIndex==5&&loaded.materials[0].textureKey==src.materials[0].textureKey&&loaded.geoDataSize==3&&loaded.geoData[2]==3;
    CHECK(ok,"round-trip geometry, material, UV, matrix and geo data");
    f=fopen(path,"r+b"); if(f){fseek(f,8,SEEK_SET);fputc(99,f);fclose(f);}
    CHECK(f!=NULL,"open file for version mismatch case");
    if(f) CHECK(btmesh_load(path,&rejected,err,sizeof(err))!=0&&strstr(err,"version")!=NULL,"reject unsupported version without crash");
    remove(path);btmesh_free(&src);btmesh_free(&loaded);btmesh_free(&rejected);
    memset(&src,0,sizeof(src));memset(&loaded,0,sizeof(loaded));memset(&rejected,0,sizeof(rejected));

    /* --- version 3 round trip with a two-entry DL table --- */
    src.assetId=9;src.vertexCount=6;src.indexCount=6;src.materialCount=2;src.geoDataSize=3;
    src.vertices=(BtMeshFileVertex*)calloc(6,sizeof(*src.vertices));src.indices=(uint32_t*)calloc(6,sizeof(*src.indices));
    src.materials=(BtMeshFileMaterial*)calloc(2,sizeof(*src.materials));src.geoData=(uint8_t*)malloc(3);
    src.dls=(BtMeshDlEntry*)calloc(2,sizeof(*src.dls));
    if(!src.vertices||!src.indices||!src.materials||!src.geoData||!src.dls){printf("FAIL allocation\n");return 1;}
    src.indices[0]=0;src.indices[1]=1;src.indices[2]=2;src.indices[3]=3;src.indices[4]=4;src.indices[5]=5;
    src.materials[0].firstIndex=0;src.materials[0].indexCount=3;
    src.materials[1].firstIndex=3;src.materials[1].indexCount=3;
    src.dls[0].dlIndex=5;src.dls[0].firstSubmesh=0;src.dls[0].submeshCount=1;
    src.dls[1].dlIndex=9;src.dls[1].firstSubmesh=1;src.dls[1].submeshCount=1;
    src.dlCount=2;src.geoData[0]=7;
    CHECK(btmesh_write(path,&src,err,sizeof(err))==0,"write v3 mesh with DL table");
    CHECK(btmesh_load(path,&loaded,err,sizeof(err))==0,"load v3 mesh with DL table");
    ok=loaded.dlCount==2&&loaded.dls[0].dlIndex==5&&loaded.dls[0].firstSubmesh==0&&
       loaded.dls[0].submeshCount==1&&loaded.dls[1].dlIndex==9&&loaded.dls[1].firstSubmesh==1&&
       loaded.dls[1].submeshCount==1&&
       (uint64_t)loaded.dls[0].submeshCount+loaded.dls[1].submeshCount<=loaded.materialCount;
    CHECK(ok,"v3 DL table round-trips and fits within the material table");
    CHECK(btmesh_dl_range(&loaded,5,&first,&cnt)==1&&first==0&&cnt==1,"dl_range finds DL 5");
    CHECK(btmesh_dl_range(&loaded,9,&first,&cnt)==1&&first==1&&cnt==1,"dl_range finds DL 9");
    first=7;cnt=7;
    CHECK(btmesh_dl_range(&loaded,6,&first,&cnt)==0&&first==0&&cnt==0,"dl_range misses DL 6 with zeroed outputs");
    CHECK(btmesh_dl_range(NULL,5,&first,&cnt)==0&&first==0&&cnt==0,"dl_range handles a NULL mesh");
    remove(path);btmesh_free(&src);btmesh_free(&loaded);
    memset(&src,0,sizeof(src));memset(&loaded,0,sizeof(loaded));

    /* --- version 2 file: version word 2, reserved word 40 zero, no table --- */
    {
        uint8_t h[44]; static const uint8_t vert[24]={0};
        uint8_t geo[3]={1,2,3}; uint32_t q[3]={0,1,2}; uint8_t mat[100]; int j;
        f=fopen(path,"wb");
        CHECK(f!=NULL,"create v2 file by hand");
        if(f){
            memset(h,0,sizeof(h));memcpy(h,"BTMESH\0\0",8);
            h[8]=2;                       /* version 2, little-endian */
            h[12]=44;h[16]=3;             /* header size, asset id 3 */
            h[20]=3;h[24]=3;h[28]=1;h[32]=3;h[36]=0;h[40]=0;  /* reserved word 40 = 0 */
            fwrite(h,1,44,f);
            for(j=0;j<3;j++)fwrite(vert,1,24,f);
            for(j=0;j<3;j++){uint8_t b[4];b[0]=(uint8_t)q[j];b[1]=(uint8_t)(q[j]>>8);b[2]=(uint8_t)(q[j]>>16);b[3]=(uint8_t)(q[j]>>24);fwrite(b,1,4,f);}
            memset(mat,0,sizeof(mat));mat[4]=(uint8_t)3;  /* firstIndex 0, indexCount 3 */
            fwrite(mat,1,100,f);fwrite(geo,1,3,f);
            fclose(f);
            CHECK(btmesh_load(path,&loaded,err,sizeof(err))==0,"load hand-written v2 file");
            CHECK(loaded.dlCount==0&&loaded.dls==NULL,"v2 file loads with dlCount 0");
            CHECK(btmesh_dl_range(&loaded,0,&first,&cnt)==0&&first==0&&cnt==0,"dl_range misses on a v2 file");
            remove(path);
        }
        btmesh_free(&loaded);memset(&loaded,0,sizeof(loaded));
    }

    /* --- v3 entry past materialCount is rejected --- */
    src.assetId=11;src.vertexCount=3;src.indexCount=3;src.materialCount=1;src.geoDataSize=3;
    src.vertices=(BtMeshFileVertex*)calloc(3,sizeof(*src.vertices));src.indices=(uint32_t*)calloc(3,sizeof(*src.indices));
    src.materials=(BtMeshFileMaterial*)calloc(1,sizeof(*src.materials));src.geoData=(uint8_t*)malloc(3);
    src.dls=(BtMeshDlEntry*)calloc(1,sizeof(*src.dls));
    if(!src.vertices||!src.indices||!src.materials||!src.geoData||!src.dls){printf("FAIL allocation\n");return 1;}
    src.materials[0].firstIndex=0;src.materials[0].indexCount=3;
    src.dls[0].dlIndex=4;src.dls[0].firstSubmesh=1;src.dls[0].submeshCount=1;  /* 1+1 > materialCount 1 */
    src.dlCount=1;
    CHECK(btmesh_write(path,&src,err,sizeof(err))==0,"write v3 mesh with out-of-range entry");
    CHECK(btmesh_load(path,&rejected,err,sizeof(err))!=0&&err[0]!=0,"reject entry past materialCount");
    remove(path);btmesh_free(&src);btmesh_free(&rejected);

    printf("test_btmesh: %d failure(s)\n",failures);return failures?1:0;
}
