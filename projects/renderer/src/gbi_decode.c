#include "gbi_decode.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define CACHE 32
#define MSTACK 33 /* GLideN64 stackSize defaults to 32 plus base matrix */
#define G_TEXTURE_GEN        0x00040000u  /* GLideN64 GBI.h:83 */
#define G_TEXTURE_GEN_LINEAR 0x00080000u  /* GLideN64 GBI.h:84 */
#define MATRIX_TABLE 8192
#define STEP_LIMIT 4000000
#define CALL_LIMIT 32
#define PI 3.14159265358979323846

typedef struct { uint32_t pc; } DlFrame;
struct GbiDecoder {
    GbiState st;
    GbiVtx vtx[CACHE];
    uint8_t vtxValid[CACHE];   /* 1 when the slot holds a vertex loaded since reset */
    uint8_t vtxV0[CACHE];      /* 1 when that load had v0 != 0 */
    float model[MSTACK][16], projection[16];
    float matrixTable[MATRIX_TABLE][16];
    float modelviewTable[MATRIX_TABLE][16];
    /* DEC-85: the combined modelview*projection in force after the same G_MTX,
     * so a vertex can carry the matrix it was loaded under. */
    float mvpTable[MATRIX_TABLE][16];
    int mdepth, matrixCount;
    uint32_t imageAddr;
    uint32_t imagePhys;        /* A5: imageAddr resolved through the segment table */
    uint8_t imageFmt, imageSiz;
    uint32_t matrixUnderflows;
    uint32_t matrixOverflows;
    uint64_t vertexLoadCount;
    uint64_t opcodeCount[256];
    uint64_t commandCount;     /* commands executed since reset */
    int lastError;             /* the last negative gbi_run result, 0 if none */
    uint32_t errorCount;       /* gbi_run calls that returned an error */
    int skipNextDl;            /* phase C: skip the next G_DL (0xDE) */
};
static void identity(float *m) { int i; memset(m,0,16*sizeof(float)); for(i=0;i<4;i++)m[i*5]=1.0f; }
static void mul(float *out,const float *a,const float *b) { int r,c,k; float t[16]; for(c=0;c<4;c++)for(r=0;r<4;r++){ t[c*4+r]=0;for(k=0;k<4;k++)t[c*4+r]+=a[k*4+r]*b[c*4+k]; } memcpy(out,t,sizeof t); }
/* Linear offset of an N64 address in the image, and a range check. Segment
 * addresses are resolved first, as the display list sees them. */
static int image_offset(const GbiMemory *m,uint32_t a,size_t n,size_t *off) {
    uint64_t o; unsigned s=(a>>24)&15;
    if(!m||!m->ram)return -1;
    if((a>>24)>=1 && (a>>24)<=15) a=m->segment[s]+(a&0xffffff);
    if(a>=m->ramBase) o=(uint64_t)a-m->ramBase;
    else o=a;
    if(o+n>m->ramSize || o+n<o)return -1;
    /* Word-swapped: byte a is at ram[(a-base) ^ 3], so the span can reach the
     * next word's first bytes. Check the highest byte actually touched. */
    if(m->wordSwapped && (((size_t)(o+n-1)|3u)>=m->ramSize))return -1;
    *off=(size_t)o; return 0;
}
int gbi_read_bytes(const GbiMemory *m,uint32_t a,void *out,size_t n) {
    size_t off,i; uint8_t *o=(uint8_t*)out;
    if(n==0)return 0;
    if(image_offset(m,a,n,&off))return -1;
    if(!m->wordSwapped) memcpy(o,m->ram+off,n);
    else for(i=0;i<n;i++) o[i]=m->ram[(off+i)^3u];
    return 0;
}
/* A5: an N64 address as the segment table in force resolves it. Segments 1-15
 * map to segment[s] + low 24 bits, exactly as image_offset resolves G_DL,
 * G_VTX and G_MTX targets. Segment 0 and KSEG0 addresses (0x80-0xBF) are left
 * as they are; so is a physical address. */
static uint32_t resolve_segment(const GbiMemory *m,uint32_t a) {
    unsigned seg=(a>>24)&15;
    if(!m)return a;
    if((a>>24)>=1 && (a>>24)<=15) return m->segment[seg]+(a&0xffffffu);
    return a;
}
uint8_t gbi_read8(const GbiMemory *m,uint32_t a) { uint8_t v=0; if(gbi_read_bytes(m,a,&v,1))return 0; return v; }
uint16_t gbi_read16(const GbiMemory *m,uint32_t a) { uint8_t b[2]; if(gbi_read_bytes(m,a,b,2))return 0; return (uint16_t)(((uint16_t)b[0]<<8)|b[1]); }
uint32_t gbi_read32(const GbiMemory *m,uint32_t a) { uint8_t b[4]; if(gbi_read_bytes(m,a,b,4))return 0; return ((uint32_t)b[0]<<24)|((uint32_t)b[1]<<16)|((uint32_t)b[2]<<8)|b[3]; }
GbiDecoder *gbi_create(void) { GbiDecoder *d=(GbiDecoder*)calloc(1,sizeof *d); if(d)gbi_reset(d); return d; }
void gbi_destroy(GbiDecoder *d) { free(d); }
void gbi_reset(GbiDecoder *d) { int i; if(!d)return; memset(d,0,sizeof *d); /* also clears skipNextDl (phase C) */ identity(d->model[0]); identity(d->projection); d->mdepth=1; for(i=0;i<8;i++)d->st.texImageAddr[i]=0;
    /* DEC-96: GLideN64's default LookAt (RSP_SetDefaultState, RSP.cpp:214-215):
     * xyz[0] = (0,1,0), xyz[1] = (1,0,0), enabled. gSPLookAt normalizes the
     * records; the stored directions are kept un-normalized here because
     * gbi_texgen_st normalizes the inverse-transformed result anyway, and a
     * uniform scale drops out of that. */
    d->st.lookat[0][1]=1.0f; d->st.lookat[1][0]=1.0f; d->st.lookatEnable=1; }
