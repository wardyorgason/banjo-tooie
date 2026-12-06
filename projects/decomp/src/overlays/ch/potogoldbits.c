#include "common.h"
void func_800CE8D8(s32, f32, s32);

extern s32 _chswitch_entrypoint_7(Actor*, s32);
extern void _chswitch_entrypoint_8(Actor*, s32);
extern s32 _chswitch_entrypoint_10(Actor*, s32, s32);

void func_80800000_chpotogoldbits(Actor* arg0)
{
    _chswitch_entrypoint_7(arg0, 0xA2D);
    _chswitch_entrypoint_8(arg0, 0x601);
}

s32 func_80800030_chpotogoldbits(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 7) {
        event_sendToActorsOfType(0x408, 7, 0);
        return 1;
    }
    return _chswitch_entrypoint_10(arg0, arg1, arg2);
}

extern ActorData D_80800920_chpotogoldbits;
ActorData* chpotogoldbits_entrypoint_0()
{
    return &D_80800920_chpotogoldbits;
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/potogoldbits/func_8080007C_chpotogoldbits.s")
#else
// NONMATCHING: local block 4 bytes too low (sp+0x20/0x2C vs sp+0x24/0x30)
extern void func_800FFA88(Unk80132ED0*);

void func_8080007C_chpotogoldbits(Actor* arg0)
{
    f32* pos;
    f32 sp2C[3];

    pos = arg0->position;
    ml_vec3f_copy((f32*)&arg0->actorData[4], pos);
    ml_vec3f_copy((f32*)&arg0->actorData[0], pos);
    if (map_getCurrent() == 0x136) {
        *(f32*)&arg0->actorData[1] = *(f32*)&arg0->actorData[1] - 500.0f;
        *(f32*)&arg0->actorData[3] = 0.0f;
        arg0->unk54 = 3.0f;
    } else {
        character_getCoords(character_getActiveIndex(), sp2C);
        if (func_800EA090() == 1 && arg0->position[1] <= sp2C[1]) {
            *(f32*)&arg0->actorData[1] = *(f32*)&arg0->actorData[1] - 2000.0f;
            *(f32*)&arg0->actorData[3] = 0.0f;
            arg0->unk54 = 3.0f;
            func_80101FDC(arg0, 9);
            func_800CE88C(0, 0);
        } else {
            func_800FFA88(arg0->unk0);
        }
    }
}
#endif

extern void _subaddieaudioquick_entrypoint_2(Actor*, f32*, void*);
extern void _subaddieaudioloop_entrypoint_4(Actor*, f32*, u32, void*);
extern void _subaddieaudioloop_entrypoint_2(Actor*);
extern s32 func_80103110(Actor*, u32);
extern s32 timer_reachedZero_dupe(f32*);
extern s32 timer_reachedValueInc(f32*, f32);
extern f32 ml_map_f(f32, f32, f32, f32, f32);
extern f32 func_800F12D4(f32, f32, f32, f32, f32);
extern f32 func_80013970(f32);
extern void func_800EFE50(f32*, f32*, f32*, f32);
extern void func_800FFA88(Unk80132ED0*);
extern f32 D_80800968_chpotogoldbits;
extern s32 D_80800978_chpotogoldbits;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/potogoldbits/func_80800188_chpotogoldbits.s")
#else
// NONMATCHING: p spilled at sp+0x28 not sp+0x2C, zero float args built with mtc1/mfc1 not li, .rodata vs R_ label
void func_80800188_chpotogoldbits(Actor* arg0)
{
    f32* p;

    switch (arg0->unk70_10) {
    case 1:
        func_80103110(arg0, 0);
        break;
    case 2:
        p = arg0->position;
        if (!arg0->unk74_30) {
            arg0->unk74_30 = 1;
            _subaddieaudioquick_entrypoint_2(arg0, p, &D_80800978_chpotogoldbits);
        }
        if (timer_reachedZero_dupe((f32*)&arg0->actorData[7])) {
            func_80101FDC(arg0, 3);
        }
        _subaddieaudioloop_entrypoint_4(arg0, p, 1, &D_80800968_chpotogoldbits);
        break;
    case 3:
        p = arg0->position;
        _subaddieaudioloop_entrypoint_4(arg0, p, 1, &D_80800968_chpotogoldbits);
        if (timer_reachedValueInc((f32*)&arg0->actorData[3], arg0->unk54)) {
            _subaddieaudioloop_entrypoint_2(arg0);
            _subaddieaudioquick_entrypoint_2(arg0, p, &D_80800978_chpotogoldbits);
            func_80101FDC(arg0, 4);
        }
        break;
    case 4:
        func_80103110(arg0, 0);
        break;
    case 5:
        p = arg0->position;
        if (!arg0->unk74_30) {
            arg0->unk74_30 = 1;
            _subaddieaudioquick_entrypoint_2(arg0, p, &D_80800978_chpotogoldbits);
        }
        if (timer_reachedZero_dupe((f32*)&arg0->actorData[7])) {
            func_80101FDC(arg0, 6);
        }
        _subaddieaudioloop_entrypoint_4(arg0, p, 1, &D_80800968_chpotogoldbits);
        break;
    case 6:
        p = arg0->position;
        _subaddieaudioloop_entrypoint_4(arg0, p, 1, &D_80800968_chpotogoldbits);
        if (timer_reachedZero_dupe((f32*)&arg0->actorData[3])) {
            _subaddieaudioloop_entrypoint_2(arg0);
            _subaddieaudioquick_entrypoint_2(arg0, p, &D_80800978_chpotogoldbits);
            func_80101FDC(arg0, 1);
        }
        break;
    case 8:
        if (!arg0->unk74_30) {
            arg0->unk74_30 = 1;
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80800978_chpotogoldbits);
        }
        if (timer_reachedZero_dupe((f32*)&arg0->actorData[7])) {
            func_80101FDC(arg0, 9);
        }
        break;
    case 9:
        if (timer_reachedValueInc((f32*)&arg0->actorData[3], arg0->unk54)) {
            _subaddieaudioloop_entrypoint_2(arg0);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80800978_chpotogoldbits);
            arg0->unk74_30 = 0;
            func_80101FDC(arg0, 0xA);
        }
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, &D_80800968_chpotogoldbits);
        break;
    case 10:
        if (!arg0->unk74_30) {
            arg0->unk74_30 = 1;
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80800978_chpotogoldbits);
        }
        if (timer_reachedZero_dupe((f32*)&arg0->actorData[7])) {
            arg0->unk50 = 0.5f;
            func_80101FDC(arg0, 0xB);
        }
        break;
    case 11:
        if (timer_reachedZero_dupe(&arg0->unk50)) {
            func_800FFA88(arg0->unk0);
        }
        arg0->alpha = (u32)ml_map_f(arg0->unk50, 0.5f, 0.0f, 255.0f, 0.0f);
        break;
    case 7:
        break;
    }
    arg0->unk58 = func_800F12D4(*(f32*)&arg0->actorData[3], 0.0f, arg0->unk54, 0.0f, 1.0f);
    func_800EFE50(arg0->position, (f32*)&arg0->actorData[4], (f32*)&arg0->actorData[0], arg0->unk58);
    if (*(f32*)&arg0->actorData[7] != 0.0f) {
        arg0->position[1] += func_80013970(ml_map_f(*(f32*)&arg0->actorData[7], 0.3f, 0.0f, 0.0f, 1.0f) * 180.0f) * 20.0f;
    }
}
#endif

