#include "common.h"
#include "core1/1E29B60.h"
#include "core2/1EB5980.h"
#include "core2/1EC8070.h"
#include "core2/1ECE0B0.h"
#include "core2/1EDC7B0.h"
#include "core2/1EA5180.h"
#include "core2/1EB3750.h"
#include "core2/1ED8C80.h"
#include "core2/1EDFED0.h"
#include "core2/1EE27C0.h"

s32 func_800F52B8(s32, Unk80132ED0 *);


typedef struct {
    u8 pad0[0x10];
    u32 pad10_1 : 31;
    u32 unk10_0 : 1;
} SubaddieDllUnk0;

void subaddieDll_entrypoint_0(Actor *arg0) {
    u32 tmp;
    if (!((SubaddieDllUnk0 *)arg0->unk0)->unk10_0) {
        tmp = func_8010A698(arg0);
        ((SubaddieDllUnk0 *)arg0->unk0)->unk10_0 = 1;
        func_80103014(arg0);
        func_8010A654(arg0, tmp);
    }
}

s32 subaddieDll_entrypoint_2(Actor *arg0, f32 *arg1);

s32 subaddieDll_entrypoint_1(Actor *arg0) {
    return subaddieDll_entrypoint_2(arg0, arg0->position);
}

s32 func_800CC338(f32 *, s32, s32);

s32 subaddieDll_entrypoint_2(Actor *arg0, f32 *arg1) {
    arg0->unk70_25 = func_800CBC3C(arg1) + 1;
    if (arg0->unk70_25 == 0) {
        return 0;
    }
    arg0->unk70_4 = func_800CC338(arg1, arg0->unk70_25 - 1, 0) + 1;
    return 1;
}

s32 subaddieDll_entrypoint_3(Actor *arg0) {
    s32 r;
    if (arg0->unk70_25 == 0 || arg0->unk70_4 == 0) {
        return 0;
    }
    r = func_800CC338(arg0->position, arg0->unk70_25 - 1, arg0->unk70_4 - 1);
    if (r != -1) {
        arg0->unk70_4 = r + 1;
        return 1;
    }
    return 0;
}

void subaddieDll_entrypoint_4(Actor *arg0, u32 arg1) {
    if (arg1) {
        arg0->unk7C = 0;
    } else {
        arg0->unk7C = actor_getActorData(arg0)->unk18;
    }
}

s32 subaddieDll_entrypoint_5(Actor *arg0, Unk80132ED0 *arg1) {
    s32 idx;
    if (arg1->unk24_22) {
        return 0;
    }
    idx = arg1->unk18_5;
    if (func_800F52B8(idx, arg0->unk0) != 0xB) {
        return 0;
    }
    if (func_800F55D0(idx) != arg0->unk0) {
        return 0;
    }
    return 1;
}

void func_80800260_subaddieDll(arg0, arg1)
    Actor *arg0;
    s32 arg1;
{
    s32 v;
    f32 f;
    v = func_8001210C(1) ? arg1 : -arg1;
    f = v;
    arg0->position[0] += f;
    arg0->position[2] += f;
}

s32 subaddieDll_entrypoint_6(Actor *arg0, s32 arg1) {
    if (func_800F52B8(character_getActiveIndex(), arg0->unk0) != 0xB) {
        return 1;
    }
    func_80800260_subaddieDll(arg0, arg1);
    return 0;
}

void subaddieDll_entrypoint_7()
{
    func_80800260_subaddieDll();
}

Actor *subaddieDll_entrypoint_8(Unk80132ED0 *arg0) {
    Actor *actor = func_80106790(arg0);
    actor_disableCollision(actor);
    return actor;
}

void subaddieDll_entrypoint_9(Unk80132ED0 *arg0, s32 arg1) {
    flag_setValueTrue(arg1);
    subaddieDll_entrypoint_8(arg0);
}

void _gccubesearch_entrypoint_7(void *, void *, s32);

void subaddieDll_entrypoint_10(s32 arg0, s16 *arg1) {
    struct {
        s32 a;
        s32 b;
    } in;
    struct {
        s16 *p0;
        s16 *p1;
        s32 pad;
    } out;
    s32 i;
    s32 a;
    s32 b;
    in.a = arg0;
    in.b = -1;
    _gccubesearch_entrypoint_7(&in, &out, 2);
    for (i = 0; i < 2; i++) {
        a = out.p0[i * 2];
        b = out.p1[i * 2];
        arg1[i] = (a < b) ? a : b;
        arg1[i + 2] = (b < a) ? a : b;
    }
}

s32 subaddieDll_entrypoint_11(Actor *arg0, s32 arg1, s32 arg2) {
    f32 pos[3];
    if (arg0->unk70_25 == 0) {
        return 1;
    }
    ml_vec3f_copy(pos, arg0->position);
    ml_translateAngleDist(pos, arg1, arg2);
    if (func_800CC338(pos, arg0->unk70_25 - 1, arg0->unk70_4 - 1) == -1) {
        return 0;
    }
    return 1;
}

void subaddieDll_entrypoint_12(s16 *arg0, s16 *arg1) {
    arg1[0] = rand_iBounded(arg0[0], arg0[2]);
    arg1[1] = rand_iBounded(arg0[1], arg0[3]);
}
