#include "common.h"
#include "core2/1E97EF0.h"
#include "core2/1EC9740.h"
#include "core2/1EC8070.h"
#include "su/baddiefind.h"

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
} ChBoxingGloveMem;

extern u32 D_80800798_chboxingglove;
extern s32 D_808007A0_chboxingglove;
extern s32 _subaddiefind_entrypoint_4(s32, Actor**, s32);
void func_80800630_chboxingglove(Actor* arg0);
s32 func_808004F8_chboxingglove(Actor*);
void func_808002E0_chboxingglove(Actor*, s32);
s32 func_80800544_chboxingglove(Actor*, f32*);
s32 func_8008FF18(void);
s32 timer_reachedZero_dupe(f32*);
s32 func_8010D248(void);
void func_8010D254(f32*);
s32 func_80101DDC(Actor*);
void func_80102424(Actor*, s32);
void func_80101FDC(Actor*, u32);
void func_8010D09C(s32, f32*, f32);
Actor* func_80106790(Unk80132ED0*);
s32 func_800F1E6C(f32[3], f32[3], f32*);
s32 actor_enableCollision(Actor*);
s32 actor_disableCollision(Actor*);
void _subaddieaudioquick_entrypoint_2(Actor*, f32[3], s32*);
u32 character_getActiveIndex(void);

extern ActorData D_80800708_chboxingglove;
ActorData* chboxingglove_entrypoint_0()
{
    return &D_80800708_chboxingglove;
}
extern ActorData D_80800750_chboxingglove;
ActorData* chboxingglove_entrypoint_1()
{
    return &D_80800750_chboxingglove;
}
void func_80800018_chboxingglove(Actor* arg0)
{
    f32 sp24[3];

    switch ((u32)*(u16*)((u8*)arg0 + 0x72) >> 10) {
    case 1:
        if (func_808004F8_chboxingglove(arg0)) {
            return;
        }
        if (func_8008FF18() != 0 || func_8010D248() == 0) {
            if (arg0->unk64_20) {
                return;
            }
        }
        if (!timer_reachedZero_dupe(&arg0->unk58)) {
            return;
        }
        func_8010D254(sp24);
        if (!(sp24[1] < *(f32*)((u8*)arg0 + 0x28) + 500.0f)) {
            if (arg0->unk64_20) {
                return;
            }
        }
        func_808002E0_chboxingglove(arg0, 2);
        return;
    case 2:
        if (!timer_reachedZero_dupe(&arg0->unk58)) {
            return;
        }
        func_808002E0_chboxingglove(arg0, 3);
        return;
    case 3:
        if (!func_80101DDC(arg0)) {
            return;
        }
        func_808002E0_chboxingglove(arg0, 4);
        return;
    case 4:
        if (!timer_reachedZero_dupe(&arg0->unk58)) {
            return;
        }
        func_808002E0_chboxingglove(arg0, 1);
        return;
    }
}

void func_80800168_chboxingglove(Actor* arg0)
{
    Actor* other;
    s32 sp18;

    arg0->unk58 = 1.0f;
    *(f32*)((u8*)arg0 + 0x28) = arg0->position[1];
    *(u8*)((u8*)arg0 + 0x65) &= 0xFFFE;
    other = _subaddiefind_entrypoint_2(0x36E, (s32)&sp18);
    arg0->unk3C = other->unk0;
    other->unk3C = arg0->unk0;
    func_80800630_chboxingglove(arg0);
}

#include "core2/1EB2840.h"
#include "core2/1ECA640.h"
#include "su/baddieaudioloop.h"

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boxingglove/func_808001CC_chboxingglove.s")
#else
// NONMATCHING: original has an extra branch-likely `if (active)` epilogue jump after the switch
void func_808001CC_chboxingglove(Actor* arg0)
{
    s32 active = 0;

    switch (arg0->unk70_10) {
    case 2:
        timer_reachedZero_dupe(&arg0->unk58);
        arg0->position[1] = *(f32*)((u8*)arg0 + 0x28) - ml_map_f(arg0->unk58, 0.0f, 1.5f, 0.0f, 70.0f);
        active = 1;
        break;
    case 4:
        timer_reachedZero_dupe(&arg0->unk58);
        arg0->position[1] = *(f32*)((u8*)arg0 + 0x28) - ml_map_f(arg0->unk58, 0.0f, 1.5f, 70.0f, 0.0f);
        active = 1;
        break;
    }
    if (active == 0) {
        if (arg0->unk5F == 0) {
            return;
        }
    }
    _subaddieaudioloop_entrypoint_4(arg0, arg0->position, active, &D_80800798_chboxingglove);
}
#endif

