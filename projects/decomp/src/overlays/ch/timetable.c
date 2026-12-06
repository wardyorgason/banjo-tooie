#include "common.h"
#include "gc/cubesearch.h"
#include "gc/dialogcamera.h"
#include "gs/propctrl.h"
#include "core2/1EB3750.h"
#include "core2/1EDC7B0.h"
#include "gl/cutDll.h"
#include "core2/1EC3810.h"
#include "su/baddiedialog.h"
#include "core2/1EC8070.h"
#include "core2/1EC9740.h"
#include "core2/1EE5DF0.h"

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ GameFlag unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
} TimetableEntry;

extern TimetableEntry D_80800730_chtimetable[];
extern TimetableEntry D_80800738_chtimetable[];
extern TimetableEntry D_8080073C_chtimetable[];
extern TimetableEntry D_80800744_chtimetable[];
extern TimetableEntry D_80800758_chtimetable[];
extern TimetableEntry D_8080076C_chtimetable[];
extern TimetableEntry D_8080080C_chtimetable[];

s32 func_808000B0_chtimetable(s32);
s32 func_80800364_chtimetable(Actor*, s32, u32);
void func_80800000_chtimetable(Actor*, s32, f32*);

void func_80800000_chtimetable(Actor* arg0, s32 arg1, f32* arg2)
{
    _gspropctrl_entrypoint_11(_gccubesearch_entrypoint_1(arg1 + 0x51F, arg0->position), arg2);
    arg2[2] = -1100.0f;
    arg2[1] = -50.0f;
}

void func_80800058_chtimetable(Actor* arg0)
{
    func_80102FDC(arg0, arg0->scale * 0.75f);
    func_80800000_chtimetable(arg0, 0, (f32*)((u8*)arg0 + 0x28));
    func_80800000_chtimetable(arg0, 1, (f32*)((u8*)arg0 + 0x18));
}

s32 func_808000B0_chtimetable(s32 arg0)
{
    s32 i;

    for (i = 0; i < 11; i++)
    {
        if (arg0 == D_80800730_chtimetable[i].unk0)
        {
            return i;
        }
    }
    return -1;
}

s32 func_8080016C_chtimetable(s32 arg0, s32 arg1, s32 arg2)
{
    s32 idx;

    if (!flag_getValue(0x86))
    {
        return 0;
    }
    if (arg2 == 0x12A && !flag_getValue(0x171))
    {
        return 0;
    }
    idx = func_808000B0_chtimetable(arg2);
    if (D_80800730_chtimetable[idx].unk10 != -1)
    {
        if (!flag_getValue(D_80800730_chtimetable[idx].unk10))
        {
            return 0;
        }
    }
    if (flag_getValue(D_80800730_chtimetable[idx].unk4))
    {
        return 0;
    }
    return 1;
}

void _glcutDll_entrypoint_22(u32 arg0);

void func_8080025C_chtimetable(s32 arg0, s32 arg1, s32 arg2)
{
    flag_setValueTrue(D_8080073C_chtimetable[func_808000B0_chtimetable(arg2)].unk0);
    flag_setValueTrue(0x6B7);
    _glcutDll_entrypoint_0();
    _glcutDll_entrypoint_7(arg1);
    _glcutDll_entrypoint_10(arg2);
    _glcutDll_entrypoint_22(0x72);
    _glcutDll_entrypoint_16();
}

s32 func_808002D4_chtimetable(s32 arg0)
{
    return D_80800738_chtimetable[func_808000B0_chtimetable(arg0)].unk0;
}

