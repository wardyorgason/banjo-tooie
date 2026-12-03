#include "ch/lavaexplodbuild.h"
#include "core2/1EC8070.h"
#include "core2/1EDC7B0.h"
#include "core2/1EE5DF0.h"
#include "core2/1EB5980.h"
#include "core2/1E8DFA0.h"
#include "core2/1E93440.h"
#include "ch/exploder.h"

extern s32 D_80800290_chlavaexplodbuild[];
extern s32 D_808002A4_chlavaexplodbuild[];

void func_80800138_chlavaexplodbuild(Actor *arg0);

void func_80800000_chlavaexplodbuild(Actor *arg0)
{
    arg0->rotation[1] = 45.0f;
    ml_vec3f_assign_value(arg0->position, -9300.0f, 50.0f, -500.0f);
    func_80103014(arg0);
}

void func_80800048_chlavaexplodbuild(Actor *arg0)
{
    s32 val;

    val = func_8010CB0C(arg0->position, 0x708, 0x7D0, -0x1F4);
    flag_setValue(FLAG3_A24_UNK, val);
}

void func_80800084_chlavaexplodbuild(s32 arg0)
{
    flag_setValueFalse(FLAG3_A24_UNK);
}

s32 func_808000A8_chlavaexplodbuild(Actor *arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0x40) {
        _chexploder_entrypoint_3(arg0, arg0->position, 0xC);
        func_80800138_chlavaexplodbuild(arg0);
        func_800C4AF0(arg0->position, D_80800290_chlavaexplodbuild);
        func_800E15CC(0, 80.0f, 0.95f);
        func_80018820(0, 4.0f, 0.45f);
        flag_setValueTrue(0x49);
    } else {
        return 0;
    }
    return 1;
}

void func_80800138_chlavaexplodbuild(Actor *arg0)
{
    s32 i;
    f32 sp80[3];
    f32 sp74[3];
    s32 s3;

    ml_vec3f_copy(sp74, arg0->position);
    s3 = func_800B53A4(0xA);

    for (i = 0; i < 0xA; i++) {
        ml_vec3f_getVecFromYaw(sp80, (f32)i * 36.0f, rand_fBounded(300.0f, 400.0f));
        ml_vec3f_add(sp80, arg0->position);
        sp80[1] += rand_fBounded(400.0f, 600.0f);
        func_800BABB8(s3, sp80, sp74, 2.25f, D_808002A4_chlavaexplodbuild);
    }
}

extern ActorData D_808002E0_chlavaexplodbuild;
ActorData* chlavaexplodbuild_entrypoint_0()
{
    return &D_808002E0_chlavaexplodbuild;
}
