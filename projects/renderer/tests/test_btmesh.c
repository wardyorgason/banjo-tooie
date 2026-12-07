#include "btmesh.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int failures;
#define CHECK(x, msg) do { if (!(x)) { printf("FAIL %s\n", msg); failures++; } else printf("PASS %s\n", msg); } while (0)

int main(void)
{
    const char *path="btmesh_test.btm"; BtMeshFile src, loaded, rejected; char err[128]; FILE *f; int ok;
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
    printf("test_btmesh: %d failure(s)\n",failures);return failures?1:0;
}
