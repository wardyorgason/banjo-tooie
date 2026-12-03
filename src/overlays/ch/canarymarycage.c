#include "common.h"

extern int func_800DB9B0(void);
extern s32 flag_getValue(s32);
extern void flag_setValueTrue(s32);
extern void flag_setValue(s32, s32);
extern void* actor_getAdditionalMem(Actor*, u32);
extern s32 _glcutDll_entrypoint_20(void);
extern void _subaddielink_entrypoint_0(s32*);
extern void func_80800000_chcanarymarycage(Actor*, s32);

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/canarymarycage/func_80800000_chcanarymarycage.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/canarymarycage/func_8080018C_chcanarymarycage.s")

void func_80800284_chcanarymarycage(Actor* arg0)
{
    void* sp1C;

    sp1C = actor_getAdditionalMem(arg0, 0);
    if (flag_getValue(0x66) != 0 || _glcutDll_entrypoint_20() != 0)
    {
        func_80800000_chcanarymarycage(arg0, 4);
    }
    _subaddielink_entrypoint_0(sp1C);
}

void func_808002E0_chcanarymarycage(u8 arg0)
{
    if (func_800DB9B0() == 0 && flag_getValue(1) != 0 && flag_getValue(0x507) == 0)
    {
        flag_setValueTrue(0x66);
        flag_setValueTrue(0x507);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/canarymarycage/func_80800338_chcanarymarycage.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/canarymarycage/func_80800410_chcanarymarycage.s")

extern ActorData D_80800674_chcanarymarycage;
ActorData* chcanarymarycage_entrypoint_0()
{
    return &D_80800674_chcanarymarycage;
}
