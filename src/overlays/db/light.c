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
s32 *dbvtxnormal_entrypoint_0(s32 *, s32);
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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/db/light/dblight_entrypoint_1.s")
