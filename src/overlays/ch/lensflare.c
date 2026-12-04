#include "common.h"

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    u8 pad28[0xC];
    f32 unk34;
    u8 pad38[0x18];
    u8 unk50;
} LensFlareActor;

typedef struct {
    s32 map;
    s32 unk4;
} LensFlareEntry;

extern LensFlareEntry D_808008F0_chlensflare[];

s32 map_getCurrent(void);
s32 _gcskyDll_entrypoint_3(void);
void actor_mark_delete(LensFlareActor *);
s32 func_800E8714(s32);
s32 chlensflare_entrypoint_0(void) {
    s32 i = 0;
    s32 map;

    map = map_getCurrent();
    if (!_gcskyDll_entrypoint_3()) {
        return 0;
    }
    for (; D_808008F0_chlensflare[i].map != -1; i++) {
        if (map == D_808008F0_chlensflare[i].map) {
            return 1;
        }
    }
    return 0;
}

void func_80800084_chlensflare(LensFlareActor *this) {
    s32 map;
    s32 i;

    map = map_getCurrent();
    for (i = 0; ; i++) {
        if (D_808008F0_chlensflare[i].map == -1) {
            actor_mark_delete(this);
            return;
        }
        if (map == D_808008F0_chlensflare[i].map) {
            this->unk24 = i;
            break;
        }
    }
    this->unk34 = 1.01f;
}

typedef struct {
    /* 0x0 */ u8 unk0;
    /* 0x1 */ u8 unk1;
    /* 0x2 */ u8 unk2;
    /* 0x3 */ u8 unk3;
    /* 0x4 */ f32 unk4;
    /* 0x8 */ s32 unk8;
    /* 0xC */ u8 unkC;
    /* 0xD */ u8 padD[3];
} LensFlareSub; /* size 0x10 */

typedef struct {
    /* 0x0 */ LensFlareSub* unk0;
    /* 0x4 */ s32 unk4;
} LensFlareSet; /* size 8 */

extern LensFlareSet D_808008F4_chlensflare[];

