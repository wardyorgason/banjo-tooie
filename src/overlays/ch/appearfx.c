#include "common.h"

extern ActorData D_80800990_chappearfx;
ActorData* chappearfx_entrypoint_0()
{
    return &D_80800990_chappearfx;
}
void func_8080000C_chappearfx(s32 arg0) 
{
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/appearfx/func_80800014_chappearfx.s")

typedef struct {
    u8 pad0[0xD];
    u8 unkD;
    u8 padE[6];
    u8 unk14[1];
} AppearFxMem;

void *actor_getAdditionalMem(Actor *, u32);
void func_800FCA90(u32);
void func_800FCAE0(u32, u32, u32);
void _subaddielink_entrypoint_3(void *);
void chappearfx_entrypoint_3();
void _chappearfx_entrypoint_3();
void _chbaddiesetup_entrypoint_4(void *, s32, s32, s32, s32);

void func_8080031C_chappearfx(Actor *arg0)
{
    AppearFxMem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->unkD) {
        mem->unkD = 0;
        func_800FCAE0(0x1C, 0, 0x1F4);
        func_800FCA90(0x1C);
    }
}

s32 func_80800360_chappearfx(Actor *arg0, s32 arg1, f32 arg2)
{
    if (arg1 == 0x95) {
        _subaddielink_entrypoint_3(((AppearFxMem *)actor_getAdditionalMem(arg0, 0))->unk14);
        return 1;
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/appearfx/func_808003A0_chappearfx.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/appearfx/func_80800554_chappearfx.s")

void chappearfx_entrypoint_1(Actor *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    _chbaddiesetup_entrypoint_4(_chappearfx_entrypoint_3, (s32)arg0->unk0, arg1, arg2, arg3);
}

void chappearfx_entrypoint_2(Actor *arg0, s32 arg1, s32 arg2, f32 arg3)
{
    chappearfx_entrypoint_3(arg0->unk0, arg1, arg2, *(s32 *)&arg3);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/appearfx/chappearfx_entrypoint_3.s")
