#include "common.h"
#include "vector.h"

extern Vector* D_80127EF4;

extern s32 B_80800160_sufade[];

void func_800B99CC(s32, s32, s32*);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/fade/sufade_entrypoint_0.s")
#else
// NONMATCHING: D_80127EF4 address kept in a base register (lui+addiu a3, one extra addiu) instead of the original's separate lui/lw and lui+sw %lo folds; same loads/stores/calls
void sufade_entrypoint_0(s32 arg0, u32* arg1)
{
    u8* p;

    if (D_80127EF4 == NULL)
    {
        D_80127EF4 = vector_new(4, 1);
    }
    p = vector_push_back(&D_80127EF4);
    p[0] = arg1[0];
    p[1] = arg1[1];
    p[2] = arg1[2];
    p[3] = arg0;
}
#endif

void sufade_entrypoint_1(s32 arg0)
{
    u8* ptr;
    u8* end;

    ptr = vector_begin(D_80127EF4);
    end = vector_end(D_80127EF4);
    for (; ptr < end; ptr += 4)
    {
        B_80800160_sufade[0] = ptr[0];
        B_80800160_sufade[1] = ptr[1];
        B_80800160_sufade[2] = ptr[2];
        func_800B99CC(arg0, ptr[3], B_80800160_sufade);
    }
    vector_clear(D_80127EF4);
}

void sufade_entrypoint_2(void)
{
    if (D_80127EF4 != NULL)
    {
        vector_free(D_80127EF4);
        D_80127EF4 = NULL;
    }
}
