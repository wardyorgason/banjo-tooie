#include "common.h"
#include "core2/1EB3750.h"
#include "core2/1ED8C80.h"
#include "core2/1EDFED0.h"
#include "core2/1EE27C0.h"

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/Dll/subaddieDll_entrypoint_0.s")

s32 subaddieDll_entrypoint_2(Actor *arg0, f32 *arg1);

s32 subaddieDll_entrypoint_1(Actor *arg0) {
    return subaddieDll_entrypoint_2(arg0, arg0->position);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/Dll/subaddieDll_entrypoint_2.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/Dll/subaddieDll_entrypoint_3.s")

void subaddieDll_entrypoint_4(Actor *arg0, u32 arg1) {
    if (arg1) {
        arg0->unk7C = 0;
    } else {
        arg0->unk7C = actor_getActorData(arg0)->unk18;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/Dll/subaddieDll_entrypoint_5.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/Dll/func_80800260_subaddieDll.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/Dll/subaddieDll_entrypoint_6.s")

void subaddieDll_entrypoint_7()
{
    func_80800260_subaddieDll();
}

Actor *subaddieDll_entrypoint_8(Unk80132ED0 *arg0) {
    Actor *actor = func_80106790(arg0);
    actor_disableCollision(actor);
    return actor;
}

void subaddieDll_entrypoint_9(Unk80132ED0 *arg0, s32 arg1) {
    flag_setValueTrue(arg1);
    subaddieDll_entrypoint_8(arg0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/Dll/subaddieDll_entrypoint_10.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/Dll/subaddieDll_entrypoint_11.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/Dll/subaddieDll_entrypoint_12.s")
