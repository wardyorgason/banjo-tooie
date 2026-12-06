#include "core2/1E71B00.h"

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10[3];
    f32 unk1C[3];
    u8 unk28;
    u8 unk29;
    u8 unk2A;
    u8 unk2B;
    f32 unk2C;
} Local1E71B00_AC;

typedef struct {
    f32 unk0[3];
    f32 unkC[3];
    f32 unk18;
    f32 unk1C[3];
    f32 unk28;
    u8 unk2C;
    u8 unk2D;
    u8 unk2E;
    u8 unk2F;
    f32 unk30;
} Local1E71B00_E0;

#define LAC(self) ((Local1E71B00_AC *)(self)->unkAC)
#define LE0(self) ((Local1E71B00_E0 *)(self)->unkE0)

extern f32 D_80124E20;
extern s32 D_80117EB0;
void func_80098658(PlayerState *, f32 *, f32 *, f32, s32, s32);
void func_80098480(PlayerState *, s32, s32);
void func_80098494(PlayerState *, f32, f32, f32, f32);
void func_800984F0(PlayerState *, f32[3]);
void func_800984CC(PlayerState *, f32[3]);
extern f32 D_80117E9C[3];
s32 func_80092B80(PlayerState *);
void func_800DFFDC(s32, s32, f32 *);
void func_800DFF64(s32, s32, f32 *);
void func_800DFC20(s32, s32, f32 *);
extern f32 D_80117E90[3];

s32 func_80098210() 
{
    return 0x30;
}

void func_80098218(PlayerState *self, s32 arg1) {
    f32 sp34[3];

    switch (func_80092B80(self)) {
        case 0x607:
        case 0x608:
            if (LAC(self)->unk28) {
                ml_vec3f_clear(sp34);
                sp34[0] = LAC(self)->unk0;
                func_800DFFDC(arg1, 0x2C, sp34);
                sp34[0] = LAC(self)->unk4;
                func_800DFFDC(arg1, 0x2D, sp34);
                sp34[0] = LAC(self)->unk8;
                func_800DFFDC(arg1, 0x2E, sp34);
                sp34[0] = LAC(self)->unkC;
                func_800DFFDC(arg1, 0x3D, sp34);
            }
            if (LAC(self)->unk2A) {
                func_800DFFA0(arg1, 0x3C, LAC(self)->unk1C);
            }
            if (LAC(self)->unk29) {
                func_800DFF64(arg1, 0x3C, LAC(self)->unk10);
                if (LAC(self)->unk10[0] == LAC(self)->unk10[1] && LAC(self)->unk10[1] == LAC(self)->unk10[2] && 1.0f == LAC(self)->unk10[2]) {
                    LAC(self)->unk29 = 0;
                }
            }
            if (1.0f != LAC(self)->unk2C) {
                func_800DFC20(arg1, 0x6C, sp34);
                ml_vec3f_assign_value(sp34, sp34[0] * LAC(self)->unk2C, sp34[1] * LAC(self)->unk2C, sp34[2] * LAC(self)->unk2C);
                func_800DFFA0(arg1, 0x6C, sp34);
            }
            break;
        case 0x61C:
            break;
        case 0x623:
            break;
    }
}

void func_80098408(PlayerState *self) {
    func_80098480(self, 0, 0);
    func_80098494(self, 0.0f, 0.0f, 0.0f, 0.0f);
    func_800984F0(self, D_80117E9C);
    func_800984CC(self, D_80117E90);
    func_80098520(self, 1.0f);
}

void func_80098480(PlayerState* self, s32 arg1, s32 arg2) {
    self->unkAC->unk28 = arg1;
    self->unkAC->unk2A = arg2;
}

void func_80098494(PlayerState *self, f32 arg1, f32 arg2, f32 arg3, f32 arg4) {
    LAC(self)->unk0 = arg1;
    LAC(self)->unk4 = arg2;
    LAC(self)->unk8 = arg3;
    LAC(self)->unkC = arg4;
}

