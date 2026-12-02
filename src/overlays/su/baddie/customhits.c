#include "common.h"

typedef struct {
    f32 unk0[3];
    f32 unkC;
    s32 unk10;
    s32 unk14;
} SuCustomHit;

typedef struct {
    u8 pad0[8];
    u32 pad8_2 : 30;
    u32 unk8_1 : 1;
    u32 unk8_0 : 1;
} SuCustomHitsInfo;

void func_800EC358(Unk80132ED0 *, s32);
void func_80103DFC(Actor*, f32*);
int position_isWithinRangeOf(f32*, f32, f32[3]);
f32 func_800EC75C(Unk80132ED0 *, f32*);
void func_80103328(Actor*);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
SuCustomHit *func_80104124();
Actor* func_80106790(Unk80132ED0 *);
s32 func_80103AA0(Unk80132ED0 *);
s32 func_801040A8(Actor*);
s32 func_800AE0B8(s32);
s32 func_800B2824(s32);
s32 func_801027F4(Actor*);
s32 func_800B1F8C(s32, f32*, s32, f32, s32, s32, f32*, f32, s32, s32);
s32 func_8001211C(void);
f32 func_80103F38(Actor*, f32*);

extern u8 D_80800350_subaddiecustomhits[];

#define ACTOR_UNK6A(a) (((u16 *)&(a)->pad68)[1])

void subaddiecustomhits_entrypoint_0(Actor *arg0, s32 arg1) {
    func_800EC358(arg0->unk0, arg1);
    arg0->unk74_31 = 1;
}

void *subaddiecustomhits_entrypoint_1(void) {
    return D_80800350_subaddiecustomhits;
}

s32 subaddiecustomhits_entrypoint_2(Unk80132ED0 *arg0, f32 *arg1, f32 arg2, s32 arg3, s32 arg4) {
    Actor *actor;
    s32 sp48;
    s32 sp44;
    s32 ret;
    s32 sp3C;
    SuCustomHit *hit;

    actor = func_80106790(arg0);
    sp48 = func_80103AA0(arg0);
    sp3C = func_801040A8(actor);
    if (!sp48 || !func_800AE0B8(sp3C)) {
        return 0;
    }
    sp44 = func_800B2824(sp48);
    if (actor->scale == 0.0f) {
        ret = 0;
    } else {
        ret = func_800B1F8C(sp44, actor->position, func_801027F4(actor), actor->scale, 0, sp3C, arg1, arg2, arg3, arg4);
    }
    if (ret) {
        hit = func_80104124();
        ml_vec3f_copy(hit->unk0, arg1);
        hit->unkC = arg2;
        hit->unk10 = arg0->unk12_1;
        hit->unk14 = func_8001211C();
    }
    return ret;
}

s32 subaddiecustomhits_entrypoint_3(Actor *arg0, f32 *arg1, f32 arg2) {
    f32 sp1C[3];

    func_80103DFC(arg0, sp1C);
    return !position_isWithinRangeOf(sp1C, ACTOR_UNK6A(arg0) * arg0->scale + arg2, arg1);
}

s32 subaddiecustomhits_entrypoint_4(Actor *arg0, f32 *arg1, f32 *arg2) {
    SuCustomHit *hit;
    f32 f;

    hit = func_80104124(arg0);
    if (hit->unk10 == arg0->unk0->unk12_1 && func_8001211C() == hit->unk14) {
        ml_vec3f_copy(arg1, hit->unk0);
        if (arg2) {
            *arg2 = hit->unkC;
        }
        return 1;
    }
    f = func_80103F38(arg0, arg1);
    if (arg2) {
        *arg2 = f;
    }
    return 0;
}

f32 subaddiecustomhits_entrypoint_5(Actor *arg0, f32 *arg1) {
    if (!((SuCustomHitsInfo *)arg0->unk0->unk0)->unk8_1) {
        return func_800EC75C(arg0->unk0, arg1);
    }
    func_80103328(arg0);
    ml_vec3f_copy(arg1, arg0->position);
    return ACTOR_UNK6A(arg0) * arg0->scale * 1.15f;
}
