#include "core2/1E64F00.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 unk8;
    u8 pad9;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    f32 unk10;
    f32 unk14;
    s16 unk18;
    u8 unk1A;
    u8 unk1B;
    u8 unk1C;
    u8 unk1D;
    u8 unk1E;
} Struct_8008C124;

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E64F00/func_8008B610.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E64F00/func_8008B64C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E64F00/func_8008B6E0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E64F00/func_8008B768.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E64F00/func_8008B850.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E64F00/func_8008B8E0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E64F00/func_8008B90C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E64F00/func_8008B954.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E64F00/func_8008B9C4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E64F00/func_8008BA5C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E64F00/func_8008BAC0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E64F00/func_8008BBC0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E64F00/func_8008BBF0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E64F00/func_8008BC2C.s")

void func_8008BC4C(s32 arg0)
{
    func_8008BBF0(arg0,0x2);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E64F00/func_8008BC6C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E64F00/func_8008BC94.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E64F00/func_8008BCB4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E64F00/func_8008BCEC.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E64F00/func_8008BD1C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E64F00/func_8008BD3C.s")

void func_8008BD74(s32 arg0)
{
    func_8008BCEC(arg0,0x2);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E64F00/func_8008BD94.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E64F00/func_8008BEB4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E64F00/func_8008C038.s")

void func_8008C0AC(Struct_8008C124 *arg0)
{
    arg0->unk1B = 1;
}

s32 func_8008C0B8(void)
{
	return 0x20;
}

s32 func_8008C0C0(Struct_8008C124 *arg0)
{
    return arg0->unk18;
}

f32 func_8008C0C8(s32 arg0)
{
    return ((Struct_8008C124 *)arg0)->unk10;
}

f32 func_8008C0D0(Struct_8008C124 *arg0)
{
    return arg0->unk14;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E64F00/func_8008C0D8.s")

void func_8008C1B8(Struct_8008C124 *, s32);
void func_8008C1C0(Struct_8008C124 *, f32);
void func_8008C1E4(Struct_8008C124 *, f32);
void func_8008C1D4(Struct_8008C124 *, s32);
s16 func_8008B8E0();

void func_8008C124(Struct_8008C124 *arg0, s32 arg1)
{
    arg0->unk1C = arg1;
    func_8008C1B8(arg0, 0);
    func_8008C1C0(arg0, 0.0f);
    func_8008C1E4(arg0, 1.0f);
    func_8008C1D4(arg0, 0);
    arg0->unk1B = 0;
    arg0->unk1D = 1;
    arg0->unk1A = 0;
    arg0->unk8 = 0;
    arg0->unkA = func_8008B8E0();
    arg0->unkC = func_8008B8E0();
    if (arg0->unk1C == 1) {
        arg0->unkE = func_8008B8E0();
    }
}

void func_8008C1B8(Struct_8008C124 *arg0, s32 arg1)
{
    arg0->unk18 = arg1;
}

void func_8008C1C0(Struct_8008C124 *arg0, f32 arg1)
{
    arg0->unk10 = arg1;
}

void func_8008C1CC(Struct_8008C124 *arg0, s32 arg1)
{
    arg0->unk1E = arg1;
}

void func_8008C1D4(Struct_8008C124 *arg0, s32 arg1)
{
    arg0->unk0 = arg1;
}

void func_8008C1DC(Struct_8008C124 *arg0, s32 arg1)
{
    arg0->unk4 = arg1;
}

void func_8008C1E4(Struct_8008C124 *arg0, f32 arg1)
{
    arg0->unk14 = arg1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E64F00/func_8008C1F0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E64F00/func_8008C200.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E64F00/func_8008C238.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E64F00/func_8008C270.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E64F00/func_8008C27C.s")
