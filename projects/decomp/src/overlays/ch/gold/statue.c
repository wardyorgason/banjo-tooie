#include "common.h"
#include "core2/1EB3750.h"
#include "core2/1EB5E70.h"
#include "core2/1ED8C80.h"
#include "core2/1EDAEA0.h"
#include "core2/1EE5DF0.h"
#include "gl/cutDll.h"
#include "su/baddieDll.h"
#include "ca/pod.h"
#include "core2/1E691A0.h"
#include "core2/1EDA900.h"
#include "core2/1EDB4D0.h"
#include "core2/1ECE0B0.h"
#include "core2/1EDCA30.h"
#include "ch/glowbo.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"
#include "su/deflect.h"

s32 _chmumbopad_entrypoint_0(s32);
void _sumumbofx_entrypoint_0(void*, s32, s32, s32);
void _sumumbofx_entrypoint_1(void*, s32);
void _sumumbofx_entrypoint_2(void*);
void _sumumbofx_entrypoint_8(void*, s32);
s32 _sumumbofx_entrypoint_10(void*);
void _sumumbofx_entrypoint_15(void*, f32);
void _sumumbofx_entrypoint_24(void*, f32);
void func_80800150_chgoldstatue(Actor *, s32);
void func_800F7D38(u32, s32, f32*, s32);
void func_8010381C(Actor*);
s32 func_8010C500(Actor*);

void func_80800000_chgoldstatue(Actor *arg0)
{
    void *mem;

    _sumumbofx_entrypoint_0(arg0, 1, 0x2D, (s16)_chmumbopad_entrypoint_0(2));
    mem = actor_getAdditionalMem(arg0, 1);
    _sumumbofx_entrypoint_2(mem);
    _sumumbofx_entrypoint_24(mem, 0.65f);
    if (!flag_getValue(0x57C)) {
        _sumumbofx_entrypoint_15(mem, 3.0f);
    } else {
        _sumumbofx_entrypoint_15(mem, 0.25f);
    }
}

void func_80800094_chgoldstatue(s32 arg0)
{
    _sumumbofx_entrypoint_1(arg0,1);
}