/* DEC-116: a new graphics task resets the RSP's state but NOT the RDP's.
 *
 * GLideN64's RSP_ProcessDList (RSP.cpp:124-155) resets only the gSP half:
 * geometry mode, the matrix stack, the vertex cache and tri_num. The RDP
 * registers live in gDPInfo (gDP.h:133-215) and survive until
 * RSP_SetDefaultState, which only RSP_Init calls (RSP.cpp:206-224, :359). The
 * combine words, other mode, env/prim/blend colours, tile descriptors and the
 * texture image address are therefore still in force when a task draws without
 * setting them.
 *
 * cap_15800 needs this: its 34 TEXRECTs (task 9, display list 0x80159600) never
 * issue G_SETCOMBINE, so the previous task's FC129804/3F15FFFF must still be
 * active. bt used to memset it to 0/0, and the uber-shader's BT_CC_CUSTOM path
 * then evaluated (0-0)*0+0 for every channel: the present was black.
 *
 * gSP half: cleared here, including the RSP texture-enable block (texOn,
 * texTile, texLevels, texScale*), which gSPTexture sets (RSP.cpp:209). GLideN64
 * leaves texturePersp on across tasks (RSP.cpp:155); bt keeps it here so a task
 * that draws before setting it samples the same way GLideN64 does.
 *
 * The matrix stack, the vertex cache and the per-run counters are rebuilt by
 * gbi_reset, exactly as they are at the start of a task in the ucode. */
void gbi_reset_task(GbiDecoder *d) {
    GbiState gdp;
    int i;
    if(!d)return;
    gdp=d->st;          /* keep the RDP half */
    gbi_reset(d);       /* matrices, vertex cache, counters, defaults */
    d->st=gdp;          /* put the RDP half back */
    d->st.geometryMode=0;
    d->st.numLights=0;
    for(i=0;i<4;i++)d->st.clipRatio[i]=0;
    d->st.perspNorm=0;
    d->st.fogMul=d->st.fogOff=0;
    d->st.lightMoveCount=0;
    memset(d->st.lights,0,sizeof d->st.lights);
    d->st.lookat[0][0]=d->st.lookat[0][2]=0.0f;
    d->st.lookat[1][1]=d->st.lookat[1][2]=0.0f;
    d->st.lookat[0][1]=1.0f; d->st.lookat[1][0]=1.0f;
    d->st.lookatEnable=1;
    d->st.texOn=0; d->st.texTile=0; d->st.texLevels=0;
    d->st.texScaleS=d->st.texScaleT=0;
}
int gbi_matrix_count(const GbiDecoder *d) { return d?d->matrixCount:0; }
uint32_t gbi_matrix_underflows(const GbiDecoder *d) { return d?d->matrixUnderflows:0; }
uint32_t gbi_matrix_overflows(const GbiDecoder *d) { return d?d->matrixOverflows:0; }
uint64_t gbi_vertex_load_count(const GbiDecoder *d) { return d ? d->vertexLoadCount : 0; }
uint64_t gbi_opcode_count(const GbiDecoder *d, uint8_t opcode) { return d ? d->opcodeCount[opcode] : 0; }
uint64_t gbi_command_count(const GbiDecoder *d) { return d ? d->commandCount : 0; }
/* Top of the modelview stack: what the next triangle would be transformed by. */
const float *gbi_modelview(const GbiDecoder *d) { return d ? d->model[d->mdepth - 1] : NULL; }
/* Matrix table: entry i is the matrix the i-th G_MTX changed (or, after a
 * G_POPMTX, the modelview it popped back to); see record_matrix. */
const float *gbi_matrix(const GbiDecoder *d, int i) {
    return d && i >= 0 && i < d->matrixCount ? d->matrixTable[i] : NULL;
}
/* DEC-85: the MV*P combined in force after the i-th G_MTX. The decoder's
 * matrices are row-vector, N64 element order: M[r][c] = m[c*4+r], so
 * (MV*P)[r][c] = sum_k MV[r][k]*P[k][c] = sum_k mv[k*4+r]*pj[c*4+k]. */
const float *gbi_matrix_mvp(const GbiDecoder *d, int i) {
    return d && i >= 0 && i < d->matrixCount ? d->mvpTable[i] : NULL;
}
const float *gbi_matrix_modelview(const GbiDecoder *d, int i) {
    return d && i >= 0 && i < d->matrixCount ? d->modelviewTable[i] : NULL;
}
const float *gbi_projection(const GbiDecoder *d) { return d ? d->projection : NULL; }
static int load_matrix(const GbiMemory *m,uint32_t a,float *out) {
    size_t off; int i;
    if(image_offset(m,a,64,&off))return -1;
    (void)off;
    for(i=0;i<16;i++){
        uint16_t hi=gbi_read16(m,a+(uint32_t)((i/4)*8+(i%4)*2));
        uint16_t lo=gbi_read16(m,a+(uint32_t)(32+(i/4)*8+(i%4)*2));
        int32_t v=((int32_t)(int16_t)hi<<16)|lo;
        out[(i%4)*4+i/4]=(float)v/65536.0f;
    }
    return 0;
}
/* Append the matrix state after a G_MTX or G_POPMTX to the table: dst (the
 * matrix that changed), the modelview top, and their combined MV*P for the
 * per-vertex clip transform (MV kept separately for GLideN64-style light
 * transforms). A G_VTX records the newest entry as its vertices' matrix. */
