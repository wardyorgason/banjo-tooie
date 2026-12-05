#include "common.h"

typedef struct {
    u8 pad0[0x8C];
    u8 unk8C;
    u8 pad8D[3];
    s16 unk90;
    s16 unk92;
    u8 pad94[4];
    u8 unk98[8];
    u8 padA0[0x18];
    u32 unkB8;
    void* unkBC;
} Unk1E44B60;

extern f32 D_80041DA0;
extern f32 D_80041DA4;
extern f32 D_80041DA8;

void* func_8002D450(Unk1E44B60*, Prop*, void*);
s32 func_8002CC9C(Unk1E44B60*, s32, s32);
void func_80028C04(s16*, f32);
u32 osVirtualToPhysical(void*);
f32 sqrtf(f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E44B60/func_8002D328.s")
#else
// NONMATCHING: -O0 original: all args homed to the stack and reloaded at each use, frame 0x28 with s0, nop delay slots, beq test chain vs my bne chain
s32 func_8002D328(Unk1E44B60* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 4) {
        arg0->unk92 = 0;
        func_8002CC9C(arg0, 4, arg2);
    } else if (arg1 == 0x11) {
        arg0->unk8C = arg2;
    } else if (arg1 == 0x12) {
        arg0->unk92 = arg2;
        arg0->unkB8 |= 2;
    } else if (arg1 == 0x13) {
        arg0->unk90 = (s16)(s32)*(f32*)&arg2;
        arg0->unkB8 |= 2;
    } else {
        func_8002CC9C(arg0, arg1, arg2);
    }
    return 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E44B60/func_8002D030.s")
#else
// NONMATCHING: -O0 original: args homed to the stack and reloaded at each use (mine keeps arg0 in s0), frame 0x30 vs 0x38, nop delay slots, GC packet store order
void* func_8002D030(Unk1E44B60* arg0, Prop* arg1, s32 arg2, void* arg3)
{
    u8* cmd;
    u8* cmd2;
    u8* cmd3;
    void* p;
    f32 scale;
    s32 k;

    p = func_8002D450(arg0, arg1, arg3);
    k = arg0->unk8C;
    if (k != 0 && k < 0x40) {
        if (k >= 6) {
            scale = D_80041DA0 / sqrtf((f32)k + 1.0f);
        } else {
            scale = 65536.0f / ((f32)k + 1.0f);
        }
        if (scale < D_80041DA4) {
            scale = D_80041DA8;
        }
        cmd = p;
        p = (u8*)p + 8;
        *(u32*)cmd = arg1->PropID;
        *(u32*)(cmd + 4) = (((u32)(s32)scale & 0xFFFF) << 16) | ((u32)(k + 1) & 0xFFFF);
    }
    if (arg0->unk92 > 0) {
        if (arg0->unkB8 != 0) {
            func_80028C04(&arg0->unk90, 22050.0f);
        }
        cmd2 = p;
        p = (u8*)p + 8;
        *(u32*)cmd2 = 0x0B000020;
        *(u32*)(cmd2 + 4) = osVirtualToPhysical(&arg0->unk98);
        if (arg0->unkB8 == 2) {
            arg0->unkB8 = 0;
        }
        cmd3 = p;
        p = (u8*)p + 8;
        *(u32*)cmd3 = (arg1->PropID & 0xFFFF) | ((arg0->unkB8 & 0xFF) << 16) | 0x0E000000;
        *(u32*)(cmd3 + 4) = osVirtualToPhysical(arg0->unkBC) & 0xFFFFFF;
        arg0->unkB8 = 0;
    }
    return p;
}
#endif
