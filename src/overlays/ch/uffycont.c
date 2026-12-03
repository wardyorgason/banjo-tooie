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
    u8 pad[6];
} ChchuffycontEntry;

extern ChchuffycontEntry D_80800B20_chchuffycont[];
extern ChchuffycontEntry D_80800B66_chchuffycont[];
extern s32 D_80800B68_chchuffycont;
extern s32 D_80800B78_chchuffycont;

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/uffycont/func_80800494_chchuffycont.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/uffycont/func_80800540_chchuffycont.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/uffycont/func_80800620_chchuffycont.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/uffycont/func_808006A4_chchuffycont.s")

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