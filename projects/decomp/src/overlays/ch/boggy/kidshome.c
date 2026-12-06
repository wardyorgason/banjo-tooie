#include "common.h"

s32 flag_getValue(s32);
s32 _glcutDll_entrypoint_20();
void actor_mark_delete(Actor *);
void _sudeflect_entrypoint_0(f32 *, f32, f32, s32);
s32 _suexpression_entrypoint_20();
void _suexpression_entrypoint_10(u32 *, Unk80132ED0 *, u32);
s32 _suexpression_entrypoint_7(Actor *, u32, s16);
void _suexpression_entrypoint_12(void *, f32, f32);
void _suexpression_entrypoint_17(s32, s32);
void func_80102424(Actor *, s32);
void _gcdialogcamera_entrypoint_3(f32 *, f32);
s32 _subaddiedialog_entrypoint_8(Actor *, f32[3], s32, s32, s32);
s32 func_801022E4(Actor *);
s32 func_80101E14(Actor *, f32);
s32 func_80101E4C(Actor *, f32 *);
s32 rand_iBounded(s32, s32);
void func_800C4B7C(s32);
void _subaddieaudioquick_entrypoint_2(Actor *, f32[3], s32 *);
void func_80800214_chboggykidshome(Actor *arg0);
void func_80800300_chboggykidshome(Actor *arg0);
s32 func_808002C0_chboggykidshome(Actor *arg0);
extern f32 D_80800540_chboggykidshome[];
extern f32 D_80800550_chboggykidshome[];
extern f32 D_80800560_chboggykidshome[];
extern s32 D_80800570_chboggykidshome;
extern s32 D_80800580_chboggykidshome;
extern s32 D_80800590_chboggykidshome;
extern s32 D_808003C0_chboggykidshome;
extern s32 D_808003E8_chboggykidshome;
extern s32 D_80800408_chboggykidshome;
extern s16 D_808005A0_chboggykidshome[];
extern f32 D_808005AC_chboggykidshome[];
extern s32 D_808005BC_chboggykidshome;
extern s32 D_808005CC_chboggykidshome;
extern s32 D_808005E8_chboggykidshome;

extern ActorData D_80800468_chboggykidshome;
ActorData* chboggykidshome_entrypoint_0()
{
    return &D_80800468_chboggykidshome;
}
extern ActorData D_808004B0_chboggykidshome;
ActorData* chboggykidshome_entrypoint_1()
{
    return &D_808004B0_chboggykidshome;
}
extern ActorData D_808004F8_chboggykidshome;
ActorData* chboggykidshome_entrypoint_2()
{
    return &D_808004F8_chboggykidshome;
}
void func_80800024_chboggykidshome(Actor *arg0) {
    if (!flag_getValue(0x1CD) && !_glcutDll_entrypoint_20()) {
        actor_mark_delete(arg0);
    }
}

void func_80800068_chboggykidshome(Actor *arg0) {
    if (arg0->unk70_10 == 1) {
        func_80800214_chboggykidshome(arg0);
    }
    _sudeflect_entrypoint_0(arg0->position, 100.0f, 50.0f, 10);
    _suexpression_entrypoint_10((u32 *)_suexpression_entrypoint_20(arg0), arg0->unk0, 0);
    func_80800300_chboggykidshome(arg0);
}

void func_808000DC_chboggykidshome(Actor* arg0) 
{
    _suexpression_entrypoint_8(arg0, 1);
}
s32 func_808000FC_chboggykidshome(Actor *arg0, s32 arg1, s32 arg2) {
    s32 sp1C;

    switch (arg1) {
        case 0x2E:
            func_80102424(arg0, 1);
            break;
        case 0x95:
            sp1C = _suexpression_entrypoint_7(arg0, 1, func_808002C0_chboggykidshome(arg0));
            _suexpression_entrypoint_12((void *)sp1C, 60.0f, 20.0f);
            _suexpression_entrypoint_17(sp1C, 1000);
            break;
        case 0x52:
            switch (arg0->unk6C_9) {
                case 0x41D:
                    _gcdialogcamera_entrypoint_3(D_80800540_chboggykidshome, arg0->scale);
                    break;
                case 0x3E4:
                    _gcdialogcamera_entrypoint_3(D_80800550_chboggykidshome, arg0->scale);
                    break;
                case 0x34E:
                    _gcdialogcamera_entrypoint_3(D_80800560_chboggykidshome, arg0->scale);
                    break;
            }
            break;
        default:
            return 0;
    }
    return 1;
}

void func_80800214_chboggykidshome(Actor *arg0) {
    switch (arg0->unk6C_9) {
        case 0x41D:
            _subaddiedialog_entrypoint_8(arg0, arg0->position, (s32)&D_80800570_chboggykidshome, (s32)&D_808003C0_chboggykidshome, 5);
            break;
        case 0x3E4:
            _subaddiedialog_entrypoint_8(arg0, arg0->position, (s32)&D_80800580_chboggykidshome, (s32)&D_808003E8_chboggykidshome, 4);
            break;
        case 0x34E:
            _subaddiedialog_entrypoint_8(arg0, arg0->position, (s32)&D_80800590_chboggykidshome, (s32)&D_80800408_chboggykidshome, 3);
            break;
    }
}

s32 func_808002C0_chboggykidshome(Actor *arg0) {
    s32 id = arg0->unk6C_9;

    if (id == 0x41D) {
        return 0x3B;
    }
    if (id == 0x3E4) {
        return 0x3C;
    }
    return 0x3D;
}

void func_80800300_chboggykidshome(Actor *arg0) {
    if (func_801022E4(arg0) == 0x246) {
        if (func_80101E14(arg0, 0.0f)) {
            func_800C4B7C(D_808005A0_chboggykidshome[rand_iBounded(0, 5)]);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_808005BC_chboggykidshome);
        }
        if (func_80101E14(arg0, 0.5f)) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_808005CC_chboggykidshome);
        }
        if (func_80101E4C(arg0, D_808005AC_chboggykidshome)) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_808005E8_chboggykidshome);
        }
    }
}
