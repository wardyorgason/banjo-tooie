#include "common.h"

extern ActorData D_80801358_chjollyroger;
ActorData* chjollyroger_entrypoint_0()
{
    return &D_80801358_chjollyroger;
}
extern ActorData D_808013A0_chjollyroger;
ActorData* chjollyroger_entrypoint_1()
{
    return &D_808013A0_chjollyroger;
}
extern ActorData D_808013E8_chjollyroger;
ActorData* chjollyroger_entrypoint_2()
{
    return &D_808013E8_chjollyroger;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jollyroger/func_80800024_chjollyroger.s")

s32 _glcutDll_entrypoint_20();
void func_80102424(Actor*, s32);
void* actor_getAdditionalMem(Actor*, u32);
void _subaddieitem_entrypoint_0(s32, u32, s32, s32);
void _subaddieitem_entrypoint_1(void*, s32);
s32 flag_getValue(GameFlag);

void func_808002E8_chjollyroger(Actor *arg0)
{
    if (_glcutDll_entrypoint_20()) {
        func_80102424(arg0, 9);
    } else if (flag_getValue(0xC0)) {
        func_80102424(arg0, 4);
    }
    _subaddieitem_entrypoint_0(actor_getAdditionalMem(arg0, 0), 0x4E4, -1, 3);
    _subaddieitem_entrypoint_1(actor_getAdditionalMem(arg0, 0), 2);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jollyroger/func_80800370_chjollyroger.s")

extern u32 D_80801430_chjollyroger[];
extern u32 D_8080143C_chjollyroger[];
void _subaddieaudioquick_entrypoint_4(Actor *, f32 *, u32 *, u32 *);

void func_8080056C_chjollyroger(Actor *arg0)
{
    _subaddieaudioquick_entrypoint_4(arg0, (f32 *)arg0->actorData, D_80801430_chjollyroger, D_8080143C_chjollyroger);
}

extern u8 D_80801456_chjollyroger;
extern u32 D_80801448_chjollyroger[];
void func_80800E6C_chjollyroger(Actor *, s32, s32);
s32 _subaddiedialog_entrypoint_8(Actor*, f32*, s32, s32, s32);
s32 _subaddiedialog_entrypoint_9(Actor*, s32, s32, s32);

s32 func_8080059C_chjollyroger(Actor *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    s32 ret;

    D_80801456_chjollyroger = arg3;
    ret = _subaddiedialog_entrypoint_8(arg0, arg0->position, (s32)D_80801448_chjollyroger, arg1, arg2);
    if (ret == 0) {
        return 0;
    }
    if (_subaddiedialog_entrypoint_9(arg0, ret, arg1, arg2) != 3) {
        func_80800E6C_chjollyroger(arg0, 3, 0);
    }
    return 1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jollyroger/func_80800624_chjollyroger.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jollyroger/func_80800930_chjollyroger.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jollyroger/func_80800AEC_chjollyroger.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jollyroger/func_80800BA0_chjollyroger.s")

u32 character_getActiveIndex(void);
s32 character_includedInTransformMask(s32, s32);
s32 _subaddiedialog_entrypoint_11(Unk80132ED0*, u32, u32, f32*, u32);
void func_80102424(Actor*, s32);

void func_80800CC4_chjollyroger(Actor *arg0)
{
    s32 charIdx;

    charIdx = character_getActiveIndex();
    _subaddiedialog_entrypoint_11(arg0->unk0, character_includedInTransformMask(charIdx, 0x200) ? 0x1054 : 0xFFB, 6, arg0->position, 0x56);
    func_80102424(arg0, 3);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jollyroger/func_80800D28_chjollyroger.s")

void func_80800DB8_chjollyroger(Actor* arg0) 
{
    _suexpression_entrypoint_8(arg0, 1);
}
s32 _gcdialogcamera_entrypoint_0(s32, s32);

s32 func_80800DD8_chjollyroger(Actor *arg0, s32 arg1, s32 arg2)
{
    if (_gcdialogcamera_entrypoint_0(arg1, arg2) != 0) {
        if (arg0->actorData[4] != 2) {
            func_80800E6C_chjollyroger(arg0, 2, 1);
        }
        return 2;
    }
    return 1;
}

void _capod_entrypoint_3(u32);

void func_80800E30_chjollyroger(Actor *arg0)
{
    if (arg0->actorData[4]) {
        _capod_entrypoint_3(0);
        arg0->actorData[4] = 0;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jollyroger/func_80800E6C_chjollyroger.s")

void _capod_entrypoint_2(Unk80132ED0*, u32, s32);
void _capod_entrypoint_6(Unk80132ED0*, s32, s32);

void func_80800F3C_chjollyroger(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg0->actorData[4]) {
    case 0:
        _capod_entrypoint_2(arg0->unk0, 0x10, arg2);
    case 2:
    case 3:
        arg0->actorData[4] = 1;
    case 1:
        _capod_entrypoint_6(arg0->unk0, arg1, arg2);
        break;
    }
}

void _capod_entrypoint_20(Unk80132ED0*, s32, s32);

void func_80800FBC_chjollyroger(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg0->actorData[4]) {
    case 0:
        _capod_entrypoint_2(arg0->unk0, 0x10, arg2);
    case 1:
    case 2:
        arg0->actorData[4] = 1;
    case 3:
        _capod_entrypoint_20(arg0->unk0, arg1, arg2);
        break;
    }
}

s32 _chdoormake_entrypoint_0(Actor*, f32, u32, s32);
void _chdoormake_entrypoint_5(Actor*, f32);
void _chdoormake_entrypoint_8(Actor*, u32);
void func_8010A800(Actor*, s32);
void func_8010A63C(Actor*);

void func_8080103C_chjollyroger(Actor *arg0)
{
    if (_chdoormake_entrypoint_0(arg0, -120.0f, 0x8000, 0xC2)) {
        _chdoormake_entrypoint_8(arg0, 1);
        _chdoormake_entrypoint_5(arg0, 3.5f);
    }
    func_8010A800(arg0, 0);
    func_8010A63C(arg0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jollyroger/func_808010A0_chjollyroger.s")

void* func_80101080(void);
Actor* func_80106790(Unk80132ED0*);
void _chexploder_entrypoint_12(Actor*, s32);
void flag_setValueTrue(GameFlag);

void func_80801194_chjollyroger(Actor *arg0)
{
    _chexploder_entrypoint_12(func_80106790(func_80101080()), 0x3C);
    flag_setValueTrue(0x41);
}
