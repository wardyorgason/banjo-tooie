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

typedef struct {
    u8 pad0[0x24];
    f32 unk24;
    u8 pad28[0xC];
    f32 unk34;
} QuizRemoteCtrlLocal;

void func_80102424(Actor*, s32);
void func_800FC660(s32);
void func_800FC74C(u32);
s32 _glglobalsettings_entrypoint_3(void);
f32 _suquiz_entrypoint_8(s32);
void _suquiz_entrypoint_25(void);

void func_808001BC_chquizremotectrl(Actor *arg0, s32 arg1)
{
    func_80102424(arg0, arg1);
    switch (arg0->unk70_10) {
        case 1:
            if (_glglobalsettings_entrypoint_3()) {
                ((QuizRemoteCtrlLocal *)arg0)->unk24 = -300.0f;
            } else {
                ((QuizRemoteCtrlLocal *)arg0)->unk24 = -500.0f;
            }
            func_800FC660(0x1E);
            ((QuizRemoteCtrlLocal *)arg0)->unk34 = 1.0f;
            func_8080012C_chquizremotectrl(arg0);
            break;
        case 2:
            func_800FC74C(0x1E);
            arg0->unk58 = _suquiz_entrypoint_8(0);
            func_80800000_chquizremotectrl(arg0, 1);
            break;
        case 3:
            func_800FC660(0x1D);
            ((QuizRemoteCtrlLocal *)arg0)->unk34 = 1.0f;
            func_80800000_chquizremotectrl(arg0, 3);
            break;
        case 5:
            func_800FC74C(0x1D);
            _suquiz_entrypoint_25();
            break;
    }
}

void _suquiz_entrypoint_1(Actor*);
s32 _suquiz_entrypoint_5(void);

void func_808002C8_chquizremotectrl(Actor *arg0)
{
    _suquiz_entrypoint_1(arg0);
    switch (arg0->unk70_10) {
        case 1:
            if (timer_reachedZero_dupe((f32*)&arg0->actorData[7])) {
                func_808001BC_chquizremotectrl(arg0, 2);
            }
            break;
        case 2:
            if (timer_reachedZero_dupe(&arg0->unk58) || _suquiz_entrypoint_5()) {
                func_808001BC_chquizremotectrl(arg0, 3);
            }
            break;
        case 3:
            if (timer_reachedZero_dupe((f32*)&arg0->actorData[7])) {
                func_808001BC_chquizremotectrl(arg0, 4);
            }
            break;
        case 4:
            func_808001BC_chquizremotectrl(arg0, 5);
            break;
        case 5:
        default:
            break;
    }
    func_80800068_chquizremotectrl(arg0);
}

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
