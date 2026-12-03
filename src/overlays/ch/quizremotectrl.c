#include "common.h"

void func_800CEA38(s32, s32);
void ml_vec3f_assign_value(f32*, f32, f32, f32);
void func_808001BC_chquizremotectrl(Actor*, s32);

void func_80800000_chquizremotectrl(Actor *arg0, s32 arg1)
{
    switch (arg1) {
        case 0:
            arg0->unk54 = 0.0f;
            arg0->unk50 = 0.5f;
            break;
        case 1:
            break;
        case 2:
            arg0->unk54 = 1.0f;
            break;
        case 3:
            break;
    }
    arg0->unk79_4 = arg1;
}

s32 timer_reachedZero_dupe(f32*);
s32 timer_reachedValueInc(f32*, f32);
f32 ml_map_f(f32 value, f32 in_min, f32 in_max, f32 out_min, f32 out_max);

void func_80800068_chquizremotectrl(Actor *arg0)
{
    switch (arg0->unk79_4) {
        case 1:
            if (timer_reachedZero_dupe(&arg0->unk50)) {
                func_80800000_chquizremotectrl(arg0, 2);
            }
            arg0->unk54 = ml_map_f(arg0->unk50, 0.5f, 0.0f, 0.0f, 1.0f);
            break;
        case 3:
            if (timer_reachedValueInc(&arg0->unk50, 0.5f)) {
                func_80800000_chquizremotectrl(arg0, 0);
            }
            arg0->unk54 = ml_map_f(arg0->unk50, 0.0f, 0.5f, 1.0f, 0.0f);
            break;
    }
}

s32 func_800A5854(s32);
s32 _suquiz_entrypoint_26(Actor*);
void _capod_entrypoint_13(Unk80132ED0*, Unk80132ED0*, u32, u32);
void _capod_entrypoint_21(Unk80132ED0*, Unk80132ED0*, u32, u32);

void func_8080012C_chquizremotectrl(Actor *arg0)
{
    s32 v;

    v = _suquiz_entrypoint_26(arg0);
    switch (func_800A5854(v)) {
        case 5:
        case 6:
        case 8:
            _capod_entrypoint_13(arg0->unk0, NULL, v, 0x834);
            break;
        case 2:
            _capod_entrypoint_21(arg0->unk0, NULL, v, 0x814);
            break;
    }
    func_80800000_chquizremotectrl(arg0, 0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/quizremotectrl/func_808001BC_chquizremotectrl.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/quizremotectrl/func_808002C8_chquizremotectrl.s")

void func_808003A0_chquizremotectrl(s32 arg0) 
{
}
void func_808003A8_chquizremotectrl(Actor *arg0)
{
    func_800CEA38(0, 1);
    ml_vec3f_assign_value(arg0->position, 0.0f, 0.0f, 0.0f);
    arg0->rotation[2] = 0.0f;
    arg0->rotation[0] = 0.0f;
    arg0->rotation[1] = 0.0f;
    func_808001BC_chquizremotectrl(arg0, 1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/quizremotectrl/func_80800410_chquizremotectrl.s")

s32 func_808005E4_chquizremotectrl(s32 arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0xB) {
        return 3;
    }
    return 0;
}

extern ActorData D_80800668_chquizremotectrl;
ActorData* chquizremotectrl_entrypoint_0()
{
    return &D_80800668_chquizremotectrl;
}
