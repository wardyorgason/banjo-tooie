#include "ch/intro/ticker.h"

typedef struct {
    s16 unk0;
    s16 unk1;
} CtickerIntroEntry;

extern CtickerIntroEntry D_808008C4_chintroticker[];
extern s32 D_808008A8_chintroticker[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/intro/ticker/func_80800000_chintroticker.s")
#else
// NONMATCHING: register choice (lh a0/v0) and one address-build order differ
typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} CtickerMapEntry;

extern CtickerMapEntry D_80800830_chintroticker[];

void func_80800000_chintroticker(Actor* arg0)
{
    CtickerMapEntry* p;
    MapId map;

    map = map_getCurrent();
    p = D_80800830_chintroticker;
    do
    {
        if (map == p->unk0)
        {
            if ((p->unk2 != -1) && (func_800FCCD4(p->unk2) != 0))
            {
                func_800FCAE0(p->unk2, 0, 0x2EE0);
                func_800FCA90(p->unk2);
            }
            if (p->unk4 != -1)
            {
                func_800FC6B0(p->unk4);
            }
        }
        p++;
    } while (p != (CtickerMapEntry*)D_808008A8_chintroticker);
}
#endif

s32 func_808000B0_chintroticker(Actor* actor, s32 arg1)
{
    s32 v;
    s32 t;

    v = 0;
    switch (arg1)
    {
    case 0xA1: case 0xA2: case 0xA3: case 0xA4: case 0xA5: case 0xA6:
    case 0xA7: case 0xA8: case 0xA9: case 0xAA: case 0xAB: case 0xAC:
        v = 2;
        break;
    case 0x167:
        break;
    case 0x17E:
    case 0x18C: case 0x18D: case 0x18E: case 0x18F: case 0x190:
        v = 3;
        break;
    case 0x192: case 0x193: case 0x194: case 0x195:
    case 0x197: case 0x198: case 0x199:
        v = 4;
        break;
    case 0x191:
    case 0x196:
        v = 5;
        break;
    case 0x18B:
        v = 1;
        break;
    }
    t = D_808008A8_chintroticker[v];
    if (t != 0)
    {
        _gcfrontend_entrypoint_9(t);
    }
    actor->unk79_4 = v;
    return 1;
}

void func_80800188_chintroticker(Actor* actor, s32 arg1)
{
    if ((arg1 == MAP_A1_CS_INTRO) || (arg1 == MAP_18B_CS_STARTUP_INTRO) || (arg1 == MAP_18E_MEANWHILE) || (arg1 == MAP_194_CS_ABOUT_TO_BOB) || (arg1 == MAP_196_CS_GRUNTY_HEAD_PLAYING))
    {
        switch (actor->unk79_4)
        {

        case 1:
            if (controller_getError())
            {
                _chattract_entrypoint_1(3);
                return;
            }
            break;
        case 2:
            flag_setValueTrue(FLAG_578_PROGRESS_BOTTLES_ENERGY_RESTORED);
            return;
        case 3:
            flag_setValueFalse(FLAG_360_PROGRESS_JINGALING_LIFE_SAPPED);
            flag_setValueFalse(FLAG_03B_PROGRESS_FINISHED_TOWER_OF_TRAGEDY);
            return;
        case 4:
            flag_setValueTrue(FLAG_360_PROGRESS_JINGALING_LIFE_SAPPED);
            flag_setValueFalse(FLAG_03B_PROGRESS_FINISHED_TOWER_OF_TRAGEDY);
            flag_setValueFalse(FLAG_578_PROGRESS_BOTTLES_ENERGY_RESTORED);
            break;
        case 0:
        case 5:
        default:
            return;
        }
    }
}

