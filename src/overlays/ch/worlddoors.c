#include "common.h"

void ml_vec3f_copy(f32 dst[3], f32 src[3]);
void ml_translateAngleDist_3D(f32[3], f32, f32, f32);
s32 func_800BBCB8(f32[3], f32[3], f32, s32, s32*);
void func_800E1720(s32 arg0);
void _subaddieaudioloop_entrypoint_2(Actor*);
void func_8010A800(Actor*, s32);
void actor_mark_delete(Actor*);
void func_80800214_chworlddoors(Actor *, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/worlddoors/func_80800000_chworlddoors.s")
#else
// NONMATCHING: rotation base register t6 vs v0 (and following temp numbering)
extern s32 D_80800990_chworlddoors[];

void func_80800000_chworlddoors(Actor *arg0)
{
    f32 sp24[3];
    f32 *p;

    ml_vec3f_copy(sp24, p = (f32 *)&(*(Actor **)&arg0)->actorData[4]);
    ml_translateAngleDist_3D(sp24, (*(Actor **)&arg0)->rotation[0], (*(Actor **)&arg0)->rotation[1], -50.0f);
    func_800BBCB8(p, sp24, 1.0f, 6, D_80800990_chworlddoors);
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/worlddoors/func_80800068_chworlddoors.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/worlddoors/func_80800214_chworlddoors.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/worlddoors/func_80800388_chworlddoors.s")

s32 func_808006A8_chworlddoors(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 0x49:
        if (arg2 >= 0x7A && arg2 < 0x84) {
            arg0->unk79_4 = arg2 - 0x7A;
            func_8010A800(arg0, 0);
            func_80800214_chworlddoors(arg0, 1);
            return 1;
        }
        actor_mark_delete(arg0);
        return 0;
    case 0xB:
        if (arg0->unk70_10 == 1) {
            func_80800214_chworlddoors(arg0, 2);
        }
        return 3;
    }
    return 0;
}

void func_80800750_chworlddoors(Actor *arg0)
{
    if (((s32 *)arg0->actorData)[3]) {
        func_800E1720(((s32 *)arg0->actorData)[3] - 1);
    }
    if (arg0->unk5F) {
        _subaddieaudioloop_entrypoint_2(arg0);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/worlddoors/func_80800798_chworlddoors.s")

extern ActorData D_80800A04_chworlddoors;
ActorData* chworlddoors_entrypoint_0()
{
    return &D_80800A04_chworlddoors;
}
