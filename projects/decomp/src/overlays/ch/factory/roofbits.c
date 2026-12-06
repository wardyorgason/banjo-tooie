#include "ch/factory/roofbits.h"
#include "core2/1EC8070.h"
#include "core2/1EB5E70.h"
#include "core2/1EDAEA0.h"
#include "core2/1ED8C80.h"
#include "ch/switch.h"
#include "ch/doormake.h"
#include "gl/cutDll.h"
#include "core2/1EE1510.h"
#include "su/baddiefind.h"
#include "core2/1E93440.h"

s32 func_8080015C_chfactoryroofbits(s32);
extern s32 _chdoor_entrypoint_1(Actor*, s32, s32);
extern void _capod_entrypoint_13(Unk80132ED0*, Unk80132ED0*, u32, u32);
extern f32 func_80103EF4(Actor*);
extern s32 _chdoormake_entrypoint_3(Actor*, f32, f32, f32, s32, s32);
extern void _chdoormake_entrypoint_9(Actor*, s32, s32, s32);
extern void _chdoormake_entrypoint_10(Actor*, s32, s32);

void func_80800000_chfactoryroofbits(Actor* arg0)
{
    ml_vec3f_assign_value((f32*)((u8*)arg0 + 4), -1124.0f, 9002.0f, 1596.0f);
}

void func_808000D4_chfactoryroofbits(Actor* arg0);

s32 func_8080003C_chfactoryroofbits(Actor* arg0, s32 arg1, s32 arg2)
{
    f32 sp1C[3];

    if (arg1 == 0x40)
    {
        ml_vec3f_copy(sp1C, arg0->position);
        ml_translateAngleDist(sp1C, *(f32*)((u8*)arg0 + 0x48), -150.0f);
        sp1C[1] -= 50.0f;
        _chexploder_entrypoint_3(arg0, sp1C, 0xC);
        return 1;
    }
    if (arg1 == 0x90)
    {
        func_808000D4_chfactoryroofbits(arg0);
        return 1;
    }
    return 0;
}

extern void* func_80101080(void);
extern Actor* func_80106790(Unk80132ED0*);
extern void _chexploder_entrypoint_6(Actor*, f32, f32);
extern s32 func_800BABB8(s32, f32*, f32*, f32, s32*);
extern void _subaddieaudioquick_entrypoint_2(Actor*, f32[3], s32*);
extern s32 D_80800920_chfactoryroofbits[];
extern s32 D_80800968_chfactoryroofbits;
void func_808000D4_chfactoryroofbits(Actor* arg0)
{
    Actor* a;

    a = func_80106790(func_80101080());
    _chexploder_entrypoint_6(a, 600.0f, 800.0f);
    flag_setValueTrue(0x196);
    func_800BABB8(0, arg0->position, arg0->position, arg0->scale, D_80800920_chfactoryroofbits);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80800968_chfactoryroofbits);
}

extern ActorData D_80800974_chfactoryroofbits;
ActorData* chfactoryroofbits_entrypoint_0()
{
    return &D_80800974_chfactoryroofbits;
}
s32 func_8080015C_chfactoryroofbits(s32 arg0)
{
    switch (arg0)
    {
    case 0x4B:
        return 0x197;
    case 0x4C:
        return 0x198;
    case 0x4D:
        return 0x199;
    case 0x4E:
        return 0x19A;
    case 0xE:
        return 0x19B;
    }
    return 0;
}

