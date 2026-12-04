#include "common.h"
#include "su/baddieaudioquick.h"
#include "su/baddiejoy.h"
#include "su/baddieDll.h"
#include "core2/1EB5980.h"
#include "core2/1EC8070.h"
#include "su/coaster.h"
#include "core2/1EDA900.h"
#include "core2/1EDC7B0.h"
#include "core2/1EDCA30.h"
#include "core2/1EE27C0.h"

typedef struct {
    s16 pos[3];
    u16 unk6;
} Ch2dBaddyNode;

Ch2dBaddyNode *_sucoaster_entrypoint_3(Actor *);
void _sucoaster_entrypoint_10(Actor *, s32);
s32 _sucoaster_entrypoint_13(Actor *);
s32 _sucoaster_entrypoint_0(Actor *, s32);
void _sucoaster_entrypoint_6(Actor *, f32, ...);
void func_80800700_ch2dbaddy(Actor *, s32);
void func_80800850_ch2dbaddy(Actor *);

extern s32 D_80800AE4_ch2dbaddy;
extern u32 D_80800AF4_ch2dbaddy;
extern s16 D_80800B00_ch2dbaddy[];

extern ActorData D_80800A9C_ch2dbaddy;
ActorData* ch2dbaddy_entrypoint_0()
{
    return &D_80800A9C_ch2dbaddy;
}
void func_8080000C_ch2dbaddy(Actor *arg0)
{
    Ch2dBaddyNode *node;

    if (_sucoaster_entrypoint_0(arg0, 10))
    {
        func_8010A3E8(arg0, 0.55f);
        func_80102FDC(arg0, arg0->scale * 0.6f);
        node = _sucoaster_entrypoint_3(arg0);
        func_80800850_ch2dbaddy(arg0);
        ml_vec3f_to_vec3s(node->pos, arg0->position);
        arg0->unk64_16 = 0;
        actor_disableCollision(arg0);
    }
}

typedef struct {
    u8 pad0[0x78];
    u32 unk78_3 : 29;
    u32 unk78_2 : 1;
    u32 unk78_0 : 2;
} Ch2dBaddyActor78;

void _sucoaster_entrypoint_2(Actor *);
void func_80102BF8(Actor *, f32, f32, f32);
f32 func_8010CD28(Actor *);
f32 func_80101F24(Actor *);
f32 func_80102D78(Actor *, f32 *);
void _sucoaster_entrypoint_19(Actor *);
void _sucoaster_entrypoint_7(Actor *, s32, f32);
s32 func_80800468_ch2dbaddy(Actor *);
s32 func_8080041C_ch2dbaddy(Actor *);
void func_80800820_ch2dbaddy(Actor *);
s32 func_808003C4_ch2dbaddy(Actor *);
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/2dbaddy/func_808000A0_ch2dbaddy.s")
#else
// NONMATCHING: frame 56 vs 48 (sp24 slot 40 vs 36), jtbl/R_ labels
void func_808000A0_ch2dbaddy(Actor *arg0)
{
    Ch2dBaddyNode *node;
    f32 sp24[3];

    _sucoaster_entrypoint_2(arg0);
    if (((Ch2dBaddyActor78 *)arg0)->unk78_2) {
        return;
    }
    switch (arg0->unk70_10) {
    case 2:
    case 3:
    case 8:
        if (func_80800468_ch2dbaddy(arg0)) {
            _sucoaster_entrypoint_10(arg0, 0x16);
            ((f32 *)arg0->actorData)[3] = 0.0f;
        }
        break;
    case 0x13:
        _sucoaster_entrypoint_19(arg0);
        if (func_8080041C_ch2dbaddy(arg0)) {
            func_80800700_ch2dbaddy(arg0, 0x14);
        }
        break;
    case 0x14:
        func_80800820_ch2dbaddy(arg0);
        arg0->unk54 = func_8010CD28(arg0);
        func_80102BF8(arg0, 0.2f, 60.0f, 300.0f);
        actor_setCollision(arg0, arg0->unk64_20);
        arg0->unk64_20 = 1;
        if (func_80101DDC(arg0)) {
            _sucoaster_entrypoint_10(arg0, arg0->unk64_29 ? 2 : 8);
        }
        break;
    case 0x16:
        _sucoaster_entrypoint_19(arg0);
        if (func_80101F24(arg0) > 0.6f) {
            actor_disableCollision(arg0);
        }
        if (func_80101DDC(arg0)) {
            func_80800700_ch2dbaddy(arg0, 0x13);
        }
        break;
    case 0x15:
        _sucoaster_entrypoint_19(arg0);
        if (!_sucoaster_entrypoint_13(arg0)) {
            if (func_808003C4_ch2dbaddy(arg0)) {
                _sucoaster_entrypoint_10(arg0, 0x16);
                ((f32 *)arg0->actorData)[3] = 0.0f;
                break;
            }
            if (_subaddierouteDll_entrypoint_4(arg0)) {
                node = _sucoaster_entrypoint_3(arg0);
                ml_vec3s_to_vec3f(sp24, node->pos);
                arg0->unk54 = func_80102D78(arg0, sp24);
            }
        }
        _sucoaster_entrypoint_7(arg0, 0x5802, 30.0f);
        break;
    case 4: case 5: case 6: case 7: case 9: case 0xA: case 0xB: case 0xC: case 0xD:
    case 0xE: case 0xF: case 0x10: case 0x11: case 0x12:
    default:
        break;
    }
}
#endif

