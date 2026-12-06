#include "common.h"

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ Vec3f unk1C;
    /* 0x28 */ Vec3f unk28;
    /* 0x34 */ f32 unk34;
    /* 0x38 */ f32 unk38;
    /* 0x3C */ f32 unk3C[3];
    /* 0x48 */ s32 unk48[3];
    /* 0x54 */ s32 unk54;
    /* 0x58 */ s16 unk58;
    /* 0x5A */ s16 unk5A;
    /* 0x5C */ s16 unk5C;
    /* 0x5E */ s16 unk5E;
    /* 0x60 */ u8 unk60_1 : 7;
    /* 0x60 */ u8 unk60_0 : 1;
    /* 0x61 */ u8 unk61;
    /* 0x62 */ u8 unk62;
    /* 0x63 */ u8 unk63;
} Sumumbofx;

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ Vec3f unk10;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28;
} SumumbofxSub;

void func_800C8CB8(s32, f32 *);
void func_800C8B84(s32);
void ml_vec3i_copy(s32 *, s32 *);
void ml_vec3f_copy(f32 *, f32 *);
void sumumbofx_entrypoint_20(Sumumbofx *, f32);
f32 rand_fBounded(f32, f32);
void sumumbofx_entrypoint_13(Sumumbofx *);
void func_800F3214(f32 *, f32 *, f32 *, f32);
void func_800C8E84(s32, u32 *);
u32 *func_80100074(Actor *, u32, u32);
void *actor_getAdditionalMem(Actor *, u32);
s32 func_800C8A98(void);
void func_800C8D4C(s32, f32 *);
extern Vec3f D_808014DC_sumumbofx;

/* dl1 unit prototypes */
f32 ml_map_f(f32, f32, f32, f32, f32);
f32 time_getDelta(void);
s32 sumumbofx_entrypoint_5(Sumumbofx *, f32);
void sumumbofx_entrypoint_8(Sumumbofx *, s32);
void sumumbofx_entrypoint_2(Sumumbofx *);
void sumumbofx_entrypoint_9(Sumumbofx *, s32);
void func_8080060C_sumumbofx(Sumumbofx *, SumumbofxSub *, f32);
void sumumbofx_entrypoint_14(Sumumbofx *);
void sumumbofx_entrypoint_6(Sumumbofx *, f32, f32, s32, s32, f32 *, f32 *, f32 *);
void func_808003E4_sumumbofx(Sumumbofx *, f32, f32);
void ml_vec3f_getVecFromYaw(f32 *, f32, f32);
void ml_vec3f_add(f32 *, f32 *);
void func_800EF5A0(f32 *, f32 *, f32, f32, f32);
void func_800EF4E4(f32 *, f32, f32, f32, f32, f32);
void sumumbofx_entrypoint_7(Sumumbofx *, f32, s32, s32, f32 *, f32 *, f32 *);
void *asset_load(s32);
void func_800E2588(u32);
void func_800E2594(u32, void *);
void func_800E24D8(s32);
void func_800E2720(void *, u8, s32, void *, f32 *, s32);
void func_800E2A14(s32);
void ml_vec3f_assign_value(f32 *, f32, f32, f32);
extern Vec3f D_808014D0_sumumbofx;
u32 character_getActiveIndex(void);
void character_getCoords(s32, f32 *);
f32 ml_vec3f_distance_sq(f32 *, f32 *);
void func_800B99CC(s32, s32, f32 *);
f32 sumumbofx_entrypoint_26(Sumumbofx *);
s32 timer_reachedZero(f32 *);
void func_800FCAE0(u32, u32, u32);

void sumumbofx_entrypoint_0(Actor *arg0, s32 arg1, s32 arg2, s16 arg3) {
    Sumumbofx *mem;
    func_80100074(arg0, arg1, arg2 * 0x2C + 0x64);
    mem = actor_getAdditionalMem(arg0, arg1);
    mem->unk0 = arg3;
    mem->unk58 = arg2;
    ml_vec3f_copy(mem->unk1C.f, arg0->position);
    mem->unk63 = 0;
}