s32 func_808001C0_chfactoryroofbits(s32 arg0, f32* arg1, f32* arg2, f32* arg3)
{
    switch (arg0)
    {
    case 0x4B:
        ml_vec3f_assign_value(arg1, -1397.0f, 8063.0f, -632.0f);
        ml_vec3f_assign_value(arg2, 0.94f, 0.73f, 1.0f);
        arg3[0] = 312.0f;
        break;
    case 0x4C:
        ml_vec3f_assign_value(arg1, 174.0f, 8066.0f, -1017.0f);
        ml_vec3f_assign_value(arg2, 0.94f, 0.73f, 1.0f);
        arg3[0] = 312.0f;
        break;
    case 0x4D:
        ml_vec3f_assign_value(arg1, -1138.0f, 2148.0f, 2300.0f);
        ml_vec3f_assign_value(arg2, 1.8f, 1.8f, 1.8f);
        arg3[0] = 0.0f;
        break;
    case 0x4E:
        ml_vec3f_assign_value(arg1, 2303.0f, 2143.0f, -376.0f);
        ml_vec3f_assign_value(arg2, 1.8f, 1.8f, 1.8f);
        arg3[0] = 0.0f;
        break;
    case 0xE:
        ml_vec3f_assign_value(arg1, 2645.0f, 1494.0f, 2645.0f);
        ml_vec3f_assign_value(arg2, 1.14f, 1.0f, 1.0f);
        arg3[0] = 0.0f;
        break;
    default:
        return 1;
    }
    return flag_getValue(func_8080015C_chfactoryroofbits(arg0));
}

void func_808003C4_chfactoryroofbits(Actor* arg0)
{
    if (func_808001C0_chfactoryroofbits(arg0->unk6C_21, (f32*)((u8*)arg0 + 4), (f32*)((u8*)arg0 + 0x28), (f32*)((u8*)arg0 + 0x44)))
    {
        func_800FFA88(arg0->unk0);
    }
}

extern s32 D_808009BC_chfactoryroofbits[];
extern s32 D_808009FC_chfactoryroofbits[];
extern s32 func_800B53A4(s32);
extern void func_800BA930(unkStruct800BA198*, s16, s16, s16, s16, s16, s16);
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/roofbits/func_80800414_chfactoryroofbits.s")
#else
// NONMATCHING: register numbers (t1..t6 vs t0..t5) and scheduling; original spills a2 to its home slot, same frame 0x38
s32 func_80800414_chfactoryroofbits(Actor* arg0, s32 arg1, Unk80132ED0* arg2)
{
    s32 obj;
    f32* pos;
    Unk80132ED0* p2;

    if (arg1 == 0x40)
    {
        p2 = arg2;
        if (*(u16*)((u8*)p2 + 0x18) & 1)
        {
            if (func_80106790(p2)->unk6C_9 == 0x15D)
            {
                obj = func_800B53A4(0x20);
                pos = arg0->position;
                func_800BABB8(obj, pos, NULL, *(f32*)&arg0->actorData[6] * 0.5f, D_808009BC_chfactoryroofbits);
                func_800BA930((unkStruct800BA198*)obj, -0xC8, 0x190, -0xC8, 0xC8, 0x320, 0xC8);
                func_800BA22C(obj, 0x20);
            }
            else
            {
                obj = func_800B53A4(0x10);
                pos = arg0->position;
                func_800BABB8(obj, pos, NULL, *(f32*)&arg0->actorData[6], D_808009BC_chfactoryroofbits);
                func_800BA22C(obj, 0x10);
            }
        }
        else
        {
            obj = func_800B53A4(8);
            pos = arg0->position;
            func_800BABB8(obj, pos, NULL, *(f32*)&arg0->actorData[6] * 1.25f, D_808009BC_chfactoryroofbits);
            func_800BA22C(obj, 8);
        }
        _subaddieaudioquick_entrypoint_2(arg0, pos, D_808009FC_chfactoryroofbits);
        flag_setValueTrue(func_8080015C_chfactoryroofbits(arg0->unk6C_21));
        actor_mark_delete(arg0);
        return 1;
    }
    return 0;
}
#endif

void func_808005DC_chfactoryroofbits(Actor* arg0, void* arg1)
{
    func_800DF500(*(f32*)((u8*)arg0 + 0x28), *(f32*)((u8*)arg0 + 0x2C), *(f32*)((u8*)arg0 + 0x30));
    func_80101870(arg0, arg1);
}

