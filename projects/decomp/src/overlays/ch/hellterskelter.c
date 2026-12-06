#include "ch/hellterskelter.h"
#include "core2/1E93440.h"
#include "core2/1EB5980.h"
#include "gc/cubesearch.h"
#include "core2/1EC8070.h"
#include "core2/1EE1510.h"
#include "su/baddieaudioquick.h"

/* Prototypes for this unit (exact final parameter and return types). */
void _capod_entrypoint_13(Unk80132ED0*, Unk80132ED0*, u32, u32);
void _chshockjump_entrypoint_2(Unk80132ED0*);
void _subaddieaudioloop_entrypoint_5(Actor*, s32, s32, s32, s32*);
void _chappearfx_entrypoint_1(Actor*, u32, u32, f32);
void _subaddiefade_entrypoint_2(Actor*);
s32 _subaddiefind_entrypoint_10(Actor*, s32, s32);
void func_80101FDC(Actor*, u32);
void func_80105834(Actor*);
s32 func_80105998(Actor*, f32);
s32 func_80105A5C(Actor*);
void func_80105A9C(Actor*, f32);
s32 func_8010CAC0(f32*, u32);
void func_800F4F34(s32, f32*, f32, f32);
s32 func_800F6478(s32);
s32 func_800DA9E4(GameFlag, s32);
void func_808004D0_chhellterskelter(Actor*);
void func_80800540_chhellterskelter(Actor*);
void func_808005E0_chhellterskelter(Actor*);
void func_80800680_chhellterskelter(Actor*, s32);
void *func_80105494(Actor*);
Actor *func_80106790(Unk80132ED0*);
Actor *func_80108528(s32, f32[3], s32, Actor**);
Actor *func_8010856C(s32, f32*, f32*);

extern ActorData D_808007C8_chhellterskelter;
ActorData* chhellterskelter_entrypoint_0()
{
    return &D_808007C8_chhellterskelter;
}
extern ActorData D_80800810_chhellterskelter;
ActorData* chhellterskelter_entrypoint_1()
{
    return &D_80800810_chhellterskelter;
}
extern ActorData D_80800858_chhellterskelter;
ActorData* chhellterskelter_entrypoint_2()
{
    return &D_80800858_chhellterskelter;
}
void func_80800024_chhellterskelter(Actor *arg0)
{
    Prop *sp24;
    Prop *sp20;

    sp24 = _gccubesearch_entrypoint_0(0x154, arg0);
    sp20 = _gccubesearch_entrypoint_0(0x320, arg0);
    ml_vec3s_to_vec3f((f32 *)((u8 *)arg0 + 0x18), sp24);
    ml_vec3s_to_vec3f((f32 *)((u8 *)arg0 + 0x28), sp20);
    if (flag_getValue(FLAG3_A4B_UNK)) {
        arg0->unk64_20 = 0;
        func_80108B04(arg0, 0x210);
    }
}

void _capod_entrypoint_13(Unk80132ED0*, Unk80132ED0*, u32, u32);
void _chshockjump_entrypoint_2(Unk80132ED0*);

void func_808000A8_chhellterskelter(Actor *arg0)
{
    if (arg0->unk64_19) {
        if (!flag_getValue(FLAG3_A4B_UNK)) {
            if (!func_800DA9E4(FLAG2_6A2_UNK, 1)) {
                _capod_entrypoint_13(arg0->unk0, NULL, 5, 0x10);
            }
            _chshockjump_entrypoint_2(arg0->unk3C);
            arg0->unk3C = NULL;
            arg0->unk64_19 = 0;
        }
    }
    if (timer_reachedZero_dupe(&arg0->unk58)) {
        func_80108B04(arg0, 0x33A);
        arg0->unk58 = rand_fBounded(6.0f, 8.0f);
    }
}

s32 _capod_entrypoint_17(f32);

s32 func_80800158_chhellterskelter(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 0x3D:
        func_80800680_chhellterskelter(arg0, arg2);
        break;
    case 0xE:
        if (arg2 == 1) {
            if (_capod_entrypoint_17(0.9f)) {
                arg0->unk64_20 = 1;
                func_80108B04(arg0, 0x210);
            }
        }
        return 3;
    case 0xA:
        if (!func_800DA9E4(FLAG2_6A1_UNK, 1)) {
            _capod_entrypoint_13(arg0->unk0, NULL, 1, 0x10);
        } else {
            arg0->unk64_20 = 0;
            func_80108B04(arg0, 0x210);
        }
        break;
    case 0x95:
        if (arg0->unk3C == NULL) {
            _subaddiefind_entrypoint_10(arg0, 0x210, 0);
        }
        break;
    default:
        return 0;
    }
    return 1;
}

void func_80800274_chhellterskelter(s32 arg0)
{
    _chswitch_entrypoint_7(arg0,FLAG3_A4B_UNK);
}

void func_80800294_chhellterskelter(Actor *arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 7) {
        event_sendToActorsOfType(0x339, 0xA, 0);
    }
    _chswitch_entrypoint_10(arg0, arg1, arg2);
}

