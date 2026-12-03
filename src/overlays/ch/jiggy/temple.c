#include "common.h"

extern ActorData D_808008C8_chjiggytemple;
ActorData* chjiggytemple_entrypoint_0()
{
    return &D_808008C8_chjiggytemple;
}
extern s32 _subaddiedialog_entrypoint_7(Actor*, f32*, s32*);
extern s32 D_80800910_chjiggytemple;

void func_8080000C_chjiggytemple(Actor* arg0)
{
    _subaddiedialog_entrypoint_7(arg0, arg0->position, &D_80800910_chjiggytemple);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/temple/func_80800034_chjiggytemple.s")

void func_808000A8_chjiggytemple(s32 arg0) 
{
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/temple/func_808000B0_chjiggytemple.s")

extern ActorData D_8080092C_chjiggytemple;
ActorData* chjiggytemple_entrypoint_1()
{
    return &D_8080092C_chjiggytemple;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/temple/func_80800320_chjiggytemple.s")

extern void _chdoor_entrypoint_1(Actor*, s32, s32);

void func_80800438_chjiggytemple(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 7)
    {
        _chdoor_entrypoint_1(arg0, arg1, arg2);
        return;
    }
    _chdoor_entrypoint_1(arg0, arg1, arg2);
}

extern ActorData D_80800974_chjiggytemple;
ActorData* chjiggytemple_entrypoint_2()
{
    return &D_80800974_chjiggytemple;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/temple/func_8080047C_chjiggytemple.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/temple/func_808004D8_chjiggytemple.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/temple/func_80800688_chjiggytemple.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/temple/func_80800784_chjiggytemple.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/temple/func_808007F4_chjiggytemple.s")
