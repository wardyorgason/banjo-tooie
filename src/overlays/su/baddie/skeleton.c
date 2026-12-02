#include "common.h"
#include "core2/1EB57A0.h"
#include "core2/1EC8070.h"
#include "core2/1EDC7B0.h"
#include "core2/1EDD9C0.h"
#include "core2/1EDFED0.h"

#include "core2/1E6B900.h"
#include "core2/1EDCA30.h"

u32 *subaddieskeleton_entrypoint_4(Actor *arg0);
s32 func_800AE0D0(s32);
s32 func_800AE630(s32, void *, s32, f32 *);
s32 _dbskeleton_entrypoint_2(void *, s32, f32 *);

s32 subaddieskeleton_entrypoint_0(Actor *arg0, s32 arg1, f32 *arg2) {
    f32 sp34[3];
    s32 sp30;

    sp30 = func_801040A8(arg0);
    if (func_800AE0D0(sp30)) {
        if (func_800AE630(sp30, func_800B27E0((void *)func_801039E4(arg0->unk0)), arg1, sp34)) {
            ml_vec3f_apply_scale(sp34, arg0->scale);
            func_800EF5A0(sp34, arg0->rotation, sp34[0], sp34[1], sp34[2]);
            ml_vec3f_sum(arg2, sp34, arg0->position);
            return 1;
        }
    } else {
        if (_dbskeleton_entrypoint_2(func_800B27E0((void *)func_801039E4(arg0->unk0)), arg1, sp34)) {
            ml_vec3f_apply_scale(sp34, arg0->scale);
            func_800EF5A0(sp34, arg0->rotation, sp34[0], sp34[1], sp34[2]);
            ml_vec3f_sum(arg2, sp34, arg0->position);
            return 1;
        }
    }
    return 0;
}

void subaddieskeleton_entrypoint_1(Actor *arg0, s32 arg1, f32 *arg2) {
    func_800DBEFC((UNKfunc_800DBEB0_ARG0 *)arg0->unk0->unk4, arg1, arg2);
}

s32 subaddieskeleton_entrypoint_2(Unk80132ED0 *arg0, s32 arg1, f32 *arg2) {
    Actor *actor;
    u32 *skel;

    actor = func_80106790(arg0);
    if (actor->unk7C_12 && (skel = subaddieskeleton_entrypoint_4(actor)) != NULL) {
        func_800DBEFC((UNKfunc_800DBEB0_ARG0 *)skel, arg1, arg2);
        return 1;
    }
    return 0;
}

s32 subaddieskeleton_entrypoint_3(Unk80132ED0 *arg0, s32 arg1, f32 *arg2) {
    Actor *actor;
    u32 *skel;

    actor = func_80106790(arg0);
    if (actor->unk7C_12) {
        skel = subaddieskeleton_entrypoint_4(actor);
        if (skel != NULL) {
            func_800DBEFC((UNKfunc_800DBEB0_ARG0 *)skel, arg1, arg2);
            return 1;
        }
    }
    ml_vec3f_copy(arg2, actor->position);
    return 0;
}

u32 *subaddieskeleton_entrypoint_4(Actor *arg0) {
    if (arg0->unk0->unk4 != NULL) {
        return arg0->unk0->unk4;
    }
    return (func_80102F74(arg0, 2)) ? (u32 *)func_80104130() : NULL;
}
