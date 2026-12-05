#include "common.h"

void func_80101870(Actor*, void*);
Actor* func_80106790(Unk80132ED0*);
s32 _subaddieskeleton_entrypoint_1(Actor*, s32, f32*);
f32 ml_normalizeAngle_f(f32);
u32 character_getActiveIndex(void);
void character_getCoords(s32, f32[3]);
void ml_translateAngleDist(f32*, f32, f32);
void func_800F8300(s32, s32, f32*);
void func_80101FDC(Actor*, u32);
void _subaddieDll_entrypoint_4(Actor*, u32);
s32 flag_getValue(s32);
void func_80108B04(Actor*, u32);
s32 inventory_getValue(s32);
Prop* _gccubesearch_entrypoint_0(s32, Actor*);
void _gspropctrl_entrypoint_11(Prop*, f32[3]);
s32 _gspropctrl_entrypoint_12(Prop*);
s32 _glsplinefind_entrypoint_3(f32*);
void func_80103110(Actor*, u32);
Actor* func_80108528(s32, f32[3], s32, Actor**);
void* func_800D7520(s32);
void func_800C7A68(void*, f32, void*);
s32 actor_disableCollision(Actor*);
s32 timer_reachedZero_dupe(f32*);
f32 ml_map_f(f32, f32, f32, f32, f32);
f32 func_800F12D4(f32, f32, f32, f32, f32);
s32 func_800BBCB8(f32*, f32*, f32, s32, s32*);
f32 func_80013970(f32);
void func_800C4140(u32, f32*, u32);
extern s32 D_80800978_chicekeydoor;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/icekeydoor/func_80800000_chicekeydoor.s")
#else
// NONMATCHING: frame size 8 bytes smaller and local stack slots shifted; rodata label
s32 func_8010C500(Actor*);
void func_8008F8B0(void);
void func_8008F8D8(s32);
void func_8008F904(void*, s32);
void func_8008F938(s32);
void func_8008F990(s32, f32);
s32 func_8010D5DC(s32, s32);
void func_800FC660(s32);
void inventory_decrementValue(s32);
void inventory_showValue(s32);
void ml_getdiff_vec3f(f32*, f32*, f32*);
void func_800F82D4(s32, s32);
void _subaddieaudioloop_entrypoint_2(Actor*);
void flag_setValueTrue(s32);
void _capod_entrypoint_13(Unk80132ED0*, Unk80132ED0*, u32, u32);
s32 func_80800640_chicekeydoor(Actor*, Actor*);
extern u32 D_80800920_chicekeydoor;
s32 _subaddieaudioloop_entrypoint_4(Actor*, f32*, u32, u32*);

