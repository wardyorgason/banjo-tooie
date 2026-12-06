#include "common.h"
#include "su/baddiejoy.h"
#include "su/baddieDll.h"
#include "core1/1E29B60.h"
#include "core2/1E93440.h"
#include "core2/1EB5E70.h"
#include "core2/1EC8070.h"
#include "su/coaster.h"
#include "core2/1EDCA30.h"
#include "core2/1EE27C0.h"
#include "core2/1EDC070.h"
#include "core2/1EE5DF0.h"
#include "core2/1EDB4D0.h"
#include "su/baddieaudioquick.h"
#include "su/baddierouteDll.h"
#include "su/baddieskeleton.h"

typedef struct {
    s16 pos[3];
    s16 unk6[3];
} ChHillbillyNode;

typedef struct {
    u8 pad0[0x78];
    u32 unk78_3 : 29;
    u32 unk78_2 : 1;
    u32 unk78_0 : 2;
} ChHillbillyActor78;

ChHillbillyNode *_sucoaster_entrypoint_3(Actor *);
void _sucoaster_entrypoint_10(Actor *, s32);
s32 _sucoaster_entrypoint_13(Actor *);
s32 _sucoaster_entrypoint_0(Actor *, s32);
void _sucoaster_entrypoint_6(Actor *, f32, ...);
void _sucoaster_entrypoint_20(Actor *, s32);
s32 func_808006B4_chhillbilly(Actor *, s32, s32);
void func_808009D8_chhillbilly(Actor *, s32, s32);
void func_80101074(void *);
void func_80800894_chhillbilly(Actor *, s32);
void func_80800944_chhillbilly(Actor *);
s32 func_8080042C_chhillbilly(Actor *);
s32 func_808003C8_chhillbilly(Actor *);
s32 func_808002F0_chhillbilly(Actor *);
void _sucoaster_entrypoint_2(Actor *);
void _sucoaster_entrypoint_7(Actor *, s32, f32);
void _sucoaster_entrypoint_19(Actor *);
extern u32 D_80800CA8_chhillbilly;
void func_8010297C(Actor *, f32, f32, f32);

extern s32 D_80800CB4_chhillbilly;
extern s32 D_80800CF0_chhillbilly;
extern s32 D_80800B54_chhillbilly;