static void record_matrix(GbiDecoder *d,const float *dst) {
    int c2,r2,k2; const float *mvtop=d->model[d->mdepth-1];
    if(d->matrixCount>=MATRIX_TABLE)return;
    memcpy(d->matrixTable[d->matrixCount],dst,64);
    memcpy(d->modelviewTable[d->matrixCount],mvtop,64);
    for(c2=0;c2<4;c2++)for(r2=0;r2<4;r2++){float s2=0;for(k2=0;k2<4;k2++)s2+=mvtop[k2*4+r2]*d->projection[c2*4+k2];d->mvpTable[d->matrixCount][c2*4+r2]=s2;}
    d->matrixCount++;
}
static void tri(GbiDecoder *d,const GbiCallbacks *cb,int a,int b,int c,int op) { GbiVtx v[3]; int i,ix[3]; if(!cb||!cb->tri)return; ix[0]=a&31;ix[1]=b&31;ix[2]=c&31; for(i=0;i<3;i++){ v[i]=d->vtx[ix[i]]; v[i].loaded=d->vtxValid[ix[i]]; v[i].v0off=d->vtxV0[ix[i]]; v[i].opcode=(uint8_t)op; } cb->tri(cb->user,v,&d->st); }
/* F3DEX2 G_SETOTHERMODE_H/L: w0 bits 0-7 are len-1, bits 8-15 are 32-sft-len,
 * so the field starts at sft and is len bits wide. w1 holds the new bits. A
 * whole-word assignment loses every other field: the ROM sets the render mode
 * with a 29-bit write and then the alpha compare with a 2-bit write, and the
 * 2-bit write used to erase the render mode (all of it), leaving othermodeL
 * = 1 on most models. */
static uint32_t othermode_merge(uint32_t cur,uint32_t w0,uint32_t w1) {
    unsigned len=((w0>>0)&0xff)+1, off=(w0>>8)&0xff;
    int shift;
    uint32_t mask;
    if(off>32)off=32;
    shift=32-(int)off-(int)len;
    if(shift<0)shift=0;
    if(len>(unsigned)(32-shift))len=(unsigned)(32-shift);
    if(len==0)return cur;
    mask=len>=32?0xffffffffu:(((1u<<len)-1u)<<shift);
    return (cur&~mask)|(w1&mask);
}
/* DEC-132: record a TMEM write (see GbiState.tmemLoad). Every older record
 * whose words overlap [tmem, tmem + words) is dropped; kind 0 only drops
 * (G_LOADTLUT). The newest record goes in a free slot, else replaces the
 * oldest (the array is kept oldest first). */
static void tmem_record(GbiState *st, unsigned tmem, unsigned words, int kind,
                        uint32_t addr, uint32_t phys, unsigned uls, unsigned ult,
                        unsigned imageWidth, unsigned imageSize, unsigned line) {
    int i, n = 0;
    unsigned lo = tmem & 0x1ffu, hi;
    if (words == 0) words = 1;
    hi = lo + words;
    for (i = 0; i < 8; i++) {
        unsigned a, b;
        if (!st->tmemLoad[i].kind) continue;
        a = st->tmemLoad[i].tmem; b = a + st->tmemLoad[i].words;
        if (a < hi && lo < b) continue;              /* overwritten: drop */
        if (n != i) st->tmemLoad[n] = st->tmemLoad[i];
        n++;
    }
    for (i = n; i < 8; i++) memset(&st->tmemLoad[i], 0, sizeof st->tmemLoad[i]);
    if (!kind) return;
    if (n == 8) {                                      /* full: drop the oldest */
        memmove(&st->tmemLoad[0], &st->tmemLoad[1], 7 * sizeof st->tmemLoad[0]);
        n = 7;
    }
    st->tmemLoad[n].addr = addr; st->tmemLoad[n].phys = phys;
    st->tmemLoad[n].tmem = (uint16_t)lo; st->tmemLoad[n].words = (uint16_t)words;
    st->tmemLoad[n].uls = (uint16_t)uls; st->tmemLoad[n].ult = (uint16_t)ult;
    st->tmemLoad[n].imageWidth = (uint16_t)imageWidth;
    st->tmemLoad[n].imageSize = (uint8_t)imageSize;
    st->tmemLoad[n].kind = (uint8_t)kind;
    st->tmemLoad[n].line = (uint8_t)line;
}

