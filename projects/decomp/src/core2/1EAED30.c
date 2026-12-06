#include "common.h"
#include "AssetStructs.h"
#include "core1/heap.h"

#include "vector.h"

extern s32 D_8012B7E8;

typedef struct {
    u32 unk0_6 : 26;
    u32 unk0_4 : 2;
    u32 unk0_0 : 4;
} Struct_8012B440;

extern u32 D_8011B900;
extern Struct_8012B440 D_8012B440;
extern Struct_8012B440 D_8012B444;
extern u32 D_8012B448;
extern u8 D_8012B658[];
extern s16 D_8012B6E0[];
extern u8 D_8012B7E4;
extern u8 D_8012B7E5;
extern u8 D_8012B7E6;
extern Vector *D_8012B7F0[2];
extern u8 assets_ROM_START[];

void rom_read_word(u32, void *);
void rom_dma_read(void *, u32, s32);
void *defrag(void *);

typedef struct {
    s32 count;
    s32 unk4;
} Struct_800D55DC;

extern void *D_8012B450[];
void func_8001A2B0(void);
void func_800E4CE8(void);
void func_800D55A0(void);
void func_800D55DC();
s32 func_800D56C4();
void func_800D5688(void);
void *func_800E6950(s32, s32, void *);
s32 func_800E4AF0(s32);
s32 func_800E4BF4(s32);
s32 _gldbDll_entrypoint_0(s32, s32 *);

void func_800D5440(arg0)
    s32 arg0;
{
    Struct_800D55DC *new;
    Struct_800D55DC *end;
    Struct_800D55DC *p;

    end = vector_end(D_8012B7F0[0]);
    for (p = vector_begin(D_8012B7F0[0]); p < end && arg0 != p->unk4; p++)
    {
    }
    if (p < end)
    {
        p->count++;
    }
    else
    {
        new = vector_push_back(&D_8012B7F0[0]);
        new->count = 1;
        new->unk4 = arg0;
    }
}

s32 func_800D54F0(arg0)
    s32 arg0;
{
    s32 i;
    Struct_800D55DC *end;
    Struct_800D55DC *p;

    for (i = 0; i < 2; i++)
    {
        end = vector_end(D_8012B7F0[i]);
        for (p = vector_begin(D_8012B7F0[i]); p < end && arg0 != p->unk4; p++)
        {
        }
        if (p < end)
        {
            return 1;
        }
    }
    return 0;
}

void func_800D55A0(void)
{
    D_8012B7F0[0] = vector_new(8, 0x10);
    D_8012B7F0[1] = vector_new(8, 0x10);
}

void func_800D55DC(void)
{
    Vector *tmp;
    Struct_800D55DC *end;
    Struct_800D55DC *p;
    s32 j;

    tmp = D_8012B7F0[0];
    D_8012B7F0[0] = D_8012B7F0[1];
    D_8012B7F0[1] = tmp;
    end = vector_end(D_8012B7F0[0]);
    for (p = vector_begin(D_8012B7F0[0]); p < end; p++)
    {
        for (j = 0; j < p->count; j++)
        {
            func_800D56C4(p->unk4);
        }
    }
    vector_clear(D_8012B7F0[0]);
}

