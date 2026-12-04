#include "common.h"
#include "su/expression.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDFED0.h"
#include "gc/dialogcamera.h"

extern Actor* _chmolehill_entrypoint_5(Actor*);
extern f32 D_80800BD0_chmoley[];

s32 func_80800000_chmoley(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg0->unk64_17) {
        return 0;
    }
    switch (arg1) {
    case 0x2E:
    case 0x2F:
    case 0x30:
        return func_8010114C((Unk80132ED0*)_chmolehill_entrypoint_5(func_80106790(arg0->unk3C)), arg1, arg2);
    case 0x52:
        _gcdialogcamera_entrypoint_3(D_80800BD0_chmoley, 1.0f);
        break;
    default:
        return 0;
    }
    return 1;
}


extern void func_800DF744(s32, s32);
extern void func_80101870(Actor*, void*);

void func_808000AC_chmoley(Actor* arg0, s32 arg1)
{
    if (arg0->unk64_20) {
        func_800DF744(3, 1);
        func_800DF744(5, 0);
    } else {
        func_800DF744(3, 0);
        func_800DF744(5, 1);
    }
    if (arg0->unk64_19) {
        func_800DF744(4, 1);
        func_800DF744(6, 0);
        func_800DF744(7, 1);
    } else {
        func_800DF744(4, 0);
        func_800DF744(6, 1);
        func_800DF744(7, 0);
    }
    func_800DF744(8, 0);
    func_80101870(arg0, (void*)arg1);
}


s32 func_80800190_chmoley(Actor* arg0)
{
    if (func_80104248(arg0) == NULL) {
        return 1;
    }
    switch (func_801022E4(arg0)) {
    case 0x2BC:
    case 0x2C8:
        return 1;
    case 0x2BF:
        if (func_80101E14(arg0, 0.0909f)) {
            arg0->unk64_19 = 1;
        } else if (func_80101E14(arg0, 0.8295f)) {
            arg0->unk64_19 = 0;
        }
        if (func_80101DDC(arg0)) {
            return 1;
        }
        break;
    default:
        if (func_80101E14(arg0, 0.999f)) {
            return 1;
        }
        break;
    }
    return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mole/y/func_80800274_chmoley.s")
#else
// NONMATCHING: delay-slot filling in the first switch (move a0,s0 vs move a1,zero), local stack slots 4 bytes lower, jtbl/.rodata labels
typedef struct {
    f32 v[4];
} ChMoleyVec4;

extern void _chmolehill_entrypoint_1(Actor*, s32);
extern void _chmolehill_entrypoint_2(Actor*, s32);
extern s32 func_80101E4C(Actor*, f32*);
extern f32 func_80101F24(Actor*);
extern int rand_percentChance(f32);
extern s32 _subaddiedialog_entrypoint_11(Unk80132ED0*, u32, u32, f32*, u32);
extern void _subaddieaudioquick_entrypoint_2(Actor*, f32*, u32*);
extern s32 _subaddieaudioquick_entrypoint_3(Actor*, f32*, u32*, f32);
extern s32 _subaddieaudioloop_entrypoint_4(Actor*, f32*, u32, u32*);
extern u32 D_80800A90_chmoley[];
extern u32 D_80800AA8_chmoley[];
extern u32 D_80800AC0_chmoley[];
extern u32 D_80800AD8_chmoley[];
extern u32 D_80800AF0_chmoley[];
extern u32 D_80800B08_chmoley[];
extern u32 D_80800B20_chmoley[];
extern u32 D_80800B38_chmoley[];
extern u32 D_80800B4C_chmoley[];
extern ChMoleyVec4 D_80800BE0_chmoley;
extern ChMoleyVec4 D_80800BF0_chmoley;
extern ChMoleyVec4 D_80800C00_chmoley;

void func_80800274_chmoley(Actor* arg0)
{
    f32* pos;
    f32 f;
    ChMoleyVec4 sp54;
    ChMoleyVec4 sp44;
    ChMoleyVec4 sp34;

    _suexpression_entrypoint_10(actor_getAdditionalMem(arg0, 1), arg0->unk0, 0);
    switch (arg0->unk79_4) {
    case 2:
        if (func_80800190_chmoley(arg0)) {
            _chmolehill_entrypoint_1(arg0, 0);
            _chmolehill_entrypoint_2(func_80106790(arg0->unk3C), 6);
        }
        break;
    case 5:
        if (func_80800190_chmoley(arg0)) {
            _chmolehill_entrypoint_1(arg0, 0);
            _chmolehill_entrypoint_2(func_80106790(arg0->unk3C), 5);
        }
        break;
    case 6:
        if (func_80800190_chmoley(arg0)) {
            _chmolehill_entrypoint_1(arg0, 0);
            _chmolehill_entrypoint_2(func_80106790(arg0->unk3C), 0xA);
        }
        break;
    case 0:
    case 1:
    case 3:
    case 4:
    default:
        break;
    }
    switch (arg0->unk70_10) {
    case 2:
        if (func_80101E14(arg0, 0.583f)) {
            arg0->unk64_20 = 1;
        } else if (func_80101E14(arg0, 0.931f)) {
            arg0->unk64_20 = 0;
        }
        if (func_80101DDC(arg0)) {
            _chmolehill_entrypoint_2(func_80106790(arg0->unk3C), 0xA);
        }
        break;
    case 7:
        if (func_80101DDC(arg0)) {
            _chmolehill_entrypoint_2(func_80106790(arg0->unk3C), 9);
        }
        break;
    case 8:
        if (func_80101DDC(arg0)) {
            _chmolehill_entrypoint_2(func_80106790(arg0->unk3C), 1);
        }
        break;
    case 6:
        if (func_80101E14(arg0, 0.0f)) {
            _subaddiedialog_entrypoint_11(arg0->unk0, 0xDBD, 4, arg0->position, 0x6F);
        } else if (func_80101DDC(arg0)) {
            if (rand_percentChance(0.099990845f)) {
                _chmolehill_entrypoint_2(func_80106790(arg0->unk3C), 0xB);
            } else {
                _chmolehill_entrypoint_2(func_80106790(arg0->unk3C), 3);
            }
        }
        break;
    case 3:
        if (func_80101DDC(arg0)) {
            _chmolehill_entrypoint_2(func_80106790(arg0->unk3C), 1);
        }
        break;
    case 11:
        if (func_80101E14(arg0, 0.0921f)) {
            arg0->unk64_20 = 1;
        } else if (func_80101DDC(arg0)) {
            arg0->unk64_20 = 0;
            _chmolehill_entrypoint_2(func_80106790(arg0->unk3C), 1);
        }
        break;
    case 10:
        if (func_80101E14(arg0, 0.999f)) {
            if (rand_percentChance(0.25f)) {
                _chmolehill_entrypoint_2(func_80106790(arg0->unk3C), 4);
            }
        }
        break;
    case 4:
        if (func_80101E14(arg0, 0.0909f)) {
            arg0->unk64_19 = 1;
        } else if (func_80101E14(arg0, 0.8295f)) {
            arg0->unk64_19 = 0;
        } else if (func_80101E14(arg0, 0.999f)) {
            _chmolehill_entrypoint_2(func_80106790(arg0->unk3C), 0xA);
        }
        break;
    case 5:
    case 9:
    default:
        break;
    }
    if (func_80104248(arg0)) {
        switch (func_801022E4(arg0)) {
        case 0x2C9:
            pos = arg0->position;
            f = func_80101F24(arg0);
            if (0.6f <= f && f <= 0.7f) {
                _subaddieaudioloop_entrypoint_4(arg0, pos, 1, D_80800B4C_chmoley);
            }
            _subaddieaudioquick_entrypoint_3(arg0, pos, D_80800A90_chmoley, 0.16f);
            _subaddieaudioquick_entrypoint_3(arg0, pos, D_80800AA8_chmoley, 0.3f);
            break;
        case 0x2C8:
            sp54 = D_80800BE0_chmoley;
            sp44 = D_80800BF0_chmoley;
            sp34 = D_80800C00_chmoley;
            if (func_80101E4C(arg0, sp54.v)) {
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800AC0_chmoley);
            } else if (func_80101E4C(arg0, sp44.v)) {
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800AD8_chmoley);
            } else if (func_80101E4C(arg0, sp34.v)) {
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800AF0_chmoley);
            }
            break;
        case 0x2BC:
            if (func_80101E14(arg0, 0.24f)) {
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800B08_chmoley);
            }
            if (func_80101E14(arg0, 0.74f)) {
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800B20_chmoley);
            }
            break;
        case 0x2BB:
            if (func_80101E14(arg0, 0.26f)) {
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800B38_chmoley);
            }
            break;
        case 0x2BD:
        case 0x2BE:
        case 0x2BF:
        case 0x2C0:
        case 0x2C1:
        case 0x2C2:
        case 0x2C3:
        case 0x2C4:
        case 0x2C5:
        case 0x2C6:
        case 0x2C7:
        default:
            break;
        }
    }
}
#endif