int gbi_tmem_source(const GbiState *st, int t, uint32_t *phys, uint32_t *raw,
                    int *rowBytes) {
    int i;
    unsigned tm;
    if (!st || t < 0 || t > 7) return 0;
    tm = st->tile[t].tmem;
    for (i = 7; i >= 0; i--) {                       /* newest first */
        unsigned a = st->tmemLoad[i].tmem, off;
        if (!st->tmemLoad[i].kind || tm < a || tm >= a + st->tmemLoad[i].words) continue;
        off = (tm - a) * 8u;
        if (st->tmemLoad[i].kind == 1) {
            /* G_LOADBLOCK: TMEM holds the image bytes in order. */
            *phys = st->tmemLoad[i].phys + off;
            *raw = st->tmemLoad[i].addr + off;
            *rowBytes = (int)st->tile[t].line * 8;
        } else {
            /* G_LOADTILE: each TMEM row of `line` words is one image row of
             * bpl bytes, starting at the load's (uls, ult). */
            unsigned sz = st->tmemLoad[i].imageSize;
            uint32_t bpl = ((uint32_t)st->tmemLoad[i].imageWidth << sz) >> 1;
            unsigned rowW = (unsigned)st->tmemLoad[i].line * 8u;
            uint32_t base = (uint32_t)(st->tmemLoad[i].ult >> 2) * bpl +
                            ((((uint32_t)st->tmemLoad[i].uls >> 2) << sz) >> 1);
            uint32_t rel = rowW ? (off / rowW) * bpl + off % rowW : off;
            *phys = st->tmemLoad[i].phys + base + rel;
            *raw = st->tmemLoad[i].addr + base + rel;
            *rowBytes = (int)bpl;
        }
        return 1;
    }
    return 0;
}

