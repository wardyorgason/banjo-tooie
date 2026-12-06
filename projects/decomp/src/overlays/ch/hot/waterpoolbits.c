#include "common.h"
#include "ca/pod.h"
#include "ch/doormake.h"
#include "ch/switch.h"
#include "core2/1E93440.h"
#include "core2/1EB3750.h"
#include "core2/1EC8070.h"
#include "core2/1ECBCC0.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED8C80.h"
#include "gl/cutDll.h"

extern s32 D_80800A50_chhotwaterpoolbits;
extern s32 D_80800A5C_chhotwaterpoolbits[];
extern s32 D_80800A68_chhotwaterpoolbits[];
void func_80800528_chhotwaterpoolbits(Actor*);
void chhotwaterpoolbits_entrypoint_5(Actor*, f32);
extern void func_800F3214(s32*, s32*, s32*, f32);

extern ActorData D_80800930_chhotwaterpoolbits;
ActorData* chhotwaterpoolbits_entrypoint_0()
{
    return &D_80800930_chhotwaterpoolbits;
}
extern ActorData D_80800978_chhotwaterpoolbits;
ActorData* chhotwaterpoolbits_entrypoint_1()
{
    return &D_80800978_chhotwaterpoolbits;
}
extern ActorData D_808009C0_chhotwaterpoolbits;
ActorData* chhotwaterpoolbits_entrypoint_2()
{
    return &D_808009C0_chhotwaterpoolbits;
}
extern ActorData D_80800A08_chhotwaterpoolbits;
ActorData* chhotwaterpoolbits_entrypoint_3()
{
    return &D_80800A08_chhotwaterpoolbits;
}
void func_80800030_chhotwaterpoolbits(Actor *arg0)
{
    s32 temp;

    temp = _chswitch_entrypoint_7(arg0, 0x167);
    _chswitch_entrypoint_8(arg0, 0x200);
    if (temp != 0) {
        _chswitch_entrypoint_9(arg0);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hot/waterpoolbits/func_80800078_chhotwaterpoolbits.s")
#else
// NONMATCHING: return value in $v1 not $v0; tail `b`/`li v0,1` block order
s32 func_80800078_chhotwaterpoolbits(Actor *arg0, s32 arg1, s32 arg2)
{
    s32 ret;

    if (arg1 == 7) {
        if (flag_getValue(FLAG_31B_PROGRESS_HFP_WATER_COOLED) == 0) {
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x12B0, 0xF, (f32*)((u8*)arg0 + 4), 0);
        } else {
            event_sendToActorsOfType(0x428, arg1, 0);
            event_sendToActorsOfType(0x439, 0xA, 0x427);
            func_80103110(arg0, 0);
            _chswitch_entrypoint_9(arg0);
        }
        ret = 1;
    } else {
        ret = _chswitch_entrypoint_10(arg0, arg1, arg2);
    }
    return ret;
}
#endif

extern void _chdoormake_entrypoint_9(Actor*, s32, s32, s32);

void func_80800124_chhotwaterpoolbits(Actor *arg0)
{
    if (_chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, 300.0f, 0x60, 0x167)) {
        _chdoormake_entrypoint_5(arg0, 2.0f);
        _chdoormake_entrypoint_6(arg0, 0.15f);
        _chdoormake_entrypoint_9(arg0, 0, 0xD, 0x10);
        _chdoormake_entrypoint_8(arg0, 0xD);
    }
}

extern s32 _chdoor_entrypoint_1(Actor*, s32, s32);

s32 func_808001A8_chhotwaterpoolbits(Actor *arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0xB && arg2 == 0xD) {
        _capod_entrypoint_14();
        _glcutDll_entrypoint_6(0x1A7, 0x29);
        actor_mark_delete(arg0);
        return 4;
    }
    return _chdoor_entrypoint_1(arg0, arg1, arg2);
}

