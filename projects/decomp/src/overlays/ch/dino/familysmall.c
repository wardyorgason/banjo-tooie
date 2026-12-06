#include "common.h"

/* prototypes for this unit */
s32 _glcutDll_entrypoint_20();
s32 flag_getValue(s32);
void ml_vec3f_assign_value(f32*, f32, f32, f32);
void func_808008B4_chdinofamilysmall(Actor*, s32);
void _capod_entrypoint_14(void);
s32 event_sendToActorsOfType(s32, s32, s32);
void func_80101FDC(Actor*, u32);
void _gcdialogcamera_entrypoint_4(f32*);
void _gcdialogcamera_entrypoint_3(f32*, f32);
s32 func_801015D0(Actor*);
s32 func_800DF744(s32, s32);
void* actor_getAdditionalMem(Actor*, u32);
void _sumumbofx_entrypoint_9(void*, void*);
void _sumumbofx_entrypoint_8(void*, void*);
void ml_vec3f_copy(f32*, f32*);
void func_800DF500(f32, f32, f32);
void func_800DF410(s32);
void func_800DF830(s32);
void* func_800DE498(GraphicsBuffers*, f32*, f32*, f32, f32*, s32);
void* asset_load(s32);
void func_801018A4(Actor*, void*);

extern f32 B_80800F70_chdinofamilysmall[];
extern f32 B_80800F94_chdinofamilysmall[];
extern f32 B_80800FA0_chdinofamilysmall[];

/* prototypes for func_80800090_chdinofamilysmall */
s32 _subaddiedialog_entrypoint_4(f32*, s32, s32);
s32 _subaddiedialog_entrypoint_11(Unk80132ED0*, u32, u32, f32*, u32);
void _sudeflect_entrypoint_1(f32*, f32, f32, f32, s32);
void _chdinofamilyfx_entrypoint_0(Actor*);
void func_80103DFC(Actor*, f32*);
f32 func_80103EAC(Actor*);
void _sumumbofx_entrypoint_7(void*, f32, s32, s32, f32*, s32, s32);
void _sumumbofx_entrypoint_14(void*);
s32 _sumumbofx_entrypoint_27(void*);
void _sumumbofx_entrypoint_5(void*, f32);
f32 _sumumbofx_entrypoint_26(void*);
f32 _sumumbofx_entrypoint_21(void*);
f32 func_800F12D4(f32, f32, f32, f32, f32);
f32 func_800138D0(f32);
f32 func_80013970(f32);
f32 ml_map_f(f32, f32, f32, f32, f32);
void func_800C4244(Unk80132ED0*, f32, u32, f32*, f32, f32);
s32 func_800E1610(s32, f32, f32, f32*);
void _subaddieaudioquick_entrypoint_2(Actor*, f32*, s32*);
extern s32 D_80800EE8_chdinofamilysmall[];
extern s32 D_80800EFC_chdinofamilysmall[];