extern ActorData D_80800C60_chhillbilly;
ActorData* chhillbilly_entrypoint_0()
{
    return &D_80800C60_chhillbilly;
}
void func_8080000C_chhillbilly(Actor *arg0)
{
    ChHillbillyNode *node;

    if (_sucoaster_entrypoint_0(arg0, 12))
    {
        node = _sucoaster_entrypoint_3(arg0);
        ml_vec3f_to_vec3s(node->unk6, arg0->position);
        ml_vec3f_to_vec3s(node->pos, arg0->position);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hillbilly/func_80800064_chhillbilly.s")
#else
// NONMATCHING: state selection uses a1 directly instead of a v0 temp; jtbl label vs .rodata
void func_80800064_chhillbilly(Actor *arg0)
{
    f32 sp34[3];
    f32 sp28[3];

    _sucoaster_entrypoint_2(arg0);
    if (((ChHillbillyActor78 *)arg0)->unk78_2)
    {
        return;
    }
    _subaddieskeleton_entrypoint_3(arg0->unk0, 4, sp34);
    ml_vec3f_to_vec3s((s16 *)_sucoaster_entrypoint_3(arg0), sp34);
    switch (arg0->unk70_10)
    {
        case 2:
        case 3:
        case 8:
            if (func_8080042C_chhillbilly(arg0))
            {
                _sucoaster_entrypoint_10(arg0, 0x14);
                ((f32 *)arg0->actorData)[3] = 0.0f;
            }
            break;
        case 0x13:
            func_80800944_chhillbilly(arg0);
            arg0->unk54 = func_8010CD28(arg0);
            func_80102BF8(arg0, 0.2f, 60.0f, 300.0f);
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_80800CA8_chhillbilly, 0.2f);
            if (func_80101DDC(arg0))
            {
                s32 state;

                if (arg0->unk74_24)
                {
                    state = 0x12;
                }
                else
                {
                    state = 8;
                    if (arg0->unk64_29)
                    {
                        state = 2;
                    }
                }
                _sucoaster_entrypoint_10(arg0, state);
            }
            break;
        case 0x14:
            _sucoaster_entrypoint_19(arg0);
            if (func_80101DDC(arg0))
            {
                func_808009D8_chhillbilly(arg0, 0x78A, 0);
                _sucoaster_entrypoint_10(arg0, 0x16);
            }
            break;
        case 0x15:
            _sucoaster_entrypoint_19(arg0);
            if (!_sucoaster_entrypoint_13(arg0))
            {
                if (func_808002F0_chhillbilly(arg0))
                {
                    _sucoaster_entrypoint_10(arg0, 0x14);
                    ((f32 *)arg0->actorData)[3] = 0.0f;
                    break;
                }
                if (_subaddierouteDll_entrypoint_4(arg0))
                {
                    ml_vec3s_to_vec3f(sp28, _sucoaster_entrypoint_3(arg0)->unk6);
                    arg0->unk54 = func_80102D78(arg0, sp28);
                }
            }
            _sucoaster_entrypoint_7(arg0, 0x5802, 30.0f);
            break;
        case 0x16:
            if (func_808003C8_chhillbilly(arg0))
            {
                func_808009D8_chhillbilly(arg0, 0x789, 0);
                _sucoaster_entrypoint_10(arg0, 0x13);
            }
            break;
        case 4:
        case 5:
        case 6:
        case 7:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        default:
            break;
    }
}
#endif

void func_80800298_chhillbilly(Actor *arg0, s32 arg1)
{
    func_800DF744(3, arg0->unk0->unk28_13 ? 0 : 1);
    _sucoaster_entrypoint_20(arg0, arg1);
}

s32 func_808002F0_chhillbilly(Actor *arg0)
{
    f32 sp1C[3];

    ml_vec3s_to_vec3f(sp1C, _sucoaster_entrypoint_3(arg0)->unk6);
    return func_800EFC7C(arg0->position, sp1C) < 10000.0f;
}

void func_80800348_chhillbilly(Actor *arg0)
{
    f32 sp24[3];

    if (arg0->unk70_10 == 0x16)
    {
        ml_vec3f_copy(sp24, arg0->position);
    }
    else
    {
        ml_vec3s_to_vec3f(sp24, _sucoaster_entrypoint_3(arg0)->pos);
    }
    func_800BBCB8(sp24, NULL, arg0->scale, 1, &D_80800CB4_chhillbilly);
}

s32 func_808003C8_chhillbilly(Actor *arg0)
{
    if (arg0->unk64_29)
    {
        return _subaddiejoy_entrypoint_6(arg0, 0) == 1;
    }
    if (arg0->unk74_24)
    {
        return 1;
    }
    return _sucoaster_entrypoint_13(arg0) == 1;
}

s32 func_8080042C_chhillbilly(Actor *arg0)
{
    if (arg0->unk64_29)
    {
        return _subaddiejoy_entrypoint_6(arg0, 0) == 1;
    }
    return 0;
}

void func_8080046C_chhillbilly(Actor *arg0)
{
    switch (arg0->unk70_10)
    {
        case 0x15:
            _sucoaster_entrypoint_10(arg0, 3);
            break;
        case 0x16:
            func_808009D8_chhillbilly(arg0, 0x789, 0);
            _sucoaster_entrypoint_10(arg0, 0x13);
            break;
    }
}

void func_808004D0_chhillbilly(Actor *arg0)
{
    s32 next;

    if (arg0->unk70_10 == 2 || arg0->unk70_10 == 3 || arg0->unk70_10 == 8)
    {
        next = _subaddieDll_entrypoint_3(arg0) ? 0x15 : 0xE;
        _sucoaster_entrypoint_6(arg0, 200.0f, next);
        _sucoaster_entrypoint_10(arg0, next);
    }
}

s32 func_80800540_chhillbilly(Actor *arg0, s32 arg1, s32 arg2)
{
    s32 tmp;
    s32 ret;

    switch (arg1)
    {
        case 1:
        case 2:
            ret = _sucoaster_entrypoint_21(arg0, arg1, arg2);
            if (((ChHillbillyActor78 *)arg0)->unk78_2)
            {
                break;
            }
            if (arg0->unk64_29)
            {
                func_8080046C_chhillbilly(arg0);
                return 1;
            }
            func_808004D0_chhillbilly(arg0);
            return 1;
        case 0x42:
            ret = func_808006B4_chhillbilly(arg0, ((s16 *)&arg2)[0], ((u8 *)&arg2)[2]);
            break;
        case 0x8F:
            tmp = arg2;
            if (tmp == 0 || tmp == 4)
            {
                func_808009D8_chhillbilly(arg0, 0x78A, 0);
                arg0->unk0->unk28_13 = 0;
            }
            ret = 1;
            break;
        case 0x95:
            func_808009D8_chhillbilly(arg0, (arg0->unk70_10 == 0x16 || arg0->unk70_10 == 0x10) ? 0x78A : 0x789, 1);
            ret = _sucoaster_entrypoint_21(arg0, arg1, arg2);
            break;
        case 0x38:
            func_80101074(&D_80800B54_chhillbilly);
            return 7;
        default:
            ret = _sucoaster_entrypoint_21(arg0, arg1, arg2);
            break;
    }
    return ret;
}

s32 func_808006B4_chhillbilly(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg2)
    {
        case 0:
            if (arg0->unk70_10 == 0x16)
            {
                return 0;
            }
            switch (arg1)
            {
                case 2:
                case 3:
                    func_80800894_chhillbilly(arg0, (arg0->unk0->unk14 == 0x78A) ? 0x16 : 0x15);
                    return 0;
                case 4:
                    func_80800894_chhillbilly(arg0, 0x15);
                    return 0;
                case 5:
                case 8:
                case 9:
                case 18:
                    return 1;
                case 7:
                    _sucoaster_entrypoint_10(arg0, 8);
                    return 0;
                case 6:
                case 10:
                case 11:
                case 12:
                case 13:
                case 14:
                case 15:
                case 16:
                case 17:
                default:
                    break;
            }
            break;
        case 2:
        case 7:
            func_80800894_chhillbilly(arg0, 0x15);
            return 0;
        case 3:
            arg0->unk6C_0 = func_800D9058(2.0f);
            func_8010297C(arg0, arg0->unk54, 70.0f, 120.0f);
            if (arg0->unk70_10 == 8)
            {
                func_80800894_chhillbilly(arg0, 0x15);
            }
            return 0;
        case 4:
            if (arg0->unk0->unk14 == 0x789)
            {
                return 1;
            }
            break;
        case 1:
        case 6:
            return 1;
        case 5:
            func_80800894_chhillbilly(arg0, 0xC);
            return 0;
        case 8:
            if (arg1 == 0x11)
            {
                func_808009D8_chhillbilly(arg0, 0x78A, 0);
                func_801020DC(arg0, 0);
            }
            ((u8 *)arg0->unk0)[0x2A] &= ~0x20;
            return 1;
        case 9:
            if (arg0->unk64_29)
            {
                _sucoaster_entrypoint_10(arg0, 2);
                return 0;
            }
            return 1;
        default:
            break;
    }
    return 0;
}

