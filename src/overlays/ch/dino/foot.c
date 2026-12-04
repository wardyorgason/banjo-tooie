#include "common.h"
#include "core1/1E2B200.h"
#include "core2/1EE5DF0.h"
#include "su/baddiefade.h"

void func_80101870(Actor*, void*);

extern ActorData D_80800818_chdinofoot;
ActorData* chdinofoot_entrypoint_0()
{
    return &D_80800818_chdinofoot;
}
s32 _glcutDll_entrypoint_20();
void func_80102424(Actor*, s32);
void func_80102FDC(Actor*, f32);

void func_8080000C_chdinofoot(Actor* arg0)
{
    if (_glcutDll_entrypoint_20()) {
        func_80102424(arg0, 5);
        arg0->unk58 = 1.4f;
    }
    _subaddiefade_entrypoint_12(arg0, 0x60, 0x80, 0x60);
    func_80102FDC(arg0, arg0->scale * 4.0f);
}

s32 character_getActiveIndex(void);
s32 func_800F6438(s32);
s32 timer_reachedZero(f32*);
s32 timer_reachedZero_dupe(f32*);
s32 func_80101DDC(Actor*);
f32 func_80101F24(Actor*);
f32 func_800F3780(f32, s32[], s32);
s32 actor_enableCollision(Actor*);
s32 actor_disableCollision(Actor*);
void _chintrotext_entrypoint_1(s32, s32, s32, s32);
void _chbadshad_entrypoint_1(Actor*, f32*, f32);
s32 func_80101E14(Actor*, f32);
s32 func_80800480_chdinofoot(Actor*);
s32 func_8080055C_chdinofoot(Actor*);
s32 func_808006BC_chdinofoot(Actor*);
extern s32 D_80800860_chdinofoot[];

void func_80800084_chdinofoot(Actor* arg0)
{
    f32 f;

    if (func_800F6438(character_getActiveIndex())) {
        func_8010D09C(character_getActiveIndex(), (f32*)&arg0->actorData[0], 0.79998779296875f);
        ((f32*)arg0->actorData)[1] = arg0->position[1];
    }
    switch (arg0->unk70_10) {
    case 1:
        if (func_80800480_chdinofoot(arg0) == 0 && arg0->unk64_20 == 0) {
            if (timer_reachedZero_dupe(&arg0->unk58)) {
                func_80102424(arg0, 3);
            }
        }
        break;
    case 2:
        if (timer_reachedZero_dupe(&arg0->unk58)) {
            _chintrotext_entrypoint_1(0x18B9, 7, 1, 0);
            func_80102424(arg0, 4);
            actor_enableCollision(arg0);
        }
        break;
    case 3:
        if (arg0->unk64_20 || func_8080055C_chdinofoot(arg0)) {
            func_80102424(arg0, 4);
            actor_enableCollision(arg0);
        }
        break;
    case 4:
        func_808006BC_chdinofoot(arg0);
        if (func_80101E14(arg0, 0.6f)) {
            actor_disableCollision(arg0);
        }
        if (func_80101DDC(arg0)) {
            func_80102424(arg0, 1);
            arg0->unk58 = 1.399993896484375f;
        }
        break;
    case 5:
        if (timer_reachedZero(&arg0->unk58)) {
            func_80102424(arg0, 6);
        }
        break;
    case 6:
        func_808006BC_chdinofoot(arg0);
        if (func_80101DDC(arg0)) {
            func_80102424(arg0, 5);
            arg0->unk58 = 1.4f;
        }
        break;
    }
    f = func_800F3780(func_80101F24(arg0), D_80800860_chdinofoot, 4);
    _subaddiefade_entrypoint_1(arg0, (s32)(f * 255.0f));
    _chbadshad_entrypoint_1(arg0, arg0->position, 8.5f);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/foot/func_808002A8_chdinofoot.s")
#else
// NONMATCHING: original homes arg2 (sw a2,0x20(sp)) and keeps a separate `b end; move v0,zero` default block
void func_8080035C_chdinofoot(Actor*, Unk80132ED0*);

s32 func_808002A8_chdinofoot(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 0x3F:
        func_8080035C_chdinofoot(arg0, arg2);
        return 1;
    case 0xB:
        arg0->unk64_20 = 0;
        func_800FDC28(0);
        return 3;
    default:
        return 0;
    }
}
#endif

void func_80800310_chdinofoot(Actor* arg0, s32 arg1)
{
    s32 v = _subaddiefade_entrypoint_0(arg0);

    _subaddiefade_entrypoint_1(arg0, 0xFF);
    func_80101870(arg0, arg1);
    _subaddiefade_entrypoint_1(arg0, v);
}

s32 character_getActiveIndex(void);
s32 func_800F7B9C(s32, u32);
s32 func_800F79DC(s32, s32, Unk80132ED0*);
s32 actor_disableCollision(Actor*);
f32 func_80101F24(Actor*);

