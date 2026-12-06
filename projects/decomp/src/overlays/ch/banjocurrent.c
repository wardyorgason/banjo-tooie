#include "common.h"

/* prototypes used by this file's functions */
extern s32 func_800F4C24(s32);
extern u32 character_getActiveIndex(void);
extern s32 func_800BEB28(s32);
extern s32 func_800B2840(void*);
extern f32 time_getDelta(void);
extern void ml_vec3s_to_vec3f(f32*, s16*);
extern f32 ml_vec3f_magnitude(f32*);
extern f32 func_800136D0(f32);
extern f32 func_800137D4(f32);
extern f32 ml_cos2f();
extern s32 func_8008FF94(void);
extern void func_80090794(f32*);
extern void func_800907C0(f32*);
extern void* func_800F5E50(s32);
extern f32 func_800F5E7C(s32);
extern f32 func_800F5F7C(s32);
extern void ml_getdiff_vec3f(f32*, f32*, f32*);
extern void ml_vec3f_normalizeMagnitude(f32*);
extern void ml_vec3f_clear(f32*);
extern void ml_vec3f_subtract(f32*, f32*);
extern void ml_vec3f_cross_product(f32*, f32*, f32*);
extern void ml_vec3f_apply_scale(f32*, f32);
extern void ml_vec3f_translate_scale(f32*, f32*, f32);
extern f32 func_80013A7C(f32);
extern void func_80800034_chbanjocurrent(u32*);
extern f32 func_80800514_chbanjocurrent(f32*, f32*, f32);
extern void func_80800050_chbanjocurrent(u16*, f32*, f32*, s32*);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u8 padC[4];
} ChBanjocurrentEntry;

void func_80800000_chbanjocurrent()
{
    func_800F4C24(character_getActiveIndex());
}

