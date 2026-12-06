#include "common.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x1C];
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ u8 unk24;
    /* 0x25 */ u8 pad25[3];
    /* 0x28 */ f32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ s32 unk30;
    /* 0x34 */ u8 pad34[0x3E];
    /* 0x72 */ u16 unk72;
} TempleData;

extern ActorData D_808008C8_chjiggytemple;
ActorData* chjiggytemple_entrypoint_0()
{
    return &D_808008C8_chjiggytemple;
}
extern s32 _subaddiedialog_entrypoint_7(Actor*, f32*, s32*);
extern s32 D_80800910_chjiggytemple;

void func_8080000C_chjiggytemple(Actor* arg0)
{
    _subaddiedialog_entrypoint_7(arg0, arg0->position, &D_80800910_chjiggytemple);
}

extern void func_8010C908(Actor*, f32*);
extern void func_80101FDC(Actor*, u32);
extern s32 func_800DB9B0(void);
extern s32 func_800D035C(s16);
extern void func_800D2498(s32, s32, s32);
extern s32 _sujiggy_entrypoint_0();
extern s32 _sujiggy_entrypoint_2(s32);

void func_80800034_chjiggytemple(Actor* arg0)
{
    s32 temp;

    func_8010C908(arg0, arg0->position);
    func_8080000C_chjiggytemple(arg0);
    if (func_800DB9B0() == 0)
    {
        func_800D2498(0x10E, func_800D035C(1), 0);
        temp = _sujiggy_entrypoint_0();
        func_800D2498(0x106, _sujiggy_entrypoint_2(temp), 0);
    }
}

void func_808000A8_chjiggytemple(s32 arg0) 
{
}
extern s32 _sujiggy_entrypoint_16(void);
extern s32 _sujiggy_entrypoint_17(void);
extern void _subaddiedialog_entrypoint_11(Unk80132ED0*, u32, u32, f32*, u32);
extern void func_800C01A8(s16, s32);
extern void func_80102424(Actor*, s32);
extern void _gcdialogcamera_entrypoint_3(f32*, f32);
extern void _gcdialogcamera_entrypoint_4(f32*);
extern f32 func_80103EAC(Actor*);
extern s32 event_sendToActorsOfType(s32, ActorEventId, s32);
extern void _capod_entrypoint_13(Unk80132ED0*, Unk80132ED0*, u32, u32);
extern void _capod_entrypoint_14(void);

s32 func_808000B0_chjiggytemple(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 text;
    f32 cam[4];

    switch (arg1)
    {
    case 0x2E:
        text = 0;
        switch (*(s16 *)&arg2)
        {
        case 0x1505:
        case 0x1506:
            switch (_sujiggy_entrypoint_17())
            {
            case -1:
                text = 0x1509;
                break;
            case 0:
                if (_sujiggy_entrypoint_16() == 1)
                {
                    text = 0x154A;
                }
                else
                {
                    text = 0x1508;
                }
                break;
            case 1:
                text = 0x1507;
                break;
            }
            break;
        case 0x1507:
            if (flag_getValue(0x532) == 0)
            {
                flag_setValueTrue(0x532);
                _capod_entrypoint_14();
            }
            else
            {
                func_800C01A8(0x6B, 0);
            }
            break;
        }
        if (text != 0)
        {
            _subaddiedialog_entrypoint_11(arg0->unk0, text, 0xF, arg0->position, 0x98);
        }
        break;
    case 0x30:
        return _sujiggy_entrypoint_16();
    case 0x2F:
        if (flag_getValue(0x532) == 0)
        {
            event_sendToActorsOfType(0x1E7, 7, 0);
            func_800C01A8(0x6B, 0);
            _capod_entrypoint_13(arg0->unk0, 0, 5, 0x2020);
        }
        break;
    case 0x95:
        if (_sujiggy_entrypoint_17() != 0)
        {
            func_80102424(arg0, 2);
        }
        else
        {
            func_80102424(arg0, 1);
        }
        break;
    case 0x52:
        cam[0] = (1.0f / arg0->scale) * 180.0f;
        cam[1] = func_80103EAC(arg0) * 2.5f;
        cam[2] = cam[1] * 2.5f;
        cam[3] = (1.0f / arg0->scale) * 120.0f;
        _gcdialogcamera_entrypoint_4(arg0->position);
        _gcdialogcamera_entrypoint_3(cam, arg0->scale);
        break;
    default:
        return 0;
    }
    return 1;
}

