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
s32 func_800DF8B4(s32*);
f32 func_800DF8C4(f32*);
void func_800B388C(s32, s32);
void func_800B3748(s32);
void func_800B38C8(s32);
void func_800B237C(s32, f32*, f32*);
void func_80019224(f32*, f32*);
void func_800B3494(s32, f32*, f32);
void func_8010E204(s32, s32, s32);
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

f32 sqrtf(f32);

void func_8010E3C4(f32* arg0, s32* arg1, f32* arg2)
{
    f32 len;
    f32 scale;
    f32 sp24[3];
    s32 i;

    for (i = 0; i < 3; i++) {
        sp24[i] = arg2[0] * arg0[i * 4 + 0]
                + arg2[1] * arg0[i * 4 + 1]
                + arg2[2] * arg0[i * 4 + 2];
    }
    len = sqrtf(sp24[0] * sp24[0] + sp24[1] * sp24[1] + sp24[2] * sp24[2]);
    if (len > 0.0f) {
        scale = 256.0f / len;
        arg1[0] = (s32)(sp24[0] * scale);
        arg1[1] = (s32)(sp24[1] * scale);
        arg1[2] = (s32)(sp24[2] * scale);
    } else {
        arg1[2] = 0;
        arg1[1] = 0;
        arg1[0] = 0;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE7960/func_8010E4C4.s")

void func_8010E7F4(void)
{
    D_80137060.unk0 = 0;
    D_80137060.unk18 = NULL;
    D_80137060.unk1C = NULL;
}
