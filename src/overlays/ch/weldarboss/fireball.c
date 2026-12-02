#include "common.h"

extern ActorData D_80800410_chweldarbossfireball;
ActorData* chweldarbossfireball_entrypoint_0()
{
    return &D_80800410_chweldarbossfireball;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/weldarboss/fireball/func_8080000C_chweldarbossfireball.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/weldarboss/fireball/func_808000C4_chweldarbossfireball.s")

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

void func_808002E0_chweldarbossfireball(Actor *);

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/weldarboss/fireball/func_808002E0_chweldarbossfireball.s")

void func_80800404_chweldarbossfireball(s32 arg0) {
}
