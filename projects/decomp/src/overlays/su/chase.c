#include "common.h"

typedef struct {
    s32 unk0;
    Unk80132ED0* unk4;
} SuchaseState;

extern SuchaseState D_808001D0_suchase;

s32 func_8001211C(void);
void func_8010D254(f32*);
void func_808000A8_suchase(SuchaseState* arg0, f32* arg1);

Unk80132ED0* suchase_entrypoint_0(void) {
    s32 id;
    f32 pos[3];

    id = func_8001211C();
    if (id != D_808001D0_suchase.unk0) {
        func_8010D254(pos);
        D_808001D0_suchase.unk4 = NULL;
        D_808001D0_suchase.unk0 = id;
        func_808000A8_suchase(&D_808001D0_suchase, pos);
    }
    return D_808001D0_suchase.unk4;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/chase/suchase_entrypoint_1.s")
#else
// NONMATCHING: the || result is built in a0 (+ move v0,a0) where the original moves the target to v1 and builds it in v0
s32 suchase_entrypoint_1(Unk80132ED0** arg0) {
    Unk80132ED0* target;

    target = suchase_entrypoint_0();
    return target == NULL || target == *arg0;
}
#endif

typedef struct {
    Unk80132ED0* unk0;
    s32 unk4;
    u32 unk8;
} SuchaseNode;

s32* func_800BE444(f32*);
SuchaseNode* func_800E9E88(s32);
SuchaseNode* func_800E9EB4(s32);
Actor* func_80106790(Unk80132ED0*);
f32 ml_vec3f_distance_sq(f32 a[3], f32 b[3]);

void func_808000A8_suchase(SuchaseState* arg0, f32* arg1) {
    f32 best;
    s32* list;
    SuchaseNode* node;
    SuchaseNode* end;
    Unk80132ED0* prop;
    Actor* actor;
    f32 dist;

    best = 1e10f;
    for (list = func_800BE444(arg1); *list != 0; list++) {
        node = func_800E9E88(*list);
        end = func_800E9EB4(*list);
        for (; node < end; node++) {
            if (node->unk8 & 1) {
                prop = node->unk0;
                if (*(u16*)((u8*)prop + 0x18) & 1) {
                    actor = func_80106790(prop);
                    if (!actor->unk64_29 && actor->unk64_30) {
                        dist = ml_vec3f_distance_sq(actor->position, arg1);
                        if (dist < best) {
                            arg0->unk4 = prop;
                            best = dist;
                        }
                    }
                }
            }
        }
    }
}
