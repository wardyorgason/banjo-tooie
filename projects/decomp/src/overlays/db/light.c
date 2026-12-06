#include "common.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u16 flags;
    u8 unk8[4];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} DbLightVtx;

typedef struct {
    u8 pad0[0x10];
    u16 unk10;
    u8 pad12[2];
    s32 unk14;
    s32 unk18[1];
} DbLightList;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} DbLightVec3s;

u8 *func_800B2190(void *);
s32 *_dbvtxnormal_entrypoint_0(void *, s32);
s32 func_800C8760(s32, s32);
s32 func_800C878C(s32, s32, s32);
void func_800C8800(s32, f32 *);
void func_800C8898(s32, f32 *);
void func_800C8900(s32, s32 *);
f32 sqrtf(f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/db/light/dblight_entrypoint_0.s")
#else
// NONMATCHING: frame 0x38 vs 0x28, one spill slot 4 off, commutative addu order and lw/lbu order only
void dblight_entrypoint_0(DbLightList *arg0, void *arg1, s32 *arg2)
{
    u8 *vtx;
    s16 *idx;
    s32 i;
    s32 j;
    u8 *p;

    if (arg2[0] != 0xFF || arg2[1] != 0xFF || arg2[2] != 0xFF) {
        idx = (s16 *)&arg0->unk18[arg0->unk10];
        vtx = func_800B2190(arg1);
        for (i = 0; i < arg0->unk14; i++) {
            p = vtx + (*idx << 4);
            for (j = 0; j < 3; j++) {
                p[0xC + j] = (s32)(arg2[j] * p[0xC + j]) >> 8;
            }
            idx++;
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/db/light/dblight_entrypoint_1.s")
#else
// NONMATCHING: register allocation (s1-s4 vs s2-s4), stack slots shifted, .rodata vs R_ labels, branch-likely only
void dblight_entrypoint_1(DbLightList *arg0, void *arg1, s32 *arg2)
{
    u8 *vtx;
    s16 *idx;
    s16 *end;
    s32 *nrm;
    s32 *n;
    f32 lx;
    f32 ly;
    f32 lz;
    f32 pos[3];
    f32 light[3];
    f32 dir[3];
    s32 col[3];
    f32 dot;
    f32 f0;
    f32 scale;
    f32 dist;
    s32 iter;
    s32 r;
    s32 g;
    s32 b;

    vtx = func_800B2190(arg1);
    idx = (s16 *)&arg0->unk18[arg0->unk10];
    end = idx + arg0->unk14;
    for (; idx < end; idx++) {
        n = (s32 *)(vtx + (*idx << 4));
        nrm = _dbvtxnormal_entrypoint_0(arg2, *idx);
        r = ((u8 *)n)[0xC];
        g = ((u8 *)n)[0xD];
        b = ((u8 *)n)[0xE];
        lx = (f32)((s8 *)nrm)[0] * 0.007874014787f;
        ly = (f32)((s8 *)nrm)[1] * 0.007874014787f;
        lz = (f32)((s8 *)nrm)[2] * 0.007874014787f;
        iter = func_800C8760(0, 4);
        if (iter != 0) {
            do {
                func_800C8800(iter, pos);
                dir[0] = pos[0] - (f32)((s16 *)n)[0];
                dir[1] = pos[1] - (f32)((s16 *)n)[1];
                dir[2] = pos[2] - (f32)((s16 *)n)[2];
                dist = sqrtf(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]);
                func_800C8898(iter, light);
                if (light[1] < dist) {
                    continue;
                }
                func_800C8900(iter, col);
                if (dist != 0.0f) {
                    scale = 1.0f / dist;
                    dir[0] = dir[0] * scale;
                    dir[1] = dir[1] * scale;
                    dir[2] = dir[2] * scale;
                    dot = dir[0] * lx + dir[1] * ly + dir[2] * lz;
                    if (dot < 0.0f) {
                        if ((((u16 *)n)[3] & 0x8000) == 0) {
                            continue;
                        }
                        dot = -dot;
                    }
                    col[0] = (s32)((f32)col[0] * dot);
                    col[1] = (s32)((f32)col[1] * dot);
                    col[2] = (s32)((f32)col[2] * dot);
                }
                if (dist <= light[0]) {
                    r += col[0];
                    g += col[1];
                    b += col[2];
                } else {
                    f0 = 1.0f - (dist - light[0]) * light[2];
                    r = (s32)((f32)r + f0 * (f32)col[0]);
                    g = (s32)((f32)g + f0 * (f32)col[1]);
                    b = (s32)((f32)b + f0 * (f32)col[2]);
                }
            } while ((iter = func_800C878C(iter, 0, 4)) != 0);
        }
        if (r >= 0x100) {
            r = 0xFF;
        }
        if (g >= 0x100) {
            g = 0xFF;
        }
        if (b >= 0x100) {
            b = 0xFF;
        }
        ((u8 *)n)[0xC] = r;
        ((u8 *)n)[0xD] = g;
        ((u8 *)n)[0xE] = b;
    }
}
#endif

