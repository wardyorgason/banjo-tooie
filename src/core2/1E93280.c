#include "common.h"

extern void func_800D2CC4();
extern s8 D_8011A6E0;

void func_800B9990(GraphicsBuffers *arg0) {
    Gfx *temp_v1;

    temp_v1 = arg0->gfx;
    arg0->gfx++;
    temp_v1->words.w0 = 0xDE000000; temp_v1->words.w1 = (u32)(&D_8011A6E0 - 0x80000000);
    func_800D2CC4();
}

extern void func_800E7FCC(s32 *);
extern void func_800B9A24(Gfx **, s32, s32 *, s32, s32, s32, s32);

void func_800B99CC(s32 arg0, s32 arg1, s32 arg2) {
    s32 sp28[4];

    func_800E7FCC(sp28);
    func_800B9A24(arg0, arg1, arg2, sp28[0], sp28[1], sp28[2], sp28[3]);
}

void func_800B9A24(Gfx **arg0, s32 arg1, s32 *arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    gSPDisplayList((*arg0)++, OS_K0_TO_PHYSICAL(&D_8011A6E0));
    gDPSetFogColor((*arg0)++, arg2[0], arg2[1], arg2[2], arg1);
    gSPTextureRectangle((*arg0)++, arg3 * 4, arg4 * 4, (arg3 + arg5) * 4, (arg4 + arg6) * 4, 0, 0, 0, 0x100, 0x100);
    func_800D2CC4();
}