void func_80800204_chhotwaterpoolbits(Actor *arg0)
{
    ml_vec3i_copy_dupe((s32*)((u8*)arg0 + 0x28), &D_80800A50_chhotwaterpoolbits);
    ((f32*)arg0->actorData)[1] = 0.0f;
    ((f32*)arg0->actorData)[0] = 127.0f;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hot/waterpoolbits/func_8080024C_chhotwaterpoolbits.s")
#else
// NONMATCHING: `mtc1 zero,$f14` placement in case 4 (instruction order only)
void func_8080024C_chhotwaterpoolbits(Actor *arg0)
{
    switch (((u32)*(u16*)((u8*)arg0 + 0x72) >> 10)) {
    case 2:
        if (timer_reachedZero(&arg0->unk58) != 0) {
            func_80101FDC(arg0, 3);
            func_80103110(arg0, 0);
        }
        func_800F3214((s32*)((u8*)arg0 + 0x28), &D_80800A50_chhotwaterpoolbits, D_80800A5C_chhotwaterpoolbits, ml_map_f(arg0->unk58, 0.0f, 4.0f, 1.0f, 0.0f));
        ((f32*)arg0->actorData)[1] = 0.0f;
        break;
    case 3:
        ml_vec3i_copy_dupe((s32*)((u8*)arg0 + 0x28), D_80800A5C_chhotwaterpoolbits);
        ((f32*)arg0->actorData)[1] = 0.0f;
        ((f32*)arg0->actorData)[0] = 100.0f;
        break;
    case 4:
        if (timer_reachedZero(&arg0->unk58) != 0) {
            func_80101FDC(arg0, 3);
            func_80103110(arg0, 0);
        }
        ((f32*)arg0->actorData)[1] = func_800F12D4(arg0->unk58, 0.0f, 10.0f, -800.0f, 0.0f);
        ((f32*)arg0->actorData)[0] = func_800F12D4(arg0->unk58, 0.0f, 10.0f, 100.0f, 127.0f);
        ml_vec3i_copy_dupe((s32*)((u8*)arg0 + 0x28), D_80800A5C_chhotwaterpoolbits);
        break;
    case 5:
        ml_vec3i_copy_dupe((s32*)((u8*)arg0 + 0x28), D_80800A5C_chhotwaterpoolbits);
        ((f32*)arg0->actorData)[0] = 100.0f;
        ((f32*)arg0->actorData)[1] = -800.0f;
        actor_mark_delete(arg0);
        break;
    }
    func_80800528_chhotwaterpoolbits(arg0);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hot/waterpoolbits/func_808003E0_chhotwaterpoolbits.s")
#else
// NONMATCHING: delay-slot filling and `li v0,1` placement in the tails
s32 func_808003E0_chhotwaterpoolbits(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 0xA:
        if (arg2 == 0x3E7) {
            func_80101FDC(arg0, 2);
            func_80103110(arg0, 1);
            arg0->unk58 = 4.0f;
        } else {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800A68_chhotwaterpoolbits);
            func_80101FDC(arg0, 4);
            func_80103110(arg0, 1);
            arg0->unk58 = 10.0f;
        }
        return 1;
    case 0x95:
        if (flag_getValue(FLAG_167_PHYSICAL_HFP_DrainedHotPool) != 0) {
            ml_vec3i_copy_dupe((s32*)((u8*)arg0 + 0x28), D_80800A5C_chhotwaterpoolbits);
            ((f32*)arg0->actorData)[0] = 100.0f;
            ((f32*)arg0->actorData)[1] = -800.0f;
            actor_mark_delete(arg0);
        } else if (flag_getValue(FLAG_31B_PROGRESS_HFP_WATER_COOLED) != 0) {
            ml_vec3i_copy_dupe((s32*)((u8*)arg0 + 0x28), D_80800A5C_chhotwaterpoolbits);
            ((f32*)arg0->actorData)[1] = 0.0f;
            ((f32*)arg0->actorData)[0] = 100.0f;
            func_80101FDC(arg0, 3);
        }
        func_80800528_chhotwaterpoolbits(arg0);
        return 1;
    }
    return 0;
}
#endif

extern void _glid_entrypoint_0(s32, s32, void*, Unk80132ED0*);
extern void _chhotwaterpoolbits_entrypoint_4();

void func_80800528_chhotwaterpoolbits(Actor *arg0)
{
    s32 temp;

    temp = func_800BEA88(1);
    if (temp != 0) {
        _glid_entrypoint_0(temp, 0xA, _chhotwaterpoolbits_entrypoint_4, arg0->unk0);
    }
}

