#include "common.h"

void ml_vec3f_copy(f32 dst[3], f32 src[3]);
void ml_translateAngleDist_3D(f32[3], f32, f32, f32);
s32 func_800BBCB8(f32[3], f32[3], f32, s32, s32*);
void func_800E1720(s32 arg0);
void _subaddieaudioloop_entrypoint_2(Actor*);
void func_8010A800(Actor*, s32);
void actor_mark_delete(Actor*);
void func_80800214_chworlddoors(Actor *, s32);
f32 func_80103EAC(Actor*);
f32 ml_map_f(f32 value, f32 in_min, f32 in_max, f32 out_min, f32 out_max);
void func_800DF830(s32);
void *asset_load(s32 a0);
void *func_800DE498(s32, f32*, f32*, f32, f32*, void *);
void func_80101870(Actor* arg0, s32 arg1);
void func_800B99CC(s32, s32, s32*);
s32 _sujiggy_entrypoint_22(s32);
s32 _gccubesearch_entrypoint_9(s32, Prop**, s32);
s32 _gspropctrl_entrypoint_8(Prop*);
void _gspropctrl_entrypoint_11(Prop*, f32[3]);
s32 _gspropctrl_entrypoint_12(Prop*);
s32 _gspropctrl_entrypoint_13(Prop*);
void func_800F18FC(f32*, f32*, f32*);
void func_800EEBF0(f32*, f32*, f32);
void ml_vec3f_add(f32[3], f32[3]);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/worlddoors/func_80800000_chworlddoors.s")
#else
// NONMATCHING: rotation base register t6 vs v0 (and following temp numbering)
extern s32 D_80800990_chworlddoors[];

void func_80800000_chworlddoors(Actor *arg0)
{
    f32 sp24[3];
    f32 *p;

    ml_vec3f_copy(sp24, p = (f32 *)&(*(Actor **)&arg0)->actorData[4]);
    ml_translateAngleDist_3D(sp24, (*(Actor **)&arg0)->rotation[0], (*(Actor **)&arg0)->rotation[1], -50.0f);
    func_800BBCB8(p, sp24, 1.0f, 6, D_80800990_chworlddoors);
}
#endif

s32 func_80800068_chworlddoors(Actor *arg0)
{
    Prop *props[2];
    f32 sp58[2];
    s32 ret;
    s32 i;
    s32 n;
    s32 id;
    Prop **p;

    id = _sujiggy_entrypoint_22(arg0->unk79_4);
    n = _gccubesearch_entrypoint_9(0x4DC, props, 2);
    i = 0;
    if (n > 0) {
        p = props;
        do {
            if (_gspropctrl_entrypoint_8(*p) == id + 0x32) {
                _gspropctrl_entrypoint_11(*p, (f32 *)&arg0->actorData[0]);
                ret = _gspropctrl_entrypoint_13(*p) - 1;
                arg0->rotation[2] = _gspropctrl_entrypoint_12(*p);
            }
            i++;
            p++;
        } while (i != n);
    }
    n = _gccubesearch_entrypoint_9(0x4DD, props, 2);
    i = 0;
    if (n > 0) {
        p = props;
        do {
            if (_gspropctrl_entrypoint_8(*p) == id + 0x32) {
                _gspropctrl_entrypoint_11(*p, (f32 *)&arg0->actorData[4]);
                arg0->unk54 = _gspropctrl_entrypoint_13(*p) / 10.0f;
                arg0->unk50 = _gspropctrl_entrypoint_12(*p) / 10.0f;
            }
            i++;
            p++;
        } while (i != n);
    }
    func_800F18FC((f32 *)&arg0->actorData[4], (f32 *)&arg0->actorData[0], sp58);
    arg0->rotation[0] = sp58[0];
    arg0->rotation[1] = sp58[1];
    func_800EEBF0((f32 *)&arg0->actorData[0], sp58, 4000.0f);
    ml_vec3f_add((f32 *)&arg0->actorData[0], (f32 *)&arg0->actorData[4]);
    return ret;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/worlddoors/func_80800214_chworlddoors.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/worlddoors/func_80800388_chworlddoors.s")

s32 func_808006A8_chworlddoors(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 0x49:
        if (arg2 >= 0x7A && arg2 < 0x84) {
            arg0->unk79_4 = arg2 - 0x7A;
            func_8010A800(arg0, 0);
            func_80800214_chworlddoors(arg0, 1);
            return 1;
        }
        actor_mark_delete(arg0);
        return 0;
    case 0xB:
        if (arg0->unk70_10 == 1) {
            func_80800214_chworlddoors(arg0, 2);
        }
        return 3;
    }
    return 0;
}

void func_80800750_chworlddoors(Actor *arg0)
{
    if (((s32 *)arg0->actorData)[3]) {
        func_800E1720(((s32 *)arg0->actorData)[3] - 1);
    }
    if (arg0->unk5F) {
        _subaddieaudioloop_entrypoint_2(arg0);
    }
}

extern s32 D_808009F8_chworlddoors[];

void func_80800798_chworlddoors(Actor *arg0, s32 arg1)
{
    f32 sp44[3];
    f32 sp40;
    s32 sp3C;
    s32 pad38;

    ml_vec3f_copy(sp44, arg0->position);
    ml_translateAngleDist_3D(arg0->position, arg0->rotation[0], arg0->rotation[1], func_80103EAC(arg0));
    switch (arg0->unk70_10) {
    case 3:
        sp40 = ml_map_f(arg0->unk58, 0.8f, 0.0f, 0.0001f, 20.0f);
        sp3C = ml_map_f(arg0->unk58, 0.8f, 0.0f, 0.0f, 255.0f);
        func_800DF830(0);
        func_800DE498(arg1, (f32 *)&arg0->actorData[4], arg0->rotation, sp40, NULL, asset_load(0x8CB));
        func_80101870(arg0, arg1);
        func_800B99CC(arg1, sp3C, D_808009F8_chworlddoors);
        break;
    case 2:
        func_80101870(arg0, arg1);
        break;
    case 4:
        func_800B99CC(arg1, ml_map_f(arg0->unk58, 2.0f, 0.0f, 255.0f, 0.0f), D_808009F8_chworlddoors);
        break;
    }
    ml_vec3f_copy(arg0->position, sp44);
}

extern ActorData D_80800A04_chworlddoors;
ActorData* chworlddoors_entrypoint_0()
{
    return &D_80800A04_chworlddoors;
}
