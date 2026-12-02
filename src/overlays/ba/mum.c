#include "common.h"

typedef struct {
    u8 pad0[0x4];
    f32 unk4;
} BaMumD0;

typedef struct {
    u8 pad0[0xD0];
    BaMumD0 *unkD0;
} BaMumPlayer;

#define MUM(self) (((BaMumPlayer *)(self))->unkD0)

extern s32 D_80800280_bamum[];

void func_8009ADF0(void *, s32, s32);
s32 func_800B5BE4(s32);
void player_getCoords(void *, f32[3]);
void func_8009C15C(void *, f32[3]);
void func_80092C6C(void *, f32[3]);
void func_80092C48(void *, f32[3]);
void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
void ml_vec3f_add(f32[3], f32[3]);
void func_800F1A88(f32 *, f32 *);
void ml_vec3f_clear(f32[3]);
void ml_vec3f_sum(f32[3], f32[3], f32[3]);
void func_800BA994(s32, s16, s16, s32, s32, s32, s32);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
void func_800BA22C(s32, s32);

s32 bamum_entrypoint_0() 
{
    return 0x8;
}

void func_80800008_bamum(void *self) {
    MUM(self)->unk4 = 0.0f;
}

void func_80800018_bamum(self)
    void *self;
{
    f32 sp84[3];
    f32 sp78[3];
    f32 sp6C[3];
    f32 sp60[3];
    f32 sp54[3];
    f32 sp48[3];
    f32 sp3C[3];
    f32 sp34[2];
    s32 sp30;

    sp30 = func_800B5BE4(0xD);
    if (MUM(self)->unk4 == 0.0f) {
        return;
    }
    player_getCoords(self, sp6C);
    func_8009C15C(self, sp60);
    ml_getdiff_vec3f(sp78, sp6C, sp60);
    func_80092C6C(self, sp54);
    func_80092C48(self, sp48);
    ml_vec3f_add(sp54, sp78);
    ml_vec3f_add(sp48, sp78);
    ml_getdiff_vec3f(sp78, sp48, sp54);
    func_800F1A88(sp78, sp34);
    sp34[0] = -sp34[0];
    ml_vec3f_clear(sp84);
    ml_vec3f_sum(sp3C, sp48, sp84);
    func_800BA994(sp30, sp34[0] - 20.0f, sp34[1] - 40.0f, 400, sp34[0] + 20.0f, sp34[1] + 40.0f, 400);
    func_800BABB8(sp30, sp3C, NULL, 1.0f, D_80800280_bamum);
    func_800BA22C(sp30, MUM(self)->unk4 * 3.0f + 0.5f);
}

void bamum_entrypoint_1(s32 arg0) 
{
}
void bamum_entrypoint_2(void *self) {
    func_80800008_bamum(self);
    func_8009ADF0(self, 5, 0);
}

void bamum_entrypoint_3()
{
    func_80800018_bamum();
}

void bamum_entrypoint_4(void *self, s32 arg1) {
    if (arg1) {
        func_8009ADF0(self, 5, 1);
        func_80800008_bamum(self);
    } else {
        func_8009ADF0(self, 5, 0);
    }
}

void bamum_entrypoint_5(void *self, f32 arg1) {
    MUM(self)->unk4 = arg1;
}
