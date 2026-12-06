#include "common.h"
#include "core2/1ED8C80.h"
#include "core2/1EDFED0.h"
#include "core2/1EC8070.h"
#include "core2/1EB2840.h"

typedef struct {
    f32 unk18[3];
    u32 unk24;
    f32 unk28[3];
    f32 unk34;
} EggMoveData;

typedef struct {
    u8 pad0[0xC];
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 unkF;
    f32 unk10;
    u8 pad14[0x20];
    s32 unk34;
} EggMoveMem;

#define EGGMOVE(a) ((EggMoveData *)(a)->actorData)

typedef struct {
    u8 pad0[0x8];
    s32 unk8;
} EggMoveHit;

EggMoveHit *func_800FAB50(f32 *, f32 *, f32 *, s32, f32);
void func_800EA600(void *, Unk80132ED0 *);
void func_800EA614(void);
void func_800F1988(f32 *, f32 *, f32 *);
void func_800F059C(f32 *, f32 *, f32 *);
void _sueggmove_entrypoint_0();
void func_80800000_sueggmove(Actor *arg0, f32 *arg1, f32 *arg2);
void func_80800108_sueggmove();
void func_8080012C_sueggmove(Actor *arg0);
void sueggmove_entrypoint_8(Actor *arg0, s32 arg1);

void func_80800000_sueggmove(Actor *arg0, f32 *arg1, f32 *arg2) {
    f32 dt;
    f32 sp20[3];

    dt = time_getDelta();
    EGGMOVE(arg0)->unk28[1] += EGGMOVE(arg0)->unk34 * dt;
    if (EGGMOVE(arg0)->unk28[1] < arg0->unk54 * dt) {
        EGGMOVE(arg0)->unk28[1] = arg0->unk54 * dt;
    }
    ml_getScaledVec3f(sp20, EGGMOVE(arg0)->unk28, dt);
    ml_vec3f_sum(arg2, arg1, sp20);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/eggmove/sueggmove_entrypoint_0.s")
#else
// NONMATCHING: original also stores a1 to its home slot (sw a1,28(sp)); dead store only
void sueggmove_entrypoint_0(Unk80132ED0 *arg0, Unk80132ED0 *arg1) {
    func_80106790(arg1)->unk3C = arg0;
}
#endif

Unk80132ED0 *sueggmove_entrypoint_1(Unk80132ED0 *arg0) {
    return func_80106790(arg0)->unk3C;
}

s32 sueggmove_entrypoint_2(Unk80132ED0 *arg0) {
    return ((EggMoveMem *)actor_getAdditionalMem(func_80106790(arg0), 0))->unk34;
}

void func_80800108_sueggmove(EggMoveMem *arg0) {
    if (arg0->unkD == 0) {
        arg0->unkC = 1;
        arg0->unkD = 8;
    }
}

void func_8080012C_sueggmove(Actor *arg0) {
    EggMoveMem *mem;
    f32 sp40[3];
    f32 sp34[3];
    EggMoveHit *hit;

    mem = actor_getAdditionalMem(arg0, 0);
    mem->unkC = 0;
    func_80800000_sueggmove(arg0, arg0->position, sp34);
    func_800EA600(_sueggmove_entrypoint_0, arg0->unk0);
    hit = func_800FAB50(arg0->position, sp34, sp40, 0x24200A0, 15.0f);
    func_800EA614();
    if (hit != NULL) {
        if (mem->unkE == 0) {
            ml_vec3f_clear(EGGMOVE(arg0)->unk28);
            func_800F1988(sp40, &arg0->rotation[0], &arg0->rotation[1]);
            arg0->rotation[0] = ml_normalizeAngle_f(arg0->rotation[0] - 90.0f);
        } else {
            func_800F059C(EGGMOVE(arg0)->unk28, EGGMOVE(arg0)->unk28, sp40);
            EGGMOVE(arg0)->unk28[1] = ml_max_f(EGGMOVE(arg0)->unk28[1], 250.0f);
            func_80800108_sueggmove(mem);
        }
        mem->unk34 = hit->unk8;
    }
    ml_vec3f_copy(arg0->position, sp34);
    mem->unk10 = -9000.0f;
}

s32 sueggmove_entrypoint_3(Actor *arg0) {
    return ((EggMoveMem *)actor_getAdditionalMem(arg0, 0))->unkC;
}

void sueggmove_entrypoint_4(Actor *arg0) {
    EggMoveMem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    arg0->unk54 = 0.0f;
    EGGMOVE(arg0)->unk34 = 0.0f;
    ml_vec3f_clear(EGGMOVE(arg0)->unk18);
    mem->unkC = 0;
    mem->unkE = 0;
    mem->unkF = 0;
    mem->unkD = 0;
    sueggmove_entrypoint_8(arg0, 1);
}

void sueggmove_entrypoint_5(Actor *arg0, s32 arg1) {
    ((EggMoveMem *)actor_getAdditionalMem(arg0, 0))->unkE = arg1;
}

void sueggmove_entrypoint_6(Actor *arg0, f32 arg1, f32 arg2) {
    EGGMOVE(arg0)->unk34 = arg1;
    arg0->unk54 = arg2;
}

void sueggmove_entrypoint_7(Actor *arg0, f32 *arg1) {
    ml_vec3f_copy(EGGMOVE(arg0)->unk28, arg1);
}

void sueggmove_entrypoint_8(Actor *arg0, s32 arg1) {
    ((EggMoveMem *)actor_getAdditionalMem(arg0, 0))->unkF = arg1;
}

void sueggmove_entrypoint_9(Actor *arg0) {
    EggMoveMem *mem;
    f32 sp20[3];

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->unkD != 0) {
        mem->unkD--;
    }
    ml_vec3f_copy(sp20, arg0->position);
    if (mem->unkF == 1) {
        func_8080012C_sueggmove(arg0);
    }
    ml_getdiff_vec3f(EGGMOVE(arg0)->unk18, arg0->position, sp20);
}

void sueggmove_entrypoint_10(f32 *arg0, f32 *arg1) {
    f32 sp24[3];

    func_800FAB50(arg0, arg1, sp24, 0x24200A0, 15.0f);
}