void func_8080088C_chmoley(Actor* arg0) 
{
    if (actor_getAdditionalMem(arg0,1) != 0)
    {
        _suexpression_entrypoint_8(arg0, 1);
    }
}
extern void* actor_getAdditionalMem(Actor*, u32);

void func_808008C0_chmoley(Actor* arg0)
{
    arg0->scale = 0.5f;
    _suexpression_entrypoint_7(arg0, 1, 0x6F);
    _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 0.0f, 0.0f);
}


extern void _chmoley_entrypoint_0(Actor*, s32);
void chmoley_entrypoint_0(Actor* arg0, s32 arg1)
{
    arg0->unk79_4 = arg1;
}

extern void func_80102424(Actor*, s32);
extern void func_800FCAE0(u32, u32, u32);
extern void func_800FCA90(u32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mole/y/chmoley_entrypoint_1.s")
#else
// NONMATCHING: same tests, constants and calls in the same order, but the case-1 (clear flag) body is laid out before the case-5 body and the default body falls through into it, so the original's extra b and different block order are missing; temp registers differ (t9/t0 vs t0/t1)
void chmoley_entrypoint_1(Actor* arg0, s32 arg1)
{
    if (arg1 == arg0->unk70_10) {
        return;
    }
    if (arg0->unk70_10 == 5) {
        func_800FCAE0(0x3A, 0, 0x7D0);
        func_800FCA90(0x3A);
    }
    func_80102424(arg0, arg1);
    switch (arg0->unk70_10) {
    case 1:
        *(u8*)((u8*)arg0 + 0x65) &= ~1;
        break;
    case 5:
        func_800FCAE0(0x3A, -1, 0x7D0);
        break;
    default:
        *(u8*)((u8*)arg0 + 0x65) |= 1;
        break;
    }
}
#endif

extern ActorData D_80800C10_chmoley;
ActorData* chmoley_entrypoint_2()
{
    return &D_80800C10_chmoley;
}