void func_80800254_chintroticker(Actor* actor)
{
    switch (actor->unk79_4)
    {
    case 0:
    case 1:
    case 5:
        break;
    case 2:
        flag_setValueFalse(0x578);
        break;
    case 3:
        flag_setValueTrue(0x360);
        flag_setValueFalse(0x3B);
        break;
    case 4:
        flag_setValueFalse(0x360);
        flag_setValueTrue(0x3B);
        flag_setValueFalse(0x1A5);
        flag_setValueTrue(0x578);
        break;
    default:
        break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/intro/ticker/func_808002DC_chintroticker.s")
#else
// NONMATCHING: register choice (t7/t8, $f4/$f20) and store order differ
extern s32 D_808008C0_chintroticker;

void _glintrosyncDll_entrypoint_2(f32);
s32 _glcutDll_entrypoint_18();
s32 func_808000B0_chintroticker(Actor*, s32);

void func_808002DC_chintroticker(Actor* arg0)
{
    s32* p;
    MapId map;

    map = map_getCurrent();
    p = &D_808008C0_chintroticker;
    do
    {
        if (map == *p)
        {
            _glintrosyncDll_entrypoint_2(0.0f);
        }
        p++;
    } while (p != (s32*)D_808008C4_chintroticker);

    if (func_808000B0_chintroticker(arg0, map) == 0)
    {
        actor_mark_delete(arg0);
        return;
    }
    func_80800188_chintroticker(arg0, map);
    if (_glcutDll_entrypoint_18() == 0x68)
    {
        *(u8*)((u8*)arg0 + 0x65) |= 0x10;
    }
    func_80800000_chintroticker(arg0);
    *(f32*)((u8*)arg0 + 0x28) = 0;
    *(f32*)((u8*)arg0 + 0x2C) = 0.0f;
}
#endif

void func_808003BC_chintroticker(s32 arg0) 
{
}
void _glcutDll_entrypoint_12(s32);
void _gsattract_entrypoint_5(s32);
void _gcfrontend_entrypoint_13(void);

void func_808003C4_chintroticker(Actor* actor)
{
    func_80800254_chintroticker(actor);
    if (func_800D395C() != 0)
    {
        _gcfrontend_entrypoint_10();
        func_800EA334(1);
        return;
    }
    if (func_800DB9B0() != 0)
    {
        _glcutDll_entrypoint_12(1);
        _glcutDll_entrypoint_17();
        return;
    }
    switch (actor->unk79_4)
    {
    case 2:
        func_800A7990(0xAF, 4, 1);
        break;
    case 1:
        _gsattract_entrypoint_5(0);
        break;
    case 4:
        func_800A7990(0x160, 4, 1);
        break;
    case 5:
        _gcfrontend_entrypoint_13();
        break;
    case 3:
        break;
    }
}
void _glcutDll_entrypoint_14();

void func_808004A8_chintroticker(Actor* arg0, s32 arg1)
{
    if (func_800A8264() == 0)
    {
        if (arg1 >= 0)
        {
            if (arg0->unk64_20)
            {
                _glcutDll_entrypoint_14(1);
                _glcutDll_entrypoint_24(arg1, -1, -1);
                return;
            }
            func_800A7990(arg1, 0, 1);
            return;
        }
        func_808003C4_chintroticker(arg0);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/intro/ticker/func_80800530_chintroticker.s")
#else
// NONMATCHING: only the order of `li a0,28` and `move v0,zero` differs
void func_808004A8_chintroticker(Actor* actor, s32 arg1);

void func_80800530_chintroticker(Actor* arg0, s32 arg1)
{
    CtickerIntroEntry* p;
    u32 i;
    s16 v;

    p = D_808008C4_chintroticker;
    i = 0;
    while (i != 0x1C)
    {
        if (arg1 == p->unk0)
        {
            break;
        }
        i++;
        p++;
    }
    while (i < 0x1C)
    {
        v = p->unk1;
        i++;
        if (v < 0)
        {
            func_808004A8_chintroticker(arg0, v);
            break;
        }
        p++;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/intro/ticker/func_808005AC_chintroticker.s")
#else
// NONMATCHING: constant 1 kept in $s0 vs re-materialised, address-build order
extern ActorData D_80800934_chintroticker;

void _glintrosyncDll_entrypoint_4(f32);

void func_808005AC_chintroticker(Actor* arg0)
{
    CtickerIntroEntry* p;
    MapId map;
    u32 mode;
    s32 one;

    one = 1;
    map = map_getCurrent();
    if (func_800DA9E4(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG, 0) != 0)
    {
        p = D_808008C4_chintroticker;
        do
        {
            if (map == p->unk0)
            {
                func_808004A8_chintroticker(arg0, p->unk1);
            }
            p++;
        } while (p != (CtickerIntroEntry*)&D_80800934_chintroticker);
    }

    mode = (u32)*(u8*)((u8*)arg0 + 0x79) >> 4;
    switch (mode)
    {
    case 1:
        if ((flag_getValue(FLAG5_D56_LOGO_SCREEN_SKIPPABLE) != 0) && (func_800A8264() == 0) && (func_80015FA0(0) == one))
        {
            _gcfrontend_entrypoint_10();
        }
        break;
    case 2:
    default:
        if (func_80016B30(0, one) == one)
        {
            func_80800530_chintroticker(arg0, map);
        }
        break;
    }

    _glintrosyncDll_entrypoint_4(func_800D9004());
    *(f32*)((u8*)arg0 + 0x28) += func_800D9004();
    *(f32*)((u8*)arg0 + 0x2C) += time_getDelta();
}
#endif

extern ActorData D_80800934_chintroticker;
ActorData* chintroticker_entrypoint_0()
{
    return &D_80800934_chintroticker;
}
