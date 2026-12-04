#include "common.h"

/* ---- prototypes and structs for this unit ---- */

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
} Unk1EE8B70Entry;

typedef struct {
    s16 ob[3];
    u16 flag;
    s16 tc[2];
    u8 cn[4];
} Unk1EE8B70Vtx;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 unk6;
    u8 unk7;
    u8 unk8;
    u8 pad9;
} Unk1EE8B70Vert;

typedef struct {
    void *unk0;
    s32 unk4;
    u8 *unk8;
    u8 *unkC;
} Unk1EE8B70Hdr;

extern Unk1EE8B70Hdr D_80137240;
extern Unk1EE8B70Entry D_80137250[];

Unk1EE8B70Entry *func_8010F280(s32);
void func_8010F384(s32, s32, s32);
void func_8010F68C(s32, s32);
void func_8010F950(s32, s32, s32, s32);
s32 func_800DF8B4(s32 *);
s32 func_800DF8BC(s32 *);
f32 func_800DF8C4(f32 *);
void func_800DF900(void *);
void func_800B237C(s32, f32 *, f32 *);
s32 func_800B2344(s32);
void func_80019224(f32 *, f32 *);
void func_800193C4(f32 *, f32 *);
s32 func_800C8760(s32, s32);
s32 func_800C878C(s32, s32, s32);
void func_800C8800(s32, f32 *);
void func_800C883C(s32, f32 *);
void func_800C8900(s32, s32 *);
void ml_vec3i_copy(s32 *, s32 *);
void mlMtxPop(void);
f32 sqrtf(f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE8B70/func_8010F280.s")
#else
// NONMATCHING: register roles swapped, multu hoisted above the div guards, end+1 folded
Unk1EE8B70Entry *func_8010F280(s32 arg0)
{
    Unk1EE8B70Entry *cur;
    Unk1EE8B70Entry *end;
    Unk1EE8B70Entry *start;
    s32 size;
    s32 n;
    u32 *dst;
    u32 *src;

    size = sizeof(Unk1EE8B70Entry);
    end = (Unk1EE8B70Entry *)D_80137240.unk8;
    start = D_80137250;
    for (cur = start; cur < end; cur++)
    {
        if (arg0 > cur->unk24)
        {
            break;
        }
    }
    if (cur == end)
    {
        if (end < (Unk1EE8B70Entry *)D_80137240.unkC)
        {
            D_80137240.unk8 = (u8 *)(end + 1);
            return cur;
        }
        return NULL;
    }
    if (end == (Unk1EE8B70Entry *)D_80137240.unkC)
    {
        end--;
        D_80137240.unk8 = (u8 *)end;
    }
    dst = (u32 *)(end + 1);
    src = (u32 *)end;
    n = (((u8 *)end - (u8 *)cur) / size) * size;
    dst--;
    src--;
    while (n > 0)
    {
        n -= 4;
        *dst-- = *src--;
    }
    D_80137240.unk8 = (u8 *)(end + 1);
    return cur;
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE8B70/func_8010F384.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE8B70/func_8010F68C.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE8B70/func_8010F950.s")
#else
// NONMATCHING: store of func_800DF8B4 result scheduled before the func_800DF8BC call (sp+0x1C vs sp+0x18)
void func_8010F950(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    s32 sp18;

    D_80137240.unk0 = (void *)arg0;
    D_80137240.unk8 = (u8 *)D_80137250;
    func_8010F384(arg0, arg1, arg3);
    sp18 = func_800DF8B4((s32 *)D_80137240.unk0);
    func_8010F68C(sp18, func_800DF8BC((s32 *)D_80137240.unk0));
}
#endif
