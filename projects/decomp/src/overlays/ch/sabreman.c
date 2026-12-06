#include "common.h"

typedef struct {
    u8 pad0[0x810];
    s32 unk810[2];
    s16 unk818;
    s16 unk81A[3];
    s16 unk820;
} SabremanMem;

void* actor_getAdditionalMem(Actor*, u32);
void _capod_entrypoint_3(u32);
void func_80102FDC(Actor*, f32);
s32 flag_getMultipleValue(s32, s32);
void actor_mark_delete(Actor*);
void func_8010D600(f32*);
f32 func_80102D78(Actor*, f32*);
void func_80102BF8(Actor*, f32, f32, f32);
s32 _subaddieskeleton_entrypoint_0(Actor*, s32, f32*);
void _sudeflect_entrypoint_0(f32*, f32, f32, s32);
s32 func_80101808(Actor* arg0, s32(*arg1)(Actor*));
s32 func_801017D0(Actor*);
s32 _subaddielink_entrypoint_4(s32*);
void func_8010A764(s32, void*);
void func_80101870(Actor* arg0, void* arg1);
void func_800DF744(s32, s32);
void func_80801218_chsabreman(Actor*);
s32 func_80101DDC(Actor*);
void func_80103110(Actor*, u32);
s32 _gcdialogcamera_entrypoint_0(s32, s32);
void _chbaddiesetup_entrypoint_6(s32 (*)(), Actor*, s32, s32, s32, s32, s32);
s32 _subaddietaxi_entrypoint_16();
void func_8010A800(Actor*, s32);
void func_80801724_chsabreman(Actor*, s32, s32);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
s32 func_800BEF00(f32[3], f32[3], f32[3], s32);
void _capod_entrypoint_2(Unk80132ED0 *, u32, s32);
void _capod_entrypoint_6(Unk80132ED0 *, s32, s32);
void _capod_entrypoint_7(s32, s32);
void _capod_entrypoint_8(s32);
void _gcdialogcamera_entrypoint_3(f32*, f32);
void _gcdialogcamera_entrypoint_4(f32*);
void _gcdialogcamera_entrypoint_5(f32*);
void _gcdialogcamera_entrypoint_8(void);
s32 map_getCurrent(void);
s16 *_gccubesearch_entrypoint_15(s32, s32, f32*);
void ml_vec3s_to_vec3f(f32 dst[3], s16 src[3]);
s32 func_800CBC3C(f32*);
s32 func_800C05B8(s32, s32, f32*, Unk80132ED0*, s32, s32, s32);
extern f32 D_80801BE8_chsabreman[];
void ml_vec3s_copy(s16 dst[3], s16 src[3]);
s32 actor_disableCollision(Actor*);
s32 func_800CB3E0(s32);
void _subaddietaxi_entrypoint_0(Actor*, s32, f32*, s32);
void _subaddietaxi_entrypoint_10(Actor*, s32, s32);
void func_808011F8_chsabreman();
s32 func_80800030_chsabreman(Actor*);
s32 func_801022E4(Actor*);
s32 func_80102320(Actor*, f32, f32);
void _subaddiefade_entrypoint_9(Actor*, s32*);
void _subaddiefade_entrypoint_11(Actor*, s32*);
void _chlifeforcespell_entrypoint_2(Actor*, Unk80132ED0*, s32*);
void _subaddiepalette_entrypoint_3(Actor*, void*, s32);
s32 func_801015D0(Actor*);
f32 func_80101F24(Actor *);
void func_8010A85C(Actor*, s32);
s32 _glcutDll_entrypoint_20();
void func_801088A8(Actor*, s32, s32, s32);
s32 actor_enableCollision(Actor*);
void func_80108B04(Actor*, u32);
void _subaddielink_entrypoint_0(s32*);
void _subaddiepalette_entrypoint_0(Actor*, void*, s32);
f32 func_8080112C_chsabreman(Actor*);

