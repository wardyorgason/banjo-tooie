#include "common.h"

s32 _chjinjo_entrypoint_2(s32);
extern u8 D_80800488_chjinjovillagecamera1[];
void _glcutDll_entrypoint_17();
extern void func_80101FDC(Actor*, u32);
void _chjinjo_entrypoint_1(s32, s32);
extern s32 timer_reachedZero(f32*);

void func_80800000_chjinjovillagecamera1(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 0x1522:
        _glcutDll_entrypoint_17();
        break;
    case 0x1523:
    case 0x1524:
    case 0x1565:
        func_80101FDC(arg0, 2);
        arg0->unk58 = 1.5f;
        break;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jinjovillagecamera1/func_80800078_chjinjovillagecamera1.s")

void func_808002BC_chjinjovillagecamera1(s32 arg0)
{
    s32 idx = _chjinjo_entrypoint_2(-1);

    if (idx == -1) {
        return;
    }
    func_800BF744(9, 0);
    func_800BF744(D_80800488_chjinjovillagecamera1[idx], 1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jinjovillagecamera1/func_80800310_chjinjovillagecamera1.s")

void func_808003C0_chjinjovillagecamera1(Actor* arg0)
{
    switch (arg0->unk70_10) {
    case 2:
        if (timer_reachedZero(&arg0->unk58)) {
            _chjinjo_entrypoint_1(_chjinjo_entrypoint_2(-1), 0);
            func_80101FDC(arg0, 3);
            arg0->unk58 = 2.5f;
        }
        break;
    case 3:
        if (timer_reachedZero(&arg0->unk58)) {
            _glcutDll_entrypoint_17();
        }
        break;
    }
}

extern ActorData D_80800494_chjinjovillagecamera1;
ActorData* chjinjovillagecamera1_entrypoint_0()
{
    return &D_80800494_chjinjovillagecamera1;
}