void func_8080035C_chdinofoot(Actor* arg0, Unk80132ED0* arg1)
{
    f32 f;

    if (arg1->unk24_22 == 0) {
        if (arg0->unk70_10 == 4) {
            f = func_80101F24(arg0);
            if (f < 0.4f) {
                func_800F7B9C(character_getActiveIndex(), 0x5A);
                actor_disableCollision(arg0);
                return;
            }
        }
        func_800F79DC(character_getActiveIndex(), 0xA, arg0->unk0);
        actor_disableCollision(arg0);
    }
}

s32 func_8010D248();
void func_8010D254(f32*);

s32 func_80800408_chdinofoot(Actor* arg0)
{
    f32 sp1C[3];

    if (func_8010D248() == 0) {
        return 0;
    }
    func_8010D254(sp1C);
    if ((sp1C[2] > 3500.0f) || (sp1C[2] < -4000.0f)) {
        return 0;
    }
    return 1;
}

s32 func_800F6438(s32);
s32 func_800F6478(s32);
void character_getCoords(s32, f32 *);
void _capod_entrypoint_13(Unk80132ED0 *, Unk80132ED0 *, s32, s32);

s32 func_80800480_chdinofoot(Actor *arg0)
{
    s32 idx;
    f32 sp20[3];

    idx = character_getActiveIndex();
    if (func_800F6438(idx) == 0 || func_800F6478(idx) == 0) {
        return 1;
    }
    if (flag_getValue(0xC5) == 0) {
        character_getCoords(idx, sp20);
        if (sp20[2] < 4500.0f) {
            flag_setValueTrue(0xC5);
            arg0->unk64_20 = 1;
            func_80102424(arg0, 2);
            arg0->unk58 = 21.5f;
            _capod_entrypoint_13(arg0->unk0, 0, 1, 0x10);
            func_800FDC28(1);
        }
        return 1;
    }
    return 0;
}

s32 func_8080055C_chdinofoot(Actor* arg0)
{
    if (func_80800408_chdinofoot(arg0)) {
        arg0->position[0] = ((f32 *)arg0->actorData)[0];
        arg0->position[2] = ((f32 *)arg0->actorData)[2];
        arg0->rotation[1] = ml_normalizeAngle_f(func_8010CD28(arg0) + 180.0f);
        return 1;
    }
    return 0;
}

void func_800EFE50(f32 *, f32 *, f32 *, f32);
f32 ml_vec3f_distance_sq(f32 *, f32 *);
void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
f32 time_getDelta(void);
void ml_vec3f_set_length(f32 *, f32);

void func_808005C4_chdinofoot(Actor *arg0)
{
    f32 sp44[3];
    f32 sp38[3];
    f32 sp2C[3];

    if (arg0->unk64_20) {
        return;
    }
    if (_glcutDll_entrypoint_20()) {
        return;
    }
    character_getCoords(character_getActiveIndex(), sp38);
    sp38[1] = -200.0f;
    func_800EFE50(sp2C, (f32 *)&arg0->actorData, sp38, 0.5f);
    if (ml_vec3f_distance_sq(arg0->position, sp2C) > 10000.0f) {
        ml_getdiff_vec3f(sp44, sp2C, arg0->position);
        ml_vec3f_set_length(sp44, time_getDelta() * 500.0f);
        arg0->position[0] += sp44[0];
        arg0->position[2] += sp44[2];
    }
}

void _subaddieaudioquick_entrypoint_2(Actor*, f32*, s32*);
void _subaddieaudioquick_entrypoint_3(Actor*, f32*, u32*, f32);
s32 func_80101E14(Actor*, f32);
s32 func_800BBCB8(f32*, f32*, f32, s32, s32*);
s32 func_800E15CC(s32, f32, f32);
void func_80018820(s32, f32, f32);
extern u32 D_80800880_chdinofoot[];
extern u32 D_80800890_chdinofoot[];
extern u32 D_808008A0_chdinofoot[];

s32 func_808006BC_chdinofoot(Actor* arg0)
{
    f32* pos = arg0->position;

    _subaddieaudioquick_entrypoint_3(arg0, pos, D_80800880_chdinofoot, 0.0f);
    if (func_80101F24(arg0) < 0.4f) {
        func_808005C4_chdinofoot(arg0);
    }
    if (func_80101E14(arg0, 0.4f) != 0) {
        _subaddieaudioquick_entrypoint_2(arg0, pos, D_80800890_chdinofoot);
        func_800BBCB8(pos, pos, 1.0f, 6, D_808008A0_chdinofoot);
        func_800E15CC(0, 40.0f, 0.8f);
        func_80018820(0, 3.0f, 0.25f);
        return 1;
    }
    return 0;
}