extern ActorData D_8080092C_chjiggytemple;
ActorData* chjiggytemple_entrypoint_1()
{
    return &D_8080092C_chjiggytemple;
}
extern s32 func_800EA090(void);
extern s32 _sujiggy_entrypoint_17(void);
extern f32 func_80103EF4(Actor*);
extern s32 _chdoormake_entrypoint_3(Actor*, f32, f32, f32, s32, s32);
extern void _chdoormake_entrypoint_5(Actor*, f32);
extern void _chdoormake_entrypoint_6(Actor*, f32);
extern void _chdoormake_entrypoint_7(Actor*, f32);
extern void _chdoormake_entrypoint_8(Actor*, u32);
extern void _chdoormake_entrypoint_9(Actor*, s32, s32, s32);
extern s32 _glcutDll_entrypoint_18(void);
extern s32 event_sendToActor(Actor*, ActorEventId, s32);

void func_80800320_chjiggytemple(Actor* arg0)
{
    s32 temp2C;
    s32 temp28;

    temp2C = func_800EA090();
    if (flag_getValue(0x532) != 0)
    {
        if ((temp2C == 1) || (_sujiggy_entrypoint_17() != 0))
        {
            func_80101FDC(arg0, 4);
        }
    }
    _chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, func_80103EF4(arg0), 2, -1);
    _chdoormake_entrypoint_5(arg0, 1.0f);
    _chdoormake_entrypoint_6(arg0, 0.5f);
    _chdoormake_entrypoint_7(arg0, 0.5f);
    _chdoormake_entrypoint_8(arg0, 5);
    _chdoormake_entrypoint_9(arg0, 1, 0x12, 0x10);
    if (flag_getValue(0x532) != 0)
    {
        temp28 = _glcutDll_entrypoint_18();
        if ((_sujiggy_entrypoint_17() == 0) && (temp28 != 0x67) && (temp28 != 0x7A))
        {
            event_sendToActor(arg0, 8, 0);
        }
    }
}

extern void _chdoor_entrypoint_1(Actor*, s32, s32);

void func_80800438_chjiggytemple(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 7)
    {
        _chdoor_entrypoint_1(arg0, arg1, arg2);
        return;
    }
    _chdoor_entrypoint_1(arg0, arg1, arg2);
}

extern ActorData D_80800974_chjiggytemple;
ActorData* chjiggytemple_entrypoint_2()
{
    return &D_80800974_chjiggytemple;
}
extern s32 _subaddieaudioloop_entrypoint_4(Actor*, f32*, u32, u32*);
extern s32 _subaddieaudioloop_entrypoint_7(s32, f32*, s32, s32*, s32);
extern s32 D_808009BC_chjiggytemple;
extern s32 D_808009D0_chjiggytemple;

void func_8080047C_chjiggytemple(Actor* arg0)
{
    _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, (u32*)&D_808009BC_chjiggytemple);
    *(u8*)((u8*)arg0 + 0x24) = (u8)_subaddieaudioloop_entrypoint_7(*(u8*)((u8*)arg0 + 0x24), arg0->position, 1, &D_808009D0_chjiggytemple, 0);
}

