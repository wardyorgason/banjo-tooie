#include "common.h"

typedef struct {
    u8 pad0[0x12];
    u16 unk12 : 15;
    u16 unk12_0 : 1;
} Unk8080003C_gcdialogcamera;

Actor *func_80106790();
s32 _ncpoddialog_entrypoint_11(s32, s32, s32);
s32 _capod_entrypoint_2(s32, s32, s32);
void _capod_entrypoint_8(s32);
void _capod_entrypoint_9(s32, f32 *);
void _capod_entrypoint_10(s32, f32 *);
void _capod_entrypoint_11(s32, f32 *);
s32 func_8010114C(s32, s32, s32);
u32 character_getActiveIndex(void);
void func_8080015C_gcdialogcamera(s32);
void gcdialogcamera_entrypoint_7(s32, f32 *);
s32 _capod_entrypoint_4(void);
s32 _capod_entrypoint_0(s32, s32, s32);
void _capod_entrypoint_3(s32);
void _capod_entrypoint_5(s32);
void _capod_entrypoint_7(s32, s32);
void func_800F5DC8(s32, f32 *);
s32 character_getTransformBit(s32);
s32 func_800F7058(s32);
s32 func_800F5D18(s32);
s32 func_800F6720(s32);
s32 func_800F67EC(s32);
f32 func_800F5C44(s32);
extern f32 D_808007C0_gcdialogcamera[][4];

typedef struct {
    u8 pad0[0x167];
    u8 unk167;
    s32 unk168;
    s32 unk16C;
} Unk80800100_gcdialogcamera;

void func_80800000_gcdialogcamera(s32 arg0, s32 *arg1, s32 *arg2)
{
    s32 a;
    s32 b;

    if (arg0 < 50)
    {
        a = arg0;
        b = 0;
    }
    else if (arg0 >= 100)
    {
        a = arg0 - 100;
        b = 1;
    }
    else
    {
        a = arg0 - 50;
        b = 50;
    }
    *arg2 = b;
    *arg1 = a;
}

s32 func_8080003C_gcdialogcamera(Unk8080003C_gcdialogcamera *arg0, s32 arg1)
{
    return (arg1 == -1) ? 0 : (arg1 == arg0->unk12);
}

s32 gcdialogcamera_entrypoint_0(s32 arg0, s32 arg1)
{
    return 1 - _ncpoddialog_entrypoint_11(arg0, arg1, 0);
}

s32 gcdialogcamera_entrypoint_1(s32 arg0, s32 arg1, s32 arg2)
{
    s32 sp1C;
    s32 sp18;

    func_80800000_gcdialogcamera(arg1, &sp1C, &sp18);
    if (arg0 == 0x58)
    {
        if (_ncpoddialog_entrypoint_11(sp1C, sp18, 0))
        {
            _capod_entrypoint_3(0);
            return 4;
        }
        return 3;
    }
    return 0;
}

void gcdialogcamera_entrypoint_2(Unk80800100_gcdialogcamera *arg0)
{
    s32 v = _capod_entrypoint_4();

    if (v != -1 && v != 1)
    {
        if (v == 6)
        {
            _capod_entrypoint_7(0, 100);
        }
        else
        {
            _capod_entrypoint_0(0x57, 0x10000, arg0->unk168);
        }
    }
}

void func_8080015C_gcdialogcamera(s32 arg0)
{
    Actor *actor;
    f32 temp;
    f32 sp18[4];

    actor = func_80106790(arg0);
    temp = (u32)*(u16 *)((u8 *)actor + 0x68) * actor->scale;
    sp18[0] = temp;
    sp18[1] = temp;
    sp18[2] = temp;
    sp18[3] = temp * 0.5f;
    _capod_entrypoint_9(0, sp18);
}

void gcdialogcamera_entrypoint_3(f32 *arg0, f32 arg1)
{
    f32 sp18[4];

    sp18[0] = arg0[0] * arg1;
    sp18[1] = arg0[1] * arg1;
    sp18[2] = arg0[2] * arg1;
    sp18[3] = arg0[3] * arg1;
    _capod_entrypoint_9(0, sp18);
}

void gcdialogcamera_entrypoint_4(f32 *arg0)
{
    _capod_entrypoint_10(0, arg0);
}

void gcdialogcamera_entrypoint_5(f32 *arg0)
{
    _capod_entrypoint_11(0, arg0);
}

void func_8080026C_gcdialogcamera(s32 arg0)
{
    if (func_8010114C(arg0, 0x52, 0) <= 0)
    {
        func_8080015C_gcdialogcamera(arg0);
    }
}

void func_808002A4_gcdialogcamera(void)
{
    Actor *actor = func_80106790();

    _capod_entrypoint_10(0, actor->position);
    _capod_entrypoint_11(0, actor->rotation);
}

