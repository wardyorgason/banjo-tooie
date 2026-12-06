#include "common.h"
#include "core2/1E93440.h"
#include "core1/1E2F380.h"
#include "core2/1EBAA10.h"
#include "core2/1EE4270.h"
#include "core2/1E9A960.h"
#include "core2/1EA9160.h"
#include "core2/1EB3750.h"
#include "core2/1EB5980.h"
#include "core2/1EC8070.h"
#include "core2/1ED8C80.h"
#include "core2/1EDB4D0.h"
#include "core2/1EE27C0.h"
#include "gl/cutDll.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
} CharmouredCavemanQuad;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} CharmouredCavemanPair;

extern ActorData D_80800B20_charmouredcaveman;
extern u32 D_80800C08_charmouredcaveman;
extern u32 D_80800C14_charmouredcaveman;
extern s32 D_80800B78_charmouredcaveman;
extern u32 D_80800BA4_charmouredcaveman;
extern u32 D_80800BB0_charmouredcaveman;
extern u32 D_80800BBC_charmouredcaveman;
extern CharmouredCavemanQuad D_80800BCC_charmouredcaveman;
extern CharmouredCavemanQuad D_80800BDC_charmouredcaveman;
extern CharmouredCavemanPair D_80800BEC_charmouredcaveman;
extern CharmouredCavemanPair D_80800BF4_charmouredcaveman;
extern s16 D_80800BFC_charmouredcaveman[];
extern u32 D_80800C20_charmouredcaveman;

void func_8080092C_charmouredcaveman(Actor* arg0);
void func_8080095C_charmouredcaveman(Actor* arg0);

ActorData* charmouredcaveman_entrypoint_0()
{
    return &D_80800B20_charmouredcaveman;
}
void func_8080000C_charmouredcaveman(Actor* arg0)
{
    s32 idx;

    idx = arg0->unk74_7 - 0x32;
    arg0->actorData[5] = idx;
    arg0->actorData[4] = idx + 0x17A;
    if (_glcutDll_entrypoint_20() != 0)
    {
        func_80102424(arg0, 7);
    }
    else
    {
        if (flag_getValue(0x5D) != 0)
        {
            if (flag_getMultipleValue(0x17A, 5) == arg0->actorData[5])
            {
                if (collectable_isCollected(0x31, TYPE_1_JIGGY) == 0)
                {
                    collectable_spawnItem(0x31, TYPE_1_JIGGY, arg0->position, 3, 0);
                }
            }
            actor_mark_delete(arg0);
            return;
        }
        if (flag_getValue(arg0->actorData[4]) != 0)
        {
            actor_mark_delete(arg0);
            return;
        }
    }
    func_8010B990(arg0, 0x1000);
}

