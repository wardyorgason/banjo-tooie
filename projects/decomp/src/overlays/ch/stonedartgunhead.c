#include "common.h"

s32 _gccubesearch_entrypoint_13(f32*, s32, f32*);
Prop* _gccubesearch_entrypoint_1(s32, f32[3]);
s32 _gspropctrl_entrypoint_12(Prop*);
s32 _gspropctrl_entrypoint_13(Prop*);
f32 func_800EFB8C(f32*, f32*);

Actor* func_801084B0(s32, Actor**);
void func_8010D254(f32*);
f32 func_800F1828(f32*, f32*);
f32 ml_absNormalizeAngle_f(f32);
f32 ml_normalizeAngle_f(f32);
void _subaddieaudioquick_entrypoint_2(Actor*, f32*, s32*);
void func_800EC398(Unk80132ED0*, f32*);
s32 func_800BABB8(s32, f32*, f32*, f32, s32*);
void func_800BA4D0(s32, s32);
void func_800BA22C(s32, s32);
s32 func_800BBCB8(f32*, f32*, f32, s32, s32*);
void func_800C4104(s32, f32, s32, f32*, f32, f32);
void actor_mark_delete(Actor*);
f32 time_getDelta(void);
void ml_translateAngleDist_3D(f32*, f32, f32, f32);
f32 ml_vec3f_distance_sq(f32*, f32*);
void func_80101FDC(Actor*, u32);
s32 timer_reachedZero(f32*);
s32 func_8010B990(Actor*, s32);
void func_80102424(Actor*, s32);
void ml_vec3f_copy(f32*, f32*);