void func_800FCA90(u32);
void func_800FCAE0(u32, u32, u32);

void sumumbofx_entrypoint_1(Actor *arg0, u32 arg1) {
    Sumumbofx *mem = actor_getAdditionalMem(arg0, arg1);
    if (mem->unk5E != 0) {
        sumumbofx_entrypoint_13(mem);
    }
    switch (mem->unk62) {
    case 1:
        break;
    case 2:
        func_800FCAE0(0x1C, 0, 0x4E20);
        func_800FCA90(0x1C);
        break;
    }
    func_80100074(arg0, arg1, 0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/mumbofx/sumumbofx_entrypoint_2.s")
#else
// NONMATCHING: rodata-vs-late_rodata relocs, register choice, store order
void sumumbofx_entrypoint_2(Sumumbofx *arg0) {
    SumumbofxSub *p;
    f32 z;
    s32 i;

    z = 0.0f;
    arg0->unk5A = 0;
    arg0->unk5C = 0;
    arg0->unk60_1 = 0;
    arg0->unk5E = 0;
    arg0->unk61 = 0;
    arg0->unk62 = 2;
    arg0->unk54 = -1;
    arg0->unk10 = 0.0f;
    arg0->unk14 = 0.0f;
    arg0->unk18 = 0.0f;
    arg0->unk4 = 0.0f;
    arg0->unkC = 1.0f;
    i = 0;
    if (arg0->unk58 > 0) {
        p = (SumumbofxSub *)((u8 *)arg0 + 0x64);
        do {
            p->unk1C = 0.0f;
            p->unk24 = rand_fBounded(0.4f, 0.8f);
            p->unk20 = rand_fBounded(z, p->unk24);
            p->unk0 = rand_fBounded(z, 359.0f);
            p->unk4 = 0.0f;
            p->unkC = rand_fBounded(8.0f, 16.0f);
            p->unk8 = rand_fBounded(8.0f, 16.0f);
            i++;
            p = (SumumbofxSub *)((u8 *)p + 0x2C);
        } while (i < arg0->unk58);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/mumbofx/sumumbofx_entrypoint_3.s")
#else
// NONMATCHING: 0.4f/0.8f/359.0f load from .rodata instead of late_rodata R_8080147C/80/84_sumumbofx
void sumumbofx_entrypoint_3(Sumumbofx *arg0, f32 arg1) {
    SumumbofxSub *p;
    s32 i;

    p = (SumumbofxSub *)((u8 *)arg0 + 0x64);
    i = 0;
    if (arg0->unk58 > 0) {
        do {
            p->unk24 = rand_fBounded(0.4f, 0.8f);
            p->unk20 = rand_fBounded(0.0f, p->unk24);
            p->unk0 = rand_fBounded(0.0f, 359.0f);
            p->unk4 = rand_fBounded(0.0f, arg1);
            p->unkC = rand_fBounded(8.0f, 16.0f);
            p->unk8 = rand_fBounded(8.0f, 16.0f);
            i++;
            p = (SumumbofxSub *)((u8 *)p + 0x2C);
        } while (i < arg0->unk58);
    }
}
#endif

void sumumbofx_entrypoint_4(Sumumbofx *arg0) {
    SumumbofxSub *p;
    s32 i;

    arg0->unk8 = 0.0f;
    p = (SumumbofxSub *)((u8 *)arg0 + 0x64);
    i = 0;
    if (arg0->unk58 > 0) {
        do {
            p->unk28 = 1.0f;
            arg0->unk8 = arg0->unk8 + 1.0f;
            i++;
            p = (SumumbofxSub *)((u8 *)p + 0x2C);
        } while (i < arg0->unk58);
    }
    if (arg0->unk4 != 1.0f) {
        arg0->unk4 = 1.0f;
        arg0->unk60_0 = 1;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/mumbofx/func_808003E4_sumumbofx.s")
#else
// NONMATCHING: frame 8 too big, extra loop guard branch (while vs do-while)
void func_8010D254(f32 *);
void ml_vec3f_getVecFromYaw(f32 *, f32, f32);
void ml_vec3f_add(f32 *, f32 *);
void ml_vec3f_apply_scale(f32 *, f32);

void func_808003E4_sumumbofx(Sumumbofx *arg0, f32 arg1, f32 arg2) {
    f32 *ptr;
    Vec3f sp28;
    Vec3f sp34;
    f32 f;

    func_8010D254(sp28.f);
    ml_vec3f_getVecFromYaw(sp34.f, *(f32 *)&arg0->unk0, arg2);
    sp34.f[1] = arg0->unk4 * 0.75f;
    if (arg1 < sp34.f[1]) {
        f = sp34.f[1];
        f -= arg1;
        while (arg1 < f) {
            f -= arg1;
        }
        sp34.f[1] = f;
    }
    ml_vec3f_add(sp34.f, sp28.f);
    ml_vec3f_apply_scale(sp34.f, 1.0f - arg0->unk28.f[0]);
    ptr = (f32 *)((u8 *)arg0 + 0x10);
    ml_vec3f_apply_scale(ptr, arg0->unk28.f[0]);
    ml_vec3f_add(ptr, sp34.f);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/mumbofx/sumumbofx_entrypoint_5.s")
#else
// NONMATCHING: rodata-vs-late_rodata reloc names, register choice and scheduling
s32 sumumbofx_entrypoint_5(Sumumbofx *arg0, f32 arg1) {
    SumumbofxSub *p;
    f32 v;
    s32 i;
    s32 idx;

    arg0->unk8 = 0.0f;
    idx = 0;
    i = 0;
    if (arg0->unk58 > 0) {
        p = (SumumbofxSub *)((u8 *)arg0 + 0x64);
        do {
            if (idx <= arg0->unk5A) {
                if (p->unk28 < 0.98f) {
                    v = (1.0f - p->unk28) * 0.075f;
                    if (v < 0.02f) {
                        v = 0.02f;
                    }
                    p->unk28 += v;
                } else {
                    p->unk28 = 1.0f;
                    i++;
                }
            }
            arg0->unk8 += p->unk28;
            idx++;
            p = (SumumbofxSub *)((u8 *)p + 0x2C);
        } while (idx < arg0->unk58);
    }
    arg0->unk5A = ml_map_f(arg0->unk18, 0.0f, arg1, 0.0f, (f32)arg0->unk58);
    arg0->unk18 += time_getDelta();
    return i >= arg0->unk58;
}
#endif

typedef struct {
    u8 pad0[0x60];
    u32 unk60_1 : 7;
    u32 unk60_rest : 25;
} SumumbofxW;

f32 func_80013970(f32);

void func_8080060C_sumumbofx(Sumumbofx *arg0, SumumbofxSub *arg1, f32 arg2) {
    f32 base;

    base = (1.0f - arg1->unk28) * 0.25f + arg1->unk28 * arg0->unkC;
    arg1->unk20 += time_getDelta();
    if (arg1->unk24 <= arg1->unk20) {
        arg1->unk20 -= arg1->unk24;
    }
    switch (((SumumbofxW *)arg0)->unk60_1) {
    case 2:
        arg2 = 1.0f - arg2;
    case 1:
        arg1->unk1C = (func_80013970(ml_map_f(arg1->unk20, 0.0f, arg1->unk24, 0.0f, 180.0f)) * 0.7f + 0.3f) * (arg2 * base);
        break;
    case 0:
        arg1->unk28 += 0.02f;
        if (1.0f < arg1->unk28) {
            arg1->unk28 = 1.0f;
        }
    case 3:
        arg1->unk1C = (func_80013970(ml_map_f(arg1->unk20, 0.0f, arg1->unk24, 0.0f, 180.0f)) * 0.7f + 0.3f) * base;
        break;
    }
}

void sumumbofx_entrypoint_6(Sumumbofx *arg0, f32 arg1, f32 arg2, s32 arg3, s32 arg4, f32 *arg5, f32 *arg6, f32 *arg7) {
    SumumbofxSub *p;
    f32 f;
    s32 i;

    f = sumumbofx_entrypoint_26(arg0);
    p = (SumumbofxSub *)((u8 *)arg0 + 0x64) + arg3;
    for (i = arg3; i < arg4; i++, p++) {
        func_8080060C_sumumbofx(arg0, p, f);
        p->unk4 += p->unk8;
        if (arg1 < p->unk4) {
            p->unk4 = 0.0f;
            if (arg0->unk60_1 != 1 && arg0->unk60_1 != 2) {
                p->unk1C = 0.25f;
            }
        }
        p->unk0 += p->unkC;
        if (p->unk0 > 359.0f) {
            p->unk0 = 0.0f;
        }
        ml_vec3f_getVecFromYaw(p->unk10.f, p->unk0, arg2);
        p->unk10.f[1] = p->unk4;
        ml_vec3f_add(p->unk10.f, arg5);
        if (arg7 != NULL) {
            func_800EF5A0(p->unk10.f, arg7, p->unk10.f[0], p->unk10.f[1], p->unk10.f[2]);
        }
        if (arg6 != NULL) {
            ml_vec3f_add(p->unk10.f, arg6);
        }
        if (p->unk28 < 1.0f) {
            func_808003E4_sumumbofx((Sumumbofx *)p, 125.0f, 40.0f);
        }
    }
    if (arg6 != NULL) {
        ml_vec3f_copy(arg0->unk1C.f, arg6);
    }
}

void sumumbofx_entrypoint_7(Sumumbofx *arg0, f32 arg1, s32 arg2, s32 arg3, f32 *arg4, f32 *arg5, f32 *arg6) {
    SumumbofxSub *p;
    f32 f;
    s32 i;

    f = sumumbofx_entrypoint_26(arg0);
    p = (SumumbofxSub *)((u8 *)arg0 + 0x64) + arg2;
    for (i = arg2; i < arg3; i++, p++) {
        func_8080060C_sumumbofx(arg0, p, f);
        p->unk4 += p->unk8 * 0.15f;
        if (p->unk4 > 359.0f) {
            while (p->unk4 > 359.0f) {
                p->unk4 -= 360.0f;
            }
            if (arg0->unk60_1 != 1 && arg0->unk60_1 != 2) {
                p->unk1C = 0.25f;
            }
        }
        p->unk0 += p->unkC * 0.3f;
        if (p->unk0 > 359.0f) {
            p->unk0 = 0.0f;
        }
        func_800EF4E4(p->unk10.f, p->unk4, p->unk0, 0.0f, 0.0f, arg1);
        ml_vec3f_add(p->unk10.f, arg4);
        if (arg6 != NULL) {
            func_800EF5A0(p->unk10.f, arg6, p->unk10.f[0], p->unk10.f[1], p->unk10.f[2]);
        }
        if (arg5 != NULL) {
            ml_vec3f_add(p->unk10.f, arg5);
        }
        if (p->unk28 < 1.0f) {
            func_808003E4_sumumbofx((Sumumbofx *)p, 125.0f, 40.0f);
        }
    }
    if (arg5 != NULL) {
        ml_vec3f_copy(arg0->unk1C.f, arg5);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/mumbofx/sumumbofx_entrypoint_8.s")
#else
// NONMATCHING: stack slot 4 off, v0/v1 register, rodata-vs-late_rodata reloc
void sumumbofx_entrypoint_8(Sumumbofx *arg0, s32 arg1) {
    SumumbofxSub *p;
    Vec3f sp74;
    Vec3f sp68;
    s32 i;
    s32 n;
    void *res;

    sp74 = D_808014D0_sumumbofx;
    arg0->unk61 = 1;
    res = asset_load(arg0->unk0);
    func_800E2588(2);
    func_800E2594(arg1, res);
    func_800E24D8(1);
    n = arg0->unk58;
    i = 0;
    if (n > 0) {
        p = (SumumbofxSub *)((u8 *)arg0 + 0x64);
        do {
            if (p->unk1C > 0.005f) {
                ml_vec3f_assign_value(sp68.f, p->unk1C, p->unk1C, p->unk1C);
                func_800E2720((void *)arg1, 0, 0, p->unk10.f, sp68.f, (s32)(arg0->unk4 * 127.0f + 128.0f));
                n = arg0->unk58;
            }
            i++;
            p = (SumumbofxSub *)((u8 *)p + 0x2C);
        } while (i < n);
    }
    func_800E2A14(arg1);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/mumbofx/sumumbofx_entrypoint_9.s")
#else
// NONMATCHING: branch-likely (bc1tl + hoisted lw) vs plain bc1t/nop, shared tail lw and v0/t9 register only
void sumumbofx_entrypoint_9(Sumumbofx *arg0, s32 arg1) {
    f32 f;
    f32 sp40[3];
    f32 d;

    if (arg0->unk54 == -1) {
        return;
    }
    switch (((SumumbofxW *)arg0)->unk60_1) {
    case 1:
        f = ml_map_f(arg0->unk10, arg0->unk14, 0.0f, 0.0f, 1.0f);
        break;
    case 0:
    case 3:
        f = 1.0f;
        break;
    case 2:
        f = ml_map_f(arg0->unk10, arg0->unk14, 0.0f, 1.0f, 0.0f);
        break;
    }
    if (arg0->unk63 != 0) {
        character_getCoords(character_getActiveIndex(), sp40);
        d = ml_vec3f_distance_sq(arg0->unk28.f, sp40);
        if (!(d < arg0->unk34)) {
            if (arg0->unk38 < d) {
                f = 0.0f;
            } else {
                f *= ml_map_f(d, arg0->unk34, arg0->unk38, 1.0f, 0.0f);
            }
        }
    }
    func_800B99CC(arg1, (s32)((f32)arg0->unk54 * f), arg0->unk48);
}
#endif

s32 sumumbofx_entrypoint_10(Sumumbofx *arg0) {
    return 255.0f - arg0->unk4 * (arg0->unk8 / arg0->unk58) * 255.0f;
}

void sumumbofx_entrypoint_11(Sumumbofx *arg0, f32 *arg1) {
    func_800C8CB8(arg0->unk5E, arg1);
}

void func_80800F8C_sumumbofx(Sumumbofx *arg0) {
    Vec3f sp24;
    Vec3f sp18;
    sp18 = D_808014DC_sumumbofx;
    func_800F3214(sp24.f, sp18.f, arg0->unk3C, arg0->unk4);
    func_800C8E84(arg0->unk5E, (u32 *)sp24.f);
}

void sumumbofx_entrypoint_12(Sumumbofx *arg0, f32 *arg1, f32 *arg2, s32 *arg3) {
    ml_vec3i_copy(arg0->unk3C, arg3);
    arg0->unk5E = func_800C8A98();
    func_80800F8C_sumumbofx(arg0);
    sumumbofx_entrypoint_11(arg0, arg1);
    func_800C8D4C(arg0->unk5E, arg2);
}

void sumumbofx_entrypoint_13(Sumumbofx *arg0) {
    func_800C8B84(arg0->unk5E);
}

void sumumbofx_entrypoint_14(Sumumbofx *arg0) {
    f32 sp40[6];
    f32 f;
    f32 d;
    f32 g;

    switch (arg0->unk60_1) {
    case 2:
        f = 1.0f - sumumbofx_entrypoint_26(arg0);
        arg0->unk60_0 = (f != arg0->unk4);
        arg0->unk4 = f;
        break;
    case 1:
        f = sumumbofx_entrypoint_26(arg0);
        arg0->unk60_0 = (f != arg0->unk4);
        arg0->unk4 = f;
        break;
    }
    if (arg0->unk61 != 0 && arg0->unk4 > 0.1f && arg0->unk62 == 2) {
        if (arg0->unk63 != 0) {
            character_getCoords(character_getActiveIndex(), sp40);
            d = ml_vec3f_distance_sq(arg0->unk28.f, sp40);
            if (d < arg0->unk34) {
                g = 1.0f;
            } else if (arg0->unk38 < d) {
                g = 0.0f;
            } else {
                g = ml_map_f(d, arg0->unk34, arg0->unk38, 1.0f, 0.0f);
            }
        } else {
            g = 1.0f;
        }
        func_800FCAE0(0x1C, (s32)(arg0->unk4 * 20000.0f * g), 0x1F4);
    }
    arg0->unk61 = 0;
    timer_reachedZero(&arg0->unk10);
    if (arg0->unk60_0) {
        arg0->unk60_0 = 0;
        if (arg0->unk5E != 0) {
            func_80800F8C_sumumbofx(arg0);
        }
    }
}

void sumumbofx_entrypoint_15(Sumumbofx *arg0, f32 arg1) {
    arg0->unk60_1 = 1;
    sumumbofx_entrypoint_20(arg0, arg1);
}

void sumumbofx_entrypoint_16(Sumumbofx *arg0, f32 arg1) {
    arg0->unk60_1 = 2;
    sumumbofx_entrypoint_20(arg0, arg1);
}

void sumumbofx_entrypoint_17(Sumumbofx *arg0, f32 arg1) {
    arg0->unk60_1 = 0;
    sumumbofx_entrypoint_20(arg0, arg1);
}

void sumumbofx_entrypoint_18(Sumumbofx *arg0, f32 arg1) {
    arg0->unk60_1 = 3;
    sumumbofx_entrypoint_20(arg0, arg1);
}

void sumumbofx_entrypoint_19(Sumumbofx *arg0, s32 arg1) {
    arg0->unk62 = arg1;
}

void sumumbofx_entrypoint_20(Sumumbofx *arg0, f32 arg1) {
    arg0->unk10 = arg1;
    arg0->unk14 = arg1;
}

f32 sumumbofx_entrypoint_21(Sumumbofx *arg0) {
    return arg0->unk10;
}

f32 sumumbofx_entrypoint_22(Sumumbofx *arg0) {
    return arg0->unk4;
}

void sumumbofx_entrypoint_23(Sumumbofx *arg0, f32 arg1) {
    arg0->unk4 = arg1;
}

void sumumbofx_entrypoint_24(Sumumbofx *arg0, f32 arg1) {
    arg0->unkC = arg1;
}

void sumumbofx_entrypoint_25(Sumumbofx *arg0, s32 arg1, s32 *arg2) {
    arg0->unk54 = arg1;
    ml_vec3i_copy(arg0->unk48, arg2);
}

f32 sumumbofx_entrypoint_26(Sumumbofx *arg0) {
    return 1.0f - arg0->unk10 / arg0->unk14;
}

s32 sumumbofx_entrypoint_27(Sumumbofx *arg0) {
    return sumumbofx_entrypoint_21(arg0) <= 0.0f;
}

void sumumbofx_entrypoint_28(Sumumbofx *arg0, f32 *arg1, f32 arg2, f32 arg3) {
    arg0->unk63 = 1;
    ml_vec3f_copy(arg0->unk28.f, arg1);
    arg0->unk34 = arg2 * arg2;
    arg0->unk38 = arg3 * arg3;
}
