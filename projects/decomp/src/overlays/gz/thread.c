#include "common.h"

extern u8* D_80800380_gzthread[];
extern u8 D_808003A8_gzthread[];

typedef struct
{
    /* 0x00 */ u8 pad00[0x4];
    /* 0x04 */ s32 priority;
    /* 0x08 */ u32 queue;
    /* 0x0C */ u8 pad0C[0x4];
    /* 0x10 */ u16 state;
    /* 0x12 */ u8 pad12[0xE2];
    /* 0xF4 */ u32 sp;
    /* 0xF8 */ u8 padF8[0x24];
    /* 0x11C */ u32 pc;
} GzThread;

s32 func_80014ED4(void);
void func_8001DB90(s32, s32, s32, u8*);
void func_8001D3D8(s16, s16, const char*, ...);
void func_8001D37C(const char*, ...);
void func_8001D98C(u16);
GzThread* func_8001DDA4(s32);
s32 func_8001E7A0(s32);

void gzthread_entrypoint_0(s32 arg0, u8* arg1)
{
    u8* src = D_80800380_gzthread[arg0];

    while ((*arg1++ = *src++) != 0)
        ;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/thread/R_808002B0_gzthread.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/thread/R_808002B4_gzthread.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/thread/R_808002BC_gzthread.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/thread/R_808002C4_gzthread.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/thread/R_808002D0_gzthread.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/thread/R_808002D8_gzthread.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/thread/R_808002E4_gzthread.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/thread/R_808002EC_gzthread.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/thread/R_808002F0_gzthread.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/thread/R_808002F8_gzthread.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/thread/gzthread_entrypoint_1.s")
#else
// NONMATCHING: loop counters in s1/s0 swapped, frame 0x38 vs 0x40 (li s6,8 kept), strings reloc to .rodata not R_8080xxxx
void gzthread_entrypoint_1(s32 arg0)
{
    GzThread* t;
    u8** names;
    s32 pri;
    s32 row;
    s32 i;

    if (arg0 >= 0)
    {
        row = arg0 + 7;
        i = 0;
        do
        {
            func_8001DB90(func_80014ED4(), i, row, D_808003A8_gzthread);
            i++;
        } while (i != 9);
    }

    func_8001D3D8(0, 5, "Thread");
    func_8001D3D8(0xB, -1, "State");
    func_8001D3D8(0x15, -1, "Pri");
    func_8001D3D8(0x1D, -1, "PC");
    func_8001D3D8(0x26, -1, "SP");
    func_8001D3D8(0x2F, -1, "Queue\n\n");

    names = D_80800380_gzthread;
    for (i = 0; i != 10; i++)
    {
        t = func_8001DDA4(i);
        func_8001D3D8(0, -1, "%s", *names);
        func_8001D98C(0xB);
        if (t != NULL)
        {
            pri = func_8001E7A0(i);
            switch (t->state)
            {
            case 1:
                func_8001D37C("Stopped");
                break;
            case 2:
                func_8001D37C("Runnable");
                break;
            case 4:
                func_8001D37C("Running");
                break;
            case 8:
                func_8001D37C("Waiting");
                break;
            }
            func_8001D3D8(0x15, -1, "%3d/%2d", pri, t->priority);
            func_8001D3D8(0x1D, -1, "%08X", t->pc);
            func_8001D3D8(0x26, -1, "%08X", t->sp);
            if (t->state == 8)
            {
                func_8001D3D8(0x2F, -1, "%08X\n", t->queue);
            }
            else
            {
                func_8001D37C("\n");
            }
        }
        else
        {
            func_8001D37C("(n/a)\n");
        }
        names++;
    }
}
#endif
