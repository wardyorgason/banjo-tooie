#include "common.h"
#include "threads.h"

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ OSThread *unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14[10];
} Struct_8007E948;

extern s16 D_8007DB80;
extern Struct_8007E948 D_8007E948;
extern s32 D_8011A3F0;
extern u8 D_80041180[];
extern OSThread D_8007E788;
extern u64 D_8007DB88[0x180];
extern __OSThreadOddFpStorage D_8007E938;
extern OSThread *__osFaultedThread;
extern OSThread *__osRunningThread;
OSThread *func_8001DDA4(s32);
OSThread *func_80012598(void);
void func_8001559C(s32);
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
    func_8001D37C(D_800418A8, func_8001211C(), D_8007E948.unk0);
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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E35DD0/func_8001E4B0.s")
#else
// NONMATCHING: jump table label (.rodata vs jtbl_) only
void func_8001E4B0(void)
{
    switch (D_8007E948.unk0)
    {
    case 0:
        func_8001E2C8();
        break;
    case 1:
        func_8001E304();
        break;
    case 2:
        func_8001E34C();
        break;
    case 3:
        func_8001E380();
        break;
    case 4:
        func_8001E418();
        break;
    case 5:
        func_8001E3E0();
        break;
    case 6:
        func_8001E44C();
        break;
    case 7:
        func_8001E490();
        break;
    default:
        func_8001E3A0();
        break;
    }
}
#endif

void func_8001E578(s32 arg0)
{
    func_8001E7B4(1);
    osSetThreadPri(func_8001DDA4(D_8007E958), 0);
    osSetThreadPri(func_8001DDA4(7), 0x5B);
    func_8001E4B0();
    _gzpublic_entrypoint_0(D_8007E94C);
}

void func_8001E5DC(s32 arg0)
{
    s32 i;
    OSThread *t;

    if (D_8011A3F0 != 0) {
        func_8001559C(0);
        D_8007E948.unk10 = osGetThreadId(NULL);
        for (i = 0; i != 10; i++) {
            t = func_8001DDA4(i);
            if (t != NULL) {
                D_8007E948.unk14[i] = osGetThreadPri(t);
            } else {
                D_8007E948.unk14[i] = 0;
            }
        }
        for (i = 0; i < 10; i++) {
            if (i != D_8007E948.unk10) {
                t = func_8001DDA4(i);
                if (t != NULL) {
                    osSetThreadPri(t, D_80041180[i]);
                }
            }
        }
        osSetThreadPri(NULL, 10);
        switch (arg0) {
            case 1:
                D_8007E948.unk4 = func_8001DDA4(6);
                break;
            case 2:
                D_8007E948.unk4 = func_80012598();
                break;
            case 0:
                D_8007E948.unk4 = __osFaultedThread;
                break;
            case 7:
                D_8007E948.unk4 = __osFaultedThread;
                break;
            default:
                D_8007E948.unk4 = __osRunningThread;
                break;
        }
        D_8007E948.unk8 = osGetThreadId(D_8007E948.unk4);
        D_8007E948.unkC = D_8007E948.unk14[D_8007E948.unk8];
        D_8007E948.unk0 = arg0;
        t = &D_8007E788;
        func_8001DCB0(t, &D_8007E938, 9, (void (*)(void *))func_8001E578, NULL, &D_8007DB88[0x180], 0x5A);
        osStartThread(t);
    }
}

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
    return D_8007E948.unk0;
}