void func_80800894_chhillbilly(Actor *arg0, s32 arg1)
{
    switch (arg1)
    {
        case 0xC:
            func_80800348_chhillbilly(arg0);
            func_808009D8_chhillbilly(arg0, 0x789, 0);
            actor_disableCollision(arg0);
            _sucoaster_entrypoint_10(arg0, 0xC);
            arg0->unk0->unk28_13 = 1;
            break;
        case 0x15:
            _sucoaster_entrypoint_10(arg0, 0x15);
            _sucoaster_entrypoint_6(arg0, 200.0f);
            break;
        case 0x16:
            _sucoaster_entrypoint_10(arg0, 0x16);
            break;
    }
}

void func_80800944_chhillbilly(Actor *arg0)
{
    f32 sp34[3];
    f32 sp28[3];

    if (arg0->unk7C_12)
    {
        if (!func_8001210C(1))
        {
            ml_vec3s_to_vec3f(sp28, _sucoaster_entrypoint_3(arg0)->pos);
            ml_vec3f_copy(sp34, sp28);
            sp34[1] -= 20.0f;
            func_800BBCB8(sp28, sp34, 1.0f, 3, &D_80800CF0_chhillbilly);
        }
    }
}

void func_808009D8_chhillbilly(Actor *arg0, s32 arg1, s32 arg2)
{
    if (arg2)
    {
        func_801032B0(arg0, (u16)arg1, arg0->unk0->unk16);
    }
    else
    {
        func_80103140(arg0, (u16)arg1, arg0->unk0->unk16);
    }
    switch (arg1)
    {
        case 0x789:
            func_8010A3E8(arg0, 0.75f);
            break;
        case 0x78A:
            func_8010A3E8(arg0, 1.0f);
            break;
    }
}
