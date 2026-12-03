#include "common.h"

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/potogoldgame/func_80800000_chpotogoldgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/potogoldgame/func_80800124_chpotogoldgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/potogoldgame/func_80800434_chpotogoldgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/potogoldgame/func_80800A94_chpotogoldgame.s")

extern s32 func_800D395C();
extern Actor* func_80106790(Unk80132ED0*);
extern void func_80800434_chpotogoldgame(Actor*, s32);

void chpotogoldgame_entrypoint_0(Actor* arg0, Unk80132ED0* arg1)
{
    if (func_800D395C()) {
        func_80800434_chpotogoldgame(func_80106790(arg1), 0xE);
    } else {
        func_80800434_chpotogoldgame(func_80106790(arg1), 8);
    }
}

extern s32 func_8080206C_chpotogoldgame(Actor*);
extern s16 func_800D211C(s32);
extern void func_800D2054(s32, s32, s32);

void func_808010A0_chpotogoldgame(Actor* arg0)
{
    s32 ret = func_8080206C_chpotogoldgame(arg0);

    if (func_800D211C(0x84) == 0x64) {
        func_800D2054(1, 0x89, arg0->actorData[2]);
    } else {
        if (ret == 0x64) {
            func_800D2054(1, 0x89, arg0->actorData[2]);
        }
        func_800D2054(0, 0x84, ret);
    }
}

extern Prop* _gccubesearch_entrypoint_1(s32, f32*);
extern void _gspropctrl_entrypoint_11(Prop*, f32*);
extern void collectable_spawnItem(s32, s32, f32*, s32, void*);
extern void func_80802124_chpotogoldgame(Actor*, s32, s32);

void func_8080111C_chpotogoldgame(Actor* arg0)
{
    f32 sp24[3];
    Prop* prop;

    prop = _gccubesearch_entrypoint_1(0x1F6, arg0->position);
    _gspropctrl_entrypoint_11(prop, sp24);
    collectable_spawnItem(0x49, 1, sp24, 1, NULL);
    func_80802124_chpotogoldgame(arg0, 3, 0x10);
}

void func_8080117C_chpotogoldgame(Actor* arg0)
{
    f32 sp24[3];
    Prop* prop;

    prop = _gccubesearch_entrypoint_1(0x201, arg0->position);
    _gspropctrl_entrypoint_11(prop, sp24);
    collectable_spawnItem(0x17, 4, sp24, 1, NULL);
    func_80802124_chpotogoldgame(arg0, 5, 0x10);
}

extern void* actor_getAdditionalMem(Actor*, u32);
extern void _subaddielink_entrypoint_0(s32*);

void func_808011DC_chpotogoldgame(Actor* arg0)
{
    u8* p;
    s32 i;

    p = actor_getAdditionalMem(arg0, 1);
    for (i = 0; i < 0xF0; i += 0x18) {
        *(u8*)((u8*)p + i + 0x14) = 0;
        _subaddielink_entrypoint_0((s32*)((u8*)p + i + 0xC));
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/potogoldgame/func_80801244_chpotogoldgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/potogoldgame/func_808013BC_chpotogoldgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/potogoldgame/func_80801494_chpotogoldgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/potogoldgame/func_80801558_chpotogoldgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/potogoldgame/func_808016E8_chpotogoldgame.s")

extern s32 _chpotogoldgame_entrypoint_1;
extern s32 func_800BEA88(s32);
extern void _glid_entrypoint_0(s32, s32, void*, Unk80132ED0*);

void func_80801870_chpotogoldgame(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    s32 temp;

    arg1 = (arg3 & 1) << 4 | arg1;
    temp = func_800BEA88(0);
    _glid_entrypoint_0(temp, arg0 * 5 - arg2 + 5, &_chpotogoldgame_entrypoint_1, arg1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/potogoldgame/chpotogoldgame_entrypoint_1.s")

extern void ml_vec3s_to_vec3f(f32* dst, s16* src);
extern s32 func_800F1EA4(f32* arg0, f32* arg1);

s32 func_80801998_chpotogoldgame(s16* arg0)
{
    f32 sp18[4];

    ml_vec3s_to_vec3f(sp18, arg0);
    func_800F1EA4(sp18, &sp18[3]);
    return sp18[3] / 72.0f;
}

extern s32 flag_getValue(GameFlag);
extern void flag_setValueTrue(GameFlag);
extern void func_800FC6B0(u32);

void chpotogoldgame_entrypoint_2(Actor* arg0, Unk80132ED0* arg1)
{
    s32 a1;
    s32 v;

    v = func_80106790(arg1)->unk6C_9;
    switch (v) {
        case 0x15A:
            a1 = 0x9F6;
            break;
        case 0x15B:
            a1 = 0x9F7;
            break;
        case 0x15C:
            a1 = 0x9F8;
            break;
        case 0x15D:
            a1 = 0x9F9;
            break;
        default:
            return;
    }
    if (flag_getValue(a1) == 0) {
        func_800FC6B0(0xE);
        flag_setValueTrue(a1);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/potogoldgame/func_80801A7C_chpotogoldgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/potogoldgame/chpotogoldgame_entrypoint_3.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/potogoldgame/func_8080206C_chpotogoldgame.s")

void func_80802124_chpotogoldgame(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg0->actorData[7]) {
        case 0:
            _capod_entrypoint_2(arg0->unk0, 0x29, 0x10);
        case 1:
            arg0->actorData[7] = 2;
        case 2:
            _capod_entrypoint_6(arg0->unk0, arg1, arg2);
            break;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/potogoldgame/func_8080219C_chpotogoldgame.s")

extern void _capod_entrypoint_3(u32);

void func_8080227C_chpotogoldgame(Actor* arg0)
{
    if (arg0->actorData[7] != 0) {
        _capod_entrypoint_3(0);
        arg0->actorData[7] = 0;
    }
}

extern ActorData D_80802578_chpotogoldgame;
ActorData* chpotogoldgame_entrypoint_4()
{
    return &D_80802578_chpotogoldgame;
}
