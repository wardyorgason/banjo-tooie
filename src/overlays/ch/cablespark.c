#include "common.h"
#include "core2/1EC1AD0.h"
#include "core2/1EB5980.h"
#include "core2/1EC8070.h"
#include "su/baddieDll.h"
#include "core2/1EE5DF0.h"
#include "core2/1EB3750.h"
#include "core2/1E97EF0.h"
#include "core2/1EDC7B0.h"

extern ActorData D_80800B88_chcablespark;
s32 func_80800828_chcablespark(Actor* arg0);
void func_808008BC_chcablespark(Actor* arg0);

ActorData* chcablespark_entrypoint_0()
{
    return &D_80800B88_chcablespark;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/cablespark/func_8080000C_chcablespark.s")

void func_8080024C_chcablespark(Actor* arg0)
{
    ((u8*)arg0)[0x18] = 0;
    arg0->unk58 = rand_fBounded(0.0f, 2.0f);
    if (arg0->unk74_7 == 0x35) {
        if (func_80800828_chcablespark(arg0)) {
            _subaddieDll_entrypoint_4(arg0, 1);
        }
    }
    func_808008BC_chcablespark(arg0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/cablespark/func_808002BC_chcablespark.s")
#else
// NONMATCHING: the u8 is loaded into v0 instead of a1 (otherwise identical)
void func_808002BC_chcablespark(Actor* arg0)
{
    u8 v = *(u8*)((u8*)arg0 + 0x18);
    if (v != 0) {
        func_800E87E0(v);
    }
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/cablespark/func_808002E8_chcablespark.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/cablespark/func_8080040C_chcablespark.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/cablespark/func_80800590_chcablespark.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/cablespark/func_80800668_chcablespark.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/cablespark/func_808007B8_chcablespark.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/cablespark/func_80800828_chcablespark.s")

void func_808008BC_chcablespark(Actor* arg0)
{
    f32 sp3C[3];
    f32 sp30[3];
    f32 sp24[3];

    ml_vec3f_copy(sp3C, arg0->position);
    ml_translateAngleDist(sp3C, arg0->rotation[1], 100.0f);
    ml_vec3f_copy(sp30, arg0->position);
    ml_translateAngleDist(sp30, arg0->rotation[1], -50.0f);
    if (func_800BEF00(sp3C, sp30, sp24, arg0->unk14) != 0) {
        ml_vec3f_copy(arg0->position, sp30);
        ml_translateAngleDist(arg0->position, arg0->rotation[1], arg0->scale * 5.0f);
        func_80103014(arg0);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/cablespark/func_80800970_chcablespark.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/cablespark/func_80800A48_chcablespark.s")
