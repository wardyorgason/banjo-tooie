#include "common.h"
#include "ba/playerstate.h"

void* actor_getAdditionalMem(Actor*, u32);
s32 func_800CEAA8(s32);
void func_800CE88C(s32, s32);
void func_80101FDC(Actor*, u32);
void func_8010D930(s32, s32, f32*, s32*);
s32 func_800B53A4(s32);
void func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
void func_800BA3FC(s32, s32);
void func_800BA22C(s32, s32);
void func_800BF744(s32, s32);
void func_800BF544(s32, s32, s32);
f32 rand_fBounded(f32, f32);
s32 rand_percentChance(f32);
u32 character_getActiveIndex(void);
PlayerState* character_getPlayerState(s32);
void func_800946C4(PlayerState*, s32);
void flag_setValueFalse(s32);
void func_80800094_chhoopswoop(Actor*);
void func_808006A0_chhoopswoop(Actor*);
s32 func_80801A10_chhoopswoop(Actor*, s32, s32);
void func_80801D8C_chhoopswoop(Actor*);
void _susubgame_entrypoint_11(s32);
s32 _susubgame_entrypoint_2(Actor*, void*);
void _susubgame_entrypoint_4(Actor*, void*);
void _sumultiscore_entrypoint_12(void*, s32, s32);
void _subaddiemulti_entrypoint_1(s32, s32);
s32 _subaddiemulti_entrypoint_2();
void _subaddiefade_entrypoint_5();
void _gcfrontend_entrypoint_10();
extern s32 D_80801F98_chhoopswoop;
extern s32 D_80801FB0_chhoopswoop;
extern s32 D_80801FDC_chhoopswoop;

extern ActorData D_80801EC0_chhoopswoop;
ActorData* chhoopswoop_entrypoint_0()
{
    return &D_80801EC0_chhoopswoop;
}
extern ActorData D_80801F08_chhoopswoop;
ActorData* chhoopswoop_entrypoint_1()
{
    return &D_80801F08_chhoopswoop;
}
extern ActorData D_80801F50_chhoopswoop;
ActorData* chhoopswoop_entrypoint_2()
{
    return &D_80801F50_chhoopswoop;
}
void func_80800024_chhoopswoop(Actor* arg0)
{
    PlayerState* ps;

    ps = character_getPlayerState(character_getActiveIndex());
    func_800946C4(ps, 1);
    flag_setValueFalse(0);
    flag_setValueFalse(3);
    flag_setValueFalse(2);
    flag_setValueFalse(1);
    *(u16*)((u8*)arg0 + 0x6E) &= 0xFE00;
    func_80800094_chhoopswoop(arg0);
    _susubgame_entrypoint_11(0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hoopswoop/func_80800094_chhoopswoop.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hoopswoop/func_8080016C_chhoopswoop.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hoopswoop/func_80800320_chhoopswoop.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hoopswoop/func_808004BC_chhoopswoop.s")

void func_80800620_chhoopswoop(Actor* arg0)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);

    if (func_800CEAA8(arg0->unk6C_0)) {
        func_800CE88C(arg0->unk6C_0, 0);
    }
    if (_susubgame_entrypoint_2(arg0, mem + 0x4C4)) {
        _susubgame_entrypoint_4(arg0, mem + 0x4C4);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hoopswoop/func_808006A0_chhoopswoop.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hoopswoop/func_808007A4_chhoopswoop.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hoopswoop/func_80800910_chhoopswoop.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hoopswoop/func_80800C04_chhoopswoop.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hoopswoop/func_80800C9C_chhoopswoop.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hoopswoop/func_80800D28_chhoopswoop.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hoopswoop/func_80801130_chhoopswoop.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hoopswoop/func_808011DC_chhoopswoop.s")

void func_808013C4_chhoopswoop(Actor* arg0, s32 arg1)
{
    _sumultiscore_entrypoint_12((u8*)actor_getAdditionalMem(arg0, 0) + 0x4DC, arg1, 1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hoopswoop/func_808013F8_chhoopswoop.s")

void func_80801494_chhoopswoop(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
        case 0xCEC:
            func_808006A0_chhoopswoop(arg0);
            break;
        case 0x10CD:
        case 0x10CE:
            _subaddiemulti_entrypoint_2();
            func_80101FDC(arg0, 6);
            _gcfrontend_entrypoint_10();
            break;
    }
}

s32 func_80801500_chhoopswoop(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0x10CD) {
        return *(s32*)((u8*)actor_getAdditionalMem(arg0, 0) + 8) + 1;
    }
    return 0;
}

void func_8080153C_chhoopswoop(Actor* arg0)
{
    func_800BF744(1, 0);
    func_800BF744(2, 1);
    func_800BF544(0, 0, 0);
    if (arg0->unk70_10 == 1) {
        _subaddiemulti_entrypoint_1(0, 0);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hoopswoop/func_808015A4_chhoopswoop.s")

void func_808017C4_chhoopswoop(Actor* arg0)
{
    f32 s;

    if (rand_percentChance(0.5f)) {
        s = 1.0f;
    } else {
        s = -1.0f;
    }
    arg0->unk50 = rand_fBounded(50.0f, 100.0f) * s;
    func_80801D8C_chhoopswoop(arg0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hoopswoop/func_80801838_chhoopswoop.s")

s32 func_80801A10_chhoopswoop(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0x4F) {
        if (arg0->unk70_10 != 5) {
            if (arg2) {
                func_8010D930(5, arg0->unk70_0, arg0->position, &D_80801F98_chhoopswoop);
            }
            _subaddiefade_entrypoint_5(arg0);
            func_80101FDC(arg0, 5);
        }
        return 1;
    }
    return 0;
}

void func_80101870();
void func_80801A94_chhoopswoop()
{
    func_80101870();
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hoopswoop/func_80801AB4_chhoopswoop.s")

void func_80801D20_chhoopswoop(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 handle = func_800B53A4(arg2);

    func_800BABB8(handle, arg0->position, arg0->position, 1.0f, &D_80801FB0_chhoopswoop);
    func_800BA3FC(handle, arg1);
    func_800BA22C(handle, arg2);
}

void func_80801D8C_chhoopswoop(Actor* arg0)
{
    func_8010D930(4, arg0->unk70_0, arg0->position, &D_80801FDC_chhoopswoop);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hoopswoop/func_80801DCC_chhoopswoop.s")