void func_80800000_chdinofamilysmall(Actor* arg0)
{
    if (_glcutDll_entrypoint_20() != 0) {
        func_808008B4_chdinofamilysmall(arg0, 0xA);
    } else if (flag_getValue(0x15F) == 0) {
        func_808008B4_chdinofamilysmall(arg0, 1);
    } else {
        func_808008B4_chdinofamilysmall(arg0, 9);
    }
    *(f32*)((u8*)arg0 + 0x34) = arg0->position[1];
    ml_vec3f_assign_value((f32*)&arg0->actorData[4], 1.0f, 1.0f, 1.0f);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/familysmall/func_80800090_chdinofamilysmall.s")
#else
// NONMATCHING: frame 96 vs 144, stack slots, registers, .rodata vs R_80800E58/E5C/E60/E64 and jtbl labels,
//              add.s operand order, branch-likely. Calls, constants, offsets all identical.
void func_80800090_chdinofamilysmall(Actor* arg0)
{
    f32 sp84[3];
    f32 sp78[3];
    f32 sp6C[3];
    f32 sp60[3];
    f32 sp50[3];
    f32 sp4C;
    f32 x;
    void* mem;

    switch ((u32)*(u16*)((u8*)arg0 + 0x72) >> 10) {
    case 1:
        mem = (void*)((u8*)arg0 + 4);
        if (_subaddiedialog_entrypoint_4((f32*)mem, 0x258, 0)) {
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x17CB, 0xF, (f32*)mem, 0x39);
        }
        _sudeflect_entrypoint_1(arg0->position, arg0->scale * 235.0f, 0.0f, arg0->scale * 179.0f, 0x1E);
        _chdinofamilyfx_entrypoint_0(arg0);
        return;
    case 2:
        if (flag_getValue(0x9DE)) {
            func_808008B4_chdinofamilysmall(arg0, 3);
        }
        _chdinofamilyfx_entrypoint_0(arg0);
        return;
    case 3:
        func_80103DFC(arg0, sp84);
        mem = actor_getAdditionalMem(arg0, 1);
        _sumumbofx_entrypoint_7(mem, func_80103EAC(arg0), 0, 0x28, sp84, 0, 0);
        _sumumbofx_entrypoint_14(actor_getAdditionalMem(arg0, 1));
        if (_sumumbofx_entrypoint_27(actor_getAdditionalMem(arg0, 1))) {
            func_808008B4_chdinofamilysmall(arg0, 4);
        }
        _chdinofamilyfx_entrypoint_0(arg0);
        return;
    case 4:
        func_80103DFC(arg0, sp78);
        mem = actor_getAdditionalMem(arg0, 1);
        _sumumbofx_entrypoint_7(mem, func_80103EAC(arg0), 0, 0x28, sp78, 0, 0);
        _sumumbofx_entrypoint_14(actor_getAdditionalMem(arg0, 1));
        _sumumbofx_entrypoint_5(actor_getAdditionalMem(arg0, 1), 2.0f);
        if (_sumumbofx_entrypoint_27(actor_getAdditionalMem(arg0, 1))) {
            func_808008B4_chdinofamilysmall(arg0, 5);
        }
        return;
    case 5:
        func_80103DFC(arg0, sp6C);
        mem = actor_getAdditionalMem(arg0, 1);
        _sumumbofx_entrypoint_7(mem, func_80103EAC(arg0), 0, 0x28, sp6C, 0, 0);
        _sumumbofx_entrypoint_14(actor_getAdditionalMem(arg0, 1));
        arg0->position[1] = func_800F12D4(_sumumbofx_entrypoint_26(actor_getAdditionalMem(arg0, 1)),
                                          0.0f, 1.0f, 0.0f, 800.0f) + *(f32*)((u8*)arg0 + 0x34);
        if (_sumumbofx_entrypoint_27(actor_getAdditionalMem(arg0, 1))) {
            func_808008B4_chdinofamilysmall(arg0, 6);
        }
        return;
    case 6:
        func_80103DFC(arg0, sp60);
        if (2.0f < _sumumbofx_entrypoint_21(actor_getAdditionalMem(arg0, 1))) {
            if (!(arg0->unk64_20)) {
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800EE8_chdinofamilysmall);
                *(u8*)((u8*)arg0 + 0x65) |= 0x10;
            }
            arg0->scale = func_800F12D4(_sumumbofx_entrypoint_21(actor_getAdditionalMem(arg0, 1)),
                                        4.0f, 2.0f, 0.5f, 0.5f);
            *(f32*)&arg0->actorData[4] = func_800F12D4(_sumumbofx_entrypoint_21(actor_getAdditionalMem(arg0, 1)),
                                                       4.0f, 2.0f, 1.0f, 2.0f);
            *(f32*)&arg0->actorData[5] = *(f32*)&arg0->actorData[4];
            *(f32*)&arg0->actorData[6] = *(f32*)&arg0->actorData[4];
        } else {
            x = _sumumbofx_entrypoint_21(actor_getAdditionalMem(arg0, 1));
            sp4C = ml_map_f(x, 2.0f, 0.0f, 1.0f, 0.0f);
            if (!(arg0->unk64_19)) {
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800EFC_chdinofamilysmall);
                *(u8*)((u8*)arg0 + 0x65) |= 8;
            }
            arg0->scale = func_800F12D4(_sumumbofx_entrypoint_21(actor_getAdditionalMem(arg0, 1)),
                                        2.0f, 0.0f, 0.5f, 1.0f);
            *(f32*)&arg0->actorData[4] = func_800138D0(sp4C * 3.0f * 360.0f) * sp4C + 1.0f;
            *(f32*)&arg0->actorData[5] = func_800138D0(sp4C * 5.0f * 360.0f) * sp4C + 1.0f;
            *(f32*)&arg0->actorData[6] = func_800138D0(sp4C * 4.0f * 360.0f) * sp4C + 1.0f;
        }
        mem = actor_getAdditionalMem(arg0, 1);
        sp4C = func_80103EAC(arg0);
        _sumumbofx_entrypoint_7(mem, (func_80013970(_sumumbofx_entrypoint_26(actor_getAdditionalMem(arg0, 1)) * 180.0f) * 2.0f + 1.0f) * sp4C,
                                0, 0x28, sp60, 0, 0);
        _sumumbofx_entrypoint_14(actor_getAdditionalMem(arg0, 1));
        if (_sumumbofx_entrypoint_27(actor_getAdditionalMem(arg0, 1))) {
            func_808008B4_chdinofamilysmall(arg0, 7);
        }
        return;
    case 7:
        func_80103DFC(arg0, sp50);
        mem = actor_getAdditionalMem(arg0, 1);
        _sumumbofx_entrypoint_7(mem, func_80103EAC(arg0), 0, 0x28, sp50, 0, 0);
        _sumumbofx_entrypoint_14(actor_getAdditionalMem(arg0, 1));
        x = _sumumbofx_entrypoint_21(actor_getAdditionalMem(arg0, 1));
        if (x <= 1.650000095f && 1.05f <= x) {
            arg0->position[1] = func_800138D0(ml_map_f(x, 1.650000095f, 1.05f, 0.0f, 90.0f)) * 800.0f
                                + *(f32*)((u8*)arg0 + 0x34);
        }
        if (x < 1.05f) {
            if (!(arg0->unk74_30)) {
                func_800C4244((Unk80132ED0*)0x416, 0.9f, 0x55F0, arg0->position, 100.0f, 2500.0f);
                arg0->unk74_30 = 1;
                func_800E1610(3, 100.0f, 0.6f, arg0->position);
                arg0->position[1] = *(f32*)((u8*)arg0 + 0x34);
            }
        }
        if (x <= 0.0f) {
            func_808008B4_chdinofamilysmall(arg0, 8);
        }
        return;
    case 8:
        func_808008B4_chdinofamilysmall(arg0, 9);
        return;
    case 9:
        mem = (void*)((u8*)arg0 + 4);
        if (_subaddiedialog_entrypoint_4((f32*)mem, 0x258, 0)) {
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x17CC, 0xF, (f32*)mem, 0x39);
        }
        _sudeflect_entrypoint_1(arg0->position, arg0->scale * 235.0f, 0.0f, arg0->scale * 179.0f, 0x1E);
        _chdinofamilyfx_entrypoint_0(arg0);
        return;
    case 10:
        _chdinofamilyfx_entrypoint_0(arg0);
        return;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/familysmall/func_808008B4_chdinofamilysmall.s")