s32 func_80800564_ch2dbaddy(Actor *, s32, s32);
void func_808004F4_ch2dbaddy(Actor *);
void func_808004A8_ch2dbaddy(Actor *);
extern u8 D_80800A3C_ch2dbaddy;

s32 func_808002A8_ch2dbaddy(Actor *arg0, s32 arg1, s32 arg2)
{
    s32 ret;

    switch (arg1)
    {
        case 1:
        case 2:
            ret = _sucoaster_entrypoint_21(arg0, arg1, arg2);
            if (((Ch2dBaddyActor78 *)arg0)->unk78_2)
            {
                break;
            }
            if (arg0->unk64_29)
            {
                func_808004A8_ch2dbaddy(arg0);
                return 1;
            }
            func_808004F4_ch2dbaddy(arg0);
            return 1;
        case 0x42:
            ret = func_80800564_ch2dbaddy(arg0, ((s16 *)&arg2)[0], ((u8 *)&arg2)[2]);
            break;
        case 0x95:
            func_801032B0(arg0, _sucoaster_entrypoint_3(arg0)->unk6, 0);
            ret = _sucoaster_entrypoint_21(arg0, arg1, arg2);
            break;
        case 0x38:
            func_80101074(&D_80800A3C_ch2dbaddy);
            return 8;
        default:
            ret = _sucoaster_entrypoint_21(arg0, arg1, arg2);
            break;
    }
    return ret;
}

s32 func_808003C4_ch2dbaddy(Actor *arg0)
{
    f32 sp1C[3];

    ml_vec3s_to_vec3f(sp1C, _sucoaster_entrypoint_3(arg0)->pos);
    return func_800EFC7C(arg0->position, sp1C) < 10000.0f;
}

s32 func_8080041C_ch2dbaddy(Actor *arg0)
{
    if (arg0->unk64_29)
    {
        return _subaddiejoy_entrypoint_6(arg0, 0) == 1;
    }
    return _sucoaster_entrypoint_13(arg0) == 1;
}

s32 func_80800468_ch2dbaddy(Actor *arg0)
{
    if (arg0->unk64_29)
    {
        return _subaddiejoy_entrypoint_6(arg0, 0) == 1;
    }
    return 0;
}

void func_808004A8_ch2dbaddy(Actor *arg0)
{
    switch (arg0->unk70_10)
    {
        case 0x15:
            _sucoaster_entrypoint_10(arg0, 3);
            break;
        case 0x13:
            func_80800700_ch2dbaddy(arg0, 0x14);
            break;
    }
}