s32 func_800BFFB4(s32, s32, f32*);
void func_800E8830(u8, f32*);
s32 func_800E88AC(u8, f32*);
f32 mlAbsF(f32);
f32 func_800E40DC(f32, f32, f32*, s32*);
void ml_getdiff_vec3f(f32*, f32*, f32*);
void ml_vec3i_assign_value(s32*, s32, s32, s32);
void func_800B99CC(s32, s32, s32);
void func_800E2588(u32);
void func_800E24F8(s32, s32, s32);
void func_800E2594(u32, void*);
void* asset_load(s32);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void ml_vec3f_copy(f32[3], f32[3]);
void ml_vec3f_translate_scale(f32*, f32*, s32);
void func_800E3980(f32*);
f32 ml_vec3f_magnitude_sq(f32[3]);
void func_800EFA98(f32[3], f32[3], f32);
void ml_vec3f_sum(f32[3], f32[3], f32[3]);
void func_800E2530(f32);
s32 func_800E2720(void*, s32, s32, void*, void*, s32);
void func_800E2A14(s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lensflare/func_808000FC_chlensflare.s")
#else
// NONMATCHING: frame 216 vs 208 (all slots +8), registers, .rodata vs R_80800694/98/9C/A0/A4/A8 labels,
//              add.s operand order, the 1.0f<f16 tail duplicated per branch. Calls/constants/offsets identical.
void func_808000FC_chlensflare(LensFlareActor* arg0, s32 arg1)
{
    f32 spC4[3];
    f32 spB8[3];
    f32 spAC[3];
    f32 spA4[2];
    f32 spA0;
    f32 sp88[3];
    f32 sp7C[3];
    f32 sp6C[3];
    f32 sp60[3];
    f32 sp50[3];
    f32 sp44;
    f32 f16;
    f32 v;
    LensFlareSub* base;
    LensFlareSub* e;
    s32 i;
    s32 s6;

    if (!func_800BFFB4(0, 4, spC4)) {
        return;
    }
    func_800E8830(arg0->unk50, spC4);
    if (func_800E88AC(arg0->unk50, spA4) == 1 || (*(u32*)((u8*)arg0 + 0x64) & 0x100000)) {
        sp50[0] = mlAbsF(spA4[0] - 152.0f);
        sp50[1] = mlAbsF(spA4[0] - 152.0f);
        sp50[2] = mlAbsF(spA4[1] - 114.0f);
        v = (mlAbsF(spA4[1] - 114.0f) * sp50[2] + sp50[1] * sp50[0]) / 19602.0f;
        f16 = v;
        if (arg0->unk34 < v) {
            arg0->unk34 *= 1.35f;
            if (v < arg0->unk34) {
                arg0->unk34 = v;
            } else {
                f16 = arg0->unk34;
            }
        } else {
            arg0->unk34 /= 1.35f;
            if (arg0->unk34 < v) {
                arg0->unk34 = v;
            } else {
                f16 = arg0->unk34;
            }
        }
    } else {
        if (arg0->unk34 < 1.01f) {
            arg0->unk34 *= 1.35f;
        }
        if (1.0f < arg0->unk34) {
            arg0->unk34 = 1.01f;
            return;
        }
        f16 = arg0->unk34;
    }
    if (1.0f < f16) {
        return;
    }
    spA4[0] = 304.0f - spA4[0];
    spA0 = f16;
    spA4[1] = 228.0f - spA4[1];
    func_800E40DC(spA4[0], spA4[1], spB8, (s32*)spAC);
    ml_getdiff_vec3f(spAC, spB8, spC4);
    base = D_808008F4_chlensflare[arg0->unk24].unk0;
    i = 0;
    e = base;
    if (base->unkC != 0) {
        do {
            i++;
            e++;
        } while (e->unkC != 0);
    }
    e = (LensFlareSub*)((u8*)base + i * 0x10);
    if (e->unk0 != 0) {
        ml_vec3i_assign_value((s32*)sp88, e->unk0, e->unk1, e->unk2);
        func_800B99CC(arg1, (s32)((f32)e->unk3 * (1.0f - spA0)), (s32*)sp88);
    }
    s6 = 0;
    func_800E2588(0);
    func_800E24F8(base->unk0, base->unk1, base->unk2);
    func_800E2594(arg1, asset_load(0x9D2));
    if (base->unkC == 0) {
        goto done;
    }
    sp44 = 1.0f - spA0;
    e = base;
    do {
        i = (s32)((f32)e->unk3 * sp44);
        if (i == s6) {
            i++;
        }
        s6 = i;
        func_800E24F8(e->unk0, e->unk1, e->unk2);
        v = e->unk4 + spA0;
        ml_vec3f_assign_value(spB8, v, v, v);
        ml_vec3f_copy(sp7C, spC4);
        ml_vec3f_translate_scale(sp7C, spAC, e->unk8);
        func_800E3980(sp60);
        ml_getdiff_vec3f(sp6C, sp7C, sp60);
        if (400000000.0f < ml_vec3f_magnitude_sq(sp6C)) {
            func_800EFA98(sp6C, sp6C, 20000.0f);
            ml_vec3f_sum(sp7C, sp60, sp6C);
        }
        switch (e->unkC) {
        case 1:
            func_800E2530(0.0f);
            func_800E2720(arg1, 0, 0, sp7C, spB8, i);
            break;
        case 2:
            func_800E2530(45.0f);
            func_800E2720(arg1, 0, 0, sp7C, spB8, i);
            break;
        case 3:
            func_800E2720(arg1, 1, 0, sp7C, spB8, i);
            break;
        }
        e = (LensFlareSub*)((u8*)e + 0x10);
    } while (e->unkC != 0);
done:
    func_800E2A14(arg1);
    *(u8*)((u8*)arg0 + 0x65) &= 0xFFEF;
}
#endif

s32 func_80800634_chlensflare(LensFlareActor *this, s32 arg1, s32 arg2) {
    if (arg1 == 0x95) {
        this->unk50 = func_800E8714(0);
        return 1;
    }
    return 0;
}

extern ActorData D_80800928_chlensflare;
ActorData* chlensflare_entrypoint_1()
{
    return &D_80800928_chlensflare;
}