static int gbi_run_impl(GbiDecoder *d,const GbiMemory *mem,uint32_t addr,const GbiCallbacks *cb) {
    DlFrame stack[CALL_LIMIT]; int sp=0,steps=0; uint32_t pc=addr; size_t cmdOff; GbiMemory work;
    if(!d||!mem)return -1;
    work=*mem;
    for(;;) {
        uint32_t w0,w1; unsigned op;
        if(++steps>STEP_LIMIT)return -3;
        if(image_offset(&work,pc,8,&cmdOff))return -1;
        w0=gbi_read32(&work,pc);w1=gbi_read32(&work,pc+4);op=w0>>24;pc+=8;d->opcodeCount[op]++;d->commandCount++;
        switch(op) {
        case 0x01: { unsigned n=(w0>>12)&255, end=(w0>>1)&127, first=end-n; unsigned i; size_t off;
            if(n>32 || image_offset(&work,w1,(size_t)n*16,&off))return -1;
            d->vertexLoadCount+=n;
            for(i=0;i<n;i++){ uint32_t a=w1+(uint32_t)(i*16); GbiVtx *o=&d->vtx[(first+i)&31];
                o->pos[0]=(int16_t)gbi_read16(&work,a);o->pos[1]=(int16_t)gbi_read16(&work,a+2);o->pos[2]=(int16_t)gbi_read16(&work,a+4);
                o->st[0]=(int16_t)gbi_read16(&work,a+8);o->st[1]=(int16_t)gbi_read16(&work,a+10);
                o->rgba[0]=gbi_read8(&work,a+12);o->rgba[1]=gbi_read8(&work,a+13);o->rgba[2]=gbi_read8(&work,a+14);o->rgba[3]=gbi_read8(&work,a+15);
                o->mtx=(uint16_t)(d->matrixCount?d->matrixCount-1:0);o->src=(uint32_t)(off+i*16);
                d->vtxValid[(first+i)&31]=1; d->vtxV0[(first+i)&31]=(first!=0); }
            break; }
        case 0x05: { unsigned a=((w0>>17)&0x7f),b=((w0>>9)&0x7f),c=((w0>>1)&0x7f);tri(d,cb,a,b,c,0x05);break; }
        case 0x06: { unsigned a=((w0>>17)&0x7f),b=((w0>>9)&0x7f),c=((w0>>1)&0x7f),x=((w1>>17)&0x7f),y=((w1>>9)&0x7f),z=((w1>>1)&0x7f);tri(d,cb,a,b,c,0x06);tri(d,cb,x,y,z,0x06);break; }
        case 0x07: { unsigned a=((w0>>17)&0x7f),b=((w0>>9)&0x7f),c=((w0>>1)&0x7f),x=((w1>>17)&0x7f),y=((w1>>9)&0x7f),z=((w1>>1)&0x7f);tri(d,cb,a,b,c,0x07);tri(d,cb,x,y,z,0x07);break; }
        case 0xDE: { uint32_t target=w1; int branch=((w0>>16)&0xff)!=0;
            /* Phase C: a mesh marker drew this display list's mesh, so the
             * G_DL that follows it must not run (the mesh replaced it). */
            if(d->skipNextDl){ d->skipNextDl=0; break; }
            if(!branch){if(sp>=CALL_LIMIT)return -4;stack[sp++].pc=pc;} pc=target;break; }
        case 0xDF: if(sp==0)return 0; else { pc=stack[--sp].pc; } break;
        case 0xDA: { float m[16],*dst; unsigned flags=(w0&0xff)^1u; int proj=(flags&4)!=0,load=(flags&2)!=0,push=(flags&1)!=0;
            if(load_matrix(&work,w1,m))return -1;
            if(proj)dst=d->projection; else { if(push){if(d->mdepth<MSTACK){memcpy(d->model[d->mdepth],d->model[d->mdepth-1],64);d->mdepth++;}else d->matrixOverflows++;}dst=d->model[d->mdepth-1]; }
            /* DEC-123: G_MTX_MUL makes the new matrix the first factor,
             * dst = m . dst (row vectors: the new transform applies before
             * the current one), as GLideN64 MultMatrix2(dst, mtx) does
             * (gSP.cpp:179,192; 3DMath.cpp:4-14 computes dest = m1 . m0).
             * dst . m put the file-select overlay's projection translation
             * outside its scale and threw the hand and icons off screen. */
            if(load)memcpy(dst,m,64);else mul(dst,m,dst); record_matrix(d,dst); break; }
        /* DEC-123: a pop changes the modelview later G_VTX loads use (GLideN64
         * transforms each vertex with the combined matrix in force at G_VTX),
         * so it gets a table entry too. Without it, the vertices a skinned
         * model loads after G_POPMTX kept the child bone's matrix: the
         * file-select hand drew its fingers apart from its palm. */
        case 0xD8: { unsigned n=(w1>>6)&0xffff; if(n<d->mdepth){d->mdepth-=n;record_matrix(d,d->model[d->mdepth-1]);}else d->matrixUnderflows++;break; }
        case 0xD9: d->st.geometryMode=(d->st.geometryMode&(w0&0xffffffu))|w1;break;
        case 0xD7: d->st.texOn=(w0&0xff)!=0;d->st.texTile=(uint8_t)((w0>>8)&7);d->st.texLevels=(uint8_t)((w0>>11)&7);d->st.texScaleS=(uint16_t)(w1>>16);d->st.texScaleT=(uint16_t)w1;break;
        case 0xDB: { unsigned idx=(w0>>16)&255, offset=w0&0xffff;
            if(idx==0x06 && offset<64 && (offset&3)==0)work.segment[offset>>2]=w1&0x00ffffffu;
            else if(idx==0x0e)d->st.perspNorm=(uint16_t)w1;
            else if(idx==0x02)d->st.numLights=w1/24;
            else if(idx==0x08){ d->st.fogMul=(int16_t)(w1>>16); d->st.fogOff=(int16_t)w1; }
            else if(idx==0x04){ unsigned slot=offset==0x00?0:offset==0x04?1:offset==0x14?2:offset==0x1c?3:4; if(slot<4)d->st.clipRatio[slot]=w1; }
            break; }
        case 0xDC: { unsigned idx=w0&0xff; unsigned moveOff=((w0>>8)&0xffu)*8u; size_t off;
            if(idx==0x0a && moveOff<48u && moveOff%24u==0 &&
               image_offset(&work,w1,12,&off)==0) {
                /* DEC-96: F3DEX2 MoveMem G_MV_LIGHT with offset < 48 is a
                 * LookAt record (GLideN64 uCodes/F3DEX2.cpp:35-43: n =
                 * offset/24, n < 2 -> gSPLookAt). Same 12-byte Light layout as
                 * the light records below: bytes 9,10,11 hold z,y,x as s8
                 * (GBI.h:472-477). gSPLookAt (gSP.cpp:440-446) stores the raw
                 * direction, then normalizes and sets
                 * lookatEnable = (n==0) || (n==1 && (x||y)); the raw value is
                 * stored here because gbi_texgen_st normalizes the transformed
                 * result anyway (a uniform scale drops out). */
                unsigned n=moveOff/24u;
                uint8_t raw[12];
                if(gbi_read_bytes(&work,w1,raw,sizeof(raw))==0) {
                    d->st.lookat[n][0]=(int8_t)raw[11]*(1.0f/127.0f);
                    d->st.lookat[n][1]=(int8_t)raw[10]*(1.0f/127.0f);
                    d->st.lookat[n][2]=(int8_t)raw[9]*(1.0f/127.0f);
                    d->st.lookatEnable=(uint8_t)((n==0)||(n==1&&(raw[11]!=0||raw[10]!=0)));
                }
            } else if(idx==0x0a && moveOff>=48u && moveOff<48u+12u*24u &&
               moveOff%24u==0 &&
               image_offset(&work,w1,12,&off)==0) {
                unsigned light=moveOff/24u-2u;
                uint8_t raw[12];
                if(gbi_read_bytes(&work,w1,raw,sizeof(raw))==0 && light<12u) {
                    d->st.lights[light].color[0]=raw[3]*(1.0f/255.0f);
                    d->st.lights[light].color[1]=raw[2]*(1.0f/255.0f);
                    d->st.lights[light].color[2]=raw[1]*(1.0f/255.0f);
                    d->st.lights[light].color2[0]=raw[7]*(1.0f/255.0f);
                    d->st.lights[light].color2[1]=raw[6]*(1.0f/255.0f);
                    d->st.lights[light].color2[2]=raw[5]*(1.0f/255.0f);
                    d->st.lights[light].dir[0]=(int8_t)raw[11]*(1.0f/127.0f);
                    d->st.lights[light].dir[1]=(int8_t)raw[10]*(1.0f/127.0f);
                    d->st.lights[light].dir[2]=(int8_t)raw[9]*(1.0f/127.0f);
                    d->st.lights[light].valid=1;
                    d->st.lightMoveCount++;
                }
            } else if(idx==0x08 && cb&&cb->viewport){ int16_t scale[4],trans[4]; unsigned i;
                if(image_offset(&work,w1,16,&off))return -1;
                for(i=0;i<4;i++){scale[i]=(int16_t)gbi_read16(&work,w1+i*2);trans[i]=(int16_t)gbi_read16(&work,w1+8+i*2);}
                cb->viewport(cb->user,scale,trans);
            }
            break; }
        case 0xE2: d->st.othermodeL=othermode_merge(d->st.othermodeL,w0,w1);break;
        case 0xE3: d->st.othermodeH=othermode_merge(d->st.othermodeH,w0,w1);break;
        case 0xEF: d->st.othermodeH=w0&0xffffffu;d->st.othermodeL=w1;break;
        case 0xFC:d->st.combine[0]=w0;d->st.combine[1]=w1;break;
        /* DEC-125: G_SETPRIMDEPTH: z = w1[31:16], dz = w1[15:0]; primDepth.z
         * = _FIXED2FLOAT(z,15) (gDP.cpp:114). The state is RDP (gDPInfo), so
         * gbi_reset_task keeps it. */
        case 0xEE:d->st.primDepth=(float)((w1>>16)&0xffffu)*(1.0f/32768.0f);break;
        case 0xFA: d->st.prim[0]=w1>>24;d->st.prim[1]=w1>>16;d->st.prim[2]=w1>>8;d->st.prim[3]=w1;d->st.primLodFrac=(uint8_t)(w0);break;
        case 0xFB: d->st.env[0]=w1>>24;d->st.env[1]=w1>>16;d->st.env[2]=w1>>8;d->st.env[3]=w1;break;
        case 0xF8: d->st.fog[0]=w1>>24;d->st.fog[1]=w1>>16;d->st.fog[2]=w1>>8;d->st.fog[3]=w1;break;
        case 0xF9: d->st.blend[0]=w1>>24;d->st.blend[1]=w1>>16;d->st.blend[2]=w1>>8;d->st.blend[3]=w1;break;
        case 0xF7: d->st.fill[0]=w1>>24;d->st.fill[1]=w1>>16;d->st.fill[2]=w1>>8;d->st.fill[3]=w1;break;
        case 0xFD: d->imageAddr=w1;d->imagePhys=resolve_segment(&work,w1);d->imageFmt=(uint8_t)((w0>>21)&7);d->imageSiz=(uint8_t)((w0>>19)&3);d->st.imageWidth=(uint16_t)((w0&0xfffu)+1u);d->st.imageSize=d->imageSiz;d->st.texImageAddr[0]=w1; d->st.texImagePhys[0]=d->imagePhys; break;
        case 0xF5: { unsigned t=(w1>>24)&7; d->st.tile[t].fmt=(w0>>21)&7;d->st.tile[t].siz=(w0>>19)&3;d->st.tile[t].line=(w0>>9)&0x1ff;d->st.tile[t].tmem=w0&0x1ff;d->st.tile[t].palette=(w1>>20)&15;d->st.tile[t].cmt=(w1>>18)&3;d->st.tile[t].maskT=(w1>>14)&15;d->st.tile[t].shiftT=(w1>>10)&15;d->st.tile[t].cms=(w1>>8)&3;d->st.tile[t].maskS=(w1>>4)&15;d->st.tile[t].shiftS=w1&15; break; }
        case 0xF3: case 0xF4: case 0xF0: {
            unsigned t=(w1>>24)&7;
            if(op==0xF0) {
                d->st.tlutAddr=d->imageAddr;
                d->st.tlutPhys=d->imagePhys;
                d->st.tlutCount=(uint16_t)(((w1>>14)&0x3ff)+1);
                /* DEC-132: the palette overwrites whatever TMEM held there. */
                tmem_record(&d->st,d->st.tile[t].tmem,d->st.tlutCount,0,0,0,0,0,0,0,0);
            } else if(t<8) {
                d->st.texImageAddr[t]=d->imageAddr;
                d->st.texImagePhys[t]=d->imagePhys;
                d->st.loadKind[t]=(uint8_t)(op==0xF3?1:2);
                /* GLideN64 gDPLoadTile/gDPLoadBlock both call
                 * gDPSetTileSize(tile, uls, ult, lrs, ...). These load bounds
                 * are distinct from the render tile's later sampled window. */
                d->st.tile[t].uls=(uint16_t)((w0>>12)&0xfffu);
                d->st.tile[t].ult=(uint16_t)(w0&0xfffu);
                d->st.tile[t].lrs=(uint16_t)((w1>>12)&0xfffu);
                if(op==0xF4)
                    d->st.tile[t].lrt=(uint16_t)(w1&0xfffu);
                /* DEC-87: G_LOADBLOCK carries row stride as dxt (w1 bits
                 * 0-11), inverse CALC_DXT: line = 2048 / dxt 64-bit words. */
                if(op==0xF3 && (w1&0xfffu)!=0)
                    d->st.tile[t].line=(uint8_t)((2048u/(w1&0xfffu))&0x1ffu);
                /* DEC-132: remember which image this TMEM range now holds.
                 * G_LOADBLOCK's lrs counts texels (lrs + 1 of them, of the load
                 * tile's size); G_LOADTILE writes one `line`-word row per image
                 * row from ult to lrt. */
                if(op==0xF3) {
                    unsigned n=((w1>>12)&0xfffu)+1u;
                    unsigned bytes=(n<<d->st.tile[t].siz)>>1;
                    tmem_record(&d->st,d->st.tile[t].tmem,(bytes+7u)/8u,1,
                                d->imageAddr,d->imagePhys,(w0>>12)&0xfffu,w0&0xfffu,
                                d->st.imageWidth,d->imageSiz,d->st.tile[t].line);
                } else {
                    unsigned ult=(w0&0xfffu)>>2, lrt=(w1&0xfffu)>>2;
                    unsigned rows=lrt>=ult?lrt-ult+1u:1u;
                    tmem_record(&d->st,d->st.tile[t].tmem,rows*(unsigned)d->st.tile[t].line,2,
                                d->imageAddr,d->imagePhys,(w0>>12)&0xfffu,w0&0xfffu,
                                d->st.imageWidth,d->imageSiz,d->st.tile[t].line);
                }
            }
            break;
        }
        case 0xF2: { unsigned t=(w1>>24)&7;d->st.tile[t].uls=(w0>>12)&0xfff;d->st.tile[t].ult=w0&0xfff;d->st.tile[t].lrs=(w1>>12)&0xfff;d->st.tile[t].lrt=w1&0xfff;break; }
        case 0xFF: if(cb&&cb->setcimg)cb->setcimg(cb->user,w1,(w0>>21)&7,(w0>>19)&3,(w0&0xfff)+1);break;
        case 0xFE: if(cb&&cb->setzimg)cb->setzimg(cb->user,w1);break;
        case 0xED: if(cb&&cb->scissor)cb->scissor(cb->user,(w0>>12)&0xfff,w0&0xfff,(w1>>12)&0xfff,w1&0xfff);break;
        case 0xF6: if(cb&&cb->fillrect)cb->fillrect(cb->user,(w1>>14)&0x3ff,(w1>>2)&0x3ff,(w0>>14)&0x3ff,(w0>>2)&0x3ff,&d->st);break;
        case 0xE4: case 0xE5: {
            uint32_t half1, half2;
            int s, t, dsdx, dtdy;
            if (image_offset(&work, pc, 16, &cmdOff)) return -1;
            half1 = gbi_read32(&work, pc + 4);
            half2 = gbi_read32(&work, pc + 12);
            s = (int16_t)(half1 >> 16);
            t = (int16_t)half1;
            dsdx = (int16_t)(half2 >> 16);
            dtdy = (int16_t)half2;
            if (cb && cb->texrect) cb->texrect(cb->user,
                (w1 >> 12) & 0xfff, w1 & 0xfff,
                (w0 >> 12) & 0xfff, w0 & 0xfff, (w1 >> 24) & 7,
                s, t, dsdx, dtdy, op == 0xE5, &d->st);
            pc += 16;
            break;
        }
        case 0xE1: case 0xF1: case 0xE6: case 0xE7: case 0xE8: case 0xE9: case 0x00: case 0xDD: case 0x03: case 0x04: case 0xD6: case 0xD5: case 0xD4: case 0xD3: case 0xD2: case 0xD1: case 0xD0: case 0xCF: case 0xCE: case 0xCD: case 0xCC: case 0xCB: case 0xCA: case 0xC9: case 0xC8: case 0xC7: case 0xC6: case 0xC5: case 0xC4: case 0xC3: case 0xC2: case 0xC1: case 0xC0: break;
        default: if(cb&&cb->unknown)cb->unknown(cb->user,w0,w1);break;
        }
        if (cb && cb->command) cb->command(cb->user, (uint8_t)op, w0, w1, &d->st);
    }
}
int gbi_run(GbiDecoder *d,const GbiMemory *mem,uint32_t addr,const GbiCallbacks *cb) {
    int rc=gbi_run_impl(d,mem,addr,cb);
    if(d){ d->lastError=rc<0?rc:0; if(rc<0)d->errorCount++; }
    return rc;
}
int gbi_last_error(const GbiDecoder *d) { return d?d->lastError:0; }
uint32_t gbi_error_count(const GbiDecoder *d) { return d?d->errorCount:0; }

