#include "common.h"
#include "core2/1E691A0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDB4D0.h"
#include "core2/1EE5DF0.h"
#include "su/baddieitem.h"

extern u8 D_808016C0_chcaptainblubber[];

void func_80800000_chcaptainblubber(Actor* arg0)
{
    if (!arg0->unk64_20) {
        func_8008F8B0();
        func_8008F8D8(1);
        func_8008F904(func_8010D5DC, arg0->unk0);
        func_8008F938(1);
        func_8008F990((s32)&D_808016C0_chcaptainblubber, 500.0f);
        arg0->unk64_20 = 1;
    }
}

void func_80800078_chcaptainblubber(Actor* arg0)
{
    s32 sp;

    sp = func_801000D8(arg0, 0, 0x14);
    _subaddieitem_entrypoint_0(sp, 0x4E4, 0x3E8, 3);
    _subaddieitem_entrypoint_2(sp);
    func_80102424(arg0, 5);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/captainblubber/func_808000CC_chcaptainblubber.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/captainblubber/func_808001F0_chcaptainblubber.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/captainblubber/func_80800580_chcaptainblubber.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/captainblubber/func_80800A1C_chcaptainblubber.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/captainblubber/func_8080143C_chcaptainblubber.s")

void func_808014C8_chcaptainblubber(Actor* arg0) 
{
    _suexpression_entrypoint_8(arg0, 1);
}
extern ActorData D_8080176C_chcaptainblubber;
ActorData* chcaptainblubber_entrypoint_0()
{
    return &D_8080176C_chcaptainblubber;
}