extern s32 D_80800E78_chstonedartgunhead;
extern s32 D_80800EBC_chstonedartgunhead;
extern s32 D_80800EE0_chstonedartgunhead;
extern s32 D_80800F58_chstonedartgunhead;
extern s32 D_80800FA0_chstonedartgunhead;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stonedartgunhead/func_80800000_chstonedartgunhead.s")
#else
// NONMATCHING: original spills the position pointer to sp+0x24 and reloads it; ours recomputes addiu s0+4. Stack slots shifted.
void func_80800000_chstonedartgunhead(Actor* arg0)
{
    f32 sp28[3];
    Prop* prop;
    f32* pos;

    pos = arg0->position;
    _gccubesearch_entrypoint_13(sp28, 0x122, pos);
    (f32)arg0->actorData[0] = func_800EFB8C(pos, sp28);
    prop = _gccubesearch_entrypoint_1(0x122, sp28);
    (f32)arg0->actorData[1] = (f32)_gspropctrl_entrypoint_12(prop) + 1.0f;
    (f32)arg0->actorData[4] = (f32)_gspropctrl_entrypoint_13(prop);
    *(u8*)((u8*)arg0 + 0x64) |= 1;
    *(u8*)((u8*)arg0->unk0 + 0x2A) |= 0x20;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stonedartgunhead/func_808000A8_chstonedartgunhead.s")
#else
// NONMATCHING: local float array sits 4 bytes lower on the stack (sp+0x28 vs sp+0x2C); frame size same
void func_808000A8_chstonedartgunhead(Actor* arg0)
{
    Actor* ret;
    f32 sp2C[3];

    ret = func_801084B0(0x123, &arg0);
    *(f32*)((u8*)ret + 0x48) = *(f32*)((u8*)arg0 + 0x48);
    *(f32*)((u8*)ret + 0x24) = *(f32*)((u8*)arg0 + 0x28) * 0.125f * 30.0f;
    ret->position[1] += 104.0f * arg0->scale;
    func_8010D254(sp2C);
    sp2C[1] += 60.0f;
    ret->rotation[0] = ml_absNormalizeAngle_f(func_800F1828(ret->position, sp2C));
    if (ret->rotation[0] > 10.0f) {
        ret->rotation[0] = 10.0f;
    } else if (ret->rotation[0] < -10.0f) {
        ret->rotation[0] = -10.0f;
    }
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80800E78_chstonedartgunhead);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stonedartgunhead/func_808001B4_chstonedartgunhead.s")
#else
// NONMATCHING: f12 sum operands swapped; 0.2f lands in .rodata not R_80800DB0 (earlier float funcs still pragma'd)
void func_808001B4_chstonedartgunhead(Actor* arg0)
{
    s32 before;
    f32 angle;

    before = (s32)*(f32*)((u8*)arg0 + 0x48);
    angle = ml_normalizeAngle_f(*(f32*)((u8*)arg0 + 0x30) * *(f32*)((u8*)arg0 + 0x2C) + *(f32*)((u8*)arg0 + 0x48));
    *(f32*)((u8*)arg0 + 0x48) = angle;
    if (before != (s32)angle) {
        *(f32*)((u8*)arg0 + 0x34) = 0.2f;
    }
}
#endif

extern void func_80101EE4(Actor*, f32);
extern s32 func_800E3AA4(f32);
extern void _subaddieDll_entrypoint_4(Actor*, u32);

void func_80800224_chstonedartgunhead(Actor* arg0, s32 arg1)
{
    if (arg0->unk70_10 == 8) {
        _subaddieDll_entrypoint_4(arg0, 0);
    }
    func_80102424(arg0, arg1);
    switch (arg0->unk70_10) {
        case 4:
            *(f32*)((u8*)arg0 + 0x58) = 0.75f;
            break;
        case 5:
            func_80101EE4(arg0, 0.856f);
            break;
        case 3:
            func_80101EE4(arg0, 0.856f);
            break;
        case 6:
            if ((f32)func_800E3AA4(*(f32*)((u8*)arg0 + 0x48)) < 180.0f) {
                *(f32*)((u8*)arg0 + 0x2C) = -1.0f;
            } else {
                *(f32*)((u8*)arg0 + 0x2C) = 1.0f;
            }
            *(f32*)((u8*)arg0 + 0x30) = 20.0f;
            *(f32*)((u8*)arg0 + 0x58) = 1.159988403f;
            _subaddieDll_entrypoint_4(arg0, 1);
            break;
        case 7:
            break;
        case 8:
            *(f32*)((u8*)arg0 + 0x58) = 20.0f;
            break;
    }
}

extern void func_8010C820(Actor*, s32, s32);
extern s32 func_8010CB0C(f32*, u32, u32, u32);
extern s32 func_80101E14(Actor*, f32);
extern void func_80016068(s32, f32*);
extern f32 func_8010CD28(Actor*);
extern void func_80102B2C(Actor*, f32);
extern s32 _subaddiejoy_entrypoint_6(Actor*, s32);
extern s32 func_80102CF4(Actor*, f32);
extern s32 func_8010D248(void);
extern f32 func_80101F24(Actor*);
extern void func_80108B04(Actor*, u32);
extern f32 ml_mapRangeUnsafe_f(f32, f32, f32, f32, f32);
extern void _subaddieaudioloop_entrypoint_0(Actor*, f32);
extern s32 _subaddieaudioloop_entrypoint_4(Actor*, f32*, u32, u32*);
extern s32 _subaddieaudioquick_entrypoint_3(Actor*, f32*, u32*, f32);
extern void func_808001B4_chstonedartgunhead(Actor*);
extern u32 D_80800E80_chstonedartgunhead[];
extern u32 D_80800E8C_chstonedartgunhead[];
extern u32 D_80800E9C_chstonedartgunhead[];
extern u32 D_80800EAC_chstonedartgunhead[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stonedartgunhead/func_80800364_chstonedartgunhead.s")
#else
// NONMATCHING: frame and spill slots, 0.0f for ml_mapRangeUnsafe_f in f8 not f14, jump table in .rodata, float regs
// (sp44/sp3C have 2 floats: func_80016068 writes the stick X and Y)
#define SDG_F(o) (*(f32*)((u8*)arg0 + (o)))

void func_80800364_chstonedartgunhead(Actor* arg0)
{
    f32 sp44[2];
    s32 sp4C;
    f32 sp3C[2];
    s32 sp38;
    f32 sp34;

    func_8010C820(arg0, 0x154, 0x64);
    *(u8*)((u8*)arg0->unk0 + 0x2A) |= 0x20;
    switch (arg0->unk70_10) {
        case 1:
            if (func_8010CB0C(arg0->position, (s32)SDG_F(0x18), 0x190, -0x190) != 0) {
                func_80800224_chstonedartgunhead(arg0, 2);
            }
            break;
        case 2:
            if (func_80101E14(arg0, 0.856f) != 0) {
                func_80800224_chstonedartgunhead(arg0, 3);
            }
            break;
        case 3:
            if (func_8010CB0C(arg0->position, (s32)SDG_F(0x18), 0x190, -0x190) == 0) {
                func_80800224_chstonedartgunhead(arg0, 5);
            } else {
                sp4C = (s32)arg0->rotation[1];
                if (arg0->unk64_29) {
                    func_80016068(((*(u32*)((u8*)arg0 + 0x64)) << 3) >> 30, sp44);
                    arg0->unk54 = sp44[0] * 4.0f + arg0->rotation[1];
                } else {
                    arg0->unk54 = func_8010CD28(arg0);
                }
                func_80102B2C(arg0, 4.0f);
                if (sp4C != (s32)arg0->rotation[1]) {
                    SDG_F(0x34) = 0.2f;
                }
                if (arg0->unk64_29) {
                    if (_subaddiejoy_entrypoint_6(arg0, 1) != 0) {
                        if (arg0->unk58 <= 0.0f) {
                            func_80800224_chstonedartgunhead(arg0, 4);
                        }
                    }
                } else if (arg0->unk58 <= 0.0f) {
                    if (func_80102CF4(arg0, 15.0f) != 0) {
                        if (func_8010D248() != 0) {
                            SDG_F(0x20) += 1.0f;
                            if (SDG_F(0x1C) <= SDG_F(0x20)) {
                                SDG_F(0x20) = 0.0f;
                                func_80800224_chstonedartgunhead(arg0, 4);
                            }
                        }
                    }
                }
            }
            break;
        case 4:
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800E80_chstonedartgunhead, 0.45f);
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800E8C_chstonedartgunhead, 0.7f);
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800E9C_chstonedartgunhead, 0.989f);
            if (arg0->unk64_29) {
                sp38 = (s32)arg0->rotation[1];
                if (0.2f <= func_80101F24(arg0) && arg0->unk58 <= 0.0f) {
                    if (_subaddiejoy_entrypoint_6(arg0, 1) != 0) {
                        func_80800224_chstonedartgunhead(arg0, 4);
                    }
                }
                func_80016068(((*(u32*)((u8*)arg0 + 0x64)) << 3) >> 30, sp3C);
                arg0->unk54 = sp3C[0] * 4.0f + arg0->rotation[1];
                func_80102B2C(arg0, 4.0f);
                if (sp38 != (s32)arg0->rotation[1]) {
                    SDG_F(0x34) = 0.2f;
                }
            }
            if (func_80101E14(arg0, 0.999f) != 0) {
                func_80800224_chstonedartgunhead(arg0, 3);
            } else if (func_80101E14(arg0, 0.05200f) != 0) {
                func_80108B04(arg0, 0);
            }
            break;
        case 5:
            if (func_80101E14(arg0, 0.999f) != 0) {
                func_80800224_chstonedartgunhead(arg0, 1);
            }
            break;
        case 6:
            *(u8*)((u8*)arg0->unk0 + 0x2A) &= ~0x20;
            func_808001B4_chstonedartgunhead(arg0);
            SDG_F(0x30) += 7.444444656f;
            if (87.0f < SDG_F(0x30)) {
                SDG_F(0x30) = 87.0f;
                func_80800224_chstonedartgunhead(arg0, 7);
            }
            break;
        case 7:
            *(u8*)((u8*)arg0->unk0 + 0x2A) &= ~0x20;
            func_808001B4_chstonedartgunhead(arg0);
            if (arg0->unk58 <= 0.0f) {
                SDG_F(0x30) -= 1.74f;
                if (SDG_F(0x30) < 0.0f) {
                    func_80800224_chstonedartgunhead(arg0, 8);
                }
            }
            break;
        case 8:
            *(u8*)((u8*)arg0->unk0 + 0x2A) &= ~0x20;
            if (arg0->unk58 <= 0.0f) {
                func_80800224_chstonedartgunhead(arg0, 1);
            }
            break;
    }
    if (0.0f < SDG_F(0x34)) {
        sp34 = ml_mapRangeUnsafe_f(SDG_F(0x30), 0.0f, 87.0f, 0.7f, 1.0f);
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_80800EAC_chstonedartgunhead);
        _subaddieaudioloop_entrypoint_0(arg0, sp34);
        SDG_F(0x34) -= time_getDelta();
    }
    timer_reachedZero(&arg0->unk58);
}
#undef SDG_F
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stonedartgunhead/func_80800908_chstonedartgunhead.s")
#else
// NONMATCHING: two stack arrays allocated swapped; 0.19f/115.0f in opposite FP regs; float literal in .rodata not R_80800E04
void func_80800908_chstonedartgunhead(Actor* arg0, Actor* arg1)
{
    f32 sp70[3];
    f32 sp7C[3];
    s32 i;
    f32 scale;
    s32 obj;

    func_800EC398((Unk80132ED0*)arg1, sp70);
    ml_vec3f_copy(sp7C, arg0->position);
    scale = arg0->scale;
    sp7C[1] += 70.0f * scale;
    for (i = 0; i < 4; i++) {
        obj = func_800BABB8(0, sp7C, sp70, scale, &D_80800EBC_chstonedartgunhead);
        func_800BA4D0(obj, (s16)(s32)(arg0->position[1] - 5.0f));
        func_800BA22C(obj, 8);
        func_800BBCB8(sp7C, sp70, scale, 1, &D_80800EE0_chstonedartgunhead);
        scale -= 0.19f;
        sp7C[1] += 115.0f;
    }
    func_800C4104(0x413, 0.7f, 0x7D00, arg0->position, 1250.0f, 2500.0f);
    actor_mark_delete(arg0);
}
#endif

