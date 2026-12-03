#include "common.h"

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/toothyfish/func_80800000_chtoothyfish.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/toothyfish/func_808000E8_chtoothyfish.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/toothyfish/func_80800188_chtoothyfish.s")

extern void _subaddieskeleton_entrypoint_2(Unk80132ED0*, s32, f32*);
extern void _subaddieaudioquick_entrypoint_4(Actor*, f32*, u32*, u32*);
extern u32 D_8080178C_chtoothyfish[];
extern u32 D_8080179C_chtoothyfish[];
extern u32 D_80801858_chtoothyfish[];
extern u32 D_80801864_chtoothyfish[];

void func_808002DC_chtoothyfish(Actor* arg0)
{
    f32 sp1C[3];

    if (arg0->unk7C_12) {
        _subaddieskeleton_entrypoint_2(arg0->unk0, 0xA, sp1C);
        _subaddieaudioquick_entrypoint_4(arg0, sp1C, D_8080178C_chtoothyfish, D_80801858_chtoothyfish);
        _subaddieaudioquick_entrypoint_4(arg0, sp1C, D_8080179C_chtoothyfish, D_80801864_chtoothyfish);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/toothyfish/func_80800350_chtoothyfish.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/toothyfish/func_808003D4_chtoothyfish.s")

extern void func_808000E8_chtoothyfish(Actor*, s32);

void func_80800470_chtoothyfish(Actor* arg0)
{
    if (arg0->unk70_10 == 6) {
        func_808000E8_chtoothyfish(arg0, 5);
    }
}


#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/toothyfish/func_808004A4_chtoothyfish.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/toothyfish/func_80800908_chtoothyfish.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/toothyfish/func_8080096C_chtoothyfish.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/toothyfish/func_80800B68_chtoothyfish.s")

extern ActorData D_80801870_chtoothyfish;
ActorData* chtoothyfish_entrypoint_0()
{
    return &D_80801870_chtoothyfish;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/toothyfish/func_80800E04_chtoothyfish.s")

void func_80800EDC_chtoothyfish(s32 arg0) 
{
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/toothyfish/func_80800EE4_chtoothyfish.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/toothyfish/func_80800F6C_chtoothyfish.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/toothyfish/func_8080106C_chtoothyfish.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/toothyfish/func_80801588_chtoothyfish.s")

extern ActorData D_80801914_chtoothyfish;
ActorData* chtoothyfish_entrypoint_1()
{
    return &D_80801914_chtoothyfish;
}
