#include "ch/conga.h"

extern ActorData D_808006A0_chconga;
extern u32 D_80800714_chconga;
extern u32 D_80800724_chconga;
ActorData* chconga_entrypoint_0()
{
    return &D_808006A0_chconga;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/conga/func_8080000C_chconga.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/conga/func_80800118_chconga.s")

void func_80800280_chconga(Actor* arg0) 
{
    _suexpression_entrypoint_8(arg0, 1);
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/conga/func_808002A0_chconga.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/conga/func_80800374_chconga.s")

s32 func_80800478_chconga(Actor* arg0, s32 arg1, s16 arg2)
{
    switch (arg1) {
    case 0x10B0:
    case 0x10B1:
        return inventory_getValue(0x4D);
    }
    return 0;
}

s32 func_808004BC_chconga(Actor* arg0, s32 arg1)
{
    s32 ret;

    if (ability_getValue(0x1B) && ability_getValue(0x2D)) {
        ret = arg1;
    } else if (ability_getValue(0x1B)) {
        ret = 0x1112;
    } else {
        ret = (ability_getValue(0x2D) != 0) ? 0x10FF : 0x1113;
    }
    return ret;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/conga/func_80800538_chconga.s")

void func_80800618_chconga(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, (u32 *)&D_80800714_chconga, (u32 *)&D_80800724_chconga);
}
