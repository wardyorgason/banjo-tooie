#include "common.h"
#include "ca/pod.h"

extern ActorData D_80801A5C_chnicecavemen;
ActorData* chnicecavemen_entrypoint_0()
{
    return &D_80801A5C_chnicecavemen;
}
extern ActorData D_80801AA4_chnicecavemen;
ActorData* chnicecavemen_entrypoint_1()
{
    return &D_80801AA4_chnicecavemen;
}
extern ActorData D_80801AEC_chnicecavemen;
ActorData* chnicecavemen_entrypoint_2()
{
    return &D_80801AEC_chnicecavemen;
}
extern ActorData D_80801B34_chnicecavemen;
ActorData* chnicecavemen_entrypoint_3()
{
    return &D_80801B34_chnicecavemen;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nicecavemen/func_80800030_chnicecavemen.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nicecavemen/func_80800128_chnicecavemen.s")

void func_808003B8_chnicecavemen(Actor* arg0) 
{
    _suexpression_entrypoint_8(arg0, 1);
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nicecavemen/func_808003D8_chnicecavemen.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nicecavemen/func_80800624_chnicecavemen.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nicecavemen/func_8080077C_chnicecavemen.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nicecavemen/func_80800AB8_chnicecavemen.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nicecavemen/func_80800BF8_chnicecavemen.s")

s32 func_80800BF8_chnicecavemen(Actor *arg0);
void func_80102424(Actor *, s32);
s32 _subaddiedialog_entrypoint_11(Unk80132ED0*, u32, u32, f32*, u32);

s32 func_80800C6C_chnicecavemen(Actor *arg0) {
    if (func_80800BF8_chnicecavemen(arg0)) {
        func_80102424(arg0, 4);
        _subaddiedialog_entrypoint_11(arg0->unk0, 0x17D8, 0xE, arg0->position, 0xA2);
        return 1;
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nicecavemen/func_80800CC8_chnicecavemen.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nicecavemen/func_80801178_chnicecavemen.s")

void* actor_getAdditionalMem(Actor*, u32);
s32 flag_getValue(s32);
s32 _glcutDll_entrypoint_20();
void _subaddiepalette_entrypoint_0(Actor*, void*, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nicecavemen/func_80801200_chnicecavemen.s")
#else
// NONMATCHING: branch-likely vs plain branch and li order differ
void func_80801200_chnicecavemen(Actor *arg0) {
    void *p;
    s32 v;

    p = actor_getAdditionalMem(arg0, 0);
    if (flag_getValue(arg0->actorData[4]) == 0 && _glcutDll_entrypoint_20() == 0) {
        v = 0x7E6;
    } else {
        v = 0x7E7;
    }
    _subaddiepalette_entrypoint_0(arg0, (u8 *)p + 0x14, (u16)v);
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nicecavemen/func_8080126C_chnicecavemen.s")

s32 _subaddiedialog_entrypoint_8(Actor *, f32 *, s32, s32, s32);
s32 _subaddiedialog_entrypoint_9(Actor *, s32, s32, s32);
s32 _gcdialogcamera_entrypoint_0(s32, s32);
void func_80801464_chnicecavemen(Actor *, s32, s32);

s32 func_8080134C_chnicecavemen(Actor *arg0, u8 *arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 ret;

    arg1[0xE] = arg4;
    ret = _subaddiedialog_entrypoint_8(arg0, arg0->position, (s32)arg1, arg2, arg3);
    if (ret == 0) {
        return 0;
    }
    if (_subaddiedialog_entrypoint_9(arg0, ret, arg2, arg3) != 3) {
        func_80801464_chnicecavemen(arg0, 2, 0);
    }
    return 1;
}

s32 _gcdialogcamera_entrypoint_0(s32, s32);
void func_80801464_chnicecavemen(Actor *, s32, s32);

s32 func_808013D0_chnicecavemen(Actor *arg0, s32 arg1, s32 arg2) {
    if (_gcdialogcamera_entrypoint_0(arg1, arg2)) {
        if (arg0->actorData[0] != 2) {
            func_80801464_chnicecavemen(arg0, 2, 1);
        }
        return 2;
    }
    return 1;
}

void func_80801428_chnicecavemen(Actor *arg0) {
    if (arg0->actorData[0]) {
        _capod_entrypoint_3(0);
        arg0->actorData[0] = 0;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nicecavemen/func_80801464_chnicecavemen.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nicecavemen/func_80801508_chnicecavemen.s")

s32 character_getActiveIndex(void);
s32 character_includedInTransformMask(s32, s32);
s32 func_8010CB84(f32 *, u32);
s32 func_800F640C(s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nicecavemen/func_80801580_chnicecavemen.s")
#else
// NONMATCHING: register choice (a0 vs t6/t7) and instruction order only
s32 func_80801580_chnicecavemen(Actor *arg0) {
    s32 idx;
    s32 ret;

    idx = character_getActiveIndex();
    if (character_includedInTransformMask(idx, 0x201) == 0) {
        return 0;
    }
    if (func_8010CB84(arg0->position, 0x12C) == 0) {
        return 0;
    }
    ret = func_800F640C(idx, 0x3CA) > 0;
    if (!ret) {
        ret = func_800F640C(idx, 0x3CB) > 0;
    }
    return ret;
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nicecavemen/func_80801604_chnicecavemen.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nicecavemen/func_808016E8_chnicecavemen.s")
