#include "common.h"
#include "gameflags.h"
#include "core2/1EB3750.h"

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/crusherboulder/func_80800000_chcrusherboulder.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/crusherboulder/func_80800100_chcrusherboulder.s")

void _sumumbofx_entrypoint_5(void*, f32);
void func_80800100_chcrusherboulder(void*, void*);

void func_808001CC_chcrusherboulder(Actor* arg0)
{
    void* temp;

    temp = actor_getAdditionalMem(arg0, 1);
    _sumumbofx_entrypoint_5(temp, 3.0f);
    func_80800100_chcrusherboulder(temp, &arg0->position);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/crusherboulder/func_80800210_chcrusherboulder.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/crusherboulder/func_80800338_chcrusherboulder.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/crusherboulder/func_8080087C_chcrusherboulder.s")

void func_80800338_chcrusherboulder(Actor*);
void func_8080087C_chcrusherboulder(Actor*);
void _sudeflect_entrypoint_0(f32*, f32, f32, s32);

void func_808009C0_chcrusherboulder(Actor* arg0)
{
    _sudeflect_entrypoint_0(&arg0->position, 150.0f, 240.0f, 10);
    if (arg0->unk74_29)
    {
        func_80800338_chcrusherboulder(arg0);
    }
    else
    {
        func_8080087C_chcrusherboulder(arg0);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/crusherboulder/func_80800A1C_chcrusherboulder.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/crusherboulder/func_80800D3C_chcrusherboulder.s")

void _sumumbofx_entrypoint_1(void*, s32);
void _subaddieaudioloop_entrypoint_2(Actor*);
s8 _subaddieaudioloop_entrypoint_3(u8);

void func_80800ED0_chcrusherboulder(Actor* arg0)
{
    u8 v;

    if (actor_getAdditionalMem(arg0, 1))
    {
        _sumumbofx_entrypoint_1(arg0, 1);
    }
    _subaddieaudioloop_entrypoint_2(arg0);
    v = _subaddieaudioloop_entrypoint_3(*(u8*)((u8*)arg0 + 0x24));
    *(f32*)((u8*)arg0 + 0x24) = *(f32*)&v;
    flag_setValueFalse(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/crusherboulder/func_80800F38_chcrusherboulder.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/crusherboulder/func_80801064_chcrusherboulder.s")

void func_800BBCB8(f32*, f32*, f32, s32, s32*);
s32 func_800BABB8(s32, f32*, f32*, f32, s32*);

extern f32 D_80801464_chcrusherboulder[3];
extern s32 D_80801470_chcrusherboulder[];

void func_808010EC_chcrusherboulder(void)
{
    func_800BBCB8(D_80801464_chcrusherboulder, NULL, 1.0f, 3, D_80801470_chcrusherboulder);
}

extern s32 D_808014BC_chcrusherboulder[];

void func_80801128_chcrusherboulder(s32 arg0, s32 arg1)
{
    s32 temp;

    temp = func_800BABB8(0, (f32*)arg0, NULL, 1.0f, D_808014BC_chcrusherboulder);
    func_800BA3FC(temp, 0x9DD);
    func_800BA22C(temp, 1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/crusherboulder/func_80801184_chcrusherboulder.s")

extern ActorData D_808014EC_chcrusherboulder;
ActorData* chcrusherboulder_entrypoint_0()
{
    return &D_808014EC_chcrusherboulder;
}
