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
SuCustomHit *func_80104124(Actor*);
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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/customhits/subaddiecustomhits_entrypoint_2.s")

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
