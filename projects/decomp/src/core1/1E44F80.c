#include "common.h"

typedef struct {
    u8 pad0[0x40];
    void* unk40;
    f32 unk44;
    u32 unk48;
    f32 unk4C;
    u32 unk50;
} Unk1E44F80;

u8* func_8002C5F8(Unk1E44F80*, s16*, s32, void*);
u32 osVirtualToPhysical(void*);
s32 func_8002CC9C(Unk1E44F80*, s32, s32);

extern f64 D_80041DB0;
extern f32 D_80041DB8;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E44F80/func_8002D450.s")
#else
// NONMATCHING: -O0 original: every arg/local homed to the stack and reloaded at each use, dead branches, nop delay slots
u8* func_8002D450(Unk1E44F80* arg0, s16* arg1, void* arg2)
{
    u8* cmd;
    u8* p;
    s16 h;
    s32 n;
    s32 k;
    f32 f;

    p = arg2;
    h = 0x170;
    if (arg0->unk48 != 0) {
        p = func_8002C5F8(arg0, &h, 0xB8, arg2);
        cmd = p;
        p = cmd + 8;
        *(u32*)cmd = (h & 0xFFFFFF) | 0x0A000000;
        *(u32*)(cmd + 4) = ((u32)(u16)*arg1 << 16) | 0x170;
        return p;
    }
    if (D_80041DB0 < arg0->unk44) {
        arg0->unk44 = D_80041DB8;
    }
    arg0->unk44 = (f32)(s32)(arg0->unk44 * 32768.0f);
    arg0->unk44 = arg0->unk44 / 32768.0f;
    f = arg0->unk4C + arg0->unk44 * 184.0f;
    n = (s32)f;
    arg0->unk4C = f - (f32)n;
    p = func_8002C5F8(arg0, &h, n, arg2);
    k = (s32)(arg0->unk44 * 32768.0f);
    cmd = p;
    p = cmd + 8;
    *(u32*)cmd = (osVirtualToPhysical(arg0->unk40) & 0xFFFFFF) | 0x05000000;
    *(u32*)(cmd + 4) = ((arg0->unk50 & 3) << 30) | ((u32)(k & 0xFFFF) << 14) | ((u32)(h & 0xFFF) << 2);
    arg0->unk50 = 0;
    return p;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E44F80/func_8002D694.s")
#else
// NONMATCHING: -O0 original: frame, argument homes and dead branches before the return
s32 func_8002D694(Unk1E44F80* arg0, s32 arg1, s32 arg2)
{
    func_8002CC9C(arg0, arg1, arg2);
    return 0;
}
#endif