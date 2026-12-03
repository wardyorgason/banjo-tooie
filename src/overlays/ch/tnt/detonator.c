#include "common.h"
#include "core2/1E93440.h"
#include "core2/1EDC7B0.h"
#include "core2/1EE27C0.h"
#include "su/baddiefade.h"
#include "su/baddieaudioloop.h"

extern ActorData D_808006A8_chtntdetonator;
extern s32 D_80800704_chtntdetonator;
extern s32 D_80800754_chtntdetonator;
extern s32 D_80800798_chtntdetonator;

ActorData* chtntdetonator_entrypoint_0()
{
    return &D_808006A8_chtntdetonator;
}

void func_8080000C_chtntdetonator(Actor *arg0)
{
    func_80102FDC(arg0, arg0->scale * 0.5f);
    _subaddiefade_entrypoint_14(arg0);
    func_8010A63C(arg0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/detonator/func_80800054_chtntdetonator.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/detonator/func_80800148_chtntdetonator.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/detonator/func_8080021C_chtntdetonator.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/detonator/func_808002D8_chtntdetonator.s")

void func_80800380_chtntdetonator(Actor *arg0)
{
    func_800BBCB8(arg0->position, 0, arg0->scale, 0xC, &D_80800704_chtntdetonator);
}

void func_808003C0_chtntdetonator(Actor *arg0)
{
    func_800BBCB8(arg0->position, 0, arg0->scale, 0xF, &D_80800754_chtntdetonator);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/detonator/func_80800400_chtntdetonator.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/detonator/func_80800588_chtntdetonator.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/detonator/chtntdetonator_entrypoint_1.s")
