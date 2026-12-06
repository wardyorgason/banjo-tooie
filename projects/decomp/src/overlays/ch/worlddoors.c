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

void _capod_entrypoint_13(void*, void*, s32, s32);
void func_800C3F48(s32);
s32 _sujiggy_entrypoint_23(s32);
s32 event_sendToActorsOfType(s32, s32, s32);
s32 func_800E15CC(s32, f32, f32);
void func_80018820(s32, f32, f32);
void func_80101FDC(Actor*, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/worlddoors/func_80800214_chworlddoors.s")
#else
// NONMATCHING: scheduling of sb zero,0x34 in case 3, jtbl/rodata labels
void func_80800214_chworlddoors(Actor *arg0, s32 arg1)
{
    s32 ret;

    switch (arg1) {
    case 1:
        ret = func_80800068_chworlddoors(arg0);
        ml_vec3f_copy(arg0->position, (f32 *)&arg0->actorData[0]);
        _capod_entrypoint_13(arg0->unk0, arg0->unk0, ret, 0x6830);
        arg0->unk58 = 0.0f;
        break;
    case 2:
        *(u8*)((u8*)arg0 + 0x34) = 0;
        arg0->unk58 = 1.0f;
        break;
    case 3:
        *(u8*)((u8*)arg0 + 0x34) = 0;
        arg0->unk58 = 0.8f;
        func_800C3F48(0x7FFFFC90);
        break;
    case 4:
        func_800E1720(((s32 *)arg0->actorData)[3] - 1);
        _subaddieaudioloop_entrypoint_2(arg0);
        arg0->unk58 = 2.0f;
        func_8010A800(arg0, 3);
        break;
    case 5:
        event_sendToActorsOfType(_sujiggy_entrypoint_23(arg0->unk79_4), 7, (s32)arg0->unk50);
        arg0->unk58 = arg0->unk50;
        break;
    case 6:
        if (arg0->unk79_4 == 0) {
            ((s32 *)arg0->actorData)[3] = func_800E15CC(2, 50.0f, 0.5f);
            func_80018820(0, 1.0f, 0.4f);
        }
        arg0->unk58 = arg0->unk54;
        break;
    }
    func_80101FDC(arg0, arg1);
}
#endif

f32 _capod_entrypoint_18(void);
void func_800E13F0(s32, f32);
void func_800C4B70(s32);
void func_800EFE50(f32*, f32*, f32*, f32);
s32 _subaddieaudioloop_entrypoint_3(s32);
s32 _subaddieaudioloop_entrypoint_4(Actor*, f32*, s32, s32*);
s32 _subaddieaudioloop_entrypoint_7(s32, f32*, s32, s32*, s32);
s32 timer_reachedZero_dupe(f32*);
void _glcutDll_entrypoint_17(void);
void func_80800000_chworlddoors(Actor *);
extern s32 D_808009E8_chworlddoors[];
extern s32 D_808009D8_chworlddoors[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/worlddoors/func_80800388_chworlddoors.s")
#else
// NONMATCHING: instructions identical; only .rodata vs R_/jtbl_ labels differ
void func_80800388_chworlddoors(Actor *arg0)
{
    f32 spd;

    switch (((u32)*(u16*)((u8*)arg0 + 0x72)) >> 10) {
    case 1:
        spd = _capod_entrypoint_18();
        if (spd < 0.1f) {
            spd = 0.1f;
        }
        if (((s32 *)arg0->actorData)[3] == 0) {
            ((s32 *)arg0->actorData)[3] = func_800E15CC(0, 0.0f, 1.0f) + 1;
        }
        func_800E13F0(((s32 *)arg0->actorData)[3] - 1, spd * 10.0f);
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_808009E8_chworlddoors);
        func_800C4B70((s32)(24000.0f * spd));
        func_80018820(0, spd, 0.1f);
        break;
    case 2:
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_808009E8_chworlddoors);
        func_800C4B70(0x5DC0);
        func_80018820(0, 1.0f, 0.1f);
        if (timer_reachedZero_dupe(&arg0->unk58)) {
            func_80800214_chworlddoors(arg0, 3);
            ml_vec3f_copy(arg0->position, (f32 *)&arg0->actorData[4]);
        } else {
            func_800EFE50(arg0->position, (f32 *)&arg0->actorData[0], (f32 *)&arg0->actorData[4], ml_map_f(arg0->unk58, 1.0f, 0.0f, 0.0f, 1.0f));
        }
        *(u8*)((u8*)arg0 + 0x34) = _subaddieaudioloop_entrypoint_7(*(u8*)((u8*)arg0 + 0x34), arg0->position, 1, D_808009D8_chworlddoors, 0);
        break;
    case 3:
        if (timer_reachedZero_dupe(&arg0->unk58)) {
            func_80800214_chworlddoors(arg0, 4);
            *(u8*)((u8*)arg0 + 0x34) = _subaddieaudioloop_entrypoint_3(*(u8*)((u8*)arg0 + 0x34));
            _subaddieaudioloop_entrypoint_2(arg0);
        } else {
            _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_808009E8_chworlddoors);
            func_800C4B70(0x5DC0);
            func_80018820(0, 1.0f, 0.1f);
            func_80800000_chworlddoors(arg0);
            *(f32*)((u8*)arg0 + 0x38) = ml_map_f(arg0->unk58, 0.8f, 0.0f, 1.0f, 0.001f);
            *(u8*)((u8*)arg0 + 0x34) = _subaddieaudioloop_entrypoint_7(*(u8*)((u8*)arg0 + 0x34), arg0->position, 1, D_808009D8_chworlddoors, 0);
            _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_808009E8_chworlddoors);
            func_800C4B70(0x5DC0);
        }
        break;
    case 4:
        if (timer_reachedZero_dupe(&arg0->unk58)) {
            func_80800214_chworlddoors(arg0, 5);
        }
        break;
    case 5:
        if (timer_reachedZero_dupe(&arg0->unk58)) {
            func_80800214_chworlddoors(arg0, 6);
        }
        break;
    case 6:
        if (timer_reachedZero_dupe(&arg0->unk58)) {
            _glcutDll_entrypoint_17();
        }
        break;
    }
}
#endif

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