extern void _capod_entrypoint_13(Unk80132ED0*, Unk80132ED0*, u32, u32);
extern void _chpotogoldbits_entrypoint_1(void);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/potogoldbits/func_80800618_chpotogoldbits.s")
#else
// NONMATCHING: frame 8 bytes large, branch-likely lost, float via .rodata not R_ labels
s32 func_80800618_chpotogoldbits(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 b;

    switch (arg1) {
    case 7:
        if (arg0->unk70_10 != 4) {
            *(u8*)((u8*)arg0 + 0x74) &= 0xFFBF;
            _capod_entrypoint_13(arg0->unk0, 0, 3, 0x810);
            func_80103110(arg0, 1);
            *(f32*)&arg0->actorData[7] = 0.3f;
            func_80101FDC(arg0, 2);
        }
        return 1;
    case 8:
        if (arg0->unk70_10 == 4) {
            *(u8*)((u8*)arg0 + 0x74) &= 0xFFBF;
            _capod_entrypoint_13(arg0->unk0, 0, 5, 0x810);
            func_80103110(arg0, 1);
            *(f32*)&arg0->actorData[7] = 0.3f;
            func_80101FDC(arg0, 5);
        }
        return 1;
    case 0x91:
        if (arg0->unk70_10 == 7) {
            func_80103110(arg0, 1);
            *(u8*)((u8*)arg0 + 0x74) &= 0xFFBF;
            *(f32*)&arg0->actorData[7] = 0.3f;
            func_80101FDC(arg0, 8);
        }
        return 1;
    case 0xB:
        if (arg2 == 3) {
            b = arg0->unk74_7;
            func_800CE8D8(0, (f32)b, b);
            func_800CE928(0, (s32)_chpotogoldbits_entrypoint_1, 0);
            func_800CE88C(0, 1);
        }
        return 3;
    }
    return 0;
}
#endif

void chpotogoldbits_entrypoint_1(Actor* arg0, s32 arg1)
{
    event_sendToActorsOfType(0x408, 8, 0);
}

extern ActorData D_80800988_chpotogoldbits;
ActorData* chpotogoldbits_entrypoint_2()
{
    return &D_80800988_chpotogoldbits;
}
extern s32 _chdoormake_entrypoint_3(Actor*, f32, f32, f32, s32, s32);
extern void _chdoormake_entrypoint_5(Actor*, f32);
extern void _chdoormake_entrypoint_7(Actor*, f32);
extern void _chdoormake_entrypoint_8(Actor*, u32);

void func_80800810_chpotogoldbits(Actor* arg0)
{
    if (func_800EA090(arg0) == 0xD) {
        func_80101FDC(arg0, 4);
    }
    _chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, arg0->scale * 212.0f, 2, -1);
    _chdoormake_entrypoint_5(arg0, 1.0f);
    _chdoormake_entrypoint_7(arg0, 0.5f);
    _chdoormake_entrypoint_8(arg0, 2);
    if (arg0->unk70_10 == 4) {
        event_sendToActor(arg0, 8, 0);
    }
}

extern ActorData D_808009D0_chpotogoldbits;
ActorData* chpotogoldbits_entrypoint_3()
{
    return &D_808009D0_chpotogoldbits;
}
