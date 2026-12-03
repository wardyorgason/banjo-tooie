#include "common.h"
#include "core2/1EB3750.h"
#include "core2/1EC4CC0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDAEA0.h"
#include "core2/1EE4020.h"
#include "gc/newoption.h"
#include "gc/sectionDll.h"
#include "su/baddieaudioloop.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} ChchuffycontEntry;

extern ChchuffycontEntry D_80800B20_chchuffycont[];
extern ChchuffycontEntry D_80800B66_chchuffycont[];
extern s32 D_80800B68_chchuffycont;
extern s32 D_80800B78_chchuffycont;
extern u8 D_8012762C;
extern void _glcutDll_entrypoint_22(u32);

void func_80800000_chchuffycont(Actor*, s32);
s32 func_808001F8_chchuffycont(Actor*, s32, s32);
void func_808002C4_chchuffycont(Actor*);
void func_80800494_chchuffycont(Actor*, OptionState*);
void func_80800540_chchuffycont(Actor*, s32);
void func_80800620_chchuffycont(Actor*, s32);
s32 func_808006A4_chchuffycont(s32);

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/uffycont/func_80800000_chchuffycont.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/uffycont/func_808001F8_chchuffycont.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/uffycont/func_808002C4_chchuffycont.s")

void func_80800440_chchuffycont(Actor* arg0)
{
    arg0->scale = 0.5f;
    func_8010A828(arg0, 2);
}

void func_8080046C_chchuffycont(Actor* arg0, OptionState* arg1)
{
    _gcnewoption_entrypoint_32(arg1, 0x42);
}

void func_80800494_chchuffycont(Actor* arg0, OptionState* arg1)
{
    s32 i;
    s32 idx = 0;

    for (i = 0; i != 7; i++) {
        if (func_808006A4_chchuffycont(i)) {
            _gcnewoption_entrypoint_12(arg1, idx, i + 0xA);
            _gcnewoption_entrypoint_31(arg1, idx, D_80800B20_chchuffycont[i].unk8);
            idx++;
        }
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/uffycont/func_80800540_chchuffycont.s")

void func_80800620_chchuffycont(Actor* arg0, s32 arg1)
{
    s32 i;
    s32 idx = 0;

    for (i = 0; i != 7; i++) {
        if (func_808006A4_chchuffycont(i)) {
            if (idx == arg1) {
                func_80800540_chchuffycont(arg0, i);
                break;
            }
            idx++;
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/uffycont/func_808006A4_chchuffycont.s")
#else
// NONMATCHING: register choice, frame size (40 vs 32) and final move v0 placement
s32 func_808006A4_chchuffycont(s32 arg0)
{
    ChchuffycontEntry* p = &D_80800B20_chchuffycont[arg0];

    return (p->unk6 == -1 || flag_getValue(p->unk6) != 0) && (flag_getValue(p->unk2) == 0);
}
#endif

s32 func_8080070C_chchuffycont(Actor* arg0)
{
    s32 count = 0;
    s32 i = 0;

    for (i = 0; i != 7; i++) {
        if (func_808006A4_chchuffycont(i)) {
            count++;
        }
    }
    return count;
}

void func_80800768_chchuffycont(Actor* arg0, void* arg1)
{
    void* mem;

    if (func_800EB854() == 3) {
        mem = actor_getAdditionalMem(arg0, 1);
        if (mem != 0) {
            _gcnewoption_entrypoint_1(mem, arg1);
        }
    } else {
        func_80101870(arg0, arg1);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/uffycont/chchuffycont_entrypoint_0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/uffycont/chchuffycont_entrypoint_1.s")

void func_80800A7C_chchuffycont(Actor* arg0)
{
    _subaddieaudioloop_entrypoint_4(arg0, (f32*)&D_80800B78_chchuffycont, 1, (u32*)&D_80800B68_chchuffycont);
}

extern ActorData D_80800B84_chchuffycont;
ActorData* chchuffycont_entrypoint_2()
{
    return &D_80800B84_chchuffycont;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/uffycont/chchuffycont_entrypoint_3.s")
#else
// NONMATCHING: register choice and setup scheduling (s0/v0 for the D_80800B20 base, sw ra placement)
void chchuffycont_entrypoint_3(void)
{
    ChchuffycontEntry* p;

    for (p = D_80800B20_chchuffycont; p != D_80800B66_chchuffycont; p++) {
        if (flag_getValue(p->unk2) != 0) {
            break;
        }
    }
    _gcsectionDll_entrypoint_4(p->unk0);
}
#endif