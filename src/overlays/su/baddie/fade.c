#include "su/baddiefade.h"

void func_800F2EE0(s32 *, u8 *);
void func_800F2EFC(s32 *, u8 *);
void func_800F2F20(u8 *, s32 *);
void func_800F2F3C(u8 *, s32 *);
void ml_vec3i_assign_value(s32 *, s32, s32, s32);
void func_800C87DC(s32 *);
s32 ml_clamp_i(s32, s32, s32);
void func_80800450_subaddiefade(s32 *, s32 *);
f32 time_getDelta(void);
void actor_mark_delete(Actor *);
s32 func_80107070(Actor *, s32);

s32 subaddiefade_entrypoint_0(Actor *arg0) {
    return arg0->alpha;
}

void subaddiefade_entrypoint_1(Actor *arg0, s32 arg1) {
    arg0->alpha = arg1;
    arg0->unk79_0 = 0;
}

void subaddiefade_entrypoint_2(Actor *arg0) {
    arg0->alpha = 0;
    arg0->unk79_0 = 1;
}

void subaddiefade_entrypoint_3(Actor *arg0) {
    arg0->unk79_0 = 2;
}

void subaddiefade_entrypoint_4(Actor *arg0) {
    arg0->unk79_0 = 1;
}

void subaddiefade_entrypoint_5(Actor *arg0) {
    arg0->unk79_0 = 3;
}

void subaddiefade_entrypoint_6(Actor *arg0, s32 arg1) {
    s32 v = arg0->alpha + arg1;

    arg0->alpha = (((v > 0xFF) ? 0xFF : v) < 0) ? 0 : ((v > 0xFF) ? 0xFF : v);
}

typedef struct {
    f32 unk0;
    f32 unk4;
} ActorData_subaddiefade;

#define d ((ActorData_subaddiefade *)&arg0->actorData)

void subaddiefade_entrypoint_7(Actor *arg0) {
    s32 v;

    if (arg0->unk74_4) {
        d->unk4 += time_getDelta();
        if (d->unk0 < d->unk4) {
            d->unk4 = d->unk0;
        }
        switch (arg0->unk79_0) {
            case 1:
                arg0->alpha = (d->unk0 != 0.0f) ? (s32)((d->unk4 / d->unk0) * 255.0f) : 0xFF;
                if (arg0->alpha == 0xFF) {
                    arg0->unk79_0 = 0;
                }
                break;
            case 2:
                arg0->alpha = (d->unk0 != 0.0f) ? 0xFF - (s32)((d->unk4 / d->unk0) * 255.0f) : 0;
                if (arg0->alpha == 0) {
                    arg0->unk79_0 = 0;
                }
                break;
        }
    } else {
        switch (arg0->unk79_0) {
            case 1:
                v = arg0->alpha + 7;
                arg0->alpha = (v > 0xFF) ? 0xFF : v;
                if (arg0->alpha == 0xFF) {
                    arg0->unk79_0 = 0;
                }
                break;
            case 2:
                v = arg0->alpha - 7;
                arg0->alpha = (v < 0) ? 0 : v;
                if (arg0->alpha == 0) {
                    if (!func_80107070(arg0, 3)) {
                        actor_mark_delete(arg0);
                    }
                }
                break;
            case 3:
                v = arg0->alpha - 7;
                arg0->alpha = (v < 0) ? 0 : v;
                if (arg0->alpha == 0) {
                    arg0->unk79_0 = 0;
                }
                break;
        }
    }
}

#undef d

void subaddiefade_entrypoint_8(Actor *arg0, s32 arg1) {
    arg0->alpha = ml_clamp_i(arg1, 0, 0xFF);
}

void subaddiefade_entrypoint_9(Actor *arg0, s32 *arg1) {
    func_800F2EE0(arg1, &arg0->unk98);
}

void subaddiefade_entrypoint_10(Actor *arg0, s32 *arg1) {
    func_800F2EFC(arg1, &arg0->unk98);
}

void subaddiefade_entrypoint_11(Actor *arg0, s32 *arg1) {
    s32 sp1C[3];

    if (arg0->unk70_2) {
        func_80800450_subaddiefade(sp1C, arg1);
        func_800F2F20(&arg0->unk98, sp1C);
    } else {
        func_800F2F20(&arg0->unk98, arg1);
    }
}

void subaddiefade_entrypoint_12(Actor *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 sp1C[3];

    ml_vec3i_assign_value(sp1C, arg1, arg2, arg3);
    subaddiefade_entrypoint_11(arg0, sp1C);
}

void subaddiefade_entrypoint_13(Actor *arg0, s32 *arg1) {
    s32 sp1C[3];

    if (arg0->unk70_2) {
        func_80800450_subaddiefade(sp1C, arg1);
        func_800F2F20(&arg0->unk98, sp1C);
    } else {
        func_800F2F3C(&arg0->unk98, arg1);
    }
}

void func_80800450_subaddiefade(s32 *arg0, s32 *arg1) {
    s32 v = (f32)(arg1[0] + arg1[1] + arg1[2]) / 3.0f;

    arg0[0] = v;
    arg0[1] = v;
    arg0[2] = v;
}

void subaddiefade_entrypoint_14(Actor *arg0) {
    s32 sp1C[3];

    func_800C87DC(sp1C);
    subaddiefade_entrypoint_11(arg0, sp1C);
}
