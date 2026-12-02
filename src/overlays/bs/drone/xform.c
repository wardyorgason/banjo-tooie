#include "bs/drone/xform.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    u8 unk1C;
    u8 pad1D[3];
    f32 unk20;
    f32 unk24;
    f32 unk28;
} BsDroneXformData;

typedef struct {
    u8 pad0[0x18C];
    BsDroneXformData *unk18C;
} BsDroneXformState;

extern s32 D_808011F0_bsdronexform[];
void _bsdronexform_entrypoint_0();
s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
void func_800BA3FC(s32, s32);
void func_800B5450(s32);
f32 time_getDelta(void);
void func_800961AC(BsDroneXformState *, s32);
void func_800C59F0(s32, s32, s32);
void func_8009CEE8(BsDroneXformState *);
void baflag_clear(BsDroneXformState *, s32);
void _badronemem_entrypoint_1(BsDroneXformState *);
void func_800BA930(s32, s16, s16, s16, s16, s16, s16);
void func_800BA7C4(s32, f32, f32);
s32 func_800B53A4(s32);
void func_808000E4_bsdronexform(BsDroneXformState *self);
f32 _batimer_get(BsDroneXformState *self, s32 id);
f32 ml_map_f(f32 value, f32 in_min, f32 in_max, f32 out_min, f32 out_max);

void func_80800000_bsdronexform(BsDroneXformState *self, s32 arg1, s32 arg2) {
    func_800BABB8(arg1, NULL, NULL, 1.0f, D_808011F0_bsdronexform);
    func_800BA3FC(arg1, arg2);
}

void func_80800050_bsdronexform(BsDroneXformState *self, s32 arg1, f32 arg2, f32 arg3) {
    s16 a;
    s16 b;

    a = arg2 * 30.0f;
    b = arg3 * 30.0f;
    func_800BA930(arg1, a, 10, b, a, 10, b);
    func_800BA7C4(arg1, self->unk18C->unk14, self->unk18C->unk14);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/drone/xform/func_808000E4_bsdronexform.s")

void func_808002CC_bsdronexform(BsDroneXformState *self) {
    func_800B5450(self->unk18C->unk4);
    func_800B5450(self->unk18C->unk0);
}

void func_80800304_bsdronexform(BsDroneXformState *self) {
    self->unk18C->unk0 = func_800B53A4(0x32);
    func_80800000_bsdronexform(self, self->unk18C->unk0, 0x6F7);
    self->unk18C->unk4 = func_800B53A4(0x32);
    func_80800000_bsdronexform(self, self->unk18C->unk4, 0x6F8);
    self->unk18C->unk10 = 0.0f;
    self->unk18C->unk8 = 0.0f;
    self->unk18C->unkC = 1.0f;
    self->unk18C->unk18 = 55.0f;
    self->unk18C->unk14 = 0.35f;
    self->unk18C->unk1C = 0;
}

void func_808003BC_bsdronexform(BsDroneXformState *self, f32 arg1) {
    self->unk18C->unkC = arg1;
}

void func_808003CC_bsdronexform(BsDroneXformState *self, f32 arg1) {
    self->unk18C->unk18 = arg1;
}

void func_808003DC_bsdronexform(BsDroneXformState *self, f32 arg1) {
    self->unk18C->unk14 = arg1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/drone/xform/func_808003EC_bsdronexform.s")

void func_8080051C_bsdronexform(BsDroneXformState *self) {
    self->unk18C->unk10 -= time_getDelta();
    while (self->unk18C->unk10 < 0.0f) {
        func_808000E4_bsdronexform(self);
        self->unk18C->unk8 += 0.017f * self->unk18C->unkC;
        self->unk18C->unk10 += 0.017f;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/drone/xform/bsdronexform_entrypoint_0.s")

void func_8080069C_bsdronexform(s32 arg0)
{
    func_8008C9D8(arg0,0);
}

void func_808006BC_bsdronexform(BsDroneXformState *self) {
    self->unk18C->unk20 = 0.0f;
    self->unk18C->unk24 = 1.0f;
    self->unk18C->unk28 = 0.0f;
    func_8008C9D8(self, _bsdronexform_entrypoint_0);
}

void func_80800704_bsdronexform(BsDroneXformState *self, f32 arg1) {
    self->unk18C->unk28 = arg1;
}

void func_80800714_bsdronexform(BsDroneXformState *self, f32 arg1) {
    self->unk18C->unk24 = arg1;
}

void func_80800724_bsdronexform(BsDroneXformState *self) {
    self->unk18C->unk20 += time_getDelta();
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/drone/xform/func_80800758_bsdronexform.s")

void bsdronexform_entrypoint_1(BsDroneXformState *self) {
    func_800961AC(self, 1);
    func_800C59F0(0xFF, 0xFF, 0xFF);
    func_808002CC_bsdronexform(self);
    func_8080069C_bsdronexform((s32)self);
    func_8009CEE8(self);
    baflag_clear(self, 0x1B);
    _badronemem_entrypoint_1(self);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/drone/xform/bsdronexform_entrypoint_2.s")

f32 func_80800B5C_bsdronexform(BsDroneXformState *self, s32 id, f32 arg2, f32 arg3, f32 arg4) {
    return ml_map_f(_batimer_get(self, id), arg2, 0.0f, arg3, arg4);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/drone/xform/bsdronexform_entrypoint_3.s")