typedef struct {
    u32 a[3];
} U3;
extern U3 D_80801E18_chsabreman;
extern U3 D_80801E24_chsabreman;
extern u32 D_80801E30_chsabreman[];
extern u32 D_80801E40_chsabreman[];
extern s32 D_80801E50_chsabreman[];
extern s32 D_80801E60_chsabreman[];
extern u32 D_80801E8C_chsabreman[];
extern u32 D_80801E9C_chsabreman[];
extern u32 D_80801EC4_chsabreman[];
extern s32 D_80801ED4_chsabreman[];
extern u32 D_80801EFC_chsabreman[];
extern u32 D_80801F08_chsabreman[];
extern u32 D_80801F14_chsabreman[];
extern u32 D_80801F2C_chsabreman[];
extern u32 D_80801F44_chsabreman[];
extern u32 D_80801F5C_chsabreman[];
extern u32 D_80801F6C_chsabreman[];
extern s16 D_80801F78_chsabreman[];
extern s16 D_80801F88_chsabreman[];
extern s16 D_80801F98_chsabreman[];
void _subaddieaudioquick_entrypoint_2(Actor*, f32[3], s32*);
s32 _subaddieaudioquick_entrypoint_3(Actor*, f32*, u32*, f32);
s32 _subaddieaudioquick_entrypoint_4(Actor*, f32*, u32*, u32*);
s32 func_80101E14(Actor*, f32);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
s32 func_800BBCB8(f32[3], f32[3], f32, s32, s32*);
s32 func_8001210C(s32);
u8 func_800C4350(u8, f32*, s16*);
void ml_translateAngleDist(f32*, f32, f32);
s32 _subaddieskeleton_entrypoint_2(Unk80132ED0*, s32, f32*);

extern ActorData D_80801BE0_chsabreman;
ActorData* chsabreman_entrypoint_0()
{
    return &D_80801BE0_chsabreman;
}
extern ActorData D_80801D30_chsabreman;
ActorData* chsabreman_entrypoint_1()
{
    return &D_80801D30_chsabreman;
}
extern ActorData D_80801D78_chsabreman;
ActorData* chsabreman_entrypoint_2()
{
    return &D_80801D78_chsabreman;
}
extern ActorData D_80801DC0_chsabreman;
ActorData* chsabreman_entrypoint_3()
{
    return &D_80801DC0_chsabreman;
}
s32 func_80800030_chsabreman(Actor *arg0)
{
    SabremanMem *mem;

    mem = (SabremanMem *)actor_getAdditionalMem(arg0, 0);
    func_80102FDC(arg0, 0.45f);
    func_801088A8(arg0, 0x10002000, 0, 0);
    _subaddielink_entrypoint_0(mem->unk810);
    if (_glcutDll_entrypoint_20())
    {
        _subaddiepalette_entrypoint_0(arg0, actor_getAdditionalMem(arg0, 0), 0x7F1);
        func_80102424(arg0, 0x19);
        arg0->position[1] = func_8080112C_chsabreman(arg0);
        return 1;
    }
    switch (flag_getMultipleValue(0x1CA, 2))
    {
    case 0:
        func_8010A85C(arg0, 2);
        _subaddiepalette_entrypoint_0(arg0, actor_getAdditionalMem(arg0, 0), 0x7F0);
        func_80108B04(arg0, 0);
        func_808011F8_chsabreman(arg0, 1);
        actor_disableCollision(arg0);
        arg0->unk74_20 = 0;
        break;
    case 1:
        _subaddiepalette_entrypoint_0(arg0, actor_getAdditionalMem(arg0, 0), 0x7F0);
        if (func_800CB3E0(0xB) == 1)
        {
            func_80108B04(arg0, 0);
        }
        func_808011F8_chsabreman(arg0, 5);
        actor_enableCollision(arg0);
        arg0->position[1] = func_8080112C_chsabreman(arg0);
        break;
    case 2:
        _subaddiepalette_entrypoint_0(arg0, actor_getAdditionalMem(arg0, 0), 0x7F1);
        func_808011F8_chsabreman(arg0, 0xA);
        actor_enableCollision(arg0);
        arg0->position[1] = func_8080112C_chsabreman(arg0);
        break;
    case 3:
        actor_mark_delete(arg0);
        return 0;
    }
    return 1;
}

