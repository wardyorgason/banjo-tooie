#include "common.h"
#include "su/baddiefind.h"
#include "core2/1EB3750.h"

extern ActorData D_808009B0_chspotlight;
ActorData* chspotlight_entrypoint_0()
{
    return &D_808009B0_chspotlight;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/spotlight/func_8080000C_chspotlight.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/spotlight/func_80800210_chspotlight.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/spotlight/func_8080047C_chspotlight.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/spotlight/func_80800518_chspotlight.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/spotlight/func_80800580_chspotlight.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/spotlight/func_80800600_chspotlight.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/spotlight/func_808006B8_chspotlight.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/spotlight/func_80800730_chspotlight.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/spotlight/func_808007F4_chspotlight.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/spotlight/func_808008A4_chspotlight.s")

Actor* func_808008EC_chspotlight(Actor *arg0)
{
    Actor *ret;

    ret = _subaddiefind_entrypoint_0(&arg0->position[0], 0x13C, -1, 0);
    if (ret != NULL) {
        arg0->unk3C = ret->unk0;
    }
    return ret;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/spotlight/func_80800934_chspotlight.s")
