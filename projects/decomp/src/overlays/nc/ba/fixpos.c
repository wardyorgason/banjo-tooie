#include "common.h"
#include "ba/playerstate.h"

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC[3];
    u8 unk18;
    u8 unk19;
    u8 unk1A;
} FixposData;

#define FIXPOS(p) ((FixposData*)(p)->unk20)

void func_801124D0(PlayerState* arg0, s32 arg1);
s32 func_80110840(PlayerState*);
f32 character_getGroundHeight(s32);
s32 func_800F71D4(u32);
f32 func_800F5E7C(s32);
f32 func_80115460(PlayerState*);
void func_801107F0(PlayerState*, f32*);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
void func_80111AE0(PlayerState*, f32*);
void func_8011329C(PlayerState*);
void func_80112524(PlayerState*, f32[3]);
void func_80110A68(PlayerState*, f32*, f32*);
void func_80110790(PlayerState*, f32*);
s32 func_800A5800(s32);
void _cadbfunc_entrypoint_29(s32, s32*);
void _cadbfunc_entrypoint_4(f32*);
void _cadbfunc_entrypoint_0(FixposData*);
void _cadbfunc_entrypoint_6(f32*, f32*);
void _cadbfunc_entrypoint_8(f32*, f32*);
void func_80111B8C(PlayerState*, f32, f32);
void func_80112570(PlayerState*, f32*, f32);

s32 ncbafixpos_entrypoint_0() 
{
    return 0x1C;
}

void ncbafixpos_entrypoint_1(PlayerState* arg0) {
    FIXPOS(arg0)->unk1A = 1;
    func_801124D0(arg0, 1);
}

void ncbafixpos_entrypoint_2(s32 arg0) 
{
}
f32 func_8080003C_ncbafixpos(PlayerState* arg0) {
    s32 idx;
    f32 h;

    idx = func_80110840(arg0);
    character_getGroundHeight(idx);
    if (func_800F71D4(idx)) {
        h = func_800F5E7C(idx);
    } else {
        h = character_getGroundHeight(idx);
    }
    return func_80115460(arg0) + h;
}

void ncbafixpos_entrypoint_3(PlayerState* arg0) {
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];
    f32 sp28[3];

    if (FIXPOS(arg0)->unk1A) {
        return;
    }
    func_801107F0(arg0, sp40);
    ml_vec3f_copy(sp28, FIXPOS(arg0)->unkC);
    sp40[0] = FIXPOS(arg0)->unk0;
    sp40[2] = FIXPOS(arg0)->unk8;
    if (FIXPOS(arg0)->unk18) {
        sp40[1] = FIXPOS(arg0)->unk4;
    } else {
        sp40[1] = func_8080003C_ncbafixpos(arg0);
    }
    func_80111AE0(arg0, sp40);
    if (FIXPOS(arg0)->unk19) {
        func_8011329C(arg0);
    }
    func_80112524(arg0, sp4C);
    func_80110A68(arg0, sp34, sp4C);
    func_80110790(arg0, sp34);
}

void ncbafixpos_entrypoint_4(PlayerState* arg0, s32 arg1) {
    f32 sp2C;
    f32 sp28;
    s32 sp24;

    func_800A5800(arg1);
    _cadbfunc_entrypoint_29(2, &sp24);
    FIXPOS(arg0)->unk18 = sp24;
    _cadbfunc_entrypoint_29(1, &sp24);
    FIXPOS(arg0)->unk19 = sp24;
    _cadbfunc_entrypoint_4(FIXPOS(arg0)->unkC);
    _cadbfunc_entrypoint_0(FIXPOS(arg0));
    _cadbfunc_entrypoint_6(&sp2C, &sp28);
    func_80111B8C(arg0, sp2C, sp28);
    _cadbfunc_entrypoint_8(&sp2C, &sp28);
    FIXPOS(arg0)->unk1A = 0;
    func_80112570(arg0, FIXPOS(arg0)->unkC, 100.0f);
}