void func_800984CC(PlayerState *self, f32 arg1[3]) {
    ml_vec3f_copy(LAC(self)->unk1C, arg1);
}

void func_800984F0(PlayerState *self, f32 arg1[3]) {
    LAC(self)->unk29 = 1;
    ml_vec3f_copy(LAC(self)->unk10, arg1);
}

void func_80098520(PlayerState* self, f32 arg1) {
    self->unkAC->unk2C = arg1;
}
s32 func_80098530() 
{
    return 0x34;
}

void func_80098538(PlayerState *self) {
    ml_vec3f_clear(LE0(self)->unk0);
    ml_vec3f_clear(LE0(self)->unkC);
    LE0(self)->unk2C = 0;
    LE0(self)->unk28 = 0.0f;
    LE0(self)->unk2F = 0;
}

s32 func_80098590(PlayerState *self, f32 *arg1) {
    ml_vec3f_copy(arg1, LE0(self)->unk0);
}

f32 func_800985B8(PlayerState* self) {
    return self->unkE0->unk4;
}

s32 func_800985C4(PlayerState *self, f32 arg1[3]) {
    s16 *prop;

    player_getCoords(self, arg1);
    prop = _gccubesearch_entrypoint_6(&D_80117EB0, (s32)arg1);
    if (prop == NULL) {
        return 0;
    }
    _gspropctrl_entrypoint_11((Prop *)prop, arg1);
    return 1;
}

f32 func_80098610(PlayerState* self) {
    return self->unkE0->unk30;
}

s32 func_8009861C(PlayerState* self) {
    return self->unkE0->unk2E;
}

f32 func_80098628(PlayerState* self) {
    return self->unkE0->unk18;
}

s32 func_80098634(PlayerState* self) {
    return self->unkE0->unk2F;
}

s32 func_80098640(PlayerState* self) {
    return self->unkE0->unk2D;
}

f32 func_8009864C(PlayerState* self) {
    return self->unkE0->unk10;
}

void func_80098658(PlayerState *self, f32 *arg1, f32 *arg2, f32 arg3, s32 arg4, s32 arg5) {
    Local1E71B00_E0 *e0 = LE0(self);

    if (0.0f < e0->unk28 && e0->unk1C[0] == arg1[0] && e0->unk1C[1] == arg1[1] && e0->unk1C[2] == arg1[2]) {
        return;
    }
    ml_vec3f_copy(e0->unk0, arg1);
    ml_vec3f_copy(LE0(self)->unkC, arg2);
    LE0(self)->unk18 = arg3;
    LE0(self)->unk2D = arg4;
    LE0(self)->unk2F = arg5;
    LE0(self)->unk2C = 1;
}

void func_80098730(PlayerState *self, f32 *arg1, f32 *arg2, f32 arg3, s32 arg4, s32 arg5) {
    func_80098658(self, arg1, arg2, arg3, arg4, arg5);
    LE0(self)->unk2E = 1;
}

s32 func_80098778(PlayerState *self, s32 arg1, s32 arg2, f32 arg3, s32 arg4, s32 arg5, f32 arg6) {
    func_80098658(self, (f32 *)arg1, (f32 *)arg2, arg3, arg4, arg5);
    LE0(self)->unk2E = 2;
    LE0(self)->unk30 = arg6;
}

void func_800987CC(PlayerState *self) {
    LE0(self)->unk28 = ml_max_f(LE0(self)->unk28 - time_getDelta(), 0.0f);
    if (LE0(self)->unk2C) {
        if (ability_getValue(5)) {
            func_8009E7C8(self, 0xC);
        }
    }
    LE0(self)->unk2C = 0;
}

void func_80098840(PlayerState *self) {
    LE0(self)->unk2C = 0;
    ml_vec3f_copy(LE0(self)->unk1C, LE0(self)->unk0);
    LE0(self)->unk28 = D_80124E20;
}