void func_808002AC_chboxingglove(Actor* arg0)
{
    f32 y = arg0->position[1];

    *(u8*)((u8*)arg0 + 0x65) &= 0xFFFE;
    arg0->position[1] = y - 70.0f;
    *(f32*)((u8*)arg0 + 0x28) = y;
    arg0->unk58 = 1.0f;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boxingglove/func_808002E0_chboxingglove.s")
#else
// NONMATCHING: frame 8 bytes too big and stack slots 8 too high; register numbering only otherwise
void func_808002E0_chboxingglove(Actor* arg0, s32 arg1)
{
    f32 v;
    f32 sp40[3];
    f32 sp34[3];
    Actor* child;
    f32* pos;

    child = func_80106790(arg0->unk3C);
    switch (arg1) {
    case 1:
        arg0->unk58 = rand_fBounded(2.0f, 3.0f);
        func_80102424(arg0, 1);
        func_80101FDC(child, arg1);
        ((u8*)child)[0x65] &= 0xFFFE;
        break;
    case 2:
        if (arg0->unk64_20) {
            func_8010D09C(character_getActiveIndex(), sp40, 1.5f);
            if (!func_80800544_chboxingglove(arg0, sp40)) {
                func_8010D254(sp40);
                if (!func_80800544_chboxingglove(arg0, sp40)) {
                    return;
                }
            }
            v = sp40[0];
            child->position[0] = v;
            arg0->position[0] = v;
            v = sp40[2];
            child->position[2] = v;
            arg0->position[2] = v;
        } else {
            ((u8*)arg0)[0x65] |= 0x10;
        }
        arg0->unk58 = 1.5f;
        child->unk58 = 1.5f;
        func_80102424(arg0, arg1);
        func_80101FDC(child, arg1);
        ((u8*)child)[0x65] |= 1;
        break;
    case 3:
        pos = arg0->position;
        _subaddieaudioquick_entrypoint_2(arg0, pos, &D_808007A0_chboxingglove);
        func_80102424(arg0, arg1);
        func_80101FDC(child, arg1);
        actor_enableCollision(arg0);
        ((u8*)arg0)[0x65] |= 1;
        func_8010D254(sp34);
        func_800F1E6C(sp34, pos, &arg0->rotation[1]);
        break;
    case 4:
        arg0->unk58 = 1.5f;
        child->unk58 = 1.5f;
        func_80102424(arg0, arg1);
        func_80101FDC(child, arg1);
        actor_disableCollision(arg0);
        ((u8*)arg0)[0x65] &= 0xFFFE;
        func_808004F8_chboxingglove(arg0);
        break;
    }
}
#endif

#include "core2/1EB3750.h"
#include "core2/1ED8C80.h"

s32 func_808004F8_chboxingglove(Actor* arg0)
{
    if (flag_getValue(0)) {
        actor_mark_delete(arg0);
        func_800FFA88(arg0->unk3C);
        return 1;
    }
    return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boxingglove/func_80800544_chboxingglove.s")
#else
// NONMATCHING: frame 16 bytes too small; local array stack slots and the loop ret are register-only diffs
s32 func_80800544_chboxingglove(Actor* arg0, f32* arg1)
{
    ChBoxingGloveMem* mem = actor_getAdditionalMem(arg0, 0);
    s32 off;
    f32 sp5C[3];
    f32 sp50[3];
    f32 sp44[3];
    s32 ret;

    for (off = 0; off != 0x40; off += 0x10) {
        if (func_800F0064(arg1, mem->unkC, &mem->unk0)) {
            return 0;
        }
        mem++;
    }
    ml_vec3f_copy(sp5C, arg1);
    ml_vec3f_copy(sp50, arg1);
    sp5C[1] = *(f32*)((u8*)arg0 + 0x28) + 200.0f;
    sp50[1] = *(f32*)((u8*)arg0 + 0x28) - 50.0f;
    ret = 0;
    if (func_800BEF00(sp5C, sp50, sp44, *(s32*)((u8*)arg0 + 0x14)) != 0) {
        ret = 1;
    }
    return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boxingglove/func_80800630_chboxingglove.s")
#else
// NONMATCHING: frame 8 bytes too small; mem pointer kept in a register instead of spilled at 0x3C
void func_80800630_chboxingglove(Actor* arg0)
{
    ChBoxingGloveMem* mem;
    Actor* sp48[4];
    Actor** p;
    Actor** end;
    s32 n;

    mem = actor_getAdditionalMem(arg0, 0);
    n = _subaddiefind_entrypoint_4(0x34D, sp48, 4);
    if (n > 0) {
        p = sp48;
        end = &sp48[n];
        do {
            ml_vec3f_copy(&mem->unk0, &(*p)->position[0]);
            mem->unkC = (*p)->scale * 150.0f;
            mem++;
            p++;
        } while (p < end);
    }
}
#endif
