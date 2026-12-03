#include "common.h"
#include "core2/1ED4E30.h"

void func_800FC884(void);
void func_800FE89C(void);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} TStruct80800734;

extern TStruct80800734 D_80800734_cothemedll[];
s32 func_80800000_cothemedll();

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/co/themedll/func_80800000_cothemedll.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/co/themedll/cothemedll_entrypoint_0.s")

s32 cothemedll_entrypoint_1(void)
{
    return D_80800734_cothemedll[func_80800000_cothemedll()].unk0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/co/themedll/cothemedll_entrypoint_2.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/co/themedll/cothemedll_entrypoint_3.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/co/themedll/func_80800388_cothemedll.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/co/themedll/cothemedll_entrypoint_4.s")

void func_80800524_cothemedll(void* arg0, s32 arg1)
{
    if (arg1 != 0)
    {
        func_800FC884();
    }
    if (((s16*)arg0)[4] == -1)
    {
        return;
    }
    if (func_800FCCD4(((s16*)arg0)[4]) != 0)
    {
        return;
    }
    func_800FE89C();
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/co/themedll/cothemedll_entrypoint_5.s")