#else
// NONMATCHING: frame 48 vs 56 (arg1 slot 0x34 vs 0x3C, zero array 0x24 vs 0x2C), jtbl_ label vs .rodata
s32 _chmumbopad_entrypoint_0(s32);
void _sumumbofx_entrypoint_0(Actor*, s32, s32, s16);
void _sumumbofx_entrypoint_2(void*);
void _sumumbofx_entrypoint_24(void*, f32);
void _sumumbofx_entrypoint_25(void*, s32, s32*);
void _sumumbofx_entrypoint_15(void*, f32);
void _sumumbofx_entrypoint_18(void*, f32);
void _sumumbofx_entrypoint_17(void*, f32);
void _sumumbofx_entrypoint_20(void*, f32);
void _sumumbofx_entrypoint_16(void*, f32);
void _sumumbofx_entrypoint_1(void*, s32);
void _chglowbo_entrypoint_6(void);
void _capod_entrypoint_13(Unk80132ED0*, s32, s32, s32);
void func_8010A800(Actor*, s32);
void func_80102424(Actor*, s32);
void flag_setValueFalse(s32);
void flag_setValueTrue(s32);

void func_808008B4_chdinofamilysmall(Actor* arg0, s32 arg1)
{
    s32 sp2C[3];

    switch (arg1) {
    case 1:
        arg0->scale = 0.5f;
        break;
    case 2:
        break;
    case 3:
        sp2C[0] = 0;
        sp2C[1] = 0;
        sp2C[2] = 0;
        _sumumbofx_entrypoint_0(arg0, 1, 0x28, (s16)_chmumbopad_entrypoint_0(7));
        _sumumbofx_entrypoint_2(actor_getAdditionalMem(arg0, 1));
        _sumumbofx_entrypoint_25(actor_getAdditionalMem(arg0, 1), 0x7D, sp2C);
        _sumumbofx_entrypoint_24(actor_getAdditionalMem(arg0, 1), 0.2f);
        _sumumbofx_entrypoint_15(actor_getAdditionalMem(arg0, 1), 3.0f);
        _capod_entrypoint_13(arg0->unk0, 0, 0x15, 0x210);
        func_8010A800(arg0, 2);
        break;
    case 4:
        _sumumbofx_entrypoint_18(actor_getAdditionalMem(arg0, 1), 2.0f);
        _chglowbo_entrypoint_6();
        break;
    case 5:
        _sumumbofx_entrypoint_17(actor_getAdditionalMem(arg0, 1), 3.0f);
        break;
    case 6:
        *(u8*)((u8*)arg0 + 0x65) &= 0xFFF7;
        *(u8*)((u8*)arg0 + 0x65) &= 0xEF;
        _sumumbofx_entrypoint_20(actor_getAdditionalMem(arg0, 1), 4.0f);
        arg0->position[1] = *(f32*)((u8*)arg0 + 0x34) + 800.0f;
        break;
    case 7:
        *(u8*)((u8*)arg0 + 0x74) &= 0xFFBF;
        _sumumbofx_entrypoint_16(actor_getAdditionalMem(arg0, 1), 3.0f);
        *(u8*)((u8*)arg0 + 0x77) &= 0xFFF0;
        arg0->scale = 1.0f;
        break;
    case 8:
        _sumumbofx_entrypoint_1(arg0, 1);
        func_8010A800(arg0, 0);
        arg0->position[1] = *(f32*)((u8*)arg0 + 0x34);
        flag_setValueFalse(0x9DE);
        flag_setValueTrue(0x9DF);
        flag_setValueTrue(0x15F);
        break;
    case 9:
    case 10:
        arg0->scale = 1.0f;
        break;
    }
    func_80102424(arg0, arg1);
}
#endif