/* DEC-96: G_TEXTURE_GEN, GLideN64 gSPProcessVertex (gSP.cpp:888-916).
 *
 * Modelview convention, derived from frame_geom_light_rgb (src/frame_geom.c),
 * which already matches GLideN64's light handling: GLideN64 stores the
 * modelview as mtx[row][col] and InverseTransformVectorNormalize
 * (3DMath.cpp:36-44) computes dst[0] = mtx[0][0]*s0 + mtx[0][1]*s1 +
 * mtx[0][2]*s2, i.e. dst.x = ROW 0 of mtx dotted with s. In the decoder's
 * layout, M[r][c] = arr[c*4+r], so row 0 of M is arr[0], arr[4], arr[8] --
 * exactly the indices the light loop uses (dir[0] = mv[0]*s0 + mv[4]*s1 +
 * mv[8]*s2). Therefore a LookAt axis is transformed with the SAME three
 * indices as a light direction, row by row over arr indices
 * (0,4,8), (1,5,9), (2,6,10), then normalized (GLideN64
 * gSPUpdateLookatVectors, gSP.cpp:461-467, does this once per
 * CHANGED_LOOKAT; here it is per vertex).
 *
 * GLideN64 then dots the normal with the view-space axes (gSP.cpp:894-896):
 *   x = dot(i_xyz[0], normal), y = dot(i_xyz[1], normal)
 * and maps (gSP.cpp:905-916; G_TEXTURE_GEN_LINEAR at 905-912):
 *   LINEAR: v = acosf(-d) * 325.94931f   (d clamped to [-1,1] first)
 *   else:   v = (d + 1) * 512
 * Those values are in texels for GLideN64 (its regular vertex st is also
 * texels: _FIXED2FLOAT(st,5) = st/32, gSP.cpp:951). bt's vertex uv holds the
 * raw S11.5 value and bt converts regular st to texels by /32, so the matching
 * raw is 32 * texels:
 *   raw = (d + 1) * 16384                     (non-linear)
 *   raw = acosf(-d) * 325.94931f * 32         (linear)
 * Both then flow through bt's own uvScale/tw normalisation
 * (src/gfx_sokol.c:1663, src/material.c:817), identical to the regular path,
 * so the G_TEXTURE scale needs no handling here. GLideN64's shader halves
 * texCoord when uTexturePersp == 0 (glsl_CombinerProgramBuilderFast.cpp:67);
 * that bit (G_MDSFT_TEXTPERSP, GBI.h:290) is bit 19 of otherModeH, which these
 * models never write (their SETOTHERMODE_H touches only the cycle-type field at
 * sft 20) and RSP.cpp:144 leaves at G_TP_PERSP (1), so no factor of 0.5 is
 * applied. Checked empirically as well (DEC-96): both constants were run
 * through the full gate and the A6 oracle; x32 scored empty=64 (x16: 67 =
 * the baseline, i.e. x16 undoes three fixes), x16 undid the three newly-textured
 * models (1989/1990/1991), and 1702's white=812pm and the A6 median 17.52 were
 * identical for both, so x32 (no persp halving) is kept.
 *
 * With LookAt off, GLideN64 forward-transforms the normal instead
 * (gSP.cpp:897-903, TransformVectorNormalize 3DMath.cpp:23-34: vres[0] =
 * mtx[0][0]*v0 + mtx[1][0]*v1 + mtx[2][0]*v2, i.e. column 0 of M = arr[0..2])
 * and takes x,y as the first two components; the pre-scale by 128 drops out of
 * the normalization. Callers gate on G_TEXTURE_GEN AND G_LIGHTING: GLideN64
 * nests texgen inside its lighting block (gSP.cpp:872, 888) and the normal
 * only exists when lighting is on. */
