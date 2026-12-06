#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Struct_1EB9940;

typedef struct {
    s32 unk0;
} Struct_1EB9940_4;

typedef struct {
    u16 unk0_4 : 12;
    u16 unk0_0 : 4;
    s16 unk2;
} Struct_1EB9940_Entry;

f32 func_800E0414(Struct_1EB9940* arg0, f32 arg1);
f32 func_800E04C0(Struct_1EB9940_Entry* arg0, f32 arg1, s32 arg2);

void func_800E0050(Struct_1EB9940* arg0, f32 arg1, s32 arg2, f32* arg3)
{
    f32 t;
    Struct_1EB9940_Entry* entry;
    s32 i;
    s32 found;
    s32 type;

    t = func_800E0414(arg0, arg1);
    arg3[0] = arg3[1] = arg3[2] = 0.0f;
    arg3[6] = arg3[7] = arg3[8] = 0.0f;
    arg3[3] = arg3[4] = arg3[5] = 1.0f;
    found = 0;
    entry = (Struct_1EB9940_Entry*)(arg0 + 1);
    for (i = 0; i < arg0->unk4; i++)
    {
        type = entry->unk0_0;
        if (entry->unk0_4 != arg2)
        {
            if (found)
            {
                return;
            }
        }
        else
        {
            found = 1;
            if (type >= 9)
            {
                type -= 9;
            }
            arg3[type] = func_800E04C0(entry, t, 0);
        }
        entry = (Struct_1EB9940_Entry*)((u8*)entry + entry->unk2 * 4 + 4);
    }
}

void func_800E084C(s32 arg0, f32* arg1, s32 arg2);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EB9940/func_800E0170.s")
#else
// NONMATCHING: frame 0x98 vs 0xA8 and the local array at sp+0x70 vs sp+0x68; the original keeps three
// float temps (f18/f16/f14) when filling the array where IDO reuses one, and the loop's first two
// instructions are scheduled in a different order; registers otherwise differ only in scratch choice
void func_800E0170(Struct_1EB9940* arg0, f32 arg1, s32 arg2, s32 arg3)
{
    f32 t;
    f32 values[9];
    Struct_1EB9940_Entry* entry;
    s32 i;
    s32 range;
    s32 type;
    s32 last;

    t = func_800E0414(arg0, arg1);
    if (arg2 != 0)
    {
        range = arg0->unk2 - arg0->unk0;
    }
    else
    {
        range = 0;
    }
    last = 0;
    entry = (Struct_1EB9940_Entry*)(arg0 + 1);
    for (i = 0; i < arg0->unk4; i++)
    {
        if (entry->unk0_4 != last)
        {
            if (last != 0)
            {
                func_800E084C(arg3, values, last);
            }
            values[0] = values[1] = values[2] = 0.0f;
            values[3] = values[4] = values[5] = 1.0f;
            values[6] = values[7] = values[8] = 0.0f;
            last = entry->unk0_4;
        }
        type = entry->unk0_0;
        if (type >= 9)
        {
            type -= 9;
        }
        values[type] = func_800E04C0(entry, t, range);
        entry = (Struct_1EB9940_Entry*)((u8*)entry + entry->unk2 * 4 + 4);
    }
    func_800E084C(arg3, values, last);
}
#endif

void func_800E02F8(Struct_1EB9940* arg0, f32 arg1, s32 arg2, s32 arg3, s32 arg4, f32* arg5)
{
    f32 t;
    Struct_1EB9940_Entry* entry;
    s32 i;
    s32 n;
    s32 range;

    t = func_800E0414(arg0, arg1);
    n = 0;
    if (arg2)
    {
        range = arg0->unk2 - arg0->unk0;
    }
    else
    {
        range = 0;
    }
    entry = (Struct_1EB9940_Entry*)(arg0 + 1);
    for (i = 0; i < arg0->unk4; i++)
    {
        if ((entry->unk0_4 >= arg3) && (entry->unk0_4 <= arg4) && (entry->unk0_0 == 7))
        {
            arg5[n] = func_800E04C0(entry, t, range);
            n++;
        }
        entry = (Struct_1EB9940_Entry*)((u8*)entry + entry->unk2 * 4 + 4);
    }
}

f32 func_800E0414(Struct_1EB9940* arg0, f32 arg1)
{
    return arg0->unk0 + arg1 * (arg0->unk2 - arg0->unk0);
}

s32 func_800E0440(Struct_1EB9940* arg0)
{
    return arg0->unk2;
}

s32 func_800E0448(Struct_1EB9940* arg0)
{
    return arg0->unk0;
}

s32 func_800E0450(Struct_1EB9940* arg0)
{
    return arg0->unk2 - arg0->unk0 + 1;
}

s32 func_800E0464(Struct_1EB9940* arg0)
{
    return arg0->unk4;
}

f32 func_800E046C(Struct_1EB9940* arg0, s32 arg1)
{
    if (arg1 == arg0->unk2)
    {
        return 0.999999f;
    }
    return (f32)(arg1 - arg0->unk0) / (arg0->unk2 - arg0->unk0);
}

void func_800E04AC(Struct_1EB9940_4 arg0)
{
}