extern u8 D_80801E16_chsabreman;
extern s32 D_80801E08_chsabreman[];
extern s32 D_80801BF8_chsabreman[];
extern s32 D_80801C20_chsabreman[];
s32 timer_reachedZero(f32*);
s32 timer_reachedZero_dupe(f32*);
s32 event_sendToActorsOfType(s32, s32, s32);
void flag_setMultipleValue(s32, s32, s32);
s32 _subaddiedialog_entrypoint_8(Actor*, f32*, s32*, s32*, s32);
s32 _subaddiedialog_entrypoint_11(Unk80132ED0*, u32, u32, f32*, u32);
void _subaddieDll_entrypoint_4(Actor*, u32);
void func_800F82D4(s32, s32);
s32 func_800F6CC8(u32);
s32 _subaddietaxi_entrypoint_1(Actor*, s32);
s32 _subaddietaxi_entrypoint_5(Actor*, s32);
void _subaddietaxi_entrypoint_9(Actor*, s32);
s32 _subaddietaxi_entrypoint_11(Actor*, s32);
s32 _subaddietaxi_entrypoint_12(Actor*, s32);
void _subaddietaxi_entrypoint_14(Actor*, s32);
s32 _subaddietaxi_entrypoint_15(Actor*, s32);
s32 func_80102CF4(Actor*, f32);
s32 func_8010B990(Actor*, s32);
f32 ml_vec3f_distance_sq(f32[3], f32[3]);
s32 func_800C0638();
s32 func_8010CAC0(f32*, u32);
s32 rand_iBounded(s32, s32);
f32 rand_fBounded(f32, f32);
void _subaddiepalette_entrypoint_1(Actor*, void*);
void _subaddiepalette_entrypoint_2(Actor*, void*, s32, f32);
void func_808017D8_chsabreman(Actor*, s32, s32);
void func_808011AC_chsabreman(Actor*);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/sabreman/func_80800218_chsabreman.s")
#else
// NONMATCHING: stack frame 0x70 vs 0x68 (local slot offsets), jump table / rodata labels
void func_80800218_chsabreman(Actor *arg0)
{
    SabremanMem *mem;
    s32 sp60;
    s32 sp5C;
    s32 sp58;
    s32 a3;
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];
    f32 *p;

    mem = (SabremanMem *)actor_getAdditionalMem(arg0, 0);
    sp60 = 2;
    sp5C = 8;
    switch (arg0->unk70_10)
    {
    case 2:
        if (timer_reachedZero((f32 *)((u8 *)arg0 + 0x58)))
        {
            func_808011F8_chsabreman(arg0, 3);
            event_sendToActorsOfType(0x1FE, 0xA, 0);
            func_8010A85C(arg0, 1);
            arg0->unk74_20 = 1;
        }
        break;
    case 3:
        if (func_80101DDC(arg0))
        {
            func_808011F8_chsabreman(arg0, 4);
        }
        break;
    case 4:
        if (func_80101DDC(arg0))
        {
            func_80801724_chsabreman(arg0, 3, 1);
            actor_enableCollision(arg0);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x1271, 0xE, arg0->position, 0xAA);
            func_808011F8_chsabreman(arg0, 6);
            flag_setMultipleValue(0x1CA, 1, 2);
        }
        break;
    case 5:
        sp5C = 0;
        D_80801E16_chsabreman = 6;
        _subaddiedialog_entrypoint_8(arg0, arg0->position, D_80801E08_chsabreman, D_80801BF8_chsabreman, 5);
        break;
    case 7:
        if (func_80101DDC(arg0))
        {
            _subaddieDll_entrypoint_4(arg0, 0);
            if (*(s32 *)((u8 *)arg0 + 0x50) >= 3)
            {
                func_800F82D4(character_getActiveIndex(), 0);
                if (func_800F6CC8(character_getActiveIndex()) == 0)
                {
                    _subaddiepalette_entrypoint_2(arg0, actor_getAdditionalMem(arg0, 0), 0x7F1, 3.0f);
                    func_808011F8_chsabreman(arg0, 8);
                    func_808017D8_chsabreman(arg0, 1, 0x30);
                }
                else
                {
                    func_808011F8_chsabreman(arg0, 5);
                }
            }
            else
            {
                func_808011F8_chsabreman(arg0, 5);
            }
        }
        break;
    case 8:
        if (*(s16 *)((u8 *)actor_getAdditionalMem(arg0, 0) + 4) == 0)
        {
            func_808011F8_chsabreman(arg0, 9);
            arg0->unk64_20 = 0;
        }
        break;
    case 9:
        if (func_80101E14(arg0, 0.23f))
        {
            event_sendToActorsOfType(0x1FE, 0x48, 3);
            arg0->unk64_20 = 1;
        }
        if (func_80101DDC(arg0))
        {
            if (character_includedInTransformMask(character_getActiveIndex(), 0x400))
            {
                sp58 = 0x12D9;
            }
            else
            {
                sp58 = 0x1273;
            }
            func_808011F8_chsabreman(arg0, 0xB);
            flag_setMultipleValue(0x1CA, 2, 2);
            func_80801724_chsabreman(arg0, 2, 1);
            _subaddiedialog_entrypoint_11(arg0->unk0, sp58, 0xE, arg0->position, 0xAA);
        }
        break;
    case 10:
        func_808011AC_chsabreman(arg0);
        D_80801E16_chsabreman = 0xB;
        _subaddiedialog_entrypoint_8(arg0, arg0->position, D_80801E08_chsabreman, D_80801C20_chsabreman, 4);
        break;
    case 11:
        func_808011AC_chsabreman(arg0);
        break;
    case 13:
        sp60 = 0;
        break;
    case 14:
        sp60 = 0;
        func_808011AC_chsabreman(arg0);
        if (_subaddietaxi_entrypoint_1(arg0, 0xB))
        {
            func_808011F8_chsabreman(arg0, 0x11);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x1275, 0xE, arg0->position, 0xAA);
            flag_setMultipleValue(0x1CA, 3, 2);
        }
        break;
    case 15:
        if (_subaddietaxi_entrypoint_11(arg0, 0xB))
        {
            if (_subaddietaxi_entrypoint_5(arg0, 0xB))
            {
                _subaddietaxi_entrypoint_14(arg0, 0xB);
                func_808011F8_chsabreman(arg0, 0x12);
                actor_enableCollision(arg0);
            }
        }
        sp60 = _subaddietaxi_entrypoint_12(arg0, 0xB);
        break;
    case 16:
        func_808011AC_chsabreman(arg0);
        break;
    case 17:
        func_808011AC_chsabreman(arg0);
        break;
    case 18:
        if (_subaddietaxi_entrypoint_15(arg0, 0xB))
        {
            func_808011F8_chsabreman(arg0, 0xC);
        }
        break;
    case 19:
        ml_vec3s_to_vec3f(sp4C, mem->unk81A);
        arg0->unk54 = func_80102D78(arg0, sp4C);
        func_80102BF8(arg0, 0.1f, 4.0f, 150.0f);
        if (func_80102CF4(arg0, 8.0f))
        {
            func_808011F8_chsabreman(arg0, 0x14);
            *(f32 *)((u8 *)arg0 + 0x24) = 50.0f;
        }
        break;
    case 20:
        ml_vec3s_to_vec3f(sp40, mem->unk81A);
        arg0->unk54 = func_80102D78(arg0, sp40);
        func_80102BF8(arg0, 0.1f, 4.0f, 150.0f);
        func_8010B990(arg0, 0x1005);
        if (ml_vec3f_distance_sq(arg0->position, sp40) < 2500.0f)
        {
            func_808011F8_chsabreman(arg0, 0x15);
        }
        break;
    case 21:
        arg0->unk54 = (f32)mem->unk818;
        func_80102BF8(arg0, 0.1f, 4.0f, 150.0f);
        if (func_80102CF4(arg0, 8.0f))
        {
            func_808011F8_chsabreman(arg0, 0x16);
        }
        break;
    case 22:
        if (func_80101DDC(arg0))
        {
            func_808011F8_chsabreman(arg0, 0x17);
        }
        break;
    case 23:
        if (func_800C0638() == 0)
        {
            if (timer_reachedZero_dupe((f32 *)((u8 *)arg0 + 0x58)))
            {
                p = arg0->position;
                if (func_8010CAC0(p, 0x190))
                {
                    if (*(f32 *)((u8 *)arg0 + 0x58) <= 0.0f)
                    {
                        _subaddiedialog_entrypoint_11(arg0->unk0, rand_iBounded(0, 3) + 0x1293, 0, p, 0xAA);
                        func_808011F8_chsabreman(arg0, 0x18);
                        arg0->unk58 = rand_fBounded(8.0f, 12.0f);
                    }
                }
            }
        }
        break;
    case 1:
    case 6:
    case 12:
    case 24:
        break;
    }
    _subaddietaxi_entrypoint_9(arg0, 0xB);
    _subaddiepalette_entrypoint_1(arg0, actor_getAdditionalMem(arg0, 0));
    func_80801218_chsabreman(arg0);
    a3 = sp60 | sp5C;
    if (a3 != 0)
    {
        if (_subaddieskeleton_entrypoint_0(arg0, 1, sp34))
        {
            _sudeflect_entrypoint_0(sp34, 0, 90.0f, a3);
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/sabreman/func_808008C8_chsabreman.s")
#else
// NONMATCHING: jump table / rodata labels; bit 5 test of the word at 0x78 is andi+beqzl instead of sll 26+bgezl
void func_80800D30_chsabreman(Actor*, s32);
void func_80801010_chsabreman(Actor*, s32);
void func_808016E4_chsabreman(Actor*);
s32 func_8080167C_chsabreman(Actor*, s32, s32);
extern s32 _chsabreman_entrypoint_0[];
s32 _subaddietaxi_entrypoint_2(Actor*, s32);
s32 _subaddietaxi_entrypoint_13(Actor*, s32, s32*, s32);
void func_800FC660(s32);
void func_800F8300(s32, s32, f32*);
Actor* func_801084B0(s32, Actor**);
void _subaddielink_entrypoint_1(s32*, s32);
Unk80132ED0* _chlifeforcespell_entrypoint_1(Actor**, f32*, s32, f32, s32);
void func_800C01A8(s16, s32);
void collectable_spawnItem(u32, s32, f32*, u32, Unk80132ED0*);
void _subaddiepalette_entrypoint_4(Actor*, void*);

s32 func_808008C8_chsabreman(Actor *arg0, s32 arg1, s32 arg2)
{
    SabremanMem *mem;
    Actor *child;

    switch (arg1)
    {
    case 0x3E:
        if (flag_getMultipleValue(0x1CA, 2) == 2)
        {
            if (_subaddietaxi_entrypoint_2(arg0, 0xB))
            {
                func_808011F8_chsabreman(arg0, 0xD);
                return 1;
            }
        }
        break;
    case 0x40:
        if (flag_getMultipleValue(0x1CA, 2) == 1)
        {
            if (arg0->unk70_10 == 5)
            {
                func_800FC660(0xE);
                func_808011F8_chsabreman(arg0, 7);
                _subaddieDll_entrypoint_4(arg0, 1);
                *(s32 *)((u8 *)arg0 + 0x50) = *(s32 *)((u8 *)arg0 + 0x50) + 1;
                if (*(s32 *)((u8 *)arg0 + 0x50) == 3)
                {
                    func_800F8300(character_getActiveIndex(), 2, arg0->position);
                }
            }
        }
        break;
    case 0x3D:
        mem = (SabremanMem *)actor_getAdditionalMem(arg0, 0);
        switch (arg2)
        {
        case 0:
            child = func_801084B0(0x1FE, &arg0);
            _subaddielink_entrypoint_1(mem->unk810, child->unk0);
            func_80102FDC(child, arg0->scale);
            child->unk3C = arg0->unk0;
            break;
        case 1:
            arg0->unk3C = _chlifeforcespell_entrypoint_1(&arg0, arg0->position, 100, 4.0f, 0x12);
            func_808017D8_chsabreman(arg0, 0x1B, 0x30);
            break;
        }
        break;
    case 0x2E:
        switch (arg0->unk70_10)
        {
        case 6:
            func_808016E4_chsabreman(arg0);
            func_808011F8_chsabreman(arg0, 5);
            _subaddieDll_entrypoint_4(arg0, 0);
            break;
        case 0xB:
            func_808016E4_chsabreman(arg0);
            func_808011F8_chsabreman(arg0, 0xA);
            break;
        case 0x18:
            func_808011F8_chsabreman(arg0, 0x17);
            break;
        }
        if (*(s16 *)&arg2 == 0x1275)
        {
            func_800C01A8(100, 0);
            func_808017D8_chsabreman(arg0, 8, 0x2030);
            collectable_spawnItem(0x3F, 1, NULL, 1, NULL);
        }
        break;
    case 0xB:
        if (arg2 == 8)
        {
            func_808016E4_chsabreman(arg0);
            func_808011F8_chsabreman(arg0, 0x13);
            return 4;
        }
        return 3;
    case 0x44:
        func_80801010_chsabreman(arg0, arg2);
        break;
    case 0x4B:
        func_80108B04(arg0, 1);
        _subaddieDll_entrypoint_4(arg0, 1);
        func_808011F8_chsabreman(arg0, 2);
        arg0->unk58 = 14.0f;
        break;
    case 0x4C:
        arg0->unk3C = NULL;
        break;
    case 0x52:
        _gcdialogcamera_entrypoint_3(D_80801BE8_chsabreman, arg0->scale);
        break;
    case 0x1F:
        func_80800D30_chsabreman(arg0, arg2);
        break;
    case 0x57:
        return func_8080167C_chsabreman(arg0, arg2 & 0xFFFF, ((u32)arg2 & 0xFFFF0000) >> 16);
    case 0x95:
        *(s32 *)((u8 *)arg0 + 0x50) = 0;
        if (_glcutDll_entrypoint_20() || _subaddietaxi_entrypoint_13(arg0, 0xB, _chsabreman_entrypoint_0, 3))
        {
            func_80800030_chsabreman(arg0);
            break;
        }
        if (*(u32 *)((u8 *)arg0 + 0x78) & 0x20)
        {
            actor_mark_delete(arg0);
        }
        break;
    case 0x29:
        _subaddiepalette_entrypoint_4(arg0, actor_getAdditionalMem(arg0, 0));
        break;
    default:
        return 0;
    }
    return 1;
}
#endif

void func_80800CDC_chsabreman(Actor *arg0, void *arg1)
{
    s32 temp_v0;

    if (func_80101808(arg0, func_801017D0))
    {
        temp_v0 = _subaddielink_entrypoint_4(((SabremanMem *)actor_getAdditionalMem(arg0, 0))->unk810);
        if (temp_v0)
        {
            func_8010A764(temp_v0, arg1);
        }
    }
}

void func_80800D30_chsabreman(Actor *arg0, s32 arg1)
{
    s32 sp4C;
    s32 sp40[3];
    s32 sp34[3];
    s32 sp30;
    s32 sp2C;
    s32 sp28;

    sp4C = func_801022E4(arg0);
    if (arg0->unk3C)
    {
        _subaddiefade_entrypoint_9(arg0, sp34);
        _chlifeforcespell_entrypoint_2(arg0, arg0->unk3C, sp40);
        _subaddiefade_entrypoint_11(arg0, sp40);
        func_801015D0(arg0);
        _subaddiefade_entrypoint_11(arg0, sp34);
    }
    else
    {
        func_801015D0(arg0);
    }
    switch (sp4C)
    {
    case 0x2FB:
        sp30 = (func_80101F24(arg0) < 0.602f) ? 1 : 0;
        sp2C = func_80102320(arg0, 0.602f, 0.819f);
        func_800DF744(5, 1);
        func_800DF744(3, 0);
        func_800DF744(6, sp30 && arg0->unk64_20);
        func_800DF744(4, sp2C);
        break;
    case 0x2FA:
        sp28 = func_80102320(arg0, 0.33f, 0.93f);
        func_800DF744(5, sp28 == 0);
        func_800DF744(3, sp28);
        func_800DF744(6, 0);
        func_800DF744(4, 0);
        break;
    default:
        func_800DF744(5, 1);
        func_800DF744(3, 0);
        func_800DF744(6, 0);
        func_800DF744(4, 0);
        break;
    }
    _subaddiepalette_entrypoint_3(arg0, actor_getAdditionalMem(arg0, 0), arg1);
}

void func_80800F04_chsabreman(Actor *arg0, s32 *arg1, s32 arg2, s32 arg3)
{
    if (flag_getMultipleValue(0x1CA, 2) != 3)
    {
        _chbaddiesetup_entrypoint_6(_subaddietaxi_entrypoint_16, arg0, arg1[0], arg1[1], arg1[2], arg2, arg3);
    }
}

s32 func_80800F74_chsabreman(Actor *arg0, f32 *arg1, f32 *arg2)
{
    s16 *temp_v0;

    if (map_getCurrent() == 0x127)
    {
        temp_v0 = _gccubesearch_entrypoint_15(0x154, 0, arg1);
        if (temp_v0 != NULL)
        {
            ml_vec3s_to_vec3f(arg2, temp_v0);
            if (func_800CBC3C(arg2) == func_800CBC3C(arg1))
            {
                return 2;
            }
        }
    }
    func_800C05B8(0x1276, 1, NULL, NULL, 0, 0, 0);
    return 1;
}

void func_80801010_chsabreman(Actor *arg0, s32 arg1)
{
    SabremanMem *mem;
    f32 sp30[3];
    Prop *prop;

    mem = (SabremanMem *)actor_getAdditionalMem(arg0, 0);
    if (func_80800030_chsabreman(arg0))
    {
        switch (func_800CB3E0(arg1))
        {
        case 1:
            break;
        case 3:
            _subaddietaxi_entrypoint_10(arg0, arg1, 0xF);
            break;
        case 4:
            ml_vec3s_to_vec3f(sp30, _gccubesearch_entrypoint_15(0x154, 0, arg0->position));
            prop = (Prop *)_gccubesearch_entrypoint_15(0x347, 0, arg0->position);
            ml_vec3s_copy(mem->unk81A, prop->position);
            mem->unk818 = prop->FlagOrRotation;
            actor_disableCollision(arg0);
            _subaddietaxi_entrypoint_0(arg0, arg1, sp30, 0xE);
            break;
        case 6:
            func_808011F8_chsabreman(arg0, 0x10);
            actor_disableCollision(arg0);
            break;
        }
    }
}

f32 func_8080112C_chsabreman(Actor *arg0)
{
    f32 sp34[3];
    f32 sp28[3];
    f32 sp1C[3];

    ml_vec3f_copy(sp34, arg0->position);
    ml_vec3f_copy(sp28, arg0->position);
    sp34[1] += 100.0f;
    sp28[1] -= 400.0f;
    func_800BEF00(sp34, sp28, sp1C, arg0->unk14);
    return sp28[1];
}

void func_808011AC_chsabreman(Actor *arg0)
{
    f32 sp1C[3];

    func_8010D600(sp1C);
    arg0->unk54 = func_80102D78(arg0, sp1C);
    func_80102BF8(arg0, 0.1f, 4.0f, 150.0f);
}

void func_808011F8_chsabreman()
{
    func_80102424();
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/sabreman/func_80801218_chsabreman.s")
#else
// NONMATCHING: stack slot order of locals, jump table / rodata labels
void func_80801218_chsabreman(Actor *arg0)
{
    U3 sp5C;
    U3 sp2C;
    f32 sp50[3];
    f32 sp44[3];
    f32 sp38[3];

    switch (func_801022E4(arg0))
    {
    case 0x2F7:
        sp5C = D_80801E18_chsabreman;
        _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_80801E30_chsabreman, sp5C.a);
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80801E40_chsabreman, 0.2f);
        break;
    case 0x2F8:
        break;
    case 0x2F9:
        if (func_80101E14(arg0, 0.02f))
        {
            if (_subaddieskeleton_entrypoint_2(arg0->unk0, 5, sp50))
            {
                ml_vec3f_copy(sp44, sp50);
                ml_translateAngleDist(sp44, arg0->rotation[1], -50.0f);
                sp44[1] += 30.0f;
                func_800BABB8(0, sp50, sp44, 1.0f, D_80801E60_chsabreman);
            }
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801E50_chsabreman);
        }
        _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_80801E8C_chsabreman, D_80801E9C_chsabreman);
        break;
    case 0x2FA:
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80801EC4_chsabreman, 0.0f);
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80801E30_chsabreman, 0.75f);
        if (func_80101F24(arg0) < 0.7f)
        {
            if (func_8001210C(1))
            {
                if (_subaddieskeleton_entrypoint_2(arg0->unk0, 4, sp38))
                {
                    func_800BBCB8(sp38, NULL, 1.0f, 1, D_80801ED4_chsabreman);
                }
            }
        }
        break;
    case 0x2FB:
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80801EFC_chsabreman, 0.6f);
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80801F08_chsabreman, 0.8f);
        break;
    case 0x2FC:
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80801F14_chsabreman, 0.025f);
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80801F2C_chsabreman, 0.12f);
        _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_80801F44_chsabreman, D_80801F5C_chsabreman);
        break;
    case 0x2FD:
        sp2C = D_80801E24_chsabreman;
        _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_80801E30_chsabreman, sp2C.a);
        break;
    case 0x2FE:
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80801F6C_chsabreman, 0.8f);
        break;
    case 0x2FF:
        if (arg0->unk5F == 0)
        {
            arg0->unk5F = func_800C4350(0, arg0->position, D_80801F78_chsabreman);
        }
        if (arg0->unk5F != 0)
        {
            if (func_80101E14(arg0, 0.0f))
            {
                func_800C4350(arg0->unk5F, arg0->position, D_80801F88_chsabreman);
            }
            if (func_80101E14(arg0, 0.65f))
            {
                func_800C4350(arg0->unk5F, arg0->position, D_80801F98_chsabreman);
            }
        }
        break;
    }
}
#endif

