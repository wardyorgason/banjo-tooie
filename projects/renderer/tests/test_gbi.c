#include "gbi_decode.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static uint8_t ram[4096];
static int failures, tris;
static GbiVtx received[3];
static GbiState receivedState;
static int rectCalls, rectValue[2][10];
static void put32(unsigned a,uint32_t x){ram[a]=x>>24;ram[a+1]=x>>16;ram[a+2]=x>>8;ram[a+3]=x;}
static void cmd(unsigned a,uint32_t x,uint32_t y){put32(a,x);put32(a+4,y);}
static void check(int ok,const char *name){if(!ok){fprintf(stderr,"FAIL: %s\n",name);failures++;}}
static void triangle(void *u,const GbiVtx v[3],const GbiState *s){(void)u;memcpy(received,v,sizeof received);receivedState=*s;tris++;}
static void texrect(void *u,int ulx,int uly,int lrx,int lry,int tile,int s,int t,int dsdx,int dtdy,int flip,const GbiState *st){(void)u;(void)st;{int *v=rectValue[rectCalls<2?rectCalls:1];v[0]=ulx;v[1]=uly;v[2]=lrx;v[3]=lry;v[4]=tile;v[5]=s;v[6]=t;v[7]=dsdx;v[8]=dtdy;v[9]=flip;rectCalls++;}}
static GbiMemory memory(void){GbiMemory m;memset(&m,0,sizeof m);m.ram=ram;m.ramSize=sizeof ram;return m;}
static void vtx(unsigned at,int x,int y,int z){ram[at]=x>>8;ram[at+1]=x;ram[at+2]=y>>8;ram[at+3]=y;ram[at+4]=z>>8;ram[at+5]=z;ram[at+8]=0;ram[at+9]=1;ram[at+10]=0;ram[at+11]=2;ram[at+12]=10;ram[at+13]=20;ram[at+14]=30;ram[at+15]=255;}
static void matrix(unsigned at,int tx,int ty,int tz){int i;for(i=0;i<16;i++){int value=(i%5==0)?65536:0;if(i==3)value=tx*65536;if(i==7)value=ty*65536;if(i==11)value=tz*65536;ram[at+(i/4)*8+(i%4)*2]=(unsigned)value>>24;ram[at+(i/4)*8+(i%4)*2+1]=(unsigned)value>>16;ram[at+32+(i/4)*8+(i%4)*2]=(unsigned)value>>8;ram[at+32+(i/4)*8+(i%4)*2+1]=(unsigned)value;}}
static void reset(void){memset(ram,0,sizeof ram);tris=0;memset(received,0,sizeof received);}
int main(void){GbiDecoder *d=gbi_create();GbiMemory m;GbiCallbacks cb;int r;memset(&cb,0,sizeof cb);cb.tri=triangle;cb.texrect=texrect;
    check(d!=NULL,"create"); if(!d)return 1;
    reset();vtx(0,11,12,13);vtx(16,21,22,23);vtx(32,31,32,33);cmd(128,0x01003006,0);cmd(136,0x05000000,0x00000204);cmd(144,0x06000204,0x00000204);cmd(152,0xDF000000,0);m=memory();gbi_reset(d);r=gbi_run(d,&m,128,&cb);check(r==0&&tris==3,"VTX/TRI1/TRI2 executes");check(received[0].pos[0]==11&&received[1].pos[0]==21&&received[2].pos[0]==31,"triangle callback vertices");
    /* F3DEX2 packs each index as index*2 in the low 7 bits of its byte, so
     * 0x00000204 is (0,1,2): three distinct vertices. The pre-T7 decoder
     * shifted by one more, which turned real data into degenerate triangles. */
    check(received[0].pos[0]!=received[1].pos[0]&&received[1].pos[0]!=received[2].pos[0],"triangle indices are distinct");
    reset(); /* push, load translation, multiply another translation, pop */
    matrix(512,2,3,4);matrix(576,5,7,11);
    cmd(128,0xDA020000,512);cmd(136,0xDA010000,576);cmd(144,0xD8000000,64);cmd(152,0xDF000000,0);m=memory();gbi_reset(d);r=gbi_run(d,&m,128,NULL);check(r==0&&gbi_matrix_count(d)>=2,"matrix push multiply pop");
    {const float *loaded=gbi_matrix(d,0);check(loaded&&loaded[0]==1.0f&&loaded[12]==2.0f&&loaded[13]==3.0f&&loaded[14]==4.0f,"matrix load stores translation values");}
    {const float *result=gbi_matrix(d,1),*base=gbi_modelview(d);check(result&&result[12]==7.0f&&result[13]==10.0f&&result[14]==15.0f,"matrix multiply translation values");check(base&&base[12]==2.0f&&base[13]==3.0f&&base[14]==4.0f,"matrix pop restores first translation");}
    reset();cmd(128,0xDE000000,256);cmd(136,0xDF000000,0);cmd(256,0xFC000000,0x12345678);cmd(264,0xDF000000,0);m=memory();gbi_reset(d);r=gbi_run(d,&m,128,NULL);check(r==0,"G_DL call returns");
    reset();cmd(128,0xDE010000,256);cmd(136,0xFC000000,0x87654321);cmd(256,0xDF000000,0);m=memory();gbi_reset(d);r=gbi_run(d,&m,128,NULL);check(r==0,"G_DL branch does not return");
    reset();cmd(128,0xFD100000,0x00000300);cmd(136,0xF5400000,0x00000000);cmd(144,0xF3000000,0x00000000);cmd(152,0xF2000000,0x00000000);cmd(160,0x05000000,0x00000204);cmd(168,0xDF000000,0);m=memory();gbi_reset(d);r=gbi_run(d,&m,128,&cb);check(r==0,"texture load commands");check(receivedState.texImageAddr[0]==0x300&&receivedState.tile[0].fmt==2,"texture source address and format reach tile state");
    /* A5: SETTIMG through segment 2 resolves to the segment base plus the low
     * 24 bits, while the raw address stays as written. LOADTLUT resolves too. */
    reset();cmd(128,0xDB060008,0x00300000);cmd(136,0xFD100000,0x02000300);cmd(144,0xF5400000,0x00000000);cmd(152,0xF3000000,0x00000000);cmd(160,0xF0000000,0x00000000);cmd(168,0x05000000,0x00000204);cmd(176,0xDF000000,0);m=memory();gbi_reset(d);r=gbi_run(d,&m,128,&cb);check(r==0,"segment-2 SETTIMG accepted");check(receivedState.texImageAddr[0]==0x02000300,"raw SETTIMG address is kept");check(receivedState.texImagePhys[0]==0x00300300,"SETTIMG through segment 2 resolves to base+offset");check(receivedState.tlutPhys==0x00300300,"LOADTLUT through segment 2 resolves too");
    /* A KSEG0 SETTIMG is left alone by the segment rule. */
    reset();cmd(128,0xFD100000,0x80300300);cmd(136,0xF5400000,0x00000000);cmd(144,0xF3000000,0x00000000);cmd(152,0x05000000,0x00000204);cmd(160,0xDF000000,0);m=memory();gbi_reset(d);r=gbi_run(d,&m,128,&cb);check(r==0,"KSEG0 SETTIMG accepted");check(receivedState.texImagePhys[0]==0x80300300,"KSEG0 SETTIMG is unchanged");
    reset();cmd(128,0xFC129804,0x3F15FFFF);cmd(136,0x05000000,0x00000204);cmd(144,0xDF000000,0);m=memory();gbi_reset(d);r=gbi_run(d,&m,128,&cb);check(r==0,"setcombine accepted");check(receivedState.combine[0]==0xFC129804&&receivedState.combine[1]==0x3F15FFFF,"literal combiner words reach triangle material");
    reset();cmd(128,0xD8000000,64);cmd(136,0xDA010000,512);cmd(144,0xD8000000,64);cmd(152,0xDF000000,0);m=memory();gbi_reset(d);r=gbi_run(d,&m,128,NULL);check(r==0&&gbi_matrix_underflows(d)==1&&gbi_matrix_count(d)==1,"matrix pop underflow is counted and stays at depth one");
    reset();cmd(128,0xE4123456,0x0709ABCD);cmd(136,0xE1000000,0xFEDCBA98);cmd(144,0xF1000000,0x89ABCDEF);cmd(152,0xE5000000,0x00000000);cmd(160,0xE1000000,0x12345678);cmd(168,0xF1000000,0x9ABCDEF0);cmd(176,0xDF000000,0);m=memory();gbi_reset(d);rectCalls=0;r=gbi_run(d,&m,128,&cb);check(r==0&&rectCalls==2,"TEXRECT and TEXRECTFLIP execute");check(rectValue[0][0]==0x123&&rectValue[0][1]==0x456&&rectValue[0][2]==0x09a&&rectValue[0][3]==0xbcd&&rectValue[0][4]==7&&rectValue[0][5]==-292&&rectValue[0][6]==-17768&&rectValue[0][7]==-30293&&rectValue[0][8]==-12817&&rectValue[0][9]==0,"TEXRECT coordinates, tile and signed S/T derivatives decode");check(rectValue[1][9]==1&&rectValue[1][5]==0x1234&&rectValue[1][6]==0x5678&&rectValue[1][7]==(int16_t)0x9abc&&rectValue[1][8]==(int16_t)0xdef0,"TEXRECTFLIP carries its own signed coordinates and flip flag");
    reset();m=memory();gbi_reset(d);r=gbi_run(d,&m,5000,NULL);check(r<0,"bad address is error");
    reset();{unsigned a;for(a=128;a<128+40*8;a+=8)cmd(a,0xDE000000,a+8);cmd(128+40*8,0xDF000000,0);}m=memory();gbi_reset(d);r=gbi_run(d,&m,128,NULL);check(r<0,"DL stack overflow is error");
    gbi_destroy(d);if(failures){fprintf(stderr,"%d tests failed\n",failures);return 1;}puts("test_gbi: all checks passed");return 0;}
