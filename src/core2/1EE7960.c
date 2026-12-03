#include "common.h"

typedef struct {
    s32 unk0;
    u8 pad4[0xC];
    u8 unk10;
    u8 unk11;
    u8 pad12[2];
    void* unk14;
    void* unk18;
    void* unk1C;
} Unk1EE7960;

extern Unk1EE7960 D_80137060;
extern s32 D_80137074;

s32 func_800B3310(s32);
void func_800B3370(s32);
s32 func_800DF8D4(void*);
void func_800B37E4(void*, void*);
void func_8010E204(void*, s32, s32);
void func_8010E070(void);

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE7960/func_8010E070.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE7960/func_8010E204.s")

void func_8010E2C4(void* arg0, s32 arg1, s32 arg2, s32 arg3)
{
    D_80137060.unk0 = (s32)arg0;
    D_80137060.unk10 = (u8)func_800DF8D4(arg0);
    if (arg2 != 0) {
        func_800B37E4((void*)D_80137060.unk14, (void*)arg2);
    } else {
        func_8010E204(arg0, arg1, arg3);
    }
    func_8010E070();
}

void func_8010E334(void)
{
    D_80137074 = func_800B3310(4);
}

void func_8010E358()
{
    if(D_80137074)
    {
       D_80137074 = func_800B38E8(D_80137074);
    }
}

void func_8010E390(void)
{
    func_800B3370(D_80137074);
    D_80137074 = 0;
}

s32 func_8010E3B8()
{
    return D_80137074;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE7960/func_8010E3C4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE7960/func_8010E4C4.s")

void func_8010E7F4(void)
{
    D_80137060.unk0 = 0;
    D_80137060.unk18 = NULL;
    D_80137060.unk1C = NULL;
}