extern ActorData D_80800A08_chfactoryroofbits;
ActorData* chfactoryroofbits_entrypoint_1()
{
    return &D_80800A08_chfactoryroofbits;
}
s32 func_80800624_chfactoryroofbits(Actor* arg0)
{
    _chdoormake_entrypoint_3(arg0, *(f32*)((u8*)arg0 + 0x48), 90.0f, func_80103EF4(arg0), 0x20AE, 0xA08);
    _chdoormake_entrypoint_5(arg0, 3.0f);
    _chdoormake_entrypoint_6(arg0, 7.0f);
    _chdoormake_entrypoint_8(arg0, 4);
    _chdoormake_entrypoint_9(arg0, 0, 1, 0x10);
    _chdoormake_entrypoint_10(arg0, 0, 0x19C);
    _chdoormake_entrypoint_9(arg0, 1, 0xB, 0x10);
    _chdoormake_entrypoint_10(arg0, 1, 0x19D);
}

extern ActorData D_80800A50_chfactoryroofbits;
ActorData* chfactoryroofbits_entrypoint_2()
{
    return &D_80800A50_chfactoryroofbits;
}
void func_808006E8_chfactoryroofbits(s32 arg0)
{
    _chswitch_entrypoint_7(arg0,FLAG3_A08_UNK);
}

typedef struct
{
    f32 unk0;
    f32 unk4;
    f32 unk8;
} V3;

extern V3 D_80800A98_chfactoryroofbits;
s32 func_80800708_chfactoryroofbits(Actor* arg0, s32 arg1, s32 arg2)
{
    V3 sp1C;

    switch (arg1)
    {
    case 0x3D:
        sp1C = D_80800A98_chfactoryroofbits;
        func_80108528(0x3F3, (f32*)&sp1C, 0x10E, &arg0);
        break;
    case 0x95:
        if (_subaddiefind_entrypoint_2(0x3F3, 0) == NULL)
        {
            func_80108B04(arg0, 0);
        }
        break;
    }
    return _chswitch_entrypoint_10(arg0, arg1, arg2);
}

extern ActorData D_80800AA4_chfactoryroofbits;
ActorData* chfactoryroofbits_entrypoint_3()
{
    return &D_80800AA4_chfactoryroofbits;
}
void func_808007B8_chfactoryroofbits(s32 arg0)
{
    _chswitch_entrypoint_7(arg0,FLAG_163_STATION_UNLOCKED_GI);
    _chswitch_entrypoint_9(arg0);
}

void func_808007E4_chfactoryroofbits(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 7)
    {
        _glcutDll_entrypoint_6(0x102, 0x44);
    }
    _chswitch_entrypoint_10(arg0, arg1, arg2);
}

extern ActorData D_80800AEC_chfactoryroofbits;
ActorData* chfactoryroofbits_entrypoint_4()
{
    return &D_80800AEC_chfactoryroofbits;
}

void func_80800840_chfactoryroofbits(Actor* arg0)
{
    _chdoormake_entrypoint_0(arg0, 90.0f, 0x80, 0x355);
    _chdoormake_entrypoint_5(arg0, 3.0f);
    _chdoormake_entrypoint_6(arg0, 1.0f);
    _chdoormake_entrypoint_8(arg0, 4);
}

s32 func_80800890_chfactoryroofbits(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0x49)
    {
        if (arg2 == 0x86)
        {
            _capod_entrypoint_13(arg0->unk0, NULL, 0x12, 0x910);
            return _chdoor_entrypoint_1(arg0, 7, 0);
        }
        return 0;
    }
    return _chdoor_entrypoint_1(arg0, arg1, arg2);
}

extern ActorData D_80800B34_chfactoryroofbits;
ActorData* chfactoryroofbits_entrypoint_5()
{
    return &D_80800B34_chfactoryroofbits;
}