void func_800D5688(void)
{
    D_8012B7F0[0] = vector_defrag(D_8012B7F0[0]);
    D_8012B7F0[1] = vector_defrag(D_8012B7F0[1]);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAED30/func_800D56C4.s")
#else
// NONMATCHING: register choice throughout, spill slots of the two temps (0x18/0x1C vs 0x1C/0x20),
// the original's extra `andi ...,0xff` intermediate, and slightly different scheduling.
s32 func_800D56C4(void *arg0)
{
    s32 i;

    if (arg0 != NULL)
    {
        for (i = 0; i < D_8012B7E4 && arg0 != D_8012B450[i]; i++)
        {
        }
        if (i == D_8012B7E4)
        {
            return 2;
        }
        D_8012B7E5 = i;
        if (D_8012B658[i] == 1)
        {
            heap_free(arg0);
            D_8012B7E4 = D_8012B7E4 - 1;
            D_8012B658[i] = D_8012B658[D_8012B7E4];
            D_8012B450[i] = D_8012B450[D_8012B7E4];
            D_8012B6E0[i] = D_8012B6E0[D_8012B7E4];
            return 0;
        }
        D_8012B658[i] = D_8012B658[i] - 1;
        return 1;
    }
    return 3;
}
#endif

void *func_800D5804(void *arg0, s32 arg1)
{
    s32 i;
    void *ret;

    for (i = 0; i < D_8012B7E4 && arg0 != D_8012B450[i]; i++)
    {
    }
    if (i == D_8012B7E4)
    {
        return arg0;
    }
    ret = defrag(arg0);
    if (ret != arg0)
    {
        D_8012B450[i] = ret;
    }
    return ret;
}

void func_800D58AC()
{
    func_800D5688();
}

void func_800D58CC(void)
{
    func_8001A2B0();
    func_800D55DC();
    func_800D55DC();
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAED30/func_800D58FC.s")
#else
// NONMATCHING: only register numbering differs ($t6 and $t7 swapped between the load of D_8011B900 and the a0*4 shift)
s32 func_800D58FC(s32 arg0)
{
    rom_read_word(D_8011B900 + arg0 * 4, &D_8012B440);
    return D_8012B440.unk0_0;
}
#endif

s32 func_800D593C() 
{
    return 0x3666;
}

s32 func_800D5944()
{
    return D_8012B7E8;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAED30/func_800D5950.s")
#else
// NONMATCHING: only the stack slot of the spilled arg0*4 temp differs (0x18(sp) vs 0x1C(sp))
s32 func_800D5950(s32 arg0)
{
    u32 offset = arg0 * 4;

    rom_read_word(D_8011B900 + offset, &D_8012B440);
    rom_read_word(D_8011B900 + offset + 4, &D_8012B444);
    return (*(u32 *)&D_8012B444 >> 6) - (*(u32 *)&D_8012B440 >> 6);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAED30/func_800D59C0.s")
#else
// NONMATCHING: only register numbering differs ($t6 and $t7 swapped between the load of D_8011B900 and the a0*4 shift)
s32 func_800D59C0(s32 arg0)
{
    rom_read_word(D_8011B900 + arg0 * 4, &D_8012B440);
    return D_8012B440.unk0_4 & 1;
}
#endif

s32 func_800D5A04(s32 arg0)
{
    s32 i;

    for (i = 0; i < D_8012B7E4 && arg0 != D_8012B6E0[i]; i++)
    {
    }
    if (i < D_8012B7E4)
    {
        return 1;
    }
    return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAED30/func_800D5A6C.s")
#else
// NONMATCHING: only register numbering differs ($t6/$t7 swapped, and t8/t9/t0 rotated)
s32 func_800D5A6C(s32 arg0)
{
    rom_read_word(D_8011B900 + arg0 * 4, &D_8012B440);
    return D_8012B448 + (*(u32 *)&D_8012B440 >> 6);
}
#endif

s32 func_800D5AB4(s32 arg0)
{
    s32 i;

    for (i = 0; i < D_8012B7E4 && arg0 != D_8012B6E0[i]; i++)
    {
    }
    D_8012B7E5 = i;
    if (i == 0x82)
    {
        return -1;
    }
    return i;
}

void func_800D5B24(void)
{
    D_8012B7E6 = 1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAED30/func_800D5B34.s")
#else
// NONMATCHING: register choice and spill slots (old 0x20 vs 0x2C, offset temp 0x1C vs 0x18,
// ret 0x24 vs 0x1C); the original re-materialises the D_8011B900 base with a fresh lui where
// mine reloads the spilled offset; one commutative addu operand order.
s32 func_800D5B34(s32 arg0)
{
    s32 old;
    s32 idx;
    s32 size;
    s32 n;
    void *ret;

    old = D_8012B7E6;
    D_8012B7E6 = 0;
    idx = func_800D5AB4(arg0);
    if (idx < 0)
    {
        return 0;
    }
    if (idx < D_8012B7E4)
    {
        D_8012B658[idx] = D_8012B658[idx] + 1;
        return (s32)D_8012B450[idx];
    }
    rom_read_word(D_8011B900 + arg0 * 4, &D_8012B440);
    if ((*(u32 *)&D_8012B440 & 0xF) == 0 && old == 0)
    {
        old = 2;
    }
    if (func_800E4AF0(arg0) != 0)
    {
        ret = func_800E4BF4(arg0);
    }
    else if ((*(u32 *)&D_8012B440 & 0xF) == 0xA)
    {
        ret = _gldbDll_entrypoint_0(arg0, &D_8012B7E8);
    }
    else if (D_8012B440.unk0_4 & 1)
    {
        ret = func_800E6950(arg0, old, NULL);
    }
    else
    {
        rom_read_word(D_8011B900 + arg0 * 4 + 4, &D_8012B444);
        rom_read_word(D_8011B900 + arg0 * 4, &D_8012B440);
        size = (*(u32 *)&D_8012B444 >> 6) - (*(u32 *)&D_8012B440 >> 6);
        D_8012B7E8 = size;
        if (size & 1)
        {
            size++;
        }
        ret = heap_alloc(size);
        rom_dma_read(ret, D_8012B448 + (*(u32 *)&D_8012B440 >> 6), size);
    }
    n = D_8012B7E4;
    D_8012B7E5 = n;
    D_8012B658[n] = 1;
    D_8012B450[n] = ret;
    D_8012B6E0[n] = arg0;
    D_8012B7E4 = n + 1;
    return (s32)ret;
}
#endif

void func_800D5D70(void)
{
    D_8012B7E6 = 0;
    func_800D55A0();
    D_8012B7E4 = 0;
    D_8012B448 = (u32)assets_ROM_START + 0xD9A4;
    func_800E4CE8();
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAED30/func_800D5DB8.s")
#else
// NONMATCHING: only the stack slot of the spilled arg0*4 temp differs (original 0x1C(sp), mine 0x18(sp))
s32 func_800D5DB8(s32 arg0)
{
    u32 offset = arg0 * 4;

    rom_read_word(D_8011B900 + offset, &D_8012B440);
    rom_read_word(D_8011B900 + offset + 4, &D_8012B444);
    return (*(u32 *)&D_8012B444 >> 6) - (*(u32 *)&D_8012B440 >> 6);
}
#endif

void func_800D5E28(s32 *arg0)
{
    func_800D5440(*arg0);
    *arg0 = 0;
}

void func_800D5E54()
{
    func_800D5440();
}

void func_800D5E74(void) 
{
    func_800D55DC();
}

void func_800D5E94()
{
    func_800D54F0();
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAED30/func_800D5EB4.s")
#else
// NONMATCHING: register choice, spill slot of the pad temp (0x1C vs 0x20), the arg2<r test
// written as beqz instead of bnez, and the original's extra tail branch (unreachable join).
s32 func_800D5EB4(s32 arg0, ModelBin *arg1, s32 arg2)
{
    s32 r;
    s32 pad;

    if (func_800D5AB4(arg0) < 0)
    {
        return 0;
    }
    rom_read_word(D_8011B900 + arg0 * 4, &D_8012B440);
    if (D_8012B440.unk0_4 & 1)
    {
        func_800E6950(arg0, 0, arg1);
        return D_8012B7E8;
    }
    rom_read_word(D_8011B900 + arg0 * 4 + 4, &D_8012B444);
    r = (*(u32 *)&D_8012B444 >> 6) - (*(u32 *)&D_8012B440 >> 6);
    if (r & 1)
    {
        r++;
    }
    pad = r;
    if (r & 0xF)
    {
        pad = (r - (r & 0xF)) + 0x10;
    }
    if (arg2 < r)
    {
        pad = 0;
    }
    else
    {
        rom_dma_read(arg1, D_8012B448 + (*(u32 *)&D_8012B440 >> 6), r);
    }
    return pad;
}
#endif

void func_800D5FDC(s32 arg0)
{
    D_8012B7E8 = arg0;
}

void *func_800D5FE8(s32 arg0)
{
    s32 i;

    for (i = 0; i < D_8012B7E4 && arg0 != D_8012B6E0[i]; i++)
    {
    }
    if (i >= D_8012B7E4)
    {
        return NULL;
    }
    return D_8012B450[i];
}
