#include "gbi_decode.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static uint8_t ram[4096];
static int failures, tris;
static GbiVtx received[3];
static GbiState receivedState;
static int rectCalls, rectValue[2][10];
static int viewportCalls;
static int16_t viewportScale[4], viewportTrans[4];
static int cimgCalls, zimgCalls, scissorCalls, fillRectCalls;
static uint32_t callbackAddr;
static int callbackFmt, callbackSiz, callbackWidth, callbackBox[4];
static void put32(unsigned a,uint32_t x){ram[a]=x>>24;ram[a+1]=x>>16;ram[a+2]=x>>8;ram[a+3]=x;}
static void cmd(unsigned a,uint32_t x,uint32_t y){put32(a,x);put32(a+4,y);}
static void check(int ok,const char *name){if(!ok){fprintf(stderr,"FAIL: %s\n",name);failures++;}}
static void triangle(void *u,const GbiVtx v[3],const GbiState *s){(void)u;memcpy(received,v,sizeof received);receivedState=*s;tris++;}
static void texrect(void *u,int ulx,int uly,int lrx,int lry,int tile,int s,int t,int dsdx,int dtdy,int flip,const GbiState *st){(void)u;(void)st;{int *v=rectValue[rectCalls<2?rectCalls:1];v[0]=ulx;v[1]=uly;v[2]=lrx;v[3]=lry;v[4]=tile;v[5]=s;v[6]=t;v[7]=dsdx;v[8]=dtdy;v[9]=flip;rectCalls++;}}
static void viewport(void *u,const int16_t scale[4],const int16_t trans[4]){(void)u;memcpy(viewportScale,scale,sizeof viewportScale);memcpy(viewportTrans,trans,sizeof viewportTrans);viewportCalls++;}
static void setcimg(void *u,uint32_t addr,int fmt,int siz,int width){(void)u;callbackAddr=addr;callbackFmt=fmt;callbackSiz=siz;callbackWidth=width;cimgCalls++;}
static void setzimg(void *u,uint32_t addr){(void)u;callbackAddr=addr;zimgCalls++;}
static void scissor(void *u,int ulx,int uly,int lrx,int lry){(void)u;callbackBox[0]=ulx;callbackBox[1]=uly;callbackBox[2]=lrx;callbackBox[3]=lry;scissorCalls++;}
static void fillrect(void *u,int ulx,int uly,int lrx,int lry,const GbiState *st){(void)u;(void)st;callbackBox[0]=ulx;callbackBox[1]=uly;callbackBox[2]=lrx;callbackBox[3]=lry;fillRectCalls++;}
static GbiMemory memory(void){GbiMemory m;memset(&m,0,sizeof m);m.ram=ram;m.ramSize=sizeof ram;return m;}
static void vtx(unsigned at,int x,int y,int z){ram[at]=x>>8;ram[at+1]=x;ram[at+2]=y>>8;ram[at+3]=y;ram[at+4]=z>>8;ram[at+5]=z;ram[at+8]=0;ram[at+9]=1;ram[at+10]=0;ram[at+11]=2;ram[at+12]=10;ram[at+13]=20;ram[at+14]=30;ram[at+15]=255;}
static void matrix(unsigned at,int tx,int ty,int tz){int i;for(i=0;i<16;i++){int value=(i%5==0)?65536:0;if(i==3)value=tx*65536;if(i==7)value=ty*65536;if(i==11)value=tz*65536;ram[at+(i/4)*8+(i%4)*2]=(unsigned)value>>24;ram[at+(i/4)*8+(i%4)*2+1]=(unsigned)value>>16;ram[at+32+(i/4)*8+(i%4)*2]=(unsigned)value>>8;ram[at+32+(i/4)*8+(i%4)*2+1]=(unsigned)value;}}
/* N64 matrix element i (row i/4, column i%4) = v[i], whole numbers (S15.16). */
static void mat16(unsigned at,const int v[16]){int i;for(i=0;i<16;i++){unsigned value=(unsigned)(v[i]*65536);ram[at+(i/4)*8+(i%4)*2]=value>>24;ram[at+(i/4)*8+(i%4)*2+1]=value>>16;ram[at+32+(i/4)*8+(i%4)*2]=value>>8;ram[at+32+(i/4)*8+(i%4)*2+1]=value;}}
static void reset(void){memset(ram,0,sizeof ram);tris=0;rectCalls=viewportCalls=cimgCalls=zimgCalls=scissorCalls=fillRectCalls=0;memset(received,0,sizeof received);memset(&receivedState,0,sizeof receivedState);memset(viewportScale,0,sizeof viewportScale);memset(viewportTrans,0,sizeof viewportTrans);memset(callbackBox,0,sizeof callbackBox);callbackAddr=0;callbackFmt=callbackSiz=callbackWidth=0;}
static void put16(unsigned a,uint16_t x){ram[a]=(uint8_t)(x>>8);ram[a+1]=(uint8_t)x;}
int main(void){GbiDecoder *d=gbi_create();GbiMemory m;GbiCallbacks cb;int r;memset(&cb,0,sizeof cb);cb.tri=triangle;cb.texrect=texrect;cb.viewport=viewport;cb.setcimg=setcimg;cb.setzimg=setzimg;cb.scissor=scissor;cb.fillrect=fillrect;
    check(d!=NULL,"create"); if(!d)return 1;
    reset();vtx(0,11,12,13);vtx(16,21,22,23);vtx(32,31,32,33);cmd(128,0x01003006,0); /* gsSPVertex(v,3,0): w0=G_VTX|3<<12|3<<1 */ cmd(136,0x05000204,0); /* gsSP1Triangle(0,1,2,0), F3DEX2 puts indices*2 in w0 */ cmd(144,0xDF000000,0);m=memory();gbi_reset(d);r=gbi_run(d,&m,128,&cb);check(r==0&&tris==1,"VTX/TRI1 executes");check(received[0].pos[0]==11&&received[1].pos[0]==21&&received[2].pos[0]==31,"TRI1 (0,1,2) callback vertices");
    /* F3DEX2 packs each index as index*2 in the low 7 bits of its byte, so
     * 0x00000204 is (0,1,2): three distinct vertices. The pre-T7 decoder
     * shifted by one more, which turned real data into degenerate triangles. */
    check(received[0].pos[0]!=received[1].pos[0]&&received[1].pos[0]!=received[2].pos[0],"triangle indices are distinct");
    reset();put16(768,120);put16(770,(uint16_t)-120);put16(772,1023);put16(774,0);put16(776,160);put16(778,160);put16(780,0);put16(782,0);
    cmd(128,0xDC000108,768); /* gsSPViewport(vp): gsDma2p G_MOVEMEM, len=16,index=G_MV_VIEWPORT */ cmd(136,0xDB0E0000,0x00001234); /* gsSPPerspNormalize(0x1234): gsMoveWd G_MW_PERSPNORM */ cmd(144,0xDB020000,48); /* gsSPNumLights(2): NUML(2)=2*24 */ cmd(152,0xDB04001C,0x0000FFFE); /* gsMoveWd(G_MW_CLIP,G_MWO_CLIP_RPY,FR_POS_FRUSTRATIO_1) */ cmd(160,0x05000204,0);cmd(168,0xDF000000,0);m=memory();gbi_reset(d);r=gbi_run(d,&m,128,&cb);check(r==0&&viewportCalls==1,"MOVEMEM viewport callback fires");check(viewportScale[0]==120&&viewportScale[1]==-120&&viewportScale[2]==1023&&viewportScale[3]==0&&viewportTrans[0]==160&&viewportTrans[1]==160&&viewportTrans[2]==0&&viewportTrans[3]==0,"viewport callback receives eight signed s16 values");check(receivedState.perspNorm==0x1234&&receivedState.numLights==2&&receivedState.clipRatio[3]==0xfffe,"MOVEWORD PERSPNORM, NUMLIGHT, and CLIP fields decode");
    reset(); /* F3DEX2 gsSPMatrix uses flags^G_MTX_PUSH: first projection load, then modelview push/load and pop. */
    matrix(512,2,3,4);matrix(576,5,7,11);matrix(640,13,17,19);
    cmd(128,0xDA000007,512); /* gsSPMatrix(..., G_MTX_PROJECTION|G_MTX_LOAD): flags ^ G_MTX_PUSH */
    cmd(136,0xDA000002,576); /* gsSPMatrix(..., G_MTX_MODELVIEW|G_MTX_LOAD|G_MTX_PUSH): flags ^ G_MTX_PUSH */
    cmd(144,0xDA000001,640); /* gsSPMatrix(..., G_MTX_MODELVIEW|G_MTX_MUL|G_MTX_NOPUSH): flags ^ G_MTX_PUSH */
    cmd(152,0xD8380002,64);  /* gsSPPopMatrixN(MTX_MODELVIEW,1): gsDma2p idx=2 */
    cmd(160,0xDF000000,0);m=memory();gbi_reset(d);r=gbi_run(d,&m,128,NULL);/* DEC-123: the pop records a fourth entry (the modelview it returns to). */ check(r==0&&gbi_matrix_count(d)==4,"projection load and modelview push/multiply/pop");
    {const float *projection=gbi_projection(d),*loaded=gbi_matrix(d,1);check(projection&&projection[12]==2.0f&&projection[13]==3.0f&&projection[14]==4.0f,"projection/load flags come from low byte");check(loaded&&loaded[0]==1.0f&&loaded[12]==5.0f&&loaded[13]==7.0f&&loaded[14]==11.0f,"inverted PUSH bit pushes modelview on zero bit");}
    {const float *result=gbi_matrix(d,2),*base=gbi_modelview(d);check(result&&result[12]==18.0f&&result[13]==24.0f&&result[14]==30.0f,"modelview push multiply values");check(base&&base[12]==0.0f&&base[13]==0.0f&&base[14]==0.0f,"F3DEX2 pop restores pre-push modelview");}
    /* DEC-85: gbi_matrix_mvp is the combined MV*P in force after the i-th G_MTX.
     * P = translate(2,3,4), M0 = I, M1 = translate(5,7,11), M2 = M1 *
     * translate(13,17,19) = translate(18,24,30). The decoder's element order is
     * N64 M[r][c] = arr[c*4+r], so the translations sit at arr[12..14] and the
     * products at arr[12..14] too: (I*P)[12..14] = (2,3,4), (M1*P)[12..14] =
     * (7,10,15), (M2*P)[12..14] = (20,27,34). */
    {const float *m0=gbi_matrix_mvp(d,0),*m1=gbi_matrix_mvp(d,1),*m2=gbi_matrix_mvp(d,2),*bad=gbi_matrix_mvp(d,4);
     printf("mvp translations: entry0=(%.1f,%.1f,%.1f) entry1=(%.1f,%.1f,%.1f) entry2=(%.1f,%.1f,%.1f)\n",
            m0?m0[12]:-999.0f,m0?m0[13]:-999.0f,m0?m0[14]:-999.0f,
            m1?m1[12]:-999.0f,m1?m1[13]:-999.0f,m1?m1[14]:-999.0f,
            m2?m2[12]:-999.0f,m2?m2[13]:-999.0f,m2?m2[14]:-999.0f);
     check(m0&&m0[0]==1.0f&&m0[12]==2.0f&&m0[13]==3.0f&&m0[14]==4.0f,"mvp entry 0 is I*P (snapshot after a PROJECTION load)");
     check(m1&&m1[0]==1.0f&&m1[12]==7.0f&&m1[13]==10.0f&&m1[14]==15.0f,"mvp entry 1 is M1*P (snapshot after a MODELVIEW load)");
     check(m2&&m2[0]==1.0f&&m2[12]==20.0f&&m2[13]==27.0f&&m2[14]==34.0f,"mvp entry 2 is M2*P (snapshot after a MODELVIEW multiply)");
     check(bad==NULL,"mvp out of range returns NULL");}
    reset();cmd(128,0xDE000000,256); /* gsSPDisplayList(dl): G_DL_PUSH */ cmd(136,0xDF000000,0);cmd(256,0xFC000000,0x12345678);cmd(264,0xDF000000,0);m=memory();gbi_reset(d);r=gbi_run(d,&m,128,NULL);check(r==0,"G_DL call returns");
    reset();cmd(128,0xDE010000,256); /* gsSPBranchList(dl): G_DL_NOPUSH */ cmd(136,0xFC000000,0x87654321);cmd(256,0xDF000000,0);m=memory();gbi_reset(d);r=gbi_run(d,&m,128,NULL);check(r==0,"G_DL branch does not return");
    reset();cmd(128,0xFD1002FF,0x00000300); /* gsDPSetTextureImage(RGBA,16b,256,0x300) */ cmd(136,0xF5400000,0x00000000); /* gsDPSetTile(RGBA,16b,0,0,tile0,...) */ cmd(144,0xF3000000,0x00000000); /* gsDPLoadBlock(tile0,0,0,0,0) */ cmd(152,0xF2000000,0x00000000); /* gsDPSetTileSize(tile0,0,0,0,0) */ cmd(160,0x05000204,0);cmd(168,0xDF000000,0);m=memory();gbi_reset(d);r=gbi_run(d,&m,128,&cb);check(r==0,"texture load commands");check(receivedState.texImageAddr[0]==0x300&&receivedState.tile[0].fmt==2,"texture source address and format reach tile state");
    /* A5: SETTIMG through segment 2 resolves to the segment base plus the low
     * 24 bits, while the raw address stays as written. LOADTLUT resolves too. */
    reset();cmd(128,0xDB060008,0x00300000); /* gsSPSegment(2,0x00300000): G_MOVEWORD w0=G_MW_SEGMENT<<16|2*4 */ cmd(136,0xFD1002FF,0x02000300); /* gsDPSetTextureImage(RGBA,16b,256,0x02000300) */ cmd(144,0xF5400000,0x00000000);cmd(152,0xF3000000,0x00000000);cmd(160,0xF0000000,0x00000000);cmd(168,0x05000204,0);cmd(176,0xDF000000,0);m=memory();gbi_reset(d);r=gbi_run(d,&m,128,&cb);check(r==0,"segment-2 SETTIMG accepted");check(receivedState.texImageAddr[0]==0x02000300,"raw SETTIMG address is kept");check(receivedState.texImagePhys[0]==0x00300300,"SETTIMG through segment 2 resolves to base+offset");check(receivedState.tlutPhys==0x00300300,"LOADTLUT through segment 2 resolves too");
    /* A KSEG0 SETTIMG is left alone by the segment rule. */
    reset();cmd(128,0xFD1002FF,0x80300300); /* gsDPSetTextureImage(RGBA,16b,256,0x80300300) */ cmd(136,0xF5400000,0x00000000);cmd(144,0xF3000000,0x00000000);cmd(152,0x05000204,0);cmd(160,0xDF000000,0);m=memory();gbi_reset(d);r=gbi_run(d,&m,128,&cb);check(r==0,"KSEG0 SETTIMG accepted");check(receivedState.texImagePhys[0]==0x80300300,"KSEG0 SETTIMG is unchanged");
    reset();cmd(128,0xFC129804,0x3F15FFFF); /* gsDPSetCombine: opcode|muxs0, muxs1 */ cmd(136,0x05000204,0);cmd(144,0xDF000000,0);m=memory();gbi_reset(d);r=gbi_run(d,&m,128,&cb);check(r==0,"setcombine accepted");check(receivedState.combine[0]==0xFC129804&&receivedState.combine[1]==0x3F15FFFF,"literal combiner words reach triangle material");
    reset();cmd(128,0xD9FFFBFF,0x00000004); /* gsSPGeometryMode(G_CULL_BACK, G_SHADE): keep-mask ~clear then set */ cmd(136,0x05000204,0);cmd(144,0xDF000000,0);m=memory();gbi_reset(d);r=gbi_run(d,&m,128,&cb);check(r==0&&receivedState.geometryMode==0x00000004,"geometry mode applies keep-mask and set-mask");
    reset();cmd(128,0xD9000000,0x00000402); /* gsSPLoadGeometryMode(G_TEXTURE_ENABLE|G_CULL_BACK) */ cmd(136,0xD9FFFBFF,0x00020000); /* gsSPGeometryMode(G_CULL_BACK,G_LIGHTING) */ cmd(144,0x05000204,0);cmd(152,0xDF000000,0);m=memory();gbi_reset(d);r=gbi_run(d,&m,128,&cb);check(r==0&&receivedState.geometryMode==0x00020002,"geometry keep mask clears only requested bits");
    reset();cmd(128,0xD8000000,64); /* F3DEX2 pop count 1: w1 >> 6 */ cmd(136,0xDA000002,512); /* gsSPMatrix(...,MODELVIEW|LOAD|PUSH), flags^PUSH */ cmd(144,0xD8380002,64); /* gsSPPopMatrixN(MODELVIEW,1): encoded num=64 */ cmd(152,0xDF000000,0);m=memory();gbi_reset(d);r=gbi_run(d,&m,128,NULL);check(r==0&&gbi_matrix_underflows(d)==1&&gbi_matrix_count(d)==2,"initial POPMTX underflows, valid encoded pop decrements and records");
    /* DEC-123: G_MTX_MUL puts the new matrix first, P' = M . P (row vectors),
     * as GLideN64 MultMatrix2(projection, mtx) does (gSP.cpp:179). P = scale
     * 2, M = translate x by 5 in row 3: M . P translates by 10, P . M by 5. */
    {static const int s2[16]={2,0,0,0, 0,2,0,0, 0,0,2,0, 0,0,0,1}, t5[16]={1,0,0,0, 0,1,0,0, 0,0,1,0, 5,0,0,1};
     reset();mat16(512,s2);mat16(576,t5);
     cmd(128,0xDA000007,512); /* gsSPMatrix(..., PROJECTION|LOAD) */
     cmd(136,0xDA000005,576); /* gsSPMatrix(..., PROJECTION|MUL|NOPUSH) */
     cmd(144,0xDF000000,0);m=memory();gbi_reset(d);r=gbi_run(d,&m,128,NULL);
     {const float *p=gbi_projection(d);check(r==0&&p&&p[3]==10.0f&&p[0]==2.0f,"G_MTX_MUL multiplies the new matrix first (M . P)");}}
    /* DEC-123: vertices loaded after G_POPMTX use the modelview the pop
     * returned to: push A (x+7), push B (x+9), pop, G_VTX -> A. */
    {static const int a7[16]={1,0,0,0, 0,1,0,0, 0,0,1,0, 7,0,0,1}, b9[16]={1,0,0,0, 0,1,0,0, 0,0,1,0, 9,0,0,1};
     const float *mv;
     reset();mat16(512,a7);mat16(576,b9);vtx(0,1,2,3);vtx(16,4,5,6);vtx(32,7,8,9);
     cmd(128,0xDA000002,512); /* MODELVIEW|LOAD|PUSH */
     cmd(136,0xDA000002,576); /* MODELVIEW|LOAD|PUSH */
     cmd(144,0xD8380002,64);  /* gsSPPopMatrixN(MODELVIEW,1) */
     cmd(152,0x01003006,0);cmd(160,0x05000204,0);cmd(168,0xDF000000,0);
     m=memory();gbi_reset(d);tris=0;r=gbi_run(d,&m,128,&cb);
     mv=tris==1?gbi_matrix_modelview(d,(int)received[0].mtx):NULL;
     check(r==0&&mv&&mv[3]==7.0f,"G_VTX after G_POPMTX uses the popped-to modelview");}
    reset();matrix(512,1,2,3);{unsigned i;for(i=0;i<33;i++)cmd(128+i*8,0xDA000002,512);cmd(128+33*8,0xDF000000,0);}m=memory();gbi_reset(d);r=gbi_run(d,&m,128,NULL);check(r==0&&gbi_matrix_overflows(d)==1,"32-entry stack's next push is skipped and display list continues");
    reset();cmd(128,0xE4789ABC,0x07012345); /* gsDPTextureRectangle(0x123,0x456,0x789,0xabc,7,...): coords in upper w0, lower w1 */ cmd(136,0xE1000000,0xFEDCBA98); /* gsDPHalf1: texture S/T */ cmd(144,0xF1000000,0x89ABCDEF); /* gsDPHalf2: derivatives */ cmd(152,0xE5789ABC,0x07012345); /* gsDPTextureRectangleFlip(... same bounds ...) */ cmd(160,0xE1000000,0x12345678);cmd(168,0xF1000000,0x9ABCDEF0);cmd(176,0xDF000000,0);m=memory();gbi_reset(d);rectCalls=0;r=gbi_run(d,&m,128,&cb);check(r==0&&rectCalls==2,"TEXRECT and TEXRECTFLIP execute");check(rectValue[0][0]==0x012&&rectValue[0][1]==0x345&&rectValue[0][2]==0x789&&rectValue[0][3]==0xabc&&rectValue[0][4]==7&&rectValue[0][5]==-292&&rectValue[0][6]==-17768&&rectValue[0][7]==-30293&&rectValue[0][8]==-12817&&rectValue[0][9]==0,"TEXRECT coordinates, tile and signed S/T derivatives decode");check(rectValue[1][9]==1&&rectValue[1][5]==0x1234&&rectValue[1][6]==0x5678&&rectValue[1][7]==(int16_t)0x9abc&&rectValue[1][8]==(int16_t)0xdef0,"TEXRECTFLIP carries its own signed coordinates and flip flag");
    reset();m=memory();gbi_reset(d);r=gbi_run(d,&m,5000,NULL);check(r<0,"bad address is error");
    reset();{unsigned a;for(a=128;a<128+40*8;a+=8)cmd(a,0xDE000000,a+8);cmd(128+40*8,0xDF000000,0);}m=memory();gbi_reset(d);r=gbi_run(d,&m,128,NULL);check(r<0,"DL stack overflow is error");
    /* DEC-116: a new task keeps the RDP's state and clears the RSP's.
     *
     * cap_15800's TEXRECT task (0x80159600) issues no G_SETCOMBINE at all and
     * relies on the previous task's FC129804/3F15FFFF. GLideN64's
     * RSP_ProcessDList resets gSP only; gDP.combine survives until
     * RSP_SetDefaultState (RSP.cpp:206-224, called only from RSP_Init). bt used
     * to memset the whole GbiState per task, so the TEXRECTs drew with 0/0,
     * which the uber-shader's BT_CC_CUSTOM path evaluates as black.
     *
     * List 1 (128) sets the combiner, blend colour and geometry mode and draws;
     * list 2 (256) draws without setting any of them. gbi_reset_task between the
     * runs must keep the RDP three and clear the RSP one. */
    {
        reset();
        vtx(1024,1,2,3);vtx(1040,4,5,6);vtx(1056,7,8,9);
        cmd(128,0xFC129804,0x3F15FFFF);         /* gsDPSetCombine */
        cmd(136,0xF9000000,0x00000080);         /* gsDPSetBlendColor */
        cmd(144,0xD9000000,0x00000400);         /* gsSPLoadGeometryMode(G_CULL_BACK) */
        cmd(152,0x01003006,1024);               /* gsSPVertex(v,3,0) */
        cmd(160,0x05000204,0);                  /* gsSP1Triangle */
        cmd(168,0xDF000000,0);
        cmd(256,0x01003006,1024);               /* list 2: vertex load only */
        cmd(264,0x05000204,0);                  /* gsSP1Triangle */
        cmd(272,0xDF000000,0);
        m=memory();
        gbi_reset(d);
        r=gbi_run(d,&m,128,&cb);
        check(r==0&&tris==1,"DEC-116 list 1 draws");
        check(receivedState.combine[0]==0xFC129804&&
              receivedState.combine[1]==0x3F15FFFF&&
              receivedState.blend[3]==0x80&&
              receivedState.geometryMode==0x00000400,
              "DEC-116 list 1 sees its own state");

        tris=0;memset(&receivedState,0,sizeof receivedState);
        gbi_reset_task(d);
        r=gbi_run(d,&m,256,&cb);
        check(r==0&&tris==1,"DEC-116 list 2 draws");
        check(receivedState.combine[0]==0xFC129804&&
              receivedState.combine[1]==0x3F15FFFF,
              "DEC-116 list 2 still sees list 1's combiner (gDP survives)");
        check(receivedState.blend[3]==0x80,
              "DEC-116 list 2 still sees list 1's blend colour");
        check(receivedState.geometryMode==0,
              "DEC-116 list 2 does not see list 1's geometry mode (gSP resets)");
    }
    /* DEC-125: G_SETPRIMDEPTH (0xEE) stores z = w1[31:16] as
     * _FIXED2FLOAT(z,15) = z/32768 (gDP.cpp:114, RDP.cpp:169-173), defaults to
     * 0.0 (gDPInfo zero-init) and is RDP state, so gbi_reset_task keeps it. */
    reset();vtx(0,11,12,13);vtx(16,21,22,23);vtx(32,31,32,33);
    cmd(128,0x01003006,0);cmd(136,0x05000204,0);cmd(144,0xDF000000,0);
    m=memory();gbi_reset(d);r=gbi_run(d,&m,128,&cb);
    check(r==0&&tris==1&&receivedState.primDepth==0.0f,"DEC-125 primDepth defaults to 0.0");
    reset();vtx(0,11,12,13);vtx(16,21,22,23);vtx(32,31,32,33);
    cmd(128,0xEE000000,0x40000000);cmd(136,0x01003006,0);cmd(144,0x05000204,0);
    cmd(152,0xDF000000,0);
    cmd(256,0x01003006,0);cmd(264,0x05000204,0);cmd(272,0xDF000000,0);
    m=memory();gbi_reset(d);r=gbi_run(d,&m,128,&cb);
    check(r==0&&tris==1&&receivedState.primDepth==0.5f,"DEC-125 G_SETPRIMDEPTH z=0x4000 decodes as 0.5");
    tris=0;gbi_reset_task(d);r=gbi_run(d,&m,256,&cb);
    check(r==0&&tris==1&&receivedState.primDepth==0.5f,"DEC-125 primDepth survives gbi_reset_task (gDP state)");
    /* DEC-129: 1819's / 1946's front and back face: the same three vertices,
     * the back face in reverse order. Both start at the same (lowest) vertex,
     * and every rotation of a triangle picks the same vertex. */
    {GbiVtx f[3],b[3];int i,k,j;memset(f,0,sizeof f);memset(b,0,sizeof b);
     f[0].pos[0]=-163;f[0].pos[1]=-80;f[1].pos[0]=77;f[1].pos[1]=-80;f[2].pos[0]=77;f[2].pos[1]=160;
     b[0]=f[0];b[1]=f[2];b[2]=f[1];
     check(gbi_tri_first_corner(f)==0&&gbi_tri_first_corner(b)==0,"DEC-129 a face and its reverse start at the same vertex");
     for(i=0;i<3;i++){GbiVtx r3[3];for(k=0;k<3;k++)r3[k]=b[(k+i)%3];j=gbi_tri_first_corner(r3);
      check(r3[j].pos[0]==-163&&r3[j].pos[1]==-80,"DEC-129 every rotation starts at the lowest vertex");}
     f[1].pos[0]=-163;f[1].pos[1]=-80;f[1].pos[2]=-5;   /* tie on x and y: z decides */
     check(gbi_tri_first_corner(f)==1,"DEC-129 a tie on x and y goes to the lower z");}
    gbi_destroy(d);if(failures){fprintf(stderr,"%d tests failed\n",failures);return 1;}puts("test_gbi: all checks passed");return 0;}
