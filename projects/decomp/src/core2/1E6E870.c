#include "core2/1E6E870.h"
#include "core2/1E79FD0.h"

void func_80095124(PlayerState *, s32, f32);

s32 func_80094F80(void)
{
	return 0x20;
}

f32 func_80094F88(PlayerState *arg0, s32 arg1) {
    switch (arg1) {
    case 0:
        return func_800A0C2C(arg0);
    case 1:
        return func_800A0C38(arg0);
    case 2:
        return 0.0f;
    case 3:
        return 0.0f;
    }
    return 0.0f;
}

void func_80095004(PlayerState *arg0, s32 arg1, f32 arg2) {
    switch (arg1) {
    case 0:
        func_800A0D74(arg0, arg2);
        break;
    case 1:
        func_800A0D84(arg0, arg2);
        break;
    case 2:
        break;
    case 3:
        break;
    }
}

void func_80095068(PlayerState *arg0) {
    s32 i;

    for (i = 0; i < 4; i++) {
        arg0->unk78[i].unk0 = 1.0f;
        arg0->unk78[i].unk4 = 0;
        func_80095004(arg0, i, 0.0f);
    }
}

void func_800950FC(PlayerState *arg0, s32 arg1, f32 arg2) {
    arg0->unk78[arg1].unk4 = 1;
    arg0->unk78[arg1].unk0 = arg2;
}

void func_80095124(PlayerState *arg0, s32 arg1, f32 arg2) {
    arg0->unk78[arg1].unk4 = 5;
    arg0->unk78[arg1].unk0 = arg2;
}

void func_8009514C(PlayerState *arg0) {
    func_80095124(arg0, 0, 0.09f);
    func_80095124(arg0, 1, 0.09f);
}

void func_8009518C(PlayerState *arg0, s32 arg1, f32 arg2) {
    arg0->unk78[arg1].unk4 = 4;
    arg0->unk78[arg1].unk0 = arg2;
}

void func_800951B4(PlayerState *arg0) {
    func_8009518C(arg0, 0, 0.034f);
    func_8009518C(arg0, 1, 0.034f);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E6E870/func_800951F4.s")
#else
// NONMATCHING: s3/s4/s5 register numbering, operand order of the two add.s (f0 + dt/x), jump table label (.rodata vs jtbl_)
void func_800951F4(PlayerState *arg0) {
    f32 dt;
    f32 f;
    s32 i;

    dt = time_getDelta();
    for (i = 0; i < 4; i++) {
        f = func_80094F88(arg0, i);
        switch (arg0->unk78[i].unk4) {
        case 0:
            break;
        case 1:
            f = f + dt / arg0->unk78[i].unk0;
            if (1.0f < f) {
                f = 1.0f;
                arg0->unk78[i].unk4 = 2;
            }
            func_80095004(arg0, i, f);
            break;
        case 2:
            arg0->unk78[i].unk4 = 3;
            break;
        case 3:
        case 4:
            f = f - dt / arg0->unk78[i].unk0;
            if (f < 0.0f) {
                f = 0.0f;
                arg0->unk78[i].unk4 = 0;
            }
            func_80095004(arg0, i, f);
            break;
        case 5:
            f = f + dt / arg0->unk78[i].unk0;
            if (1.0f < f) {
                f = 1.0f;
                arg0->unk78[i].unk4 = 0;
            }
            func_80095004(arg0, i, f);
            break;
        }
    }
}
#endif