void func_808000B4_chgoldstatue(Actor *arg0, s32 arg1)
{
    void *mem;
    s32 t;

    mem = actor_getAdditionalMem(arg0, 1);
    func_80101870(arg0, arg1);
    if (mem != NULL) {
        t = _sumumbofx_entrypoint_10(mem);
        _sumumbofx_entrypoint_8(mem, arg1);
        func_800DF5D8(0xFF, (s32)(t * 0.5f + 128.0f), 0xFF, 0xFF);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gold/statue/func_80800150_chgoldstatue.s")
#else
// NONMATCHING: only the jump-table label (.rodata vs jtbl_) differs
void func_80800150_chgoldstatue(Actor *arg0, s32 arg1)
{
    func_80102424(arg0, arg1);
    switch (((u32)*(u16*)((u8*)arg0 + 0x72)) >> 10) {
    case 2:
        _subaddieDll_entrypoint_4(arg0, 1);
        func_801032B0(arg0, 0x673, *(u16*)((u8*)arg0->unk0 + 0x16));
        if (!flag_getValue(0x57C)) {
            _capod_entrypoint_13(arg0->unk0, 0, 2, 0x20);
        } else {
            _capod_entrypoint_13(arg0->unk0, 0, 8, 0x20);
        }
        event_sendToActorsOfType(0x2B0, 0xBB, 2);
        func_80800000_chgoldstatue(arg0);
        func_80090734(2, arg0->position);
        break;
    case 3:
        flag_setValue(0x57C, 1);
        break;
    case 4:
        break;
    case 5:
        _capod_entrypoint_14();
        func_80800094_chgoldstatue((s32)arg0);
        func_800F7D38(character_getActiveIndex(), 0x3F, arg0->position, *(s32*)((u8*)arg0 + 0x48));
        flag_setValueFalse(0x9DE);
        func_8010381C(arg0);
        *(u8*)((u8*)arg0 + 0x65) &= 0xFFFE;
        break;
    case 6:
        if (*(u16*)((u8*)arg0 + 0x64) & 1) {
            func_8010381C(arg0);
            *(u8*)((u8*)arg0 + 0x65) &= 0xFFFE;
        }
        break;
    case 7:
        func_801032B0(arg0, 0x673, *(u16*)((u8*)arg0->unk0 + 0x16));
        break;
    }
}
#endif

void func_808002C8_chgoldstatue(Actor *arg0)
{
    _subaddieDll_entrypoint_1(arg0);
    if (func_8010D278() == 0xE) {
        func_80800150_chgoldstatue(arg0, 6);
    } else {
        flag_setValueFalse(0x9DE);
        if (_glcutDll_entrypoint_20()) {
            func_80800150_chgoldstatue(arg0, 7);
        }
    }
}

extern Vec3f D_80800910_chgoldstatue;
extern Vec3f D_8080091C_chgoldstatue;
extern Vec3f D_80800928_chgoldstatue;
extern Vec3f D_80800934_chgoldstatue;
s32 _subaddieskeleton_entrypoint_2(Unk80132ED0*, s32, f32*);
s32 _sumumbofx_entrypoint_5(void*, f32);
void _sumumbofx_entrypoint_6(void*, f32, f32, s32, s32, Vec3f*, Vec3f*, Vec3f*);
void _sumumbofx_entrypoint_7(void*, f32, s32, s32, Vec3f*, Vec3f*, Vec3f*);
void _sumumbofx_entrypoint_14(void*);
void _sumumbofx_entrypoint_17(void*, f32);
f32 _sumumbofx_entrypoint_21(void*);

void func_8080032C_chgoldstatue(Actor *arg0)
{
    Vec3f sp64 = D_80800910_chgoldstatue;
    Vec3f sp58;
    Vec3f sp4C = D_8080091C_chgoldstatue;
    Vec3f sp40 = D_80800928_chgoldstatue;
    Vec3f sp34 = D_80800934_chgoldstatue;
    void *mem;

    mem = actor_getAdditionalMem(arg0, 1);
    if (arg0->unk7C_12) {
        _subaddieskeleton_entrypoint_2(arg0->unk0, 2, sp58.f);
        _sumumbofx_entrypoint_7(mem, 175.0f, 0, 0x14, &sp40, &sp58, &sp64);
        _sumumbofx_entrypoint_6(mem, 150.0f, 150.0f, 0x15, 0x23, &sp34, &sp58, &sp64);
        _sumumbofx_entrypoint_6(mem, 150.0f, 100.0f, 0x24, 0x2D, &sp4C, &sp58, &sp64);
        _sumumbofx_entrypoint_14(mem);
        if (arg0->unk70_10 == 2 && _sumumbofx_entrypoint_21(mem) == 0.0f && _sumumbofx_entrypoint_5(mem, 2.0f)) {
            _sumumbofx_entrypoint_17(mem, 1.0f);
            if (!flag_getValue(0x57C)) {
                func_80800150_chgoldstatue(arg0, 3);
            } else {
                func_80800150_chgoldstatue(arg0, 4);
            }
        }
    }
}

extern s32 D_80800890_chgoldstatue[];
extern s32 D_808008A0_chgoldstatue[];
extern s32 D_808008B8_chgoldstatue[];
extern f32 D_80800940_chgoldstatue[];
extern f32 D_80800954_chgoldstatue[];
extern s32 D_80800968_chgoldstatue[];
extern s32 D_8080097C_chgoldstatue[];
void _sumumbofx_entrypoint_16(void*, f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gold/statue/func_80800528_chgoldstatue.s")
#else
// NONMATCHING: scheduling of the final audioloop_7 arg setup, rodata labels
void func_80800528_chgoldstatue(Actor *arg0)
{
    s32 flag;
    void *mem;

    flag = 0;
    if (arg0->unk64_17) {
        return;
    }
    mem = actor_getAdditionalMem(arg0, 1);
    switch (((u32)*(u16*)((u8*)arg0 + 0x72)) >> 10) {
    case 1:
        _sudeflect_entrypoint_1(arg0->position, 240.0f, 0.0f, 100.0f, 0xE);
        if (flag_getValue(0x9DE)) {
            func_80800150_chgoldstatue(arg0, 2);
        }
        break;
    case 2:
        func_8080032C_chgoldstatue(arg0);
        break;
    case 3:
        if (func_80101E14(arg0, 0.35f)) {
            _chglowbo_entrypoint_6();
        }
        if (func_80101F24(arg0) < 0.38f) {
            flag = 1;
        }
        if (func_80101E14(arg0, 0.38f)) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800890_chgoldstatue);
        } else if (func_80101E4C(arg0, D_80800940_chgoldstatue)) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808008A0_chgoldstatue);
        } else if (func_80101E4C(arg0, D_80800954_chgoldstatue)) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808008B8_chgoldstatue);
        }
        if (func_80101E14(arg0, 0.39f)) {
            flag_setValueTrue(0x9DF);
            _sumumbofx_entrypoint_16(mem, 3.0f);
        }
        func_8080032C_chgoldstatue(arg0);
        if (func_80101DDC(arg0)) {
            func_80800150_chgoldstatue(arg0, 5);
        }
        break;
    case 4:
        func_8080032C_chgoldstatue(arg0);
        if (func_80101F24(arg0) < 0.38f) {
            flag = 1;
        }
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, (u32*)D_80800890_chgoldstatue, 0.38f);
        if (func_80101E14(arg0, 0.34f)) {
            _sumumbofx_entrypoint_16(mem, 0.25f);
            flag_setValueTrue(0x9DF);
        } else if (func_80101E14(arg0, 0.39f)) {
            func_80800150_chgoldstatue(arg0, 5);
        }
        break;
    case 5:
        if (!func_8010C500(arg0)) {
            func_80800150_chgoldstatue(arg0, 6);
        }
        break;
    case 6:
        if (func_8010C500(arg0)) {
            func_800F7B9C(character_getActiveIndex(), 0x82);
        }
        break;
    }
    if (flag) {
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, (u32*)D_80800968_chgoldstatue);
        *(u16*)((u8*)arg0 + 0x6E) = (_subaddieaudioloop_entrypoint_7(*(u32*)((u8*)arg0 + 0x6C) & 0xFF, arg0->position, 1, D_8080097C_chgoldstatue, *(u32*)((u8*)arg0 + 0x70) & 1) & 0x1FF) | (*(u16*)((u8*)arg0 + 0x6E) & 0xFE00);
    }
}
#endif

extern ActorData D_80800990_chgoldstatue;
ActorData* chgoldstatue_entrypoint_0()
{
    return &D_80800990_chgoldstatue;
}
