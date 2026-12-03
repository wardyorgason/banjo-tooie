#include "common.h"

typedef struct {
    s32 unk0;
    Unk80132ED0* unk4;
} SuchaseState;

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/chase/suchase_entrypoint_0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/chase/suchase_entrypoint_1.s")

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