extern ActorData D_808007D0_chbanjocurrent;
ActorData* chbanjocurrent_entrypoint_0()
{
    return &D_808007D0_chbanjocurrent;
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/banjocurrent/func_80800034_chbanjocurrent.s")
#else
// NONMATCHING: register choice only ($v1/$a1 vs $t6/$t7)
void func_80800034_chbanjocurrent(u32* arg0)
{
    u32 a = arg0[1];
    u32 b = arg0[2];
    u32 c = arg0[0];

    arg0[0] = a;
    arg0[1] = b;
    arg0[2] = c;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/banjocurrent/func_80800050_chbanjocurrent.s")
#else
// NONMATCHING: register allocation, instruction order and delay-slot filling
void func_80800050_chbanjocurrent(u16* arg0, f32* arg1, f32* arg2, s32* arg3)
{
    s32 i;
    s32 x;
    u8* base;
    ChBanjocurrentEntry* e;
    u16* p;
    f32* v;
    f32* h;
    s32* idx;

    x = func_800BEB28(1);
    if (x == 0) {
        x = func_800BEB28(0);
    }
    base = (u8*)func_800B2840((void*)x) + 0x18;
    p = arg0;
    v = arg1;
    h = arg2;
    idx = arg3;
    for (i = 0; i < 3; i++) {
        e = (ChBanjocurrentEntry*)(base + *p * 16);
        ml_vec3s_to_vec3f(v, (s16*)e);
        h[0] = (f32)e->unk8;
        h[1] = (f32)e->unkA;
        *idx = i;
        p++;
        v += 3;
        h += 2;
        idx++;
    }
    if (arg2[arg3[2] * 2] <= arg2[arg3[1] * 2]) {
        func_80800034_chbanjocurrent((u32*)arg3);
        if (arg2[arg3[2] * 2] <= arg2[arg3[1] * 2]) {
            func_80800034_chbanjocurrent((u32*)arg3);
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/banjocurrent/func_808001D0_chbanjocurrent.s")
#else
// NONMATCHING: stack layout (v at sp+0xD4, locals in other slots), register choice for t/k, add.s operand order, jalr through a cast for the void func_80800000, branch-likely/nop slots
void func_808001D0_chbanjocurrent(Actor* arg0)
{
    u32 charIdx;
    s32 v;
    f32 tmp;
    f32 k;
    f32 pos[3];
    f32 cross[3];
    f32 vA[3];
    f32 out[3];
    f32 diff[3];
    s32 idx[3];
    f32 h[6];
    f32 vec[3][3];
    f32 t;
    f32 scale;
    f32 delta;
    s32 m;
    void* p;
    s32 i;

    if (((s32 (*)(void))func_80800000_chbanjocurrent)() == 0) {
        return;
    }
    charIdx = character_getActiveIndex();
    v = func_8008FF94();
    if (v == 0) {
        return;
    }
    if (v == 2) {
        tmp = func_800F5E7C(charIdx);
        t = tmp - func_800F5F7C(charIdx);
        if (1000.0f <= t) {
            return;
        }
        if (t < 0.0f) {
            t = 0.0f;
        }
        k = 1.0f - t * 0.001f;
    } else {
        k = 1.0f;
    }
    p = func_800F5E50(charIdx);
    m = (((u32 *)p)[2] & 0x78000000) >> 27;
    if (m == 0) {
        return;
    }
    if (arg0->rotation[1] != 0.0f) {
        if (arg0->rotation[1] != (f32)m) {
            return;
        }
    }
    func_80800050_chbanjocurrent((u16 *)p, &vec[0][0], h, idx);
    ml_getdiff_vec3f(diff, vec[idx[2]], vec[idx[1]]);
    if (h[idx[2] * 2] - h[idx[1] * 2] == 0.0f) {
        ml_vec3f_clear(vA);
    } else {
        t = (h[idx[0] * 2] - h[idx[1] * 2]) / (h[idx[2] * 2] - h[idx[1] * 2]);
        for (i = 0; i < 3; i++) {
            out[i] = diff[i] * t + vec[idx[1]][i];
        }
        ml_getdiff_vec3f(vA, out, vec[idx[0]]);
        ml_vec3f_normalizeMagnitude(vA);
    }
    ml_vec3f_subtract(vec[1], vec[0]);
    ml_vec3f_subtract(vec[2], vec[0]);
    ml_vec3f_cross_product(cross, vec[1], vec[2]);
    ml_vec3f_normalizeMagnitude(cross);
    scale = func_80013A7C(cross[1]) * 0.05f + 1.0f;
    ml_vec3f_apply_scale(vA, scale);
    func_80090794(pos);
    delta = time_getDelta();
    scale = delta * (f32)arg0->unk74_7 * k;
    ml_vec3f_translate_scale(pos, vA, scale);
    if (arg0->rotation[1] != 0.0f) {
        func_800907C0(pos);
    }
}
#endif

extern ActorData D_80800818_chbanjocurrent;
ActorData* chbanjocurrent_entrypoint_1()
{
    return &D_80800818_chbanjocurrent;
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/banjocurrent/func_80800514_chbanjocurrent.s")
#else
// NONMATCHING: branch sense reversed and num/m divide hoisted above the m==0 test (same stores and result)
f32 func_80800514_chbanjocurrent(f32* arg0, f32* arg1, f32 arg2)
{
    f32 m;
    f32 ang;
    f32 num;
    f32 c;

    m = ml_vec3f_magnitude(arg0);
    ang = func_800137D4(func_800136D0((m - arg2) * 0.01570796408f)) * 20.0f;
    c = ml_cos2f();
    num = c * 20.0f * 0.01570796408f;
    if (m == 0.0f) {
        arg1[0] = arg0[0] * num;
        arg1[1] = arg0[2] * num;
    } else {
        arg1[0] = arg0[0] * (num / m);
        arg1[1] = arg0[2] * (num / m);
    }
    return ang;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/banjocurrent/func_808005F4_chbanjocurrent.s")
#else
// NONMATCHING: stack frame 72 not 80, jalr through a cast for the void func_80800000 (same target), branch-likely/register/rodata layout, add operand order
void func_808005F4_chbanjocurrent(Actor* arg0)
{
    u32 idx;
    s32 v;
    s32 v3;
    f32 t;
    f32 vec[3];
    f32 out[2];
    f32 tmp;

    if (((s32 (*)(void))func_80800000_chbanjocurrent)() == 0) {
        return;
    }
    idx = character_getActiveIndex();
    arg0->unk58 = arg0->unk58 + time_getDelta() * (f32)arg0->unk74_7 * 4.0f;
    v = func_8008FF94();
    if (v == 0) {
        return;
    }
    if (v == 2) {
        tmp = func_800F5E7C(idx);
        t = tmp - func_800F5F7C(idx);
        if (2000.0f <= t) {
            return;
        }
        if (t < 0.0f) {
            t = 0.0f;
        }
        t = 1.0f - t * 0.0005f;
    } else {
        t = 1.0f;
    }
    v3 = (((u32 *)func_800F5E50(idx))[2] & 0x78000000) >> 27;
    if (v3 == 0) {
        return;
    }
    if (arg0->rotation[1] == (f32)v3) {
        func_80090794(vec);
        func_80800514_chbanjocurrent(vec, out, arg0->unk58);
        vec[0] = vec[0] + out[0] * 8.0f * t;
        vec[2] = vec[2] + out[1] * 8.0f * t;
        func_800907C0(vec);
    }
}
#endif
