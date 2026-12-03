#include "common.h"
#include "gl/cutDll.h"

typedef struct {
    /* 0x00 */ u8 pad0[3];
    /* 0x03 */ u8 unk3[2];
} CreditsState;

typedef struct {
    s16 unk0;
    u8 pad[6];
} CreditsTableEntry;

extern CreditsState D_8012760D;
extern CreditsTableEntry D_80801208_chcredits[];
extern CreditsTableEntry D_80801202_chcredits[];
extern CreditsTableEntry D_808012C0_chcredits[];
extern CreditsTableEntry D_808012BA_chcredits[];

s32 func_80800000_chcredits(s32 arg0)
{
    if (D_8012760D.unk3[1] == 2)
    {
        return D_808012C0_chcredits[arg0].unk0;
    }
    return D_80801208_chcredits[arg0].unk0;
}

s32 func_8080003C_chcredits(s32 arg0)
{
    if (D_8012760D.unk3[1] == 2)
    {
        return D_808012BA_chcredits[arg0].unk0;
    }
    return D_80801202_chcredits[arg0].unk0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/credits/func_80800078_chcredits.s")
#else
// NONMATCHING: base address folded as D_8012760D+3 in the original, plain symbol + 3 offset here
s32 func_80800078_chcredits(void)
{
    if (D_8012760D.unk3[1] == 2)
    {
        return D_8012760D.unk3[0] > 0x50;
    }
    return D_8012760D.unk3[0] > 0x15;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/credits/func_808000B4_chcredits.s")
#else
// NONMATCHING: base address folded as D_8012760D+3 in the original, plain symbol + 3 offset here
void func_808000B4_chcredits(u8 arg0)
{
    D_8012760D.unk3[0] = 0;
    D_8012760D.unk3[1] = arg0;
}
#endif

void func_808000C8_chcredits()
{
    _glcutDll_entrypoint_17();
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/credits/func_808000E8_chcredits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/credits/chcredits_entrypoint_0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/credits/chcredits_entrypoint_1.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/credits/func_808002A4_chcredits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/credits/func_80800300_chcredits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/credits/func_8080038C_chcredits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/credits/func_808003E8_chcredits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/credits/func_80800464_chcredits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/credits/func_80800710_chcredits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/credits/func_80800800_chcredits.s")

void func_80800BCC_chcredits(s32 arg0) 
{
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/credits/func_80800BD4_chcredits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/credits/func_80800C84_chcredits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/credits/func_80800E4C_chcredits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/credits/func_80800F50_chcredits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/credits/func_80801108_chcredits.s")

extern ActorData D_8080159C_chcredits;
ActorData* chcredits_entrypoint_2()
{
    return &D_8080159C_chcredits;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/credits/R_808011B0_chcredits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/credits/R_808011B4_chcredits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/credits/R_808011B8_chcredits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/credits/R_808011BC_chcredits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/credits/R_808011C0_chcredits.s")
