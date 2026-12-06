#include "ch/conga.h"

extern ActorData D_808006A0_chconga;
extern u32 D_80800714_chconga;
extern u32 D_80800724_chconga;
extern u32 D_808006E8_chconga;
extern s16 D_808006FC_chconga;
extern s16 D_808006FE_chconga;
extern u32 D_808006F8_chconga;

void func_80800374_chconga(Actor*, s32, s16);
s32 func_80800478_chconga(Actor*, s32, s16);
s32 func_808004BC_chconga(Actor*, s32);
s32 _suexpression_entrypoint_7(Actor*, u32, s16);
/* floats are passed as raw 32-bit values in the original */
void _suexpression_entrypoint_12(void*, u32, u32);
void _gcdialogcamera_entrypoint_3(f32*, f32);
/* float passed as raw 32-bit value in the original */
void func_80105A9C(Actor*, u32);
s32 func_800D395C(void);
s32 _glcutDll_entrypoint_20(void);
void _subaddieitem_entrypoint_0(s32, u32, s32, s32);
void _subaddieitem_entrypoint_1(void*, s32);
void _subaddieitem_entrypoint_2(s32);
ActorData* chconga_entrypoint_0()
{
    return &D_808006A0_chconga;
}
void func_8080000C_chconga(Actor* arg0)
{
    s32 flag;
    s32 included;
    s32 v;

    flag = flag_getValue(0x17F);
    included = character_includedInTransformMask(character_getActiveIndex(), 1);
    v = func_800D395C();
    if (_glcutDll_entrypoint_20() != 0) {
        func_80102424(arg0, 5);
        goto tail;
    }
    if (flag_getValue(0x9C) != 0) {
        actor_mark_delete(arg0);
        return;
    }
    if ((v != 0) && (flag == 0)) {
        func_80102424(arg0, 4);
        func_80105A9C(arg0, 0x43C80000);
        goto tail;
    }
    if ((flag != 0) && (included != 0)) {
        actor_mark_delete(arg0);
        return;
    }
tail:
    _subaddieitem_entrypoint_0((s32)actor_getAdditionalMem(arg0, 0), 0x4E2, -1, 3);
    _subaddieitem_entrypoint_1(actor_getAdditionalMem(arg0, 0), 4);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/conga/func_80800118_chconga.s")
#else
// NONMATCHING: frame size/local slot (sp2C at 0x34, frame 64 vs 56), branch-likely vs plain branch, hoisted addiu a0, jtbl label
void func_80800538_chconga(Actor*);
void func_80800618_chconga(Actor*);
void func_80105854(Actor*);
void _sudeflect_entrypoint_0(f32*, u32, u32, s32);

void func_80800118_chconga(Actor* arg0)
{
    f32 sp2C[3];

    _suexpression_entrypoint_10(actor_getAdditionalMem(arg0, 1), arg0->unk0, 0);
    switch (arg0->unk70_10) {
        case 1:
            inventory_showValue(0x4D);
            func_80800538_chconga(arg0);
            func_80800618_chconga(arg0);
            break;
        case 2:
            inventory_showValue(0x4D);
            func_80800618_chconga(arg0);
            break;
        case 3:
            inventory_showValue(0x4D);
            func_80103DFC(arg0, sp2C);
            if (_subaddieitem_entrypoint_3(arg0, (s32*)sp2C, actor_getAdditionalMem(arg0, 0)) != 0) {
                flag_setValueTrue(0x4A);
                func_80102424(arg0, 2);
                _subaddiedialog_entrypoint_11(arg0->unk0, *(u32*)((u8*)arg0 + 0x28), 0xE, arg0->position, 0x52);
                if (ability_getValue(0x1B) != 0) {
                    if (ability_getValue(0x2D) != 0) {
                        event_sendToActorsOfType(0x46E, 7, 0);
                    }
                }
            }
            break;
        case 4:
            func_80105854(arg0);
            break;
        case 5:
            func_80800618_chconga(arg0);
            break;
        default:
            break;
    }
    _sudeflect_entrypoint_0(arg0->position, 0x43160000, 0x432F0000, 10);
}
#endif

void func_80800280_chconga(Actor* arg0) 
{
    _suexpression_entrypoint_8(arg0, 1);
}
s32 func_808002A0_chconga(Actor* arg0, s32 arg1, s32 arg2)
{
    s16* sz;
    void* temp_v0;

    sz = (s16*)&arg2;
    switch (arg1) {
    case 0x2E:
        func_80800374_chconga(arg0, sz[0], sz[1]);
        break;
    case 0x30:
        return func_80800478_chconga(arg0, sz[0], sz[1]);
    case 0x52:
        _gcdialogcamera_entrypoint_3((f32*)&D_808006E8_chconga, arg0->scale);
        break;
    case 0x95:
        _suexpression_entrypoint_7(arg0, 1, 0x52);
        temp_v0 = actor_getAdditionalMem(arg0, 1);
        _suexpression_entrypoint_12(temp_v0, 0x42340000, 0x41700000);
        break;
    default:
        return 0;
    }
    return 1;
}

void func_80800374_chconga(Actor* arg0, s32 arg1, s16 arg2)
{
    switch (arg1) {
    case 0x10B1:
        arg0->actorData[4] = func_808004BC_chconga(arg0, 0x10F2);
        _subaddieitem_entrypoint_2(actor_getAdditionalMem(arg0, 0));
        func_80102424(arg0, 3);
        break;
    case 0x10B3:
        arg0->actorData[4] = func_808004BC_chconga(arg0, 0x10F3);
        _subaddieitem_entrypoint_2(actor_getAdditionalMem(arg0, 0));
        func_80102424(arg0, 3);
        break;
    case 0x10F2:
    case 0x10F3:
    case 0x1101:
        func_80102424(arg0, 4);
        func_80105A9C(arg0, 0x43C80000);
        event_sendToActorsOfType(0x13C, 0xA, 0);
        break;
    default:
        func_80102424(arg0, 1);
        break;
    }
}

s32 func_80800478_chconga(Actor* arg0, s32 arg1, s16 arg2)
{
    switch (arg1) {
    case 0x10B0:
    case 0x10B1:
        return inventory_getValue(0x4D);
    }
    return 0;
}

s32 func_808004BC_chconga(Actor* arg0, s32 arg1)
{
    s32 ret;

    if (ability_getValue(0x1B) && ability_getValue(0x2D)) {
        ret = arg1;
    } else if (ability_getValue(0x1B)) {
        ret = 0x1112;
    } else {
        ret = (ability_getValue(0x2D) != 0) ? 0x10FF : 0x1113;
    }
    return ret;
}

void func_80800538_chconga(Actor* arg0)
{
    if (flag_getValue(0x4A) && character_includedInTransformMask(character_getActiveIndex(), 1)) {
        D_808006FE_chconga = func_808004BC_chconga(arg0, 0x1101);
    } else {
        D_808006FC_chconga = (inventory_getValue(0x4D) >= 4) ? 0x10B1 : 0x10B0;
        D_808006FE_chconga = (inventory_getValue(0x4D) >= 4) ? 0x10B3 : 0x10B2;
    }
    if (_subaddiedialog_entrypoint_7(arg0, (s32)arg0->position, (s32*)&D_808006F8_chconga) == 0x1101) {
        event_sendToActorsOfType(0x46E, 7, 0);
    }
}

void func_80800618_chconga(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, (u32 *)&D_80800714_chconga, (u32 *)&D_80800724_chconga);
}