typedef struct {
    u8 unk0[2];
    s16 unk2;
    u8 unk4[8];
    u8 unkC[4];
} UnkWaterpoolColor;

void chhotwaterpoolbits_entrypoint_4(s32 arg0, UnkWaterpoolColor *arg1, UnkWaterpoolColor *arg2, s32 arg3, Unk80132ED0 *arg4)
{
    UnkWaterpoolColor *end;
    Actor *actor;
    u8 t0;
    s16 t1;
    s32 i;

    actor = func_80106790(arg4);
    t0 = (u8)(u32)((f32*)actor->actorData)[0];
    t1 = (s16)(s32)((f32*)actor->actorData)[1];
    end = arg2 + arg3;
    while (arg2 < end) {
        for (i = 0; i < 3; i++) {
            arg2->unkC[i] = (s32)(arg1->unkC[i] * ((u32*)actor->actorData)[i + 4]) >> 8;
        }
        arg2->unkC[3] = t0;
        arg1++;
        arg2->unk2 = arg1[-1].unk2 + t1;
        arg2++;
    }
}

void func_808006BC_chhotwaterpoolbits(Actor *arg0)
{
    if (arg0->unk74_7 == 0x33 && flag_getValue(0x31B) != 0) {
        actor_mark_delete(arg0);
    } else {
        ml_vec3f_copy((f32*)arg0->actorData, arg0->position);
    }
}

extern s32 func_800F6A38(s32);
extern s32 func_800F5C94(s32);
extern void func_800F7D90(s32, s32, void*, s32);
extern s32 func_800F55FC(s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hot/waterpoolbits/func_80800718_chhotwaterpoolbits.s")
#else
// NONMATCHING: coords[] one stack word high; 0.04f loads merge to .rodata
void func_80800718_chhotwaterpoolbits(Actor *arg0)
{
    u32 idx;
    s32 sp38;
    s32 sp34;
    f32 coords[3];
    s32 r;

    switch (((u32)*(u16*)((u8*)arg0 + 0x72) >> 10)) {
    case 1:
        idx = character_getActiveIndex();
        if (func_800F6A38(idx) != 0) {
            sp38 = func_800F5C94(idx);
            sp34 = func_800F5D18(idx);
            r = character_includedInTransformMask(idx, 2);
            if (sp38 != 0xC && sp38 != 0xE && (sp34 != 0 || r != 0) && timer_reachedZero(&arg0->unk58) != 0) {
                func_800F7D90(idx, 0x52, arg0->actorData, 1);
                func_80101FDC(arg0, 2);
                chhotwaterpoolbits_entrypoint_5(arg0, 1.0f);
                arg0->unk58 = 1.0f;
            }
            return;
        }
        character_getCoords(idx, coords);
        coords[1] = character_getGroundHeight(idx);
        if (func_800F55FC(idx) & 0x08000000) {
            ml_vec3f_copy((f32*)arg0->actorData, coords);
        }
        arg0->unk58 = 0.04f;
        break;
    case 2:
        if (timer_reachedZero(&arg0->unk58) != 0 && character_getCurrentHealth(character_getActiveIndex()) > 0) {
            func_80101FDC(arg0, 1);
            arg0->unk58 = 0.04f;
        }
        break;
    }
}
#endif

extern f32 D_80800A88_chhotwaterpoolbits[];
extern s32 D_80800AC0_chhotwaterpoolbits[];
extern f32 D_80800AD8_chhotwaterpoolbits[];
void func_800F7620(s32, f32, f32, f32);

void chhotwaterpoolbits_entrypoint_5(Actor *arg0, f32 arg1)
{
    f32 sp34[3];
    f32 sp28[3];
    u32 ch;

    ch = character_getActiveIndex();
    func_800F7620(ch, 1.0f, 0.5f, 0.4f);
    character_getCoords(ch, sp28);
    ml_vec3f_sum(sp34, sp28, D_80800AD8_chhotwaterpoolbits);
    func_800BABB8(0, sp28, sp34, arg1, D_80800A88_chhotwaterpoolbits);
    _subaddieaudioquick_entrypoint_2(arg0, sp28, D_80800AC0_chhotwaterpoolbits);
}