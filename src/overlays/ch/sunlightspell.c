#include "common.h"
#include "core2/1EB3750.h"
#include "core2/1EBCFC0.h"
#include "core2/1EC8070.h"
#include "core2/1ECB0F0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDAEA0.h"

extern f32 D_808008B0_chsunlightspell[];

s32 func_800BFFB4(s32, s32, f32 *);
void _sumumbofx_entrypoint_7(void *, s32, s32, s32, f32 *, s32, s32);
void _sumumbofx_entrypoint_8(void *, s32);
void _sumumbofx_entrypoint_14(void *);
void _subaddieDll_entrypoint_0(Actor *);
void func_80800404_chsunlightspell(Actor *arg0, s32 arg1);

void func_80800000_chsunlightspell(Actor *arg0)
{
    if (flag_getValue(0xE9)) {
        func_800FFA88(arg0->unk0);
    } else {
        func_80800404_chsunlightspell(arg0, 1);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/sunlightspell/func_80800048_chsunlightspell.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/sunlightspell/func_80800404_chsunlightspell.s")

void func_80800668_chsunlightspell(Actor *arg0)
{
    f32 sp34[3];
    f32 sp28[3];
    f32 sp20[2];

    if (func_800BFFB4(0, 4, sp34)) {
        func_800E3980(sp28);
        func_800F18FC(sp28, sp34, sp20);
        func_800EEBF0(sp34, sp20, 1000.0f);
        ml_vec3f_sum(arg0->position, sp28, sp34);
        func_800F18FC(arg0->position, D_808008B0_chsunlightspell, sp20);
        arg0->rotation[1] = sp20[1];
        arg0->rotation[0] = sp20[0];
    }
}

void func_80800704_chsunlightspell(Actor *arg0, s32 arg1)
{
    _sumumbofx_entrypoint_7(actor_getAdditionalMem(arg0, 1), arg1, 0, 0x2E, arg0->position, 0, 0);
    _sumumbofx_entrypoint_14(actor_getAdditionalMem(arg0, 1));
}

void func_80800768_chsunlightspell(Actor *arg0, s32 arg1)
{
    if (actor_getAdditionalMem(arg0, 1)) {
        _sumumbofx_entrypoint_8(actor_getAdditionalMem(arg0, 1), arg1);
    }
    if (arg0->unk64_19) {
        func_80101870(arg0, (void *)arg1);
    }
}

s32 func_808007CC_chsunlightspell(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 0x4B:
        _subaddieDll_entrypoint_0(arg0);
        func_80800404_chsunlightspell(arg0, 2);
        return 1;
    case 0x2E:
        func_800FFA88(arg0->unk0);
        return 1;
    }
    return 0;
}

extern ActorData D_808008BC_chsunlightspell;
ActorData* chsunlightspell_entrypoint_0()
{
    return &D_808008BC_chsunlightspell;
}
