#include "common.h"

extern ActorData D_80801E80_chmonsterinterior;
ActorData* chmonsterinterior_entrypoint_0()
{
    return &D_80801E80_chmonsterinterior;
}
extern ActorData D_80801EC8_chmonsterinterior;
ActorData* chmonsterinterior_entrypoint_1()
{
    return &D_80801EC8_chmonsterinterior;
}
extern ActorData D_80801F10_chmonsterinterior;
ActorData* chmonsterinterior_entrypoint_2()
{
    return &D_80801F10_chmonsterinterior;
}
extern ActorData D_80801F58_chmonsterinterior;
ActorData* chmonsterinterior_entrypoint_3()
{
    return &D_80801F58_chmonsterinterior;
}
extern ActorData D_80801FA0_chmonsterinterior;
ActorData* chmonsterinterior_entrypoint_4()
{
    return &D_80801FA0_chmonsterinterior;
}
void _susubgame_entrypoint_11(s32);
void func_8080003C_chmonsterinterior(Actor *arg0)
{
    u8 *mem = actor_getAdditionalMem(arg0, 0);

    if (!func_800F6438(character_getActiveIndex())) {
        actor_mark_delete(arg0);
        return;
    }
    *(s32 *)mem = 0;
    _susubgame_entrypoint_0(arg0, mem + 0x10, 0);
    _susubgame_entrypoint_11(0);
    arg0->unk6C_0 = 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/monsterinterior/func_808000BC_chmonsterinterior.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/monsterinterior/func_808002D4_chmonsterinterior.s")

void func_8080060C_chmonsterinterior(Actor *arg0)
{
    u8 *mem = actor_getAdditionalMem(arg0, 0);

    if (func_800CEAA8(arg0->unk6C_0)) {
        func_800CE88C(arg0->unk6C_0, 0);
    }
    if (_susubgame_entrypoint_2(arg0, mem + 0x10)) {
        _susubgame_entrypoint_4(arg0, mem + 0x10);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/monsterinterior/func_8080068C_chmonsterinterior.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/monsterinterior/func_8080078C_chmonsterinterior.s")

s32 func_800D211C(s32);
s32 func_808009C0_chmonsterinterior(Actor *arg0, s32 arg1, f32 arg2)
{
    s32 *mem = actor_getAdditionalMem(arg0, 0);

    switch (arg1) {
        case 0x17F7:
            return *mem;
        case 0x17F3:
            return 0x4B;
        case 0x1808:
        case 0x181A:
            return func_800D211C(0x85);
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/monsterinterior/func_80800A44_chmonsterinterior.s")

extern u16 D_80801FE8_chmonsterinterior[];
extern u16 D_80801FF0_chmonsterinterior[];
void func_80800BC8_chmonsterinterior(Actor *arg0, s32 arg1)
{
    if (func_800D3948()) {
        func_801032B0(arg0, D_80801FF0_chmonsterinterior[arg1], arg0->unk0->unk16);
    } else {
        func_801032B0(arg0, D_80801FE8_chmonsterinterior[arg1], arg0->unk0->unk16);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/monsterinterior/func_80800C38_chmonsterinterior.s")

void _sumultiscore_entrypoint_3(void*);
void _sumultiscore_entrypoint_4(void*, s32, s32, s32);
void _subaddiemulti_entrypoint_3(s32);
void func_80800DA4_chmonsterinterior(Actor *arg0)
{
    u8 *mem = actor_getAdditionalMem(arg0, 0);

    _subaddiemulti_entrypoint_3(0xA);
    arg0->unk6C_0 = 5;
    _sumultiscore_entrypoint_3(mem + 0x28);
    _sumultiscore_entrypoint_4(mem + 0x28, 8, 0, 1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/monsterinterior/func_80800E0C_chmonsterinterior.s")

void _sumultiscore_entrypoint_12(void*, s32, s32);
void func_8080101C_chmonsterinterior(Actor *arg0, s32 arg1)
{
    _sumultiscore_entrypoint_12((u8*)actor_getAdditionalMem(arg0, 0) + 0x28, arg1, 1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/monsterinterior/func_80801050_chmonsterinterior.s")

void func_8080068C_chmonsterinterior(Actor *);
void _subaddiemulti_entrypoint_2();
void func_80801114_chmonsterinterior(Actor *arg0, s32 arg1, f32 arg2)
{
    switch (arg1) {
        case 0xCEC:
            func_8080068C_chmonsterinterior(arg0);
            break;
        case 0x17F8:
        case 0x17F9:
            _subaddiemulti_entrypoint_2();
            func_80101FDC(arg0, 6);
            _gcfrontend_entrypoint_10();
            break;
    }
}

s32 func_80801180_chmonsterinterior(Actor *arg0, s32 arg1, f32 arg2)
{
    if (arg1 == 0x17F8) {
        return ((s32 *)actor_getAdditionalMem(arg0, 0))[1] + 1;
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/monsterinterior/func_808011BC_chmonsterinterior.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/monsterinterior/func_808013D0_chmonsterinterior.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/monsterinterior/func_808014E8_chmonsterinterior.s")

void func_808017E8_chmonsterinterior(s32 arg0) 
{
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/monsterinterior/func_808017F0_chmonsterinterior.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/monsterinterior/func_80801930_chmonsterinterior.s")

f32 rand_fBounded(f32, f32);
f32 func_80801ADC_chmonsterinterior(s32 arg0, f32 *arg1)
{
    switch (arg0) {
        case 0:
            return rand_fBounded(500.0f, *arg1 = 600.0f);
        case 1:
            return rand_fBounded(350.0f, *arg1 = 450.0f);
        case 2:
            return rand_fBounded(200.0f, *arg1 = 300.0f);
    }
    return -1.0f;
}

f32 func_80801B7C_chmonsterinterior(s32 arg0)
{
    switch (arg0) {
        case 0:
            return rand_fBounded(2.5f, 3.0f);
        case 1:
            return rand_fBounded(3.0f, 3.5f);
        case 2:
            return rand_fBounded(3.5f, 4.5f);
    }
    return -1.0f;
}

typedef struct {
    u8 pad0[8];
    f32 unk8;
    u8 padC[0x1C];
    f32 unk28;
} MonsterInteriorTimer;

s32 timer_reachedZero(f32*);
f32 func_800F12D4(f32, f32, f32, f32, f32);

s32 func_80801C1C_chmonsterinterior(MonsterInteriorTimer *arg0)
{
    s32 ret = timer_reachedZero(&arg0->unk28);
    arg0->unk8 = func_800F12D4(arg0->unk28, 0.0f, 0.6f, 0.0f, -250.0f);
    return ret;
}

s32 func_80801C78_chmonsterinterior(MonsterInteriorTimer *arg0)
{
    s32 ret = timer_reachedZero(&arg0->unk28);
    arg0->unk8 = func_800F12D4(arg0->unk28, 0.0f, 0.6f, -250.0f, 0.0f);
    return ret;
}