void func_80800640_charmouredcaveman(Actor* arg0);
void func_8080072C_charmouredcaveman(Actor* arg0);
void func_808008B0_charmouredcaveman(Actor* arg0);
void func_808009D4_charmouredcaveman(Actor* arg0);
s32 func_8010D23C(void);
s32 func_8010D278(void);
s32 func_8010C9B0(f32[3], u32);
s32 _sudeflect_entrypoint_1(f32[3], f32, f32, f32, s32);
void _subaddiefade_entrypoint_5(Actor*);
s32 _subaddiefade_entrypoint_0(Actor*);
f32 func_8010CD28(Actor*);
void func_80102BF8(Actor*, f32, f32, f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/armouredcaveman/func_808000EC_charmouredcaveman.s")
#else
// NONMATCHING: branch tested the other way for the 0/1 select in case 6, extra branch in case 3, scheduling/registers; jtbl label vs .rodata
void func_808000EC_charmouredcaveman(Actor* arg0)
{
    s32 cont = 1;
    s32 v30 = func_8010D23C();
    s32 a5 = 0;
    s32 state = (u32)*(u16*)((u8*)arg0 + 0x72) >> 10;
    s32 s;

    if (state != 6) {
        a5 = _sudeflect_entrypoint_1(arg0->position, 250.0f, -10.0f, 140.0f, 10) & 8;
        state = (u32)*(u16*)((u8*)arg0 + 0x72) >> 10;
    }
    switch (state) {
        case 1:
            func_80800640_charmouredcaveman(arg0);
            if (a5) {
                func_808009D4_charmouredcaveman(arg0);
            }
            if (v30) {
                if (func_8010D278() != 0x11) {
                    if (func_8010C9B0(arg0->position, 0x190)) {
                        arg0->unk64_19 = 0;
                        func_80102424(arg0, 4);
                    }
                }
            }
            break;
        case 2:
            func_80800640_charmouredcaveman(arg0);
            cont = 0;
            break;
        case 3:
            func_8080072C_charmouredcaveman(arg0);
            if (func_80101DDC(arg0)) {
                s = 1;
                if (arg0->unk64_20) {
                    s = 2;
                }
                func_80102424(arg0, s);
            }
            break;
        case 4:
            func_808008B0_charmouredcaveman(arg0);
            if (func_80101DDC(arg0)) {
                if (arg0->unk64_19) {
                    func_8080095C_charmouredcaveman(arg0);
                } else {
                    func_80102424(arg0, 1);
                }
            }
            break;
        case 5:
            cont = 0;
            func_8080092C_charmouredcaveman(arg0);
            if (func_80101DDC(arg0)) {
                func_80102424(arg0, 6);
                _subaddiefade_entrypoint_5(arg0);
            }
            break;
        case 6:
            cont = 0;
            s = (_subaddiefade_entrypoint_0(arg0) != 0) ? 1 : 0;
            *(u8*)((u8*)arg0 + 0x65) = (*(u8*)((u8*)arg0 + 0x65) & 0xFE) | (s & 1);
            *(u8*)((u8*)arg0 + 0x75) = (*(u8*)((u8*)arg0 + 0x75) & 0xEF) | ((s << 4) & 0x10);
            break;
        case 7:
            func_8080072C_charmouredcaveman(arg0);
            break;
    }
    if (cont && v30) {
        if (func_8010D278() != 0x11) {
            arg0->unk54 = func_8010CD28(arg0);
        }
        func_80102BF8(arg0, 0.3f, 3.0f, 300.0f);
    }
}
#endif

extern f32 D_80800B68_charmouredcaveman[];
s32 _sueggmisc_entrypoint_0(Unk80132ED0*);
void func_800EC398(Unk80132ED0*, f32[3]);
f32 func_800F2094(f32, f32);
void func_80109600(Actor*, Unk80132ED0*);
void _chbaddiesetup_entrypoint_10(void);
void _gcdialogcamera_entrypoint_3(f32*, f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/armouredcaveman/func_80800370_charmouredcaveman.s")
#else
// NONMATCHING: stack slot offsets of locals (frame 88 vs 96), register colouring; jtbl label vs .rodata
s32 func_80800370_charmouredcaveman(Actor* this, s32 arg1, Unk80132ED0* arg2)
{
    f32 sp50[3];
    f32 sp40[3];
    f32* pos;
    Unk80132ED0* other;
    s32 first;
    s32 v38;

    switch (arg1) {
        case 0x40:
            other = arg2;
            if (other->unk24_22 == 0x270) {
                if (_sueggmisc_entrypoint_0(other) == 0) {
                    if ((u32)(*(u32*)((u8*)this->unk0 + 0x18) << 11) >> 28 == 1) {
                        func_800EC398(other, sp50);
                        pos = this->position;
                        if (100.0f < func_800F2094(func_800F1DF4(pos, sp50), this->rotation[1])) {
                            func_80109600(this, other);
                            actor_disableCollision(this);
                            func_80102424(this, 5);
                            _subaddieDll_entrypoint_4(this, 1);
                            func_80103DFC(this, sp40);
                            _chbaddiesetup_entrypoint_5((s32)_chbaddiesetup_entrypoint_10, 4, *(s32*)&sp40[0],
                                                        *(s32*)&sp40[1], *(s32*)&sp40[2], *(s32*)&this->rotation[1]);
                            first = (flag_getMultipleValue(0x17A, 5) == 0);
                            flag_setValueTrue(this->actorData[4]);
                            if (first) {
                                v38 = 0x17E3;
                            } else if (flag_getMultipleValue(0x17A, 5) == 0x1F) {
                                v38 = 0x1806;
                                flag_setValueTrue(0x5D);
                                flag_setMultipleValue(0x17A, this->actorData[5], 5);
                                collectable_spawnItem(0x31, 1, pos, 1, 0);
                            } else {
                                v38 = 0x17E4;
                            }
                            _subaddiedialog_entrypoint_11(this->unk0, v38, 0x44, pos, 0xA6);
                            *(u8*)((u8*)this + 0x75) &= 0xFD;
                            return 1;
                        }
                    }
                }
            }
            /* fallthrough */
        case 0x3E:
        case 0x3F:
            if (arg2->unk24_22 == 0) {
                if (character_includedInTransformMask((u32)*(u16*)((u8*)arg2 + 0x1A) >> 5, 0x10000)) {
                    return 0;
                }
            }
            func_808009D4_charmouredcaveman(this);
            func_80109600(this, arg2);
            return 1;
        case 0x2E:
            if (((s16*)&arg2)[0] == 0x17E2) {
                flag_setValueTrue(0x66C);
                *(u8*)((u8*)this + 0x65) &= 0xEF;
                actor_enableCollision(this);
                func_80102424(this, 1);
            } else {
                actor_mark_delete(this);
            }
            return 1;
        case 0x30:
            return 5 - func_800DA980(0x17A, 5);
        case 0x52:
            _gcdialogcamera_entrypoint_3(D_80800B68_charmouredcaveman, this->scale);
            return 1;
        default:
            return 0;
    }
}
#endif

void func_80800640_charmouredcaveman(Actor* arg0)
{
    s32 ret;
    f32 sp38[3];
    f32 sp2C[3];

    ret = _subaddieaudioquick_entrypoint_4(arg0, arg0->position, &D_80800BA4_charmouredcaveman, &D_80800BBC_charmouredcaveman);
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_80800BB0_charmouredcaveman, 0.83f);
    if (ret == 0)
    {
        return;
    }
    if (!arg0->unk7C_12)
    {
        return;
    }
    ml_vec3f_copy(sp38, arg0->position);
    sp38[1] += arg0->scale * 180.0f;
    ml_vec3f_copy(sp2C, sp38);
    sp2C[1] -= arg0->scale * 10.0f;
    func_800BBCB8(sp38, sp2C, 1.0f, 8, &D_80800B78_charmouredcaveman);
}

void func_8080072C_charmouredcaveman(Actor* arg0)
{
    CharmouredCavemanQuad sp60;
    CharmouredCavemanQuad sp50;
    CharmouredCavemanPair sp48;
    CharmouredCavemanPair sp40;
    s32 i;

    sp60 = D_80800BCC_charmouredcaveman;
    sp50 = D_80800BDC_charmouredcaveman;
    sp48 = D_80800BEC_charmouredcaveman;
    sp40 = D_80800BF4_charmouredcaveman;
    if (!arg0->unk5F)
    {
        arg0->unk5F = func_800C4350(0, arg0->position, D_80800BFC_charmouredcaveman);
    }
    for (i = 0; i < 4; i++)
    {
        if (func_80101E14(arg0, ((f32*)&sp60)[i]))
        {
            func_800C301C(arg0->unk5F, ((s16*)&sp48)[i]);
            func_800C31DC(arg0->unk5F, ((f32*)&sp50)[i] + rand_fBounded(-0.02f, 0.02f));
            func_800C3058(arg0->unk5F, ((s16*)&sp40)[i]);
            func_800C3BDC(arg0->unk5F);
            break;
        }
    }
}

void func_808008B0_charmouredcaveman(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_80800C08_charmouredcaveman, 0.3f);
    if (_subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_80800C14_charmouredcaveman, 0.5f) != 0)
    {
        func_80018820(0, 1.0f, 0.4f);
        func_800E15CC(0, 20.0f, 0.85f);
    }
}

void func_8080092C_charmouredcaveman(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_80800C20_charmouredcaveman, 0.1f);
}

void func_8080095C_charmouredcaveman(Actor* arg0)
{
    arg0->unk64_19 = 0;
    if (flag_getValue(0x66C) == 0)
    {
        _subaddiedialog_entrypoint_11(arg0->unk0, 0x17E2, 0xE, arg0->position, 0xA6);
        arg0->unk64_20 = 1;
        actor_disableCollision(arg0);
    }
    func_80102424(arg0, 3);
}

void func_808009D4_charmouredcaveman(Actor* arg0)
{
    switch (arg0->unk70_10)
    {
        case 3:
            break;
        case 4:
            arg0->unk64_19 = 1;
            break;
        default:
            func_8080095C_charmouredcaveman(arg0);
            break;
    }
}
