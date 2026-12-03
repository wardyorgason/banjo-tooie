#include "core1/1E32FE0.h"

typedef struct
{
    void* unk0;
    s32 unk4;
} UNKD_8007BF10;

extern UNKD_8007BF10 D_8007BF10[];
extern s32 D_8007C6E0;

void func_8001B4B0(void)
{
    s32 index;

    for (index = 1; index < 0xFA; index++)
    {
        D_8007BF10[index].unk0 = 0;
    }
}

void func_8001B4E8(void) {
    s32 index;

    for (index = 1; index < 0xFA; index++) {
        if (D_8007BF10[index].unk0 != NULL) {
        }
    }
}

void func_8001B50C(void)
{
    D_8007C6E0 = 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E32FE0/func_8001B518.s")
#else
// NONMATCHING: register allocation and delay-slot filling (reload of the slot in the jal delay slot, temp reuse on entry)
extern s32 D_8007C6E4;
extern void func_800E0040(void *);
extern void func_800E0AC0(void *);

void func_8001B518(s32 arg0)
{
    s32 i;
    s32 limit;
    s32 v;
    void *ptr;
    void *newp;
    UNKD_8007BF10 *list;

    if (D_8007C6E0 != 0 && arg0 == 0)
    {
        return;
    }

    D_8007C6E0 = 1;
    limit = arg0 ? 0xFA : 0x14;
    i = 1;

    if (limit < 2)
    {
        return;
    }

    do
    {
        v = D_8007C6E4 + 1;
        D_8007C6E4 = v;
        if (v >= 0xFA)
        {
            D_8007C6E4 = 0;
            v = 0;
        }

        ptr = D_8007BF10[v].unk0;
        if (ptr != NULL)
        {
            newp = defrag(ptr);
            list = &D_8007BF10[D_8007C6E4];
            list->unk0 = newp;
            if (newp != ptr)
            {
                switch (list->unk4)
                {
                case 0:
                    break;
                case 1:
                    func_800E0040(newp);
                    break;
                case 3:
                    func_800E0AC0(newp);
                    break;
                case 5:
                    vector_update_pointers(newp);
                    break;
                }
            }
        }
        i++;
    } while (i != limit);
}
#endif

s16 func_8001B668(s32 arg0, s32 arg1)
{
    s32 index = 1;
    while (D_8007BF10[index].unk0 != 0)
    {
        index++;
    }
    if (index < 0xFA)
    {
        D_8007BF10[index].unk0 = heap_alloc_sided(arg1, 2);
        D_8007BF10[index].unk4 = arg0;
        func_8001B3A0(D_8007BF10[index].unk0);
        return index;
    }
    return 0;
}

void func_8001B710(s16 arg0, s32 arg1)
{
    D_8007BF10[arg0].unk0 = heap_realloc(D_8007BF10[arg0].unk0, arg1);
}

void func_8001B754(s16 arg0)
{
    heap_free(D_8007BF10[arg0].unk0);
    D_8007BF10[arg0].unk0 = NULL;
}

void* func_8001B798(s16 arg0)
{
    return D_8007BF10[arg0].unk0;
}

void func_8001B7B8(s16 arg0) 
{
    heap_get_allocation_size(D_8007BF10[arg0].unk0);
}

void func_8001B7F0(s16 arg0, u8 arg1, s32 arg2)
{
    rare_memset(D_8007BF10[arg0].unk0, arg1, arg2);
}