void gbi_texgen_st(const GbiState *st, const float *modelview,
                   const GbiVtx *v, int16_t out[2])
{
    float normal[3], d[2];
    int k;

    if (!st || !v || !out) return;
    normal[0] = (int8_t)v->rgba[0] / 127.0f;
    normal[1] = (int8_t)v->rgba[1] / 127.0f;
    normal[2] = (int8_t)v->rgba[2] / 127.0f;
    if (st->lookatEnable) {
        for (k = 0; k < 2; k++) {
            const float *src = st->lookat[k];
            float axis[3], len;

            if (modelview) {
                axis[0] = modelview[0] * src[0] + modelview[4] * src[1] +
                          modelview[8] * src[2];
                axis[1] = modelview[1] * src[0] + modelview[5] * src[1] +
                          modelview[9] * src[2];
                axis[2] = modelview[2] * src[0] + modelview[6] * src[1] +
                          modelview[10] * src[2];
            } else {
                axis[0] = src[0]; axis[1] = src[1]; axis[2] = src[2];
            }
            len = sqrtf(axis[0] * axis[0] + axis[1] * axis[1] + axis[2] * axis[2]);
            if (len > 0.000001f) {
                axis[0] /= len; axis[1] /= len; axis[2] /= len;
            }
            d[k] = normal[0] * axis[0] + normal[1] * axis[1] + normal[2] * axis[2];
        }
    } else {
        float t[3], len;

        if (modelview) {
            t[0] = modelview[0] * normal[0] + modelview[1] * normal[1] +
                   modelview[2] * normal[2];
            t[1] = modelview[4] * normal[0] + modelview[5] * normal[1] +
                   modelview[6] * normal[2];
            t[2] = modelview[8] * normal[0] + modelview[9] * normal[1] +
                   modelview[10] * normal[2];
        } else {
            t[0] = normal[0]; t[1] = normal[1]; t[2] = normal[2];
        }
        len = sqrtf(t[0] * t[0] + t[1] * t[1] + t[2] * t[2]);
        if (len > 0.000001f) {
            t[0] /= len; t[1] /= len; t[2] /= len;
        }
        d[0] = t[0];
        d[1] = t[1];
    }
    for (k = 0; k < 2; k++) {
        float val;

        if (st->geometryMode & G_TEXTURE_GEN_LINEAR) {
            if (d[k] < -1.0f) d[k] = -1.0f;
            if (d[k] > 1.0f) d[k] = 1.0f;
            val = acosf(-d[k]) * 325.94931f * 32.0f;   /* gSP.cpp:910, x32 */
        } else {
            val = (d[k] + 1.0f) * 512.0f * 32.0f;      /* gSP.cpp:913, x32 */
        }
        if (val > 32767.0f) val = 32767.0f;
        if (val < -32768.0f) val = -32768.0f;
        out[k] = (int16_t)lrintf(val);
    }
}

/* DEC-129: see gbi_decode.h. */
static int vtx_less(const GbiVtx *a, const GbiVtx *b)
{
    int k;

    for (k = 0; k < 3; k++) {
        if (a->pos[k] != b->pos[k]) {
            return a->pos[k] < b->pos[k];
        }
    }
    return a->mtx < b->mtx;
}

int gbi_tri_first_corner(const GbiVtx v[3])
{
    int best = 0, i;

    for (i = 1; i < 3; i++) {
        if (vtx_less(&v[i], &v[best])) {
            best = i;
        }
    }
    return best;
}

void gbi_skip_next_dl(GbiDecoder *d)
{
    if (d) {
        d->skipNextDl = 1;
    }
}

/* Phase C (C3b): the same index G_VTX stores in GbiVtx.mtx
 * (d->matrixCount ? d->matrixCount - 1 : 0), so a mesh drawn at a marker uses
 * the matrix the display list's own vertices would have used there. */
int gbi_current_matrix_index(const GbiDecoder *d)
{
    if (!d) {
        return 0;
    }
    return d->matrixCount ? d->matrixCount - 1 : 0;
}
