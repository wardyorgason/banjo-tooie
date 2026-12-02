#include "ba/packctrl.h"
#include "core2/1E78170.h"
#include "core2/1EC8070.h"

typedef struct ba_packctrl_s {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10[3];
    u8 unk1C;
} BaPackCtrl;

void func_800984F0(PlayerState *self, f32 arg1[3]);
s32 bapackctrl_entrypoint_1(PlayerState *self);
void bapackctrl_entrypoint_5(PlayerState *self, s32 arg1);

s32 bapackctrl_entrypoint_0()
{
    return 0x20;
}

void func_80800008_bapackctrl(PlayerState *self) {
    f32 sp1C[3];

    if (bapackctrl_entrypoint_1(self)) {
        ml_vec3f_assign_value(sp1C, 1.7f, 1.7f, 2.6f);
    } else {
        ml_vec3f_assign_value(sp1C, 1.0f, 1.0f, 1.0f);
    }
    func_800984F0(self, sp1C);
}

s32 bapackctrl_entrypoint_1(PlayerState *self) {
    return func_8009EA58();
}

void bapackctrl_entrypoint_2(PlayerState* self)
{
    bapackctrl_entrypoint_5(self,0);
}

void bapackctrl_entrypoint_3(PlayerState *self) {
    self->packctrl->unk0 = self->packctrl->unk4 = self->packctrl->unk8 = self->packctrl->unkC;
    ml_vec3f_clear(self->packctrl->unk10);
    func_80800008_bapackctrl(self);
    self->packctrl->unk1C = 0;
    bapackctrl_entrypoint_5(self, 1);
}

void bapackctrl_entrypoint_4(PlayerState *self, s32 arg1) {
    func_8009EADC(arg1);
    func_80800008_bapackctrl(self);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/packctrl/bapackctrl_entrypoint_5.s")
