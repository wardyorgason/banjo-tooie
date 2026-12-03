#include "common.h"

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mumbo/healspell/func_80800000_chmumbohealspell.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mumbo/healspell/func_80800074_chmumbohealspell.s")

void _capod_entrypoint_14(void);
void func_80103110(Actor*, u32);
void func_80800450_chmumbohealspell(Actor*, s32);

s32 func_808003A8_chmumbohealspell(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
        case 0x4B:
            func_80800450_chmumbohealspell(arg0, 2);
            func_80103110(arg0, 1);
            return 1;
        case 0xB:
            if (arg2 == 0x10) {
                _capod_entrypoint_14();
                func_80800450_chmumbohealspell(arg0, 7);
                return 4;
            }
            return 3;
        case 0x49:
            if (arg2 == 0x71) {
                func_80800450_chmumbohealspell(arg0, 9);
                return 1;
            }
            return 0;
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mumbo/healspell/func_80800450_chmumbohealspell.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mumbo/healspell/func_80800740_chmumbohealspell.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mumbo/healspell/func_80800800_chmumbohealspell.s")

extern ActorData D_80800900_chmumbohealspell;
ActorData* chmumbohealspell_entrypoint_0()
{
    return &D_80800900_chmumbohealspell;
}
