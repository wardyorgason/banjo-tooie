#include "common.h"

extern ActorData D_80800410_chweldarbossfireball;
ActorData* chweldarbossfireball_entrypoint_0()
{
    return &D_80800410_chweldarbossfireball;
}
typedef struct {
    u8 pad0[0x18];
    f32 unk18[3];
    u8 pad24[4];
    f32 unk28[3];
    s32 unk34;
} FireballActor;

f32 rand_fBounded(f32, f32);
void _subaddieaudioquick_entrypoint_2(Actor *, f32[3], s32 *);
void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
void func_800F18FC(f32 *, f32 *, f32 *);
void ml_vec3f_set_length(f32 vec[3], f32 target_length);
s32 func_800C8A98(void);
void func_800C8E54(s32, f32, f32);
extern s32 D_80800458_chweldarbossfireball;

void func_8080000C_chweldarbossfireball(Actor *arg0) {
    f32 sp30[2];

    ((FireballActor *)arg0)->unk34 = 0;
    arg0->unk50 = rand_fBounded(0.0f, 360.0f);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80800458_chweldarbossfireball);
    ml_getdiff_vec3f(((FireballActor *)arg0)->unk28, ((FireballActor *)arg0)->unk18, arg0->position);
    func_800F18FC(arg0->position, ((FireballActor *)arg0)->unk18, sp30);
    arg0->rotation[0] = -sp30[0];
    arg0->rotation[1] = sp30[1];
    ml_vec3f_set_length(((FireballActor *)arg0)->unk28, 1800.0f);
    ((FireballActor *)arg0)->unk34 = func_800C8A98();
    func_800C8E54(((FireballActor *)arg0)->unk34, 500.0f, 800.0f);
}

f32 time_getDelta(void);
s32 func_8010B990(Actor *, s32);
void func_808002E0_chweldarbossfireball(Actor *);
void func_80800404_chweldarbossfireball(Actor *);
void func_800C8CB8(s32, f32[3]);
s32 func_8001210C(s32);
void func_800C8E84(s32, u32[3]);
extern u32 D_80800468_chweldarbossfireball[3];
extern u32 D_80800474_chweldarbossfireball[3];

void func_808000C4_chweldarbossfireball(Actor *arg0) {
    arg0->unk50 += time_getDelta() * 500.0f;
    if (arg0->unk70_10 == 1) {
        if (func_8010B990(arg0, 0x400007) & 0x20) {
            func_808002E0_chweldarbossfireball(arg0);
        }
        func_80800404_chweldarbossfireball(arg0);
    }
    if (((FireballActor *)arg0)->unk34 != 0) {
        func_800C8CB8(((FireballActor *)arg0)->unk34, arg0->position);
        func_800C8E84(((FireballActor *)arg0)->unk34, func_8001210C(1) ? D_80800474_chweldarbossfireball : D_80800468_chweldarbossfireball);
    }
}

void func_800C8B84(s32);

void func_8080017C_chweldarbossfireball(Actor *arg0, s32 arg1) {
    arg1 = arg0->actorData[7];
    if (arg1 != 0) {
        func_800C8B84(arg1);
        arg0->actorData[7] = 0;
    }
}

void func_80101970(Actor *);
void func_800DF830(s32);
void *asset_load(s32);
void *func_800DE448(f32 *, f32 *, f32, f32 *, s32);
void func_801018A4();

void func_808001B4_chweldarbossfireball(Actor *arg0, s32 arg1) {
    func_80101970(arg0);
    func_800DF830(2);
    func_800DE448(arg0->position, arg0->rotation, arg0->scale, 0, (s32)asset_load(0x89D));
    func_801018A4(arg0, arg1);
}

s32 func_801040D0(void);
s32 func_801015D0(Actor *);
void func_800DF41C(s32);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void func_800D93A0(f32[4], f32[3]);
void func_800DFF2C(s32, s32, f32[4]);

void func_80800214_chweldarbossfireball(Actor *arg0, s32 arg1) {
    s32 sp34;
    f32 sp28[3];
    f32 sp18[4];

    sp34 = func_801040D0();
    func_801015D0(arg0);
    func_800DF41C(sp34);
    ml_vec3f_assign_value(sp28, arg0->unk50, 0.0f, 0.0f);
    func_800D93A0(sp18, sp28);
    func_800DFF2C(sp34, 0x2A, sp18);
}

s32 func_80800284_chweldarbossfireball(Actor *arg0, s32 arg1, volatile s32 arg2) {
    switch (arg1) {
        case 0x40:
            func_808002E0_chweldarbossfireball(arg0);
            break;
        case 0x1F:
            func_80800214_chweldarbossfireball(arg0, arg2);
            break;
        default:
            return 0;
    }
    return 1;
}

Actor *func_80106790(Unk80132ED0 *);
void func_80103DFC(Actor *, f32 *);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
f32 func_800F1DF4(f32[3], f32[3]);
void ml_translateAngleDist(f32 *, f32, f32);
s32 func_800BBCB8(f32[3], f32[3], f32, s32, s32 *);
s32 _chlightfader_entrypoint_1(s32, f32, s32);
s32 actor_disableCollision(Actor *);
void actor_mark_delete(Actor *);
extern f32 B_808004E0_chweldarbossfireball[3];
extern s32 D_80800480_chweldarbossfireball;
extern s32 D_808004C4_chweldarbossfireball;

void func_808002E0_chweldarbossfireball(Actor *arg0) {
    f32 sp54[3];
    f32 sp48[3];
    f32 *sp44;
    Actor *sp40;

    sp40 = func_80106790(arg0->unk3C);
    func_80103DFC(arg0, sp54);
    ml_vec3f_copy(sp48, sp54);
    sp44 = (sp40 != 0) ? sp40->position : B_808004E0_chweldarbossfireball;
    ml_translateAngleDist(sp48, func_800F1DF4(arg0->position, sp44), 60.0f);
    sp48[1] -= 40.0f;
    func_800BBCB8(sp54, sp48, 1.0f, 10, &D_80800480_chweldarbossfireball);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_808004C4_chweldarbossfireball);
    if (((FireballActor *)arg0)->unk34 != 0) {
        f32 sp34[3];

        ml_vec3f_copy(sp34, arg0->position);
        sp34[1] += 100.0f;
        func_800C8CB8(((FireballActor *)arg0)->unk34, sp34);
        ((FireballActor *)arg0)->unk34 = _chlightfader_entrypoint_1(((FireballActor *)arg0)->unk34, 1.4f, 1);
    }
    actor_disableCollision(arg0);
    actor_mark_delete(arg0);
}

void func_80800404_chweldarbossfireball(Actor *arg0) {
}