void func_8080158C_chsabreman(Actor *arg0)
{
    func_80102FDC(arg0, 0.45f);
    if (flag_getMultipleValue(0x1CA, 2) != 3)
    {
        actor_mark_delete(arg0);
    }
}

void func_808015D4_chsabreman(Actor *arg0)
{
    f32 sp1C[3];

    if (_subaddieskeleton_entrypoint_0(arg0, 1, sp1C))
    {
        _sudeflect_entrypoint_0(arg0->position, 0, 100.0f, 0xA);
    }
    func_80801218_chsabreman(arg0);
}

void func_80801620_chsabreman(Actor *arg0, void *arg1)
{
    func_800DF744(5, 1);
    func_800DF744(3, 0);
    func_800DF744(6, 0);
    func_800DF744(4, 0);
    func_80101870(arg0, arg1);
}

s32 func_8080167C_chsabreman(Actor *arg0, s32 arg1, s32 arg2)
{
    SabremanMem *temp_v0;

    if (_gcdialogcamera_entrypoint_0(arg1, arg2))
    {
        temp_v0 = (SabremanMem *)actor_getAdditionalMem(arg0, 0);
        if ((temp_v0 != NULL) && (temp_v0->unk820 != 2))
        {
            func_80801724_chsabreman(arg0, 2, 1);
        }
        return 2;
    }
    return 1;
}