typedef struct {
    u8 pad0[0x72];
    u16 unk72;
} ChStoneDartGunLocal;

void func_80800224_chstonedartgunhead(Actor*, s32);
void func_80800908_chstonedartgunhead(Actor*, Actor*);
void func_808000A8_chstonedartgunhead(Actor* arg0);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stonedartgunhead/func_80800AA4_chstonedartgunhead.s")
#else
// NONMATCHING: arg2 not spilled; branch-likely forms and instruction order differ (same operations)
s32 func_80800AA4_chstonedartgunhead(Actor* arg0, s32 arg1, Actor* arg2)
{
    s32 temp;

    switch (arg1) {
        case 0x3D:
            func_808000A8_chstonedartgunhead(arg0);
            return 1;
        case 0x3F:
            temp = (u32)((ChStoneDartGunLocal*)arg0)->unk72 >> 10;
            if (!(temp < 6)) {
                if (temp < 10) {
                    return 1;
                }
            }
            if ((((*(u32*)((u8*)arg0->unk0 + 0x18)) << 11) >> 28) == 1) {
                if (temp == 6) {
                    return 1;
                }
                if (temp == 7) {
                    return 1;
                }
                func_80800224_chstonedartgunhead(arg0, 6);
            }
            return 1;
        case 0x40:
            func_80800908_chstonedartgunhead(arg0, arg2);
            return 1;
    }
    return 0;
}
#endif