extern f32 time_getDelta(void);
extern void ml_vec3f_sum(f32*, f32*, f32*);
extern s32 func_800B53A4(s32);
extern void func_800B5534(s32);
extern s32 func_800BABB8(s32, f32*, f32*, f32, s32*);
extern void func_800BA22C(s32, s32);
extern s32 func_800E15CC(s32, f32, f32);
extern void func_800E13F0(s32, f32);
extern f32 func_800F3780(f32, s32*, s32);
extern void func_80018820(s32, f32, f32);
extern void _capod_entrypoint_14(void);
extern s32 _sujiggy_entrypoint_0();
extern void _sujiggy_entrypoint_15(s32, s32);
extern s32 D_808009E0_chjiggytemple;
extern s32 D_80800A24_chjiggytemple;
extern s32 D_80800A30_chjiggytemple;
extern s32 _glcutDll_entrypoint_19(u32);
extern void actor_mark_delete(Actor*);
extern void _capod_entrypoint_13(Unk80132ED0*, Unk80132ED0*, u32, u32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/temple/func_808004D8_chjiggytemple.s")
#else
// NONMATCHING: frame 8 bytes too big / stack slot offsets differ; all instructions identical
void func_808004D8_chjiggytemple(Actor* arg0)
{
    TempleData* data;
    s32 sp40;
    f32 sp34[3];
    s32 var_a0;
    f32 delta;

    data = (TempleData*)arg0;
    delta = time_getDelta();
    sp40 = 0;
    if (data->unk20 < 1.0f)
    {
        data->unk20 = data->unk20 + delta * data->unk28;
        if (data->unk20 >= 1.0f)
        {
            data->unk20 = 1.0f;
            sp40 = 1;
        }
    }
    var_a0 = data->unk2C;
    if (var_a0 == 0)
    {
        ml_vec3f_sum(sp34, arg0->position, &D_80800A24_chjiggytemple);
        data->unk2C = func_800B53A4(0x32);
        func_800B5534(data->unk2C);
        data->unk2C = func_800BABB8(data->unk2C, arg0->position, sp34, 1.0f, &D_808009E0_chjiggytemple);
        var_a0 = data->unk2C;
    }
    func_800BA22C(var_a0, 4);
    if (_glcutDll_entrypoint_19(0x67) != 0)
    {
        if (data->unk30 == 0)
        {
            data->unk30 = func_800E15CC(0, 0, 1.0f) + 1;
        }
        func_800E13F0(data->unk30 - 1, 10.0f);
    }
    switch (((u32)data->unk72 >> 10))
    {
    case 1:
        if (_glcutDll_entrypoint_19(0x67) != 0)
        {
            func_80018820(0, 0.75f, 0.5f);
            func_8080047C_chjiggytemple(arg0);
            return;
        }
        return;
    case 2:
        data->unk1C = func_800F3780(data->unk20, &D_80800A30_chjiggytemple, 4);
        if (sp40 != 0)
        {
            _capod_entrypoint_14();
            _sujiggy_entrypoint_15(_sujiggy_entrypoint_0() - 1, 0);
        }
        func_8080047C_chjiggytemple(arg0);
        break;
    }
}
#endif

extern void func_800E3A58(Vec3f*);
extern void func_800E3980(f32*);
extern void func_80101870(Actor*, void*);
extern s32 func_800F1E6C(f32*, f32*, f32*);
extern f32 func_800F1DCC(f32, f32);
extern f32 mlAbsF(f32);
extern s32 _sufade_entrypoint_0(s32, void*);
extern s32 D_80800A50_chjiggytemple;

void func_80800688_chjiggytemple(Actor* arg0, s32 arg1)
{
    Vec3f sp34;
    f32 sp30;
    f32 sp24[3];
    f32 temp_f0;
    f32 temp_f2;

    func_800E3A58(&sp34);
    arg0->rotation[1] = sp34.f[1];
    func_80101870(arg0, (void*)arg1);
    temp_f0 = *(f32*)((u8*)arg0 + 0x1C);
    if (temp_f0 > 0.0f)
    {
        _sufade_entrypoint_0((s32)(temp_f0 * 255.0f), &D_80800A50_chjiggytemple);
    }
    func_800E3980(sp24);
    if (func_800F1E6C(arg0->position, sp24, &sp30) != 0)
    {
        temp_f2 = mlAbsF(func_800F1DCC(sp30, sp34.f[1])) / 25.0f;
        if (temp_f2 < 1.0f)
        {
            _sufade_entrypoint_0((s32)((1.0f - temp_f2) * 100.0f), &D_80800A50_chjiggytemple);
        }
    }
}

extern void func_800B5450(s32);
extern void func_800E1720(s32);
extern s8 _subaddieaudioloop_entrypoint_3(u8);

void func_80800784_chjiggytemple(Actor* arg0)
{
    TempleData* data;
    s32 temp_a2;
    s32 temp_v0;
    u8 temp_a0;

    data = (TempleData*)arg0;
    temp_a2 = data->unk2C;
    if (temp_a2 != 0)
    {
        func_800B5450(temp_a2);
        data->unk2C = 0;
    }
    temp_v0 = data->unk30;
    if (temp_v0 != 0)
    {
        func_800E1720(temp_v0 - 1);
        data->unk30 = 0;
    }
    temp_a0 = data->unk24;
    if (temp_a0 != 0)
    {
        data->unk24 = _subaddieaudioloop_entrypoint_3(temp_a0);
    }
}

s32 func_808007F4_chjiggytemple(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
    case 0x95:
        if ((_glcutDll_entrypoint_19(0x67) == 0) && (_glcutDll_entrypoint_19(0x7A) == 0))
        {
            actor_mark_delete(arg0);
        }
        else
        {
            _capod_entrypoint_13(arg0->unk0, 0, 0x14, 0x2820);
        }
        break;
    case 0xB:
        func_80101FDC(arg0, 2);
        *(f32*)((u8*)arg0 + 0x20) = 0.0f;
        *(f32*)((u8*)arg0 + 0x28) = 2.0f;
        return 3;
    default:
        return 0;
    }
    return 1;
}
