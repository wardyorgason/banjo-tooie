#include "common.h"

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/in/drv_fx/func_80800000_indrv_fx.s")
#else
// NONMATCHING: the -1 compare constant is materialised in at instead of v0
#include "core2/1EB57A0.h"
#include "core2/1E93440.h"
#include "core2/1EC8070.h"
#include "core2/1EDFED0.h"

void func_80800000_indrv_fx(Unk80132ED0 *arg0, s32 arg1, f32 arg2, s32 arg3, s32 *arg4)
{
    f32 sp24[3];

    if (func_80106790(arg0)->unk7C_12 || arg1 == -1) {
        if (arg1 != -1) {
            func_800DBEFC((UNKfunc_800DBEB0_ARG0 *)arg0->unk4, arg1, sp24);
        } else {
            ml_vec3s_to_vec3f(sp24, &arg0->unk0->unk4);
        }
        func_800BBCB8(sp24, sp24, arg2, arg3, arg4);
    }
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/in/drv_fx/indrv_fx_entrypoint_0.s")