void func_80800000_chicekeydoor(Actor* arg0)
{
    Actor* sp38;
    f32 sp34;

    switch (arg0->unk70_10) {
    case 2:
        if (func_8010C500(arg0)) {
            func_8008F8B0();
            func_8008F8D8(1);
            func_8008F904(func_8010D5DC, (s32)arg0->unk0);
            func_8008F938(1);
            func_8008F990((s32)arg0->actorData, 500.0f);
            func_80101FDC(arg0, 3);
        }
        break;
    case 3:
        inventory_showValue(0x53);
        break;
    case 4:
        if (timer_reachedZero_dupe(&arg0->unk58)) {
            func_80108B04(arg0, 0);
            arg0->unk58 = 5.0f;
            _capod_entrypoint_13(arg0->unk0, arg0->unk0, 0x1F, 0x10);
            func_800FC660(0xE);
            inventory_decrementValue(0x53);
            func_80101FDC(arg0, 5);
        }
        inventory_showValue(0x53);
        break;
    case 5:
        if (arg0->unk3C) {
            if (func_80800640_chicekeydoor(arg0, func_80106790(arg0->unk3C))) {
                func_800C4140(0x7FFB5D6D, arg0->position, 0x4B000FA);
                arg0->unk58 = 1.0f;
                func_80101FDC(arg0, 6);
            }
        }
        inventory_showValue(0x53);
        break;
    case 6:
        if (arg0->unk3C) {
            sp38 = func_80106790(arg0->unk3C);
            if (timer_reachedZero_dupe(&arg0->unk58)) {
                ml_getdiff_vec3f((f32*)((u8*)sp38 + 0x28), sp38->position, arg0->position);
                arg0->unk58 = 4.0f;
                sp38->rotation[0] = 90.0f;
                func_800C4140(0x7FFB5C56, arg0->position, 0x4B000FA);
                func_80101FDC(arg0, 7);
            } else {
                sp38->rotation[0] = func_800F12D4(arg0->unk58, 1.0f, 0.0f, 0.0f, 90.0f);
            }
        }
        inventory_showValue(0x53);
        break;
    case 7:
        if (timer_reachedZero_dupe(&arg0->unk58)) {
            arg0->rotation[1] = -90.0f;
            func_800F82D4(character_getActiveIndex(), 0);
            flag_setValueTrue(0x3E2);
            _subaddieaudioloop_entrypoint_2(arg0);
            func_800C4140(0x7FFB5CC7, arg0->position, 0x4B000FA);
            _subaddieDll_entrypoint_4(arg0, 0);
            func_80101FDC(arg0, 8);
        } else {
            sp34 = func_800F12D4(arg0->unk58, 4.0f, 0.0f, 0.0f, 1.0f);
            _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, &D_80800920_chicekeydoor);
            arg0->rotation[1] = sp34 * -90.0f;
        }
        inventory_showValue(0x53);
        break;
    case 1:
    case 8:
    default:
        break;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/icekeydoor/func_80800318_chicekeydoor.s")
#else
// NONMATCHING: .rodata vs R_ float label (earlier floats still pragma'd), plus branch/delay-slot order
s32 func_80800318_chicekeydoor(Actor* arg0, s32 arg1, s32 arg2)
{
    f32 sp34[3];
    Prop* prop;
    f32 sp24[3];
    Actor* actor;

    switch (arg1) {
    case 0x32:
        character_getCoords((s32)character_getActiveIndex(), sp34);
        ml_translateAngleDist(sp34, *(f32*)((u8*)arg0 + 0x24), 200.0f);
        func_800F8300((s32)character_getActiveIndex(), 2, sp34);
        func_80101FDC(arg0, 4);
        *(f32*)((u8*)arg0 + 0x58) = 1.0f;
        _subaddieDll_entrypoint_4(arg0, 1);
        return 0;
    case 0x95:
        if (flag_getValue(0x3E2)) {
            *(f32*)((u8*)arg0 + 0x48) = -90.0f;
            func_80108B04(arg0, 1);
            func_80101FDC(arg0, 8);
        } else if (inventory_getValue(0x53)) {
            prop = _gccubesearch_entrypoint_0(0x299, arg0);
            _gspropctrl_entrypoint_11(prop, (f32*)((u8*)arg0 + 0x18));
            *(f32*)((u8*)arg0 + 0x24) = (f32)_gspropctrl_entrypoint_12(prop);
            prop = _gccubesearch_entrypoint_0(0x511, arg0);
            _gspropctrl_entrypoint_11(prop, sp24);
            *(f32*)((u8*)arg0 + 0x34) = (f32)_glsplinefind_entrypoint_3(sp24);
            func_80101FDC(arg0, 2);
        } else {
            func_80103110(arg0, 0);
            func_80101FDC(arg0, 1);
        }
        return 0;
    case 0x3D:
        actor = func_80108528(0x513, arg0->position, 0, &arg0);
        actor->unk3C = arg0->unk0;
        arg0->unk3C = actor->unk0;
        switch (arg2) {
        case 0:
            func_800C7A68(func_800D7520((s32)*(f32*)((u8*)arg0 + 0x34)), 0.0f, (u8*)actor + 4);
            actor->scale = 0.1f;
            break;
        case 1:
            actor->scale = 1.0f;
            break;
        }
        actor_disableCollision(actor);
        *(u8*)((u8*)actor + 0x65) &= 0xFFFE;
        return 1;
    }
    return 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/icekeydoor/func_8080057C_chicekeydoor.s")
#else
// NONMATCHING: register numbers only (byte RMW on 0x65 and the state word)
void func_8080057C_chicekeydoor(Actor* arg0, void* arg1)
{
    Actor* child;

    func_80101870(arg0, arg1);
    if (arg0->unk3C != NULL && arg0->unk7C_12) {
        child = func_80106790(arg0->unk3C);
        *(u8*)((u8*)child + 0x65) |= 1;
        if ((s32)(((u32)*(u16*)((u8*)arg0 + 0x72)) >> 10) >= 6) {
            _subaddieskeleton_entrypoint_1(arg0, 4, (f32*)((u8*)child + 0x4));
            child->rotation[1] = ml_normalizeAngle_f(arg0->rotation[1] - 180.0f);
        }
        func_80101870(child, arg1);
        *(u8*)((u8*)child + 0x65) &= 0xFFFE;
    }
}
#endif

extern ActorData D_80800930_chicekeydoor;
ActorData* chicekeydoor_entrypoint_0()
{
    return &D_80800930_chicekeydoor;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/icekeydoor/func_80800640_chicekeydoor.s")
#else
// NONMATCHING: timer spills 8 bytes higher, .rodata vs R_ float labels, one register pick
s32 func_80800640_chicekeydoor(Actor* arg0, Actor* arg1)
{
    s32 timer;
    f32 oldRot;
    f32 mapped;

    oldRot = arg1->rotation[1];
    timer = timer_reachedZero_dupe(&arg0->unk58);
    mapped = ml_map_f(arg0->unk58, 5.0f, 0.0f, 0.0f, 1.0f);
    func_800C7A68(func_800D7520((s32)*(f32*)((u8*)arg0 + 0x34)), mapped, arg1->position);
    arg1->rotation[0] = 0.0f;
    if (mapped < 0.9f) {
        func_800BBCB8(arg1->position, arg1->position, 1.0f, 1, &D_80800978_chicekeydoor);
        arg1->rotation[1] = ml_normalizeAngle_f(func_800F12D4(mapped, 0.0f, 0.9f, 0.0f, 1260.0f));
    } else {
        arg1->rotation[1] = 180.0f;
    }
    if (mapped < 0.5f) {
        arg1->scale = func_800F12D4(mapped, 0.0f, 0.5f, 0.1f, 1.0f);
    } else {
        arg1->scale = 1.0f;
    }
    if ((oldRot < 160.0f && 160.0f <= arg1->rotation[1]) ||
        (oldRot < 340.0f && 340.0f <= arg1->rotation[1])) {
        func_800C4140((((u32)(func_80013970(mapped * 180.0f) * 0.4f + 1227.6001f)) << 21) + 0x1B5E64, arg1->position, 0x4B000FA);
    }
    return timer;
}
#endif
