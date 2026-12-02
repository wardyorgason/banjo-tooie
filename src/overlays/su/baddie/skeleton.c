#include "common.h"
#include "core2/1EB57A0.h"
#include "core2/1EC8070.h"
#include "core2/1EDC7B0.h"
#include "core2/1EDD9C0.h"
#include "core2/1EDFED0.h"

u32 *subaddieskeleton_entrypoint_4(Actor *arg0);

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/skeleton/subaddieskeleton_entrypoint_0.s")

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