void func_808002E8_chhellterskelter(s32 arg0) 
{
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hellterskelter/func_808002F0_chhellterskelter.s")
#else
// NONMATCHING: register/spill choice, instruction order, and the 0.94f float slot (R_808007A4) only
typedef struct {
    u8 pad0[0xC];
    f32 unkC;
} ChHellTerskelterEff;

extern s32 D_808008A0_chhellterskelter;
extern s32 D_808008AC_chhellterskelter;

void func_808002F0_chhellterskelter(Actor *arg0)
{
    f32 y;
    s32 index;
    s32 near;
    f32 *pos;
    ChHellTerskelterEff *eff;

    y = arg0->position[1];
    index = character_getActiveIndex();
    if (character_includedInTransformMask(index, 0x8000) || !func_800F6478(index)) {
        func_800F4F34(index, arg0->position, 50.0f, 80.0f);
    }
    func_80105834(arg0);
    func_808004D0_chhellterskelter(arg0);
    if (!arg0->unk64_20) {
        pos = arg0->position;
        if (func_8010CAC0(pos, 0x190)) {
            _subaddieaudioquick_entrypoint_2(arg0, pos, &D_808008A0_chhellterskelter);
            arg0->unk64_20 = 1;
        }
    }
    switch (arg0->unk70_10) {
    case 1:
        pos = arg0->position;
        near = func_8010CAC0(pos, 0x5DC);
        eff = func_80105494(arg0);
        if ((near != 0) || (arg0->unk5F != 0)) {
            _subaddieaudioloop_entrypoint_5(arg0, (s32)pos, near, 0x4B0, &D_808008AC_chhellterskelter);
        }
        if (0.94f < eff->unkC) {
            func_80101FDC(arg0, 2);
        }
        break;
    case 2:
        if ((-110.0f < y) && (arg0->position[1] <= -110.0f)) {
            func_80800540_chhellterskelter(arg0);
        }
        if (func_80105998(arg0, 0.985f)) {
            func_808005E0_chhellterskelter(arg0);
        }
        if (func_80105A5C(arg0)) {
            actor_mark_delete(arg0);
        }
        break;
    }
}
#endif

typedef struct {
    u8 pad0[0xC];
    f32 unkC;
} ChHellTerskelterUnk;

void *func_80105494(Actor *);
extern s32 D_808008C0_chhellterskelter;

void func_808004D0_chhellterskelter(Actor *arg0)
{
    ChHellTerskelterUnk *p;

    p = func_80105494(arg0);
    if (0.9f < p->unkC) {
        return;
    }
    if (rand_percentChance(0.1f)) {
        func_800BBCB8((f32 *)((u8 *)arg0 + 4), NULL, 1.0f, 1, &D_808008C0_chhellterskelter);
    }
}

extern s32 D_808008F4_chhellterskelter;
extern s32 D_80800924_chhellterskelter;

void func_80800540_chhellterskelter(Actor *arg0)
{
    f32 sp24[3];

    ml_vec3f_copy(sp24, (f32 *)((u8 *)arg0 + 4));
    sp24[1] = sp24[1] - 100.0f;
    ml_translateAngleDist(sp24, ((f32 *)((u8 *)arg0 + 0x48))[0] + 180.0f, 50.0f);
    func_800BBCB8((f32 *)((u8 *)arg0 + 4), sp24, 1.0f, 0xA, &D_808008F4_chhellterskelter);
    _subaddieaudioquick_entrypoint_2(arg0, (f32 *)((u8 *)arg0 + 4), &D_80800924_chhellterskelter);
}

extern s32 D_80800938_chhellterskelter;
extern s32 D_80800974_chhellterskelter;

void func_808005E0_chhellterskelter(Actor *arg0)
{
    f32 sp24[3];

    ml_vec3f_copy(sp24, arg0->position);
    sp24[1] = sp24[1] - 100.0f;
    ml_translateAngleDist(sp24, ((f32 *)((u8 *)arg0 + 0x48))[0] + 180.0f, 50.0f);
    func_800BABB8(0, arg0->position, sp24, 1.0f, &D_80800938_chhellterskelter);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80800974_chhellterskelter);
}

void func_80800680_chhellterskelter(Actor *arg0, s32 arg1)
{
    f32 sp28[2];
    Actor *actor;
    Unk80132ED0 *unk0;
    Actor *eff;

    switch (arg1) {
    case 0x33A:
        unk0 = arg0->unk0;
        sp28[0] = 0.0f;
        sp28[1] = *(f32 *)((u8 *)arg0 + 0x48);
        actor = func_8010856C(arg1, (f32 *)((u8 *)arg0 + 0x18), sp28);
        arg0 = func_80106790(unk0);
        func_80102FDC(actor, arg0->scale);
        func_80105A9C(actor, 700.0f);
        break;
    case 0x210:
        eff = func_80108528(arg1, (f32 *)((u8 *)arg0 + 0x28), 0, &arg0);
        func_80102FDC(eff, 0.7f);
        if (arg0->unk64_20) {
            _subaddiefade_entrypoint_2(eff);
            _chappearfx_entrypoint_1(eff, 0x22, 1, 1.0f);
        }
        arg0->unk64_20 = 0;
        arg0->unk64_19 = 1;
        arg0->unk3C = eff->unk0;
        break;
    }
}
