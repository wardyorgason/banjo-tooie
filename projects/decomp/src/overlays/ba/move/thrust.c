#include "common.h"

typedef struct {
    u8 pad0[0x4];
    f32 unk4[3];
    f32 unk10[3];
    u8 pad1C[0xC];
    f32 unk28[3];
    f32 unk34;
    f32 unk38;
    u8 pad3C[0x48];
    f32 unk84;
    f32 unk88;
    f32 unk8C;
} Struct_bamovethrust_C8;

typedef struct {
    u8 pad0[0xC8];
    Struct_bamovethrust_C8 *unkC8;
} Struct_bamovethrust_PS;

f32 func_8009BFCC(Struct_bamovethrust_PS *);
f32 yaw_get(Struct_bamovethrust_PS *self);
f32 time_getDelta(void);
void ml_vec3f_sum(f32 dst[3], f32 a[3], f32 b[3]);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
void ml_vec3f_add(f32[3], f32[3]);
void ml_vec3f_apply_scale(f32 vec[3], f32 scale);
void func_800EF4E4(f32[3], f32, f32, f32, f32, f32);
void ml_getScaledVec3f(f32*, f32*, f32);

void func_80800000_bamovethrust(Struct_bamovethrust_PS *self, f32 *arg1, f32 arg2) {
    f32 sp24;

    sp24 = func_8009BFCC(self);
    func_800EF4E4(arg1, sp24, yaw_get(self), 0.0f, 0.0f, arg2);
}

void bamovethrust_entrypoint_0(s32 arg0)
{
}
void bamovethrust_entrypoint_1(Struct_bamovethrust_PS *self) {
    self->unkC8->unk8C = 1.0f;
    self->unkC8->unk84 = 1.0f;
    self->unkC8->unk88 = 1.0f;
}

void bamovethrust_entrypoint_2(Struct_bamovethrust_PS *self, f32 arg1) {
    func_80800000_bamovethrust(self, self->unkC8->unk10, arg1);
}

void bamovethrust_entrypoint_3(Struct_bamovethrust_PS *self, f32 arg1) {
    self->unkC8->unk8C = arg1;
}

void bamovethrust_entrypoint_4(Struct_bamovethrust_PS *self, f32 arg1) {
    self->unkC8->unk84 = arg1;
}

void bamovethrust_entrypoint_5(Struct_bamovethrust_PS *self) {
    f32 dt;
    f32 sp38[3];
    f32 sp2C[3];

    func_80800000_bamovethrust(self, sp38, self->unkC8->unk8C);
    ml_vec3f_copy(sp2C, self->unkC8->unk10);
    ml_vec3f_apply_scale(sp2C, self->unkC8->unk84);
    ml_vec3f_sum(self->unkC8->unk10, sp2C, sp38);
    dt = time_getDelta();
    self->unkC8->unk10[1] += self->unkC8->unk34 * dt;
    if (self->unkC8->unk10[1] < self->unkC8->unk38) {
        self->unkC8->unk10[1] = self->unkC8->unk38;
    }
    ml_getScaledVec3f(self->unkC8->unk28, self->unkC8->unk10, dt);
    ml_vec3f_add(self->unkC8->unk4, self->unkC8->unk28);
}

f32 bamovethrust_entrypoint_6(Struct_bamovethrust_PS *self) {
    return self->unkC8->unk8C;
}