void gcdialogcamera_entrypoint_6(s32 arg0)
{
    func_808002A4_gcdialogcamera();
    func_8080026C_gcdialogcamera(arg0);
}
void func_8080030C_gcdialogcamera(void)
{
    f32 sp2C[3];
    f32 sp20[3];
    s32 idx;

    idx = character_getActiveIndex();
    character_getCoords(idx, sp2C);
    func_800F5DC8(idx, sp20);
    _capod_entrypoint_10(1, sp2C);
    _capod_entrypoint_11(1, sp20);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/dialog/camera/gcdialogcamera_entrypoint_7.s")
#else
// NONMATCHING: index assigned to v1 then moved to a1 instead of `li a1` in the delay slot; arg1 re-loaded from its home slot 44(sp) after each call in the original; sp1C at 36(sp) vs 28(sp), f2 vs f4; branch-likely vs plain
void gcdialogcamera_entrypoint_7(s32 arg0, f32 *arg1)
{
    f32 sp1C;
    s32 idx;
    s32 i;
    s32 v;
    f32 *tbl;

    sp1C = 1.0f;
    idx = character_getTransformBit(arg0);
    switch (idx) {
    case 1:
        if (func_800F7058(arg0) != 0) {
            i = 0x10;
            break;
        }
        /* fall through */
    case 0x200:
        v = func_800F5D18(arg0);
        if (v == 1) {
            i = 7;
        } else if (v == 2) {
            i = 8;
        } else if (v == 0) {
            if (func_800F6720(arg0) != 0) {
                i = 0xC;
            } else {
                i = 1;
            }
        } else {
            i = 0;
        }
        break;
    case 2:
        i = 0x12;
        sp1C = func_800F5C44(arg0);
        break;
    case 0x20:
        i = 0xA;
        break;
    case 0x40:
        i = 9;
        break;
    case 0x80:
        i = 2;
        break;
    case 0x100:
        i = 0xB;
        break;
    case 0x400:
        if (func_800F67EC(arg0) != 0) {
            i = 0x11;
        } else {
            i = 5;
        }
        break;
    case 0x800:
        i = 0xE;
        break;
    case 0x1000:
        i = 6;
        break;
    case 0x2000:
        i = 0x13;
        break;
    case 0x4000:
        i = 4;
        break;
    case 0x8000:
        i = 3;
        break;
    case 0x10000:
        i = 0xF;
        break;
    case 0x20000:
        i = 0xD;
        break;
    case 0x40000:
        i = 0x14;
        break;
    default:
        i = 0;
        break;
    }
    tbl = D_808007C0_gcdialogcamera[i];
    arg1[0] = tbl[0] * sp1C;
    arg1[1] = tbl[1] * sp1C;
    arg1[2] = tbl[2] * sp1C;
    arg1[3] = tbl[3] * sp1C;
}
#endif

void func_808005C0_gcdialogcamera(void)
{
    f32 sp20[4];

    gcdialogcamera_entrypoint_7(character_getActiveIndex(), sp20);
    _capod_entrypoint_9(1, sp20);
}

void gcdialogcamera_entrypoint_8()
{
    func_8080030C_gcdialogcamera();
    func_808005C0_gcdialogcamera();
}

s32 func_80800620_gcdialogcamera(s32 arg0)
{
    if (_capod_entrypoint_2(0, 6, arg0))
    {
        _capod_entrypoint_8(1);
        return 1;
    }
    return 0;
}

void gcdialogcamera_entrypoint_9(s32 arg0, s32 arg1, s32 arg2)
{
    gcdialogcamera_entrypoint_6(arg0);
    gcdialogcamera_entrypoint_8();
    if (arg1 == 7)
    {
        _capod_entrypoint_5(0x200);
    }
    _capod_entrypoint_7(arg1, arg2);
}

void gcdialogcamera_entrypoint_10(Unk80800100_gcdialogcamera *arg0, s32 arg1, s32 arg2)
{
    s32 sp24;
    s32 sp20;

    func_80800000_gcdialogcamera(arg1, &sp24, &sp20);
    if (arg0->unk167 == 0)
    {
        return;
    }
    if (func_8080003C_gcdialogcamera((Unk8080003C_gcdialogcamera *)arg0->unk168, arg0->unk16C))
    {
        switch (_capod_entrypoint_4())
        {
            case -1:
                func_80800620_gcdialogcamera(arg2);
            case 6:
                gcdialogcamera_entrypoint_9(arg0->unk168, sp24, sp20);
                break;
            default:
                switch (_capod_entrypoint_0(0x57, (sp20 << 16) | sp24, arg0->unk168))
                {
                    case 0:
                    case 1:
                        break;
                    case 2:
                        gcdialogcamera_entrypoint_9(arg0->unk168, sp24, sp20);
                        break;
                }
                break;
        }
    }
    else if (_capod_entrypoint_4() == 6)
    {
        gcdialogcamera_entrypoint_9(arg0->unk168, sp24, sp20);
    }
}
