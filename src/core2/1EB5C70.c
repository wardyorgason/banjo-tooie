#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32* unkC;
    s16 unk10;
} Struct_D_8012C800;

extern Struct_D_8012C800 D_8012C800;
s32* func_80012EDC(void);
void func_8001EB10(Struct_D_8012C800*);
void *func_80020790(s16, u16, u8, f32, u8, s32, s32);

void func_800DC380(void)
{
    D_8012C800.unk0 = 0x32;
    D_8012C800.unk4 = 0x100;
    D_8012C800.unk10 = 0x40;
    D_8012C800.unk8 = 0x18;
    D_8012C800.unkC = func_80012EDC();
    func_8001EB10(&D_8012C800);
}

void func_800DC3D4(s32 arg0, f32 arg1, u16 arg2, u8 arg3, u8 arg4, s32 arg5)
{
    func_80020790(arg0 + 1, arg2, arg3, arg1, arg4, 0, arg5);
}

void func_800DC42C(s32 arg0, f32 arg1)
{
    func_80020C08(arg0, 0x10, *(s32*)&arg1);
}

void func_800DC454(s32 arg0, u16 arg1)
{
    s32 var_a2;

    var_a2 = arg1;
    if (var_a2 >= 0x8000) {
        var_a2 = 0x7FFF;
    }
    func_80020C08(arg0, 8, var_a2);
}

void func_800DC48C(s32 arg0,s32 arg1)
{
    func_80020C08(arg0,0x100,arg1);
}

void func_800DC4B0(s32 arg0,s32 arg1)
{
    func_80020C08(arg0,0x4,arg1);
}

void func_800DC4D4(s32 arg0)
{
    if (arg0 != 0) {
        if (func_80020760(arg0)) {
            func_80020A60(arg0);
        }
    }
}

void func_800DC508()
{
    func_80020760();
}

void func_800DC528(void)
{
    func_800E9054(0);
}

typedef struct {
    s32 unk0;
    s32 unk4;
} Struct_800DC548;

Struct_800DC548* func_800E9320(s32, s32, s32);

s32 func_800DC548(s32 arg0, s32 arg1, s32 arg2)
{
    if (func_800E9320(arg0, arg1, arg2)->unk4 == -1) {
        return 1;
    }
    return 0;
}
