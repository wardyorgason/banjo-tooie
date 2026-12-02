#include "common.h"

extern s16 D_8007DB80;
extern s32 D_8007E948;
extern s32 D_8007E94C;
extern s32 D_8007E950;
extern s32 D_8007E958;
extern s32 D_8007E95C[];
extern char D_80041840[];
extern char D_80041868[];
extern char D_8004187C[];
extern char D_800418A8[];
extern char D_800418D4[];
extern char D_800418EC[];
extern char D_800418FC[];

void func_8001D96C();
void func_8001D37C();
void func_8001D3D8();
void func_8001D9CC(s32, s32);
s32 func_8001211C(void);
void _gzreg_entrypoint_1(void);
void _gzpublic_entrypoint_0(s32);
void func_8001E4B0(void);
void func_8001E7B4(s32);

void func_8001E2A0()
{
    func_8001DA60(func_80014F00());
}

void func_8001E2C8()
{
    func_8001D96C();
    func_8001D37C(D_80041840, D_8007E950);
    func_8001E2A0();
}

void func_8001E304()
{
    func_8001D96C();
    func_8001D37C(D_80041868);
    func_8001D9CC(0, 10);
    _gzreg_entrypoint_1();
    func_8001E2A0();
}

void func_8001E34C()
{
    func_8001D96C();
    func_8001D37C(D_8004187C);
    func_8001E2A0();
}

void func_8001E380()
{
    func_8001E2A0();
}

void func_8001E3A0()
{
    func_8001D37C(D_800418A8, func_8001211C(), D_8007E948);
    func_8001E2A0();
}

void func_8001E3E0()
{
    func_8001D37C(D_800418D4, func_8001211C());
    func_8001E2A0();
}

void func_8001E418()
{
    func_8001D96C();
    func_8001D37C(D_800418EC);
    func_8001E2A0();
}

void func_8001E44C()
{
    func_8001D96C();
    func_8001D3D8(0x11, 0x18, D_800418FC, D_8007E950);
    func_8001E2A0();
}

void func_8001E490()
{
    osDestroyThread(NULL);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E35DD0/func_8001E4B0.s")

void func_8001E578(s32 arg0)
{
    func_8001E7B4(1);
    osSetThreadPri(func_8001DDA4(D_8007E958), 0);
    osSetThreadPri(func_8001DDA4(7), 0x5B);
    func_8001E4B0();
    _gzpublic_entrypoint_0(D_8007E94C);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E35DD0/func_8001E5DC.s")

s32 func_8001E7A0(s32 arg0)
{
    return D_8007E95C[arg0];
}

void func_8001E7B4(s32 arg0)
{
    D_8007DB80 = arg0;
}

s32 func_8001E7C0()
{
    return D_8007DB80;
}

s32 func_8001E7CC()
{
    return D_8007E948;
}
