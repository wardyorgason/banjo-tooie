#include "core2/1EBE020.h"

extern s32 D_8012D560[];
extern void* D_8012D570;
extern u8 D_801275E0;

typedef struct {
    void *unk0;
    u8 pad4[0x24];
    void *unk28;
    u8 pad2C[8];
    void *unk34;
    u8 pad38[2];
    s16 unk3A;
} Struct8012D560;

extern Struct8012D560 *D_8012D564;
extern Struct8012D560 *D_8012D568;
extern Struct8012D560 *D_8012D56C;

s32 func_800E4730(arg0)
    s32 arg0;
{
    if (D_8012D560[0] && ((Struct8012D560 *)D_8012D560[0])->unk3A == arg0) {
        return 0;
    }
    if (D_8012D564 && D_8012D564->unk3A == arg0) {
        return 1;
    }
    if (D_8012D568 && D_8012D568->unk3A == arg0) {
        return 2;
    }
    if (D_8012D56C && D_8012D56C->unk3A == arg0) {
        return 3;
    }
    return -1;
}

s32 func_800E47CC(void)
{
    if (D_8012D560[0] == 0) {
        return 0;
    }
    if (((Struct8012D560 *)D_8012D560[0])->unk3A == -1) {
        return 0;
    }
    if (D_8012D564 == NULL) {
        return 1;
    }
    if (D_8012D564->unk3A == -1) {
        return 1;
    }
    if (D_8012D568 == NULL) {
        return 2;
    }
    if (D_8012D568->unk3A == -1) {
        return 2;
    }
    if (D_8012D56C == NULL) {
        return 3;
    }
    if (D_8012D56C->unk3A == -1) {
        return 3;
    }
    return -1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EBE020/func_800E488C.s")

s32 func_800E4AF0(void)
{
    if (func_800E4730() < 0)
    {
        return 0;
    }
    return 1;
}

void func_800E4B1C(s32 arg0)
{
#define P (((Struct8012D560 **)D_8012D560)[arg0])
    if (P) {
        if (P->unk34) {
            heap_free(P->unk34);
        }
        if (P->unk0) {
            heap_free(P->unk0);
        }
        if (P->unk28) {
            heap_free(P->unk28);
        }
        heap_free(P);
        P = NULL;
    }
#undef P
}

s32 func_800E4BB8(void)
{
    s32 temp_v0;

    temp_v0 = func_800E4730();
    if (temp_v0 < 0)
    {
        return 0;
    }
    func_800E4B1C(temp_v0);
    return 1;
}

s32 func_800E488C(s32);

s32 func_800E4BF4(s32 arg0)
{
    s32 idx;
    s32 ret;

    idx = func_800E4730();
    if (idx == -1) {
        return 0;
    }
    while (!func_800E488C(arg0)) {
    }
    ret = *(s32 *)(D_8012D560[idx] + 0x34);
    heap_free((void *)D_8012D560[idx]);
    D_8012D560[idx] = 0;
    return ret;
}

void func_800E4C7C(void)
{
    s32 index;
    s32 var_s0;

    var_s0 = &D_8012D560;
    for (index = 0; index < 4; index++)
    {
        var_s0 = D_8012D560[index];
        if (var_s0 != NULL)
        {
            D_8012D560[index] = defrag(var_s0);
        }
    }
    D_8012D570 = defrag(D_8012D570);
}

void func_800E4CE8(void)
{
    s32 var_s0;
    for (var_s0 = 0; var_s0 < 4; var_s0++)
    {
        func_800E4B1C(var_s0);
    }
}

typedef struct {
    u8 *unk0;
    s32 unk4;
    u8 *unk8;
    u32 unkC;
    u32 unk10;
    u32 unk14;
    u8 pad18[0x18];
    u32 unk30;
    u8 pad34[5];
    u8 unk39;
} Struct800E4D28;

void func_8001311C(void *arg0, u32 arg1);

u32 func_800E4D28(Struct800E4D28 *arg0)
{
    u32 b;
    u32 k;
    u32 ret;

    b = arg0->unkC;
    k = arg0->unk10;
    while (k < 1) {
        if (arg0->unk4 >= 0x1800) {
            arg0->unk4 = 0;
            func_8001311C(arg0->unk0, arg0->unk30);
            arg0->unk30 += 0x1800;
        }
        b |= arg0->unk0[arg0->unk4++] << k;
        k += 8;
    }
    arg0->unk39 = b & 1;
    b >>= 1;
    k -= 1;
    while (k < 2) {
        if (arg0->unk4 >= 0x1800) {
            arg0->unk4 = 0;
            func_8001311C(arg0->unk0, arg0->unk30);
            arg0->unk30 += 0x1800;
        }
        b |= arg0->unk0[arg0->unk4++] << k;
        k += 8;
    }
    ret = b & 3;
    b >>= 2;
    k -= 2;
    arg0->unkC = b;
    arg0->unk10 = k;
    return ret;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EBE020/func_800E4E54.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EBE020/func_800E5390.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EBE020/func_800E589C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EBE020/func_800E5EC0.s")

extern u16 D_80123204[];
extern u16 D_80123244[];
extern u16 D_80123264[];
extern u16 D_801232A0[];

s32 func_800E589C(s32 *, s32, s32, u16 *, u16 *, void **, s32 *, Struct800E4D28 *);
s32 func_800E5390(Struct800E4D28 *);

s32 func_800E659C(Struct800E4D28 *arg0)
{
    s32 i;
    void *tl;
    void *td;
    s32 bl;
    s32 bd;
    s32 l[288];

    for (i = 0; i < 144; i++) {
        l[i] = 8;
    }
    for (; i < 256; i++) {
        l[i] = 9;
    }
    for (; i < 280; i++) {
        l[i] = 7;
    }
    for (; i < 288; i++) {
        l[i] = 8;
    }
    bl = 7;
    func_800E589C(l, 288, 257, D_80123204, D_80123244, &tl, &bl, arg0);
    for (i = 0; i < 30; i++) {
        l[i] = 5;
    }
    bd = 5;
    func_800E589C(l, 30, 0, D_80123264, D_801232A0, &td, &bd, arg0);
    ((s32 *)arg0)[8] = bl;
    ((s32 *)arg0)[9] = bd;
    ((void **)arg0)[6] = tl;
    ((void **)arg0)[7] = td;
    func_800E5390(arg0);
    return 0;
}

#define NEEDBITS_800E6728(n)     while (k < (n)) {         if (arg0->unk4 >= 0x1800) {             arg0->unk4 = 0;             func_8001311C(arg0->unk0, arg0->unk30);             arg0->unk30 += 0x1800;         }         b |= arg0->unk0[arg0->unk4++] << k;         k += 8;     }

s32 func_800E6728(Struct800E4D28 *arg0)
{
    u32 b;
    u32 k;
    u32 w;
    u32 n;
    u8 *slide;

    slide = arg0->unk8;
    k = arg0->unk10;
    b = arg0->unkC;
    w = arg0->unk14;
    n = k & 7;
    b >>= n;
    k -= n;
    NEEDBITS_800E6728(16);
    n = b & 0xFFFF;
    b >>= 16;
    k -= 16;
    NEEDBITS_800E6728(16);
    b >>= 16;
    k -= 16;
    while (n--) {
        NEEDBITS_800E6728(8);
        slide[w++] = b;
        b >>= 8;
        k -= 8;
    }
    arg0->unk14 = w;
    arg0->unkC = b;
    arg0->unk10 = k;
    return 0;
}

void func_800E692C(void) {
    D_8012D570 = heap_alloc(0x40);
}
s32 func_800D5A6C(s32);
void rom_read_word(u32, void *);
void func_800D5FDC(s32);
s32 func_800D5950(s32);
void func_80117248(s32, s32, void *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EBE020/func_800E6950.s")
#else
// NONMATCHING: size spilled to the stack where the original keeps it in s1
void *func_800E6950(s32 arg0, s32 arg1, void *arg2)
{
    void *dest;
    s32 addr;
    register s32 size;
    u32 word;

    addr = func_800D5A6C(arg0);
    rom_read_word(addr, &word);
    size = word = (word >> 16) << 4;
    func_800D5FDC(size);
    if (arg2 == NULL) {
        dest = heap_alloc_sided(size, arg1);
        if (dest == NULL) {
            return NULL;
        }
    } else {
        dest = arg2;
    }
    func_80117248(addr, func_800D5950(arg0), dest);
    osWritebackDCache(dest, size);
    return dest;
}
#endif

s32 func_800E6A00(void) {
    return D_801275E0;
}