s32 func_80800308_chtimetable(void)
{
    s32 i;

    for (i = 0; i < 11; i++)
    {
        if (flag_getValue(D_80800730_chtimetable[i].unk4))
        {
            return D_80800730_chtimetable[i].unk0;
        }
    }
    return -1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/timetable/func_80800364_chtimetable.s")
#else
// NONMATCHING: bne operands swapped (bne v0,a0 instead of bne a0,v0) in the map_getCurrent compare
s32 func_80800364_chtimetable(Actor* arg0, s32 arg1, u32 arg2)
{
    s32 idx;

    arg2 |= 6;
    if (arg1 == 0)
    {
        if (flag_getValue(0x95))
        {
            idx = func_80800308_chtimetable();
            if (idx == (s32)map_getCurrent())
            {
                arg1 = 0xCF4;
            }
            else
            {
                arg1 = func_808002D4_chtimetable(idx);
            }
        }
        else
        {
            arg1 = 0xCF3;
        }
    }
    _subaddiedialog_entrypoint_11(arg0->unk0, arg1, arg2, arg0->position, 0x42);
    arg0->unk74_30 = 1;
    return 1;
}
#endif

void func_80800404_chtimetable(Actor* arg0)
{
    f32 sp3C[3];
    f32 sp30[3];
    f32 sp24[3];

    if (!arg0->unk74_30)
    {
        func_8010D254(sp3C);
        ml_vec3f_assign_value(sp30, -500.0f, 0.0f, -700.0f);
        ml_vec3f_assign_value(sp24, 0.0f, 1500.0f, 700.0f);
        ml_vec3f_add(sp30, (f32*)((u8*)arg0 + 0x28));
        ml_vec3f_add(sp24, (f32*)((u8*)arg0 + 0x28));
        if (func_800EFED0(sp30, sp24, sp3C))
        {
            if (!arg0->unk64_20)
            {
                func_80800364_chtimetable(arg0, 0xD07, 1);
                arg0->unk64_20 = 1;
            }
        }
        else
        {
            arg0->unk64_20 = 0;
        }
        ml_vec3f_assign_value(sp30, 0.0f, 0.0f, -700.0f);
        ml_vec3f_assign_value(sp24, 500.0f, 1500.0f, 700.0f);
        ml_vec3f_add(sp30, (f32*)((u8*)arg0 + 0x18));
        ml_vec3f_add(sp24, (f32*)((u8*)arg0 + 0x18));
        if (func_800EFED0(sp30, sp24, sp3C))
        {
            if (!arg0->unk64_19)
            {
                func_80800364_chtimetable(arg0, 0xD07, 1);
                arg0->unk64_19 = 1;
            }
        }
        else
        {
            arg0->unk64_19 = 0;
        }
    }
    if (arg0->unk70_10 == 1 && _subaddiedialog_entrypoint_5(arg0->position, 0xFA, 0x3C, 0))
    {
        func_80800364_chtimetable(arg0, 0, 9);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/timetable/func_808005B8_chtimetable.s")
#else
// NONMATCHING: arg0 kept in a2 (original a3), early sw a0, bne+nop instead of bnel, jump table label
typedef struct {
    s16 unk0;
    s16 unk2;
} TimetableArg2;

extern u8 D_808007BC_chtimetable[];
s32 func_808005B8_chtimetable(Actor* arg0, s32 arg1, TimetableArg2 arg2)
{
    switch (arg1)
    {
        case 0x2E:
            arg0->unk74_30 = 0;
            switch (arg2.unk0)
            {
                case 0xD06:
                    if (arg2.unk2 == 1)
                    {
                        func_8080025C_chtimetable((s32)arg0, func_80800308_chtimetable(), map_getCurrent());
                    }
                    return 1;
                case 0xCF5:
                case 0xCF6:
                case 0xCF7:
                case 0xCF8:
                case 0xCF9:
                case 0xCFA:
                case 0xCFB:
                    if (func_8080016C_chtimetable((s32)arg0, func_80800308_chtimetable(), map_getCurrent()))
                    {
                        func_80800364_chtimetable(arg0, 0xD06, 0x48);
                        return 1;
                    }
                case 0xCF4:
                    func_800C0850();
                    return 1;
            }
            break;
        case 0x52:
            _gcdialogcamera_entrypoint_3((f32*)D_808007BC_chtimetable, arg0->scale);
            return 1;
        default:
            return 0;
    }
    return 1;
}
#endif

extern ActorData D_808007CC_chtimetable;
ActorData* chtimetable_entrypoint_0()
{
    return &D_808007CC_chtimetable;
}
