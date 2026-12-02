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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/dialog/camera/gcdialogcamera_entrypoint_1.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/dialog/camera/gcdialogcamera_entrypoint_2.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/dialog/camera/func_8080015C_gcdialogcamera.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/dialog/camera/gcdialogcamera_entrypoint_3.s")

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
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/dialog/camera/func_8080030C_gcdialogcamera.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/dialog/camera/gcdialogcamera_entrypoint_7.s")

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/dialog/camera/gcdialogcamera_entrypoint_9.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/dialog/camera/gcdialogcamera_entrypoint_10.s")
