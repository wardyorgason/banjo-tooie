#include "common.h"
#include "su/baddiefind.h"
#include "core2/1EB3750.h"
#include "core2/1EB5E70.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDC070.h"
#include "core2/1EA1DA0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDFED0.h"

void func_80102780(Actor*, f32*);

extern f32 D_80800990_chspotlight[];

extern ActorData D_808009B0_chspotlight;
ActorData* chspotlight_entrypoint_0()
{
    return &D_808009B0_chspotlight;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/spotlight/func_8080000C_chspotlight.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/spotlight/func_80800210_chspotlight.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/spotlight/func_8080047C_chspotlight.s")

void func_80800518_chspotlight(Actor *arg0, s32 arg1)
{
    f32 sp2C[3];

    func_80102780(arg0, sp2C);
    sp2C[0] = 0.0f;
    func_800DF47C(func_801017D0, arg0);
    func_800DE448(arg0->position, sp2C, arg0->scale, NULL, func_8010347C(arg0->unk0));
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/spotlight/func_80800580_chspotlight.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/spotlight/func_80800600_chspotlight.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/spotlight/func_808006B8_chspotlight.s")
#else
// NONMATCHING: only register numbers and the f32 temp's stack slot differ
void func_808006B8_chspotlight(Actor *arg0)
{
    Unk80132ED0 *mem;
    Actor *obj;
    f32 sp1C[2];

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->unk0 != NULL) {
        obj = func_80106790(arg0->unk3C);
        sp1C[0] = *(f32 *)((u8 *)obj + 0x28) * D_80800990_chspotlight[0];
        sp1C[1] = *(f32 *)((u8 *)obj + 0x28) * D_80800990_chspotlight[1];
        func_800C8D4C((s32)mem->unk0, sp1C);
    }
}
#endif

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