void func_808016E4_chsabreman(Actor *arg0)
{
    SabremanMem *temp_v0;

    temp_v0 = (SabremanMem *)actor_getAdditionalMem(arg0, 0);
    if (temp_v0->unk820 != 0)
    {
        _capod_entrypoint_3(0);
        temp_v0->unk820 = 0;
    }
}

void func_80801724_chsabreman(Actor *arg0, s32 arg1, s32 arg2)
{
    SabremanMem *mem;

    mem = (SabremanMem *)actor_getAdditionalMem(arg0, 0);
    switch (mem->unk820)
    {
    case 0:
        _capod_entrypoint_2(arg0->unk0, 0xE, 0);
    case 1:
        _capod_entrypoint_8(1);
        mem->unk820 = 2;
        _gcdialogcamera_entrypoint_3(D_80801BE8_chsabreman, arg0->scale);
        _gcdialogcamera_entrypoint_4(arg0->position);
        _gcdialogcamera_entrypoint_5(arg0->rotation);
        _gcdialogcamera_entrypoint_8();
    case 2:
        _capod_entrypoint_7(arg1, arg2);
        break;
    }
}

void func_808017D8_chsabreman(Actor *arg0, s32 arg1, s32 arg2)
{
    SabremanMem *mem;

    mem = (SabremanMem *)actor_getAdditionalMem(arg0, 0);
    switch (mem->unk820)
    {
    case 0:
        _capod_entrypoint_2(arg0->unk0, 0xE, arg2);
    case 2:
        mem->unk820 = 1;
    case 1:
        _capod_entrypoint_6(arg0->unk0, arg1, arg2);
        break;
    }
}

void func_80801864_chsabreman(Actor *arg0)
{
    if (flag_getMultipleValue(0x1CA, 2) > 0)
    {
        func_80102424(arg0, 3);
        func_80103110(arg0, 0);
    }
    if (flag_getMultipleValue(0x1CA, 2) >= 2)
    {
        arg0->unk64_20 = 1;
    }
    func_8010A800(arg0, 2);
}

void func_808018DC_chsabreman(Actor *arg0)
{
    switch (arg0->unk70_10)
    {
    case 2:
        if (func_80101DDC(arg0))
        {
            func_80102424(arg0, 3);
            func_80103110(arg0, 0);
        }
        break;
    case 3:
        break;
    }
}

void func_8080193C_chsabreman(Actor *arg0, void *arg1)
{
    func_800DF744(3, (arg0->unk64_20) ? 0 : 1);
    func_800DF744(4, 1);
    func_800DF744(5, 1);
    func_80101870(arg0, arg1);
}

s32 func_808019A4_chsabreman(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
    case 0xA:
        func_80102424(arg0, 2);
        break;
    case 0x48:
        arg0->unk64_20 = 1;
        break;
    default:
        return 0;
    }
    return 1;
}
