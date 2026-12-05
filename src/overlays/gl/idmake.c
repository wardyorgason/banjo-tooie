#include "common.h"

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/idmake/func_80800000_glidmake.s")
#else
// NONMATCHING: frame 8 bytes too big / spill slot 4 off
int ml_vec3f_is_zero(f32 *);

void *func_80800000_glidmake(void *arg0)
{
    u8 *p = (u8 *)arg0 + 8;

    if (ml_vec3f_is_zero((f32 *)p) != 0) {
        return NULL;
    }
    return p;
}
#endif

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ u8 pad8[0xC];
    /* 0x14 */ s32 unk14;
} GlIdMake;

void glidmake_entrypoint_2(GlIdMake *arg0, s32 arg1, s16 *arg2, s16 *arg3);

void glidmake_entrypoint_0(void *arg0, s32 arg1, s16 *arg2)
{
    s16 max[3];
    s16 min[3];

    glidmake_entrypoint_2(arg0, arg1, max, min);
    arg2[0] = (max[0] + min[0]) / 2;
    arg2[1] = (max[1] + min[1]) / 2;
    arg2[2] = (max[2] + min[2]) / 2;
}

void *asset_load(s32 a0);
void *func_800B274C(u8 *arg0);

void *glidmake_entrypoint_1(void *arg0)
{
    return func_800B274C(asset_load(*(s32 *)arg0));
}

s16 *_dbid_entrypoint_2(s16 *arg0, s32 arg1);
u8 *func_800B2190(s32);
void ml_vec3s_clear(s16 *vec);
void ml_vec3s_add_3f(s16 *target, f32 *modifier);
void *func_80800000_glidmake(void *arg0);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/idmake/glidmake_entrypoint_2.s")
#else
// NONMATCHING: vertex loop scheduled/allocated differently; frame 24 smaller
s16 *_dbid_entrypoint_2(s16 *arg0, s32 arg1);
u8 *func_800B2190(s32);
void ml_vec3s_clear(s16 *vec);
void ml_vec3s_add_3f(s16 *target, f32 *modifier);
void *func_80800000_glidmake(void *arg0);

void glidmake_entrypoint_2(GlIdMake *arg0, s32 arg1, s16 *arg2, s16 *arg3)
{
    u8 *vtx;
    u8 *base;
    u8 *p;
    u8 *end;
    u8 *q;
    u8 *min;
    u8 *max;
    s32 i;

    ml_vec3s_clear(arg2);
    ml_vec3s_clear(arg3);
    vtx = _dbid_entrypoint_2(func_800B274C(asset_load(arg0->unk0)), arg1);
    if (vtx != NULL) {
        base = func_800B2190(arg0->unk14);
        end = vtx + 4 + *(s16 *)(vtx + 2) * 2;
        for (p = vtx + 4; p < end; p += 2) {
            q = base + *(s16 *)p * 16;
            min = (u8 *)arg2;
            max = (u8 *)arg3;
            for (i = 0; i < 6; i += 2) {
                if (p - 4 != vtx) {
                    *(s16 *)min = (*(s16 *)q < *(s16 *)min) ? *(s16 *)q : *(s16 *)min;
                    *(s16 *)max = (*(s16 *)q > *(s16 *)max) ? *(s16 *)q : *(s16 *)max;
                } else {
                    *(s16 *)max = *(s16 *)q;
                    *(s16 *)min = *(s16 *)q;
                }
                q += 2;
                min += 2;
                max += 2;
            }
        }
        vtx = func_80800000_glidmake(arg0);
        if (vtx != NULL) {
            ml_vec3s_add_3f(arg2, (f32 *)vtx);
            ml_vec3s_add_3f(arg3, (f32 *)vtx);
        }
    }
}
#endif

s32 glidmake_entrypoint_3(void *arg0, s32 arg1)
{
    s16 *p = _dbid_entrypoint_2(func_800B274C(asset_load(*(s32 *)arg0)), arg1);

    return (p != NULL) ? p[1] : 0;
}

void glidmake_entrypoint_4(void* arg0) 
{
    heap_free(arg0);
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/idmake/glidmake_entrypoint_5.s")
#else
// NONMATCHING: frame 16 too big, spill slots shifted, temp registers rotated
typedef struct {
    /* 0x00 */ s16 id;
    /* 0x02 */ s16 count;
    /* 0x04 */ s32 size;
} MakeEntry;

s32 _dbid_entrypoint_0(s16 *arg0, s32 arg1);
s32 _dbid_entrypoint_1(s16 *arg0);
s32 func_800B2840(void *arg0);
void ml_vec3f_copy(f32 *dst, f32 *src);
void ml_vec3f_clear(f32 *dst);
void aligned4_memcpy(void *dst, void *src, s32 len);

s32 glidmake_entrypoint_5(s32 arg0, f32 *arg1)
{
    void *asset;
    s16 *db;
    u8 *model;
    u8 *out;
    MakeEntry *e;
    s16 *p;
    s16 *q;
    u8 *dst;
    u16 *run;
    s32 size;
    s32 i;
    s32 j;
    s32 start;
    s32 nruns;

    asset = asset_load(arg0);
    db = func_800B274C(asset);
    if (db == NULL) {
        return 0;
    }
    model = func_800B2840(asset);
    size = _dbid_entrypoint_1(db) * 16 + db[0] * 8 + 0x1C;
    p = db + 1;
    i = 0;
    while (i < db[0]) {
        size += _dbid_entrypoint_0(db, p[0]) * 4;
        p += p[1];
        p += 2;
        i++;
    }
    out = heap_alloc(size);
    *(s32 *)out = arg0;
    *(s32 *)(out + 4) = *(s16 *)db;
    if (arg1 != NULL) {
        ml_vec3f_copy((f32 *)(out + 8), arg1);
    } else {
        ml_vec3f_clear((f32 *)(out + 8));
    }
    *(u8 **)(out + 0x14) = model;
    *(s32 *)(out + 0x18) = 0;
    if (*(s16 *)db <= 0) {
        return out;
    }
    p = db + 1;
    e = (MakeEntry *)(out + 0x1C);
    for (i = 0; i < db[0]; i++) {
        e->id = p[0];
        e->count = _dbid_entrypoint_0(db, p[0]);
        start = p[2];
        run = (u16 *)(e + 1);
        dst = (u8 *)run + e->count * 4;
        aligned4_memcpy(dst, model + 0x18 + start * 16, 0x10);
        dst += 0x10;
        nruns = 1;
        q = p + 1;
        for (j = 1; j < p[1]; j++) {
            if (q[2] != q[1] + 1) {
                run[0] = start;
                run[1] = nruns;
                run += 2;
                nruns = 0;
                start = q[2];
            }
            aligned4_memcpy(dst, model + 0x18 + q[2] * 16, 0x10);
            nruns++;
            q++;
            dst += 0x10;
        }
        run[0] = start;
        run[1] = nruns;
        e->size = dst - (u8 *)e;
        e = (MakeEntry *)dst;
        p += p[1];
        p += 2;
    }
    return out;
}
#endif
