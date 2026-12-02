#include "common.h"
#include "vector.h"

extern Vector* D_80127EF4;

extern s32 B_80800160_sufade[];

void func_800B99CC(s32, s32, s32*);

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/fade/sufade_entrypoint_0.s")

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
