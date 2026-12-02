#include "common.h"

extern void (*D_80800230_glglobaldata[2])(s32 *, s32 *);

void glglobaldata_entrypoint_0(void)
{
    s32 total;
    s32 i;
    s32 size;
    s32 sp38;

    total = 1;
    for (i = 0; i < 2; i++) {
        D_80800230_glglobaldata[i](&size, &sp38);
        total += size;
    }
}

s32 glglobaldata_entrypoint_1(u8 *arg0)
{
    return arg0[0] == 8;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/obaldata/glglobaldata_entrypoint_2.s")

void func_80800124_glglobaldata(u8 *arg0, s32 *arg1)
{
    arg0[*arg1] = 8;
    (*arg1)++;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/obaldata/glglobaldata_entrypoint_3.s")

void glglobaldata_entrypoint_4(u8 *arg0)
{
    s32 i;

    for (i = 0; i < 0x80; i++) {
        arg0[i] = 0;
    }
}
