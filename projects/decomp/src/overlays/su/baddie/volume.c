#include "common.h"
#include "core1/mlmtx.h"
#include "core2/1EB5980.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1EDCA30.h"

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/volume/subaddievolume_entrypoint_0.s")
#else
// NONMATCHING: stack frame 8 bytes smaller (i*3 kept as a spilled induction variable), registers and scheduling
s32 func_80103D98(Unk80132ED0 *);
f32 func_80103F38(Actor *, f32 *);
f32 *func_801027F4(Actor *);
void *func_800ADE2C(void *, s32);
void func_80019AA0(void *, void *);
void func_800198D4(f32 *, f32 *);
void func_80019994(f32 *, f32 *);
void func_80019224(f32 *, f32 *);

s32 subaddievolume_entrypoint_0(Actor *arg0, f32 *arg1, s32 arg2, s32 arg3, s32 *arg4) {
    s16 *vol;
    void *sp114;
    s32 sp100;
    s32 total;
    u8 *sp108;
    u8 *sp104;
    f32 sp120[16];
    f32 spDC[3];
    f32 spD0[3];
    f32 spAC[3];
    f32 spB8[3];
    f32 sp9C[3];
    f32 spF0[3];
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s32 r;
    u8 *e;
    f32 *out;
    f32 *out2;
    f32 *q;
    f32 f20;
    f32 f26;

    if (arg0 == NULL) {
        return 0;
    }
    if (!arg0->unk7C_12) {
        return -1;
    }
    vol = (s16 *)func_80103D98(arg0->unk0);
    sp114 = (void *)func_801040A8(arg0);
    if (sp114 == NULL || vol == NULL) {
        n = ml_min_i(arg2 * 3, arg3);
        f26 = func_80103F38(arg0, spF0);
        out = arg1;
        for (i = 0; i < n; i++) {
            f20 = rand_fBounded(0.0f, 359.0f);
            func_800EEC30(out, f20, rand_fBounded(0.0f, 359.0f), f26);
            ml_vec3f_add(out, spF0);
            out += 3;
        }
        return n;
    }
    sp108 = (u8 *)vol + vol[0] * 24 + 8;
    sp104 = sp108 + vol[1] * 16;
    total = vol[0] + vol[1] + vol[2];
    if (arg4 != NULL) {
        sp100 = *arg4;
    } else {
        sp100 = 0;
    }
    if (sp100 >= total) {
        sp100 = 0;
    }
    func_80019CD4();
    func_80019750(arg0->position, func_801027F4(arg0), arg0->scale, NULL);
    mlMtxGet((MtxF *)sp120);
    i = 0;
    while (i < arg3) {
        if (arg4 != NULL) {
            *arg4 = sp100 + 1;
        }
        if (sp100 < vol[0]) {
            e = (u8 *)vol + (vol[0] - sp100) * 24 - 16;
            out = &arg1[i * 3];
            out2 = out;
            for (j = 0; j < arg2; j++) {
                ml_vec3s_to_vec3f(spDC, (s16 *)(e + 0xC));
                spD0[0] = (f32)e[0x12] * 2.0f;
                spD0[1] = (f32)e[0x13] * 2.0f;
                spD0[2] = (f32)e[0x14] * 2.0f;
                func_80019AA0(sp120, func_800ADE2C(sp114, ((s8 *)e)[0x16]));
                func_80019994(spDC, spD0);
                q = out2;
                for (k = 0; k < 3; k++) {
                    *q++ = rand_fBounded((f32)((s16 *)e)[k], (f32)((s16 *)e)[k + 3]);
                }
                r = rand_iBounded(0, 3);
                if (rand_percentChance(0.5f)) {
                    out2[r] = (f32)((s16 *)e)[r];
                } else {
                    out2[r] = (f32)((s16 *)e)[r + 3];
                }
                func_80019224(out, out);
                out += 3;
                out2 += 3;
                i++;
                if (i >= arg3) {
                    return i;
                }
                mlMtxPop();
            }
        } else if (sp100 < vol[0] + vol[1]) {
            e = sp108 + (vol[0] + vol[1] - sp100 - 1) * 16;
            out = &arg1[i * 3];
            for (j = 0; j < arg2; j++) {
                ml_vec3s_to_vec3f(spB8, (s16 *)(e + 4));
                spAC[0] = (f32)e[0xA] * 2.0f;
                spAC[1] = (f32)e[0xB] * 2.0f;
                spAC[2] = (f32)e[0xC] * 2.0f;
                spAC[0] += 90.0f;
                func_80019AA0(sp120, func_800ADE2C(sp114, ((s8 *)e)[0xE]));
                func_800198D4(spB8, spAC);
                ml_vec3f_getVecFromYaw(out, rand_fBounded(0.0f, 359.0f), (f32)((s16 *)e)[0]);
                f20 = (f32)((s16 *)e)[1];
                out[1] = rand_fBounded(f20 * -0.5f, f20 * 0.5f);
                func_80019224(out, out);
                out += 3;
                i++;
                if (i >= arg3) {
                    return i;
                }
                mlMtxPop();
            }
        } else {
            e = sp104 + (total - sp100) * 12 - 12;
            out = &arg1[i * 3];
            for (j = 0; j < arg2; j++) {
                ml_vec3s_to_vec3f(sp9C, (s16 *)(e + 2));
                func_80019AA0(sp120, func_800ADE2C(sp114, ((s8 *)e)[9]));
                mlMtxTranslate(sp9C[0], sp9C[1], sp9C[2]);
                f20 = rand_fBounded(0.0f, 359.0f);
                func_800EEC30(out, f20, rand_fBounded(0.0f, 359.0f), (f32)((s16 *)e)[0]);
                func_80019224(out, out);
                out += 3;
                i++;
                if (i >= arg3) {
                    return i;
                }
                mlMtxPop();
            }
        }
        sp100++;
        if (sp100 >= total) {
            sp100 = 0;
        }
    }
    return i;
}
#endif
