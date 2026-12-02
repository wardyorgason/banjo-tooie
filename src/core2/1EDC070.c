#include "core2/1EDC070.h"

void func_80102780(Actor *arg0, f32 *arg1) {
    arg1[0] = arg0->rotation[0];
    arg1[1] = arg0->rotation[1];
    arg1[2] = arg0->rotation[2];
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDC070/func_8010279C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDC070/func_801027F4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDC070/func_80102844.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDC070/func_801028C4.s")

void func_80102924(Actor *arg0, f32 arg1) {
    arg0->unk54 = ml_normalizeAngle_f(arg1);
}

void func_80102950(Actor *arg0, f32 arg1) {
    arg0->unk50 = ml_normalizeAngle_f(arg1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDC070/func_8010297C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDC070/func_80102A04.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDC070/func_80102B2C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDC070/func_80102B6C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDC070/func_80102BAC.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDC070/func_80102BF8.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDC070/func_80102C58.s")

void func_80102CA4(Actor *arg0) {
    func_800F20BC(arg0->rotation[0], arg0->unk50, 3.0f);
}

void func_80102CCC(Actor *arg0) {
    func_800F20BC(arg0->rotation[1], arg0->unk54, 3.0f);
}

void func_80102CF4(Actor* arg0, f32 arg1)
{
    func_800F20BC(arg0->rotation[1], arg0->unk54, arg1);
}

void func_80102D20(Actor *arg0, f32 arg1, f32 arg2) {
    func_800F20BC(arg0->rotation[1], arg2, arg1);
}

void func_80102D4C(Actor *arg0, f32 arg1) {
    func_800F20BC(arg0->rotation[0], arg0->unk50, arg1);
}

f32 func_80102D78(Actor *arg0, f32 *arg1) {
    return func_800F1DF4(arg0->position, arg1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDC070/func_80102D98.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDC070/func_80102E08.s")
