#include "common.h"
#include "core2/1ED8C80.h"

void func_80800000_chskeletonexplode(Actor* arg0)
{
    void* mem = actor_getAdditionalMem(arg0, 1);

    arg0->unk58 = 0.0f;
    *(f32*)mem = 0.0f;
}

void func_800ADFE0(s16);

void func_80800034_chskeletonexplode(Actor* arg0)
{
    if (arg0->unk0->unk10) {
        func_800ADFE0(arg0->unk0->unk10);
        arg0->unk0->unk10 = 0;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/skeletonexplode/func_8080007C_chskeletonexplode.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/skeletonexplode/func_808001BC_chskeletonexplode.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/skeletonexplode/func_808004DC_chskeletonexplode.s")

void func_80800594_chskeletonexplode(Actor* arg0)
{
    *(f32*)&arg0->actorData[6] = 15.0f;
    *(f32*)&arg0->actorData[0] = 15.0f;
    *(f32*)&arg0->actorData[4] = 800.0f;
    *(f32*)&arg0->actorData[5] = 1000.0f;
    *(f32*)&arg0->actorData[7] = -2000.0f;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/skeletonexplode/func_808005CC_chskeletonexplode.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/skeletonexplode/func_80800894_chskeletonexplode.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/skeletonexplode/chskeletonexplode_entrypoint_0.s")

void chskeletonexplode_entrypoint_1(Actor* arg0, f32 arg1, f32 arg2)
{
    *(f32*)&arg0->actorData[4] = arg1;
    *(f32*)&arg0->actorData[5] = arg2;
}

void chskeletonexplode_entrypoint_2(Actor* arg0, f32 arg1, f32 arg2)
{
    *(f32*)&arg0->actorData[6] = arg1;
    *(f32*)&arg0->actorData[0] = arg2;
}

void chskeletonexplode_entrypoint_3(Actor* arg0, s32 arg1, s32 arg2)
{
    s32* mem = actor_getAdditionalMem(arg0, 1);

    mem[arg1 + 1] = arg2;
    if (mem[1] < arg1) {
        mem[1] = arg1;
    }
}

void chskeletonexplode_entrypoint_4(Actor* arg0, s32 arg1)
{
    *(u8*)((u8*)actor_getAdditionalMem(arg0, 1) + 0xF4) = arg1;
}

void chskeletonexplode_entrypoint_5(Actor* arg0, s32 arg1)
{
    *(u8*)((u8*)actor_getAdditionalMem(arg0, 1) + 0xF5) = arg1;
}

void ml_vec3f_to_vec3i(s32 dst[3], f32 src[3]);
void _chbaddiesetup_entrypoint_6(s32*, s32, s32, s32, s32, u32, Unk80132ED0*);
void _chskeletonexplode_entrypoint_0();

void chskeletonexplode_entrypoint_6(Actor* arg0, f32* arg1, s32 arg2, s32 arg3)
{
    s32 sp2C[3];

    ml_vec3f_to_vec3i(sp2C, arg1);
    _chbaddiesetup_entrypoint_6((s32*)_chskeletonexplode_entrypoint_0, (s32)arg0->unk0,
                                sp2C[0], sp2C[1], sp2C[2], arg2, (Unk80132ED0*)arg3);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/skeletonexplode/chskeletonexplode_entrypoint_7.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/skeletonexplode/chskeletonexplode_entrypoint_8.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/skeletonexplode/func_80800E88_chskeletonexplode.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/skeletonexplode/func_8080100C_chskeletonexplode.s")
#else
// NONMATCHING: one extra unconditional branch after `li v0,1` in the true arm
void func_80800E88_chskeletonexplode(Actor* arg0);

s32 func_8080100C_chskeletonexplode(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 0x1F:
        func_80800E88_chskeletonexplode(arg0);
        return 1;
    default:
        return 0;
    }
}
#endif

extern ActorData D_80801138_chskeletonexplode;
ActorData* chskeletonexplode_entrypoint_9()
{
    return &D_80801138_chskeletonexplode;
}