void func_800DF744(s32, s32);
void func_80101870(Actor*, void*);

void func_80800B6C_chstonedartgunhead(Actor* arg0, s32 arg1)
{
    s32 val;

    func_800DF744(2, 1);
    func_800DF744(3, 0);
    if (arg0->unk0->unk28_13) {
        val = 1;
    } else {
        val = 2;
    }
    func_800DF744(4, val);
    func_80101870(arg0, (void*)arg1);
}

extern ActorData D_80800F10_chstonedartgunhead;
ActorData* chstonedartgunhead_entrypoint_0()
{
    return &D_80800F10_chstonedartgunhead;
}
void func_80800BE8_chstonedartgunhead(Actor* arg0)
{
    ml_vec3f_copy((f32*)((u8*)arg0 + 0x18), arg0->position);
    arg0->unk58 = 4.0f;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stonedartgunhead/func_80800C28_chstonedartgunhead.s")
#else
// NONMATCHING: position pointer spills to sp+0x28 instead of sp+0x2C; 22500.0f lands in .rodata not R_80800E10
void func_80800C28_chstonedartgunhead(Actor* arg0)
{
    s32 state;

    state = (u32)*(u16*)((u8*)arg0 + 0x72) >> 10;
    switch (state) {
        case 1:
            ml_translateAngleDist_3D(arg0->position, *(f32*)((u8*)arg0 + 0x44), *(f32*)((u8*)arg0 + 0x48),
                                     *(f32*)((u8*)arg0 + 0x24) * time_getDelta());
            if (ml_vec3f_distance_sq((f32*)((u8*)arg0 + 0x18), arg0->position) > 22500.0f) {
                func_80101FDC(arg0, 10);
            }
            break;
        case 10:
            if (timer_reachedZero((f32*)((u8*)arg0 + 0x58)) || func_8010B990(arg0, 0x100006) != 0) {
                func_80102424(arg0, 9);
            }
            break;
        case 9:
            func_800BBCB8(arg0->position, 0, *(f32*)((u8*)arg0 + 0x38), 2, &D_80800F58_chstonedartgunhead);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80800FA0_chstonedartgunhead);
            actor_mark_delete(arg0);
            break;
    }
}
#endif

typedef struct {
    u8 pad0[0x24];
    u32 unk24;
} Unk80800D50;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stonedartgunhead/func_80800D50_chstonedartgunhead.s")
#else
// NONMATCHING: unused arg0 is spilled instead of arg2; bnez vs bnezl; result computed in v1 then moved
s32 func_80800D50_chstonedartgunhead(Actor* arg0, s32 arg1, Unk80800D50* arg2)
{
    s32 ret;

    if (arg1 == 0x40) {
        if ((arg2->unk24 >> 22) == 0) {
            func_80102424(arg0, 9);
        }
        ret = 1;
    } else {
        ret = 0;
    }
    return ret;
}
#endif

extern ActorData D_80800FB0_chstonedartgunhead;
ActorData* chstonedartgunhead_entrypoint_1()
{
    return &D_80800FB0_chstonedartgunhead;
}