void func_808004F4_ch2dbaddy(Actor *arg0)
{
    s32 next;

    if (arg0->unk70_10 == 2 || arg0->unk70_10 == 3 || arg0->unk70_10 == 8)
    {
        next = _subaddieDll_entrypoint_3(arg0) ? 0x15 : 0xE;
        _sucoaster_entrypoint_6(arg0, 200.0f, next);
        _sucoaster_entrypoint_10(arg0, next);
    }
}

void func_8010297C(Actor *, f32, f32, f32);
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/2dbaddy/func_80800564_ch2dbaddy.s")
#else
// NONMATCHING: case 4 branch-likely vs beq+nop+b, jtbl labels
s32 func_80800564_ch2dbaddy(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg2) {
    case 0:
        if (arg0->unk70_10 == 0x13) {
            return 0;
        }
        switch (arg1) {
        case 2:
        case 3:
            func_80800700_ch2dbaddy(arg0, 0x15);
            return 0;
        case 4:
            func_80800700_ch2dbaddy(arg0, 0x15);
            return 0;
        case 5:
        case 8:
        case 9:
        case 0x12:
            return 1;
        case 7:
            _sucoaster_entrypoint_10(arg0, 8);
            return 0;
        case 6:
        case 0xA:
        case 0xB:
        case 0xC:
        case 0xD:
        case 0xE:
        case 0xF:
        case 0x10:
        case 0x11:
        default:
            break;
        }
        break;
    case 2:
    case 7:
        func_80800700_ch2dbaddy(arg0, 0x15);
        return 0;
    case 3:
        arg0->unk6C_0 = func_800D9058(2.0f);
        func_8010297C(arg0, arg0->unk54, 70.0f, 120.0f);
        if (arg0->unk70_10 == 8) {
            func_80800700_ch2dbaddy(arg0, 0x15);
        }
        return 0;
    case 4:
        if (arg0->unk70_10 != 0x13) {
            return 1;
        }
        return 0;
    case 1:
    case 6:
        return 1;
    case 5:
        func_80800700_ch2dbaddy(arg0, 0xC);
        return 0;
    case 8:
        if (arg1 == 0x11) {
            func_801020DC(arg0, 0);
        }
        return 1;
    case 9:
        if (arg0->unk64_29) {
            _sucoaster_entrypoint_10(arg0, 2);
            return 0;
        }
        return 1;
    default:
        return 0;
    }
}
#endif

void func_80800700_ch2dbaddy(Actor *arg0, s32 arg1)
{
    Ch2dBaddyNode *node = _sucoaster_entrypoint_3(arg0);

    switch (arg1)
    {
        case 0xC:
            actor_disableCollision(arg0);
            _sucoaster_entrypoint_10(arg0, arg1);
            break;
        case 0x15:
            _sucoaster_entrypoint_10(arg0, arg1);
            _sucoaster_entrypoint_6(arg0, 200.0f);
            break;
        case 0x13:
            _sucoaster_entrypoint_10(arg0, arg1);
            actor_disableCollision(arg0);
            if (!arg0->unk64_29)
            {
                func_80800850_ch2dbaddy(arg0);
                func_801032B0(arg0, node->unk6, 0);
            }
            arg0->unk64_16 = 0;
            break;
        case 0x14:
            _sucoaster_entrypoint_10(arg0, arg1);
            arg0->unk64_16 = 1;
            arg0->unk64_20 = 0;
            actor_disableCollision(arg0);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80800AE4_ch2dbaddy);
            break;
    }
}

void func_80800820_ch2dbaddy(Actor *arg0)
{
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_80800AF4_ch2dbaddy, 0.1f);
}

void func_80800850_ch2dbaddy(Actor *arg0)
{
    Ch2dBaddyNode *node = _sucoaster_entrypoint_3(arg0);

    node->unk6 = D_80800B00_ch2dbaddy[rand_iBounded(0, 3)];
}
