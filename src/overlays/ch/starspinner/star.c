#include "common.h"
#include "core1/1E2B200.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1ECA640.h"
#include "core2/1ECB9F0.h"
#include "core2/1E9A960.h"
#include "core2/1EDB4D0.h"
#include "su/baddieaudioloop.h"
#include "gl/cutDll.h"

s32 _chstarspinnerctrl_entrypoint_3(Actor *, f32 *);
s32 _chstarspinnerctrl_entrypoint_4(Actor *, void *, s32);
void func_80800660_chstarspinnerstar(Actor *);
s32 func_80800454_chstarspinnerstar(Actor *, f32);

extern ActorData D_808006B0_chstarspinnerstar;
extern f32 B_80800710_chstarspinnerstar[];
extern u32 D_808006F8_chstarspinnerstar[];

ActorData* chstarspinnerstar_entrypoint_0()
{
    return &D_808006B0_chstarspinnerstar;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/starspinner/star/func_8080000C_chstarspinnerstar.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/starspinner/star/func_80800320_chstarspinnerstar.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/starspinner/star/func_808003F8_chstarspinnerstar.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/starspinner/star/func_80800454_chstarspinnerstar.s")

void func_808005F8_chstarspinnerstar(Actor *arg0, s32 arg1)
{
    u8 var_v0;

    func_801015D0(arg0);
    var_v0 = func_800D731C(arg0->unk0->unk14);
    if (var_v0 != 0) {
        if (flag_getValue(0xEA) == 0) {
            if (_glcutDll_entrypoint_20() == 0) {
                func_800DBE60(var_v0, 0, 0);
            }
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/starspinner/star/func_80800660_chstarspinnerstar.s")
#else
// NONMATCHING: same instructions; IDO puts B_ in a0 for the second address (mine v0) and schedules sw ra later
void func_80800660_chstarspinnerstar(Actor *arg0)
{
    ml_vec3f_copy(B_80800710_chstarspinnerstar, arg0->position);
    B_80800710_chstarspinnerstar[1] = B_80800710_chstarspinnerstar[1];
}
#endif
