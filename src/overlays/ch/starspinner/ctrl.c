#include "common.h"
#include "core1/1E29B60.h"
#include "core2/1E93440.h"
#include "core2/1E97EF0.h"
#include "core2/1EB3750.h"
#include "core2/1EB5E70.h"
#include "core2/1EC8070.h"
#include "core2/1ED4E30.h"
#include "core2/1ED8C80.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDFED0.h"
#include "core2/1EE27C0.h"
#include "gl/id.h"
#include "su/baddiedialog.h"

typedef struct {
    u8 pad0[0xC];
    s32 unkC;
} StarSpinnerCtrlElem;

extern s32 D_80800918_chstarspinnerctrl;
extern s32 D_808009BC_chstarspinnerctrl[];

void _chpowerhut_entrypoint_0(Actor *, s32 *);
void _chstarspinnerctrl_entrypoint_2();
void func_800F2FD0(s32 *, s32 *, f32);
void func_80800554_chstarspinnerctrl(Actor *);

extern ActorData D_8080092C_chstarspinnerctrl;
ActorData* chstarspinnerctrl_entrypoint_0()
{
    return &D_8080092C_chstarspinnerctrl;
}
extern ActorData D_80800974_chstarspinnerctrl;
ActorData* chstarspinnerctrl_entrypoint_1()
{
    return &D_80800974_chstarspinnerctrl;
}
void func_80800018_chstarspinnerctrl(Actor *arg0) {
    _chpowerhut_entrypoint_0(arg0, &D_80800918_chstarspinnerctrl);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/starspinner/ctrl/func_8080003C_chstarspinnerctrl.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/starspinner/ctrl/func_80800184_chstarspinnerctrl.s")

void func_808002B4_chstarspinnerctrl(Actor *arg0) {
    _glid_entrypoint_0(func_800BEA88(0), 1, _chstarspinnerctrl_entrypoint_2, arg0->unk0);
}

void chstarspinnerctrl_entrypoint_2(s32 arg0, StarSpinnerCtrlElem *arg1, StarSpinnerCtrlElem *arg2, s32 arg3, Unk80132ED0 *arg4) {
    f32 temp_f20;

    temp_f20 = ((f32 *)actor_getAdditionalMem(func_80106790(arg4), 0))[6];
    for (; arg3 > 0; arg3--) {
        func_800F2FD0(&arg2->unkC, &arg1->unkC, temp_f20);
        arg1++;
        arg2++;
    }
}

void func_80800374_chstarspinnerctrl(Actor *arg0) {
    if (flag_getValue(0x679)) {
        actor_disableCollision(arg0);
        arg0->unk64_20 = 1;
    }
}

void func_808003B8_chstarspinnerctrl(Actor *arg0) {
    f32 sp24[3];

    if (arg0->unk64_20) {
        if (func_8001210C(3) == 0) {
            ml_vec3f_copy(sp24, arg0->position);
            ml_translateAngleDist(sp24, arg0->rotation[1], 40.0f);
            sp24[1] += 30.0f;
            func_800BBCB8(sp24, sp24, 0.8f, 1, D_808009BC_chstarspinnerctrl);
        }
    }
}

void func_8080044C_chstarspinnerctrl(Actor *arg0, s32 arg1) {
    func_800DF744(1, arg0->unk64_20 ? 0 : 1);
    func_800DF744(2, arg0->unk64_20 ? 1 : 0);
    func_80101808(arg0, func_801015D0);
}

s32 func_808004CC_chstarspinnerctrl(Actor *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
    case 0x40:
        actor_disableCollision(arg0);
        arg0->unk64_20 = 1;
        flag_setValueTrue(0x679);
        func_80800554_chstarspinnerctrl(arg0);
        func_800FC660(0xE);
        _subaddiedialog_entrypoint_11(arg0->unk0, 0x10F4, 4, arg0->position, 0x22);
        break;
    default:
        return 0;
    }
    return 1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/starspinner/ctrl/func_80800554_chstarspinnerctrl.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/starspinner/ctrl/chstarspinnerctrl_entrypoint_3.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/starspinner/ctrl/func_8080069C_chstarspinnerctrl.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/starspinner/ctrl/chstarspinnerctrl_entrypoint_4.s")