typedef struct {
    /* 0x0 */ u16 unk0;
    /* 0x2 */ u16 unk2;
    /* 0x4 */ s32 unk4;
} Dh1DinoTable; /* size 8 */

extern Dh1DinoTable D_80800E94_chdinofamilysmall[];
extern f32 D_80800F10_chdinofamilysmall;

s32 func_80800AF4_chdinofamilysmall(Actor* arg0, s32 arg1, s32 arg2)
{
    Actor* a = arg0;

    switch (arg1) {
        case 0xB:
            _capod_entrypoint_14();
            event_sendToActorsOfType(0x290, 0x33, 1);
            return 4;
        case 0x4B:
            func_80101FDC(a, 2);
            return 1;
        case 0x52:
            _gcdialogcamera_entrypoint_4(a->position);
            _gcdialogcamera_entrypoint_3(&D_80800F10_chdinofamilysmall, a->scale);
            return 3;
        case 0x1F:
            func_801015D0(a);
            if (D_80800E94_chdinofamilysmall[a->unk70_10].unk0 == 0x14D) {
                func_800DF744(3, 1);
                return 1;
            }
            func_800DF744(1, 0);
            func_800DF744(2, 1);
            func_800DF744(3, 2);
            return 1;
    }
    return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/familysmall/func_80800C10_chdinofamilysmall.s")
#else
// NONMATCHING: only the order of the two `lui`/`addiu` address setups for B_80800F94 / B_80800FA0 differs
void func_80800C10_chdinofamilysmall(Actor* arg0, void* arg1)
{
    f32* dst;
    f32* src;
    s32 i;

    if (actor_getAdditionalMem(arg0, 1) != NULL) {
        _sumumbofx_entrypoint_9(actor_getAdditionalMem(arg0, 1), arg1);
    }
    if (arg0->unk70_10 == 6) {
        func_801015D0(arg0);
        src = B_80800F94_chdinofamilysmall;
        dst = B_80800FA0_chdinofamilysmall;
        for (i = 4; i != 0; i--) {
            ml_vec3f_copy(dst, src);
            if (dst[0] != 0.0f && dst[1] != 0.0f && dst[2] != 0.0f) {
                func_800DF744(3, 1);
                func_800DF500(dst[0], dst[1], dst[2]);
                func_800DF410(0xA0 - i * 30);
                func_800DF830(2);
                func_800DE498(arg1, arg0->position, arg0->rotation, arg0->scale, 0, asset_load(arg0->unk0->unk14));
            }
            dst -= 3;
            src -= 3;
        }
        ml_vec3f_copy(B_80800F70_chdinofamilysmall, (f32*)&arg0->actorData[4]);
        if (*(f32*)&arg0->actorData[4] != 0.0f && *(f32*)&arg0->actorData[5] != 0.0f
            && *(f32*)&arg0->actorData[6] != 0.0f) {
            func_800DF500(*(f32*)&arg0->actorData[4], *(f32*)&arg0->actorData[5], *(f32*)&arg0->actorData[6]);
        }
    }
    func_801018A4(arg0, arg1);
    if (actor_getAdditionalMem(arg0, 1) != NULL) {
        _sumumbofx_entrypoint_8(actor_getAdditionalMem(arg0, 1), arg1);
    }
}
#endif

extern ActorData D_80800F20_chdinofamilysmall;
ActorData* chdinofamilysmall_entrypoint_0()
{
    return &D_80800F20_chdinofamilysmall;
}
