#include "core1/1E2F380.h"

extern u8 D_8007AEE8[];

void func_80017850(s32 arg0) {
    D_8007AEE8[arg0] = 1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2F380/func_80017864.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2F380/func_800178C4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2F380/func_80017D74.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2F380/func_80017EC0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2F380/func_80017FC0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2F380/func_80018028.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2F380/func_80018090.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2F380/func_80018108.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2F380/func_8001817C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2F380/func_800183D4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2F380/func_80018444.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2F380/func_800184E8.s")

void func_8001862C(void) {
}

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2F380/func_80018634.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2F380/func_80018704.s")

void func_80018704(s32, f32, f32, f32, s32);

void func_800187B4(s32 arg0, f32 arg1, f32 arg2, f32 arg3) {
    func_80018704(arg0, arg1, arg2, arg3, 0);
}

void func_800187E8(s32 arg0, f32 arg1, f32 arg2, f32 arg3) {
    func_80018704(arg0, arg1, arg2, arg3, 1);
}

void func_80018820(s32 arg0, f32 arg1, f32 arg2) {
    func_800187B4(arg0, arg1, arg1, arg2);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2F380/func_80018854.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2F380/func_800189A8.s")
