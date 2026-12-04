#include "common.h"

typedef struct {
    u8 pad0[0x1C];
    f32 unk1C;
    u8 pad20[0x24 - 0x20];
    s32 unk24;
    u8 pad28[0x58 - 0x28];
    f32 unk58;
    u8 pad5C[0x82 - 0x5C];
    s16 unk82;
} MagnetActor;

void ml_vec3f_copy(f32*, f32*);
void ml_vec3f_sum(f32*, f32*, f32*);
void ml_vec3f_assign_value(f32*, f32, f32, f32);
u32 character_getActiveIndex(void);
void character_getCoords(s32, f32[3]);
f32 func_800EFC7C(f32*, f32*);
void func_800F4EC8(s32, f32*, f32, f32, f32);
f32 func_800F12D4(f32, f32, f32, f32, f32);
void func_800EFE50(f32*, f32*, f32*, f32);
f32 func_80103EAC(Actor*);
Actor* _subaddiefind_entrypoint_2(s32, s32);
void _sumumbofx_entrypoint_1(void*, s32);
void _sumumbofx_entrypoint_7(void*, f32, s32, s32, void*, s32, s32);
s32 activePlayer_includedInTransformMask(s32);
s32 timer_reachedValueDec(f32*, f32);
s32 timer_reachedValueInc(f32*, f32);
f32 rand_fBounded(f32, f32);
void flag_setValueFalse(GameFlag);
s32 flag_getValue(GameFlag);
s32 map_getCurrent(void);
void _chmrtannoy_entrypoint_0(void);
void _sumumbofx_entrypoint_15(void*, f32);
void _sumumbofx_entrypoint_16(void*, f32);
void _sumumbofx_entrypoint_17(void*, f32);
void _sumumbofx_entrypoint_18(void*, f32);
void func_80801CD8_chfactorymagnet(Actor*);
void func_8010A624(Actor*);
void func_8010A63C(Actor*);
void flag_setValueTrue(GameFlag);
void func_8080083C_chfactorymagnet(Actor*);
s32 func_808012E4_chfactorymagnet(Actor*, f32);
void func_80800FE8_chfactorymagnet(Actor*);
void func_80801368_chfactorymagnet(MagnetActor*);
void func_80801460_chfactorymagnet(Actor*, void*);
void func_80801B74_chfactorymagnet(Actor*);
void _sumumbofx_entrypoint_5(void*, f32);
void _sumumbofx_entrypoint_14(void*);
s32 _sumumbofx_entrypoint_27(void*);
s32 func_800CEAA8(s32);
s32 func_800CEA84(s32);
void func_80103110(Actor*, s32);
void func_800F8418(s32, f32*);
void ml_vec3f_apply_scale(f32*, f32);
void ml_vec3f_add(f32*, f32*);
void ml_getdiff_vec3f(f32*, f32*, f32*);
f32 time_getDelta(void);
s32 func_800C05B8(s32, s32, f32*, void*, s32, s32, s32);
void* actor_getAdditionalMem(Actor*, u32);
s32 func_800C8A98(void);
void func_800C8B84(s32);
void func_800C8E54(s32, f32, f32);
void func_800C8F64(s32, s32);
void func_800C8FE0(s32, s32);
void func_80801A9C_chfactorymagnet(Actor*, f32*, f32*);
extern f32 D_8080298C_chfactorymagnet[];
extern f32 D_80802998_chfactorymagnet[];
s16 _chmumbopad_entrypoint_0(s32);
void _sumumbofx_entrypoint_0(Actor*, s32, s32, s16);
void _sumumbofx_entrypoint_2(void*);
void _sumumbofx_entrypoint_24(void*, s32);
void _sumumbofx_entrypoint_25(void*, s32, s32*);
void _sumumbofx_entrypoint_28(void*, f32*, s32, s32);
void func_8010A800(Actor*, s32);
void func_800F4D74(s32, f32*, f32, f32, f32);
f32 func_80103EF4(Actor*);
f32 func_80013970(f32);
void _sumumbofx_entrypoint_8(void*, void*);
void _sumumbofx_entrypoint_9(void*, void*);
void func_808016A4_chfactorymagnet(Actor*, void*);
extern Vec3f D_8080291C_chfactorymagnet;
extern Vec3f D_808029A4_chfactorymagnet;
extern Vec3f D_808029B0_chfactorymagnet;
void func_800C8CB8(s32, Vec3f*);
void func_800C8FB0(s32, s32, s32, s32);
s32 rand_iBounded(s32, s32);
f32 rand_f(void);
void func_800BAA9C(void*, f32);
void func_800BA5B0(void*, s32, s32);
void func_800BABB8(void*, f32*, s32, f32, void*);
void* func_800B53A4(s32);
extern s32 D_808029BC_chfactorymagnet;
s32 _gccubesearch_entrypoint_9(s32, s32*, s32);
void _gspropctrl_entrypoint_11(s32, f32*);
void func_800FFA88(void*);
void func_80801508_chfactorymagnet(Actor*, s32);
s32 timer_reachedZero_dupe(f32*);
void func_800BBCB8(void*, void*, f32, s32, void*);
void func_800C8D4C(s32, void*);
void func_80101FDC(Actor*, u32);
s32 func_8001210C(s32);
void _subaddieaudioloop_entrypoint_2(Actor*);
void _subaddieaudioloop_entrypoint_4(Actor*, void*, s32, void*);
extern s32 D_80802AFC_chfactorymagnet;
extern s32 D_80802B50_chfactorymagnet;
extern s32 D_80802B58_chfactorymagnet;
f32 ml_map_f(f32, f32, f32, f32, f32);
s32 func_801015D0(Actor*);
void func_800187B4(s32, f32, f32, f32);
void func_800DF744(s32, s32);
void func_800F18FC(f32*, f32*, f32*);
f32 ml_vec3f_distance(f32*, f32*);
void ml_translateAngleDist_3D(f32*, f32, f32, f32);
s32 _gspropctrl_entrypoint_8(s32);
void actor_mark_delete(Actor*);
s32 _subaddieaudioloop_entrypoint_7(s32, void*, s32, void*, s32);
void _subaddieaudioquick_entrypoint_2(void*, void*, void*);
void func_800BA1D0(void*, f32*, f32*, s32);
f32 func_800138D0(f32);
Actor* func_80106790(Unk80132ED0*);
extern s32 D_80802910_chfactorymagnet;
extern s32 D_80802934_chfactorymagnet;
void* func_80800E40_chfactorymagnet(Actor*);
void func_80801AE8_chfactorymagnet(Actor*);
void func_80800898_chfactorymagnet(Actor*, s32);
void chfactorymagnet_entrypoint_0(s32, s32);
extern void _chfactorymagnet_entrypoint_0(void);
void func_800CE8D8(s32, f32, s32);
void func_800CE928(s32, void*, s32);
void func_800CE88C(s32, s32);
Actor* func_80108528(s32, void*, s32, void*);
void func_80108B04(Actor*, s32);
void _sumumbofx_entrypoint_3(void*, f32);
void _sumumbofx_entrypoint_4(void*);
extern s32 D_80802940_chfactorymagnet;
extern s32 D_8080294C_chfactorymagnet;
extern s32 D_80802954_chfactorymagnet;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/magnet/func_80800000_chfactorymagnet.s")
#else
// NONMATCHING: the 3-element selection sort is the same work but the original is an unrolled loop (different loop shape), stack slots of sp40/sp64.. are shifted by 4, swap store order differs
void func_80800000_chfactorymagnet(Actor* arg0)
{
    s32 sp84[3];
    s32 sp7C;
    f32 sp70[3];
    f32 sp64[3];
    f32 sp58[3];
    f32 sp4C[3];
    f32 sp40[3];
    s32 i;
    s32 j;
    f32 tmp;

    if (_gccubesearch_entrypoint_9(0x299, sp84, 3) != 3)
    {
        func_800FFA88(arg0->unk0);
        return;
    }
    if (_gccubesearch_entrypoint_9(0x3FC, &sp7C, 1) == 0)
    {
        func_800FFA88(arg0->unk0);
        return;
    }
    _gspropctrl_entrypoint_11(sp84[0], sp64);
    _gspropctrl_entrypoint_11(sp84[1], sp58);
    _gspropctrl_entrypoint_11(sp84[2], sp4C);
    _gspropctrl_entrypoint_11(sp7C, sp70);
    sp40[0] = func_800EFC7C(sp70, sp64);
    sp40[1] = func_800EFC7C(sp70, sp58);
    sp40[2] = func_800EFC7C(sp70, sp4C);
    for (i = 0; i < 2; i++)
    {
        for (j = i + 1; j < 3; j++)
        {
            if (sp40[j] < sp40[i])
            {
                tmp = sp40[i];
                sp40[i] = sp40[j];
                sp40[j] = tmp;
            }
        }
    }
    *(f32*)((u8*)arg0 + 0x28) = sp40[0];
    *(f32*)((u8*)arg0 + 0x2C) = sp40[1];
    *(f32*)((u8*)arg0 + 0x30) = sp40[2];
    for (i = 0; i < 30; i++)
    {
        func_80801508_chfactorymagnet(arg0, i);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/magnet/func_80800224_chfactorymagnet.s")
#else
// NONMATCHING: stack slots / frame size (not rebuilt after the last local reorder), tail f18 load scheduling, branch-likely, andi order in case 5, jump table label
void func_80800224_chfactorymagnet(Actor* arg0)
{
    f32 sp54[3];
    f32 sp48[3];
    void* mem8;
    void* mem9;
    void* mem11;
    void* mem12;
    void* mem13;
    u32 v;

    switch ((u32)*(u16*)((u8*)arg0 + 0x72) >> 10) {
    case 1:
        if (func_808012E4_chfactorymagnet(arg0, *(f32*)((u8*)arg0 + 0x2C)) != 0) {
            func_80800898_chfactorymagnet(arg0, 2);
        }
        break;
    case 2:
        if (timer_reachedValueInc((f32*)((u8*)arg0 + 0x58), 1.0f) != 0) {
            func_80800898_chfactorymagnet(arg0, flag_getValue(0x19E) != 0 ? 3 : 4);
        }
        break;
    case 3:
        func_8080083C_chfactorymagnet(arg0);
        if (func_808012E4_chfactorymagnet(arg0, *(f32*)((u8*)arg0 + 0x28)) != 0) {
            func_80800898_chfactorymagnet(arg0, 4);
        } else if (func_808012E4_chfactorymagnet(arg0, *(f32*)((u8*)arg0 + 0x2C)) == 0) {
            func_80800898_chfactorymagnet(arg0, 5);
        }
        break;
    case 4:
        if (func_808012E4_chfactorymagnet(arg0, *(f32*)((u8*)arg0 + 0x30)) != 0) {
            character_getCoords(character_getActiveIndex(), sp54);
            ml_getdiff_vec3f(sp48, sp54, arg0->position);
            timer_reachedZero_dupe((f32*)((u8*)arg0 + 0x18));
            ml_vec3f_apply_scale(sp48, ml_map_f(*(f32*)((u8*)arg0 + 0x18), 20.0f, 0.0f, 1.0f, 0.5f));
            ml_vec3f_add(sp48, arg0->position);
            func_800F8418(character_getActiveIndex(), sp48);
        } else {
            func_80800898_chfactorymagnet(arg0, 5);
        }
        func_8080083C_chfactorymagnet(arg0);
        break;
    case 5:
        if (func_808012E4_chfactorymagnet(arg0, *(f32*)((u8*)arg0 + 0x2C)) != 0) {
            func_80800898_chfactorymagnet(arg0, 2);
        } else {
            v = (*(u32*)((u8*)arg0 + 0x6C) - 1) & 0x1FF;
            *(u16*)((u8*)arg0 + 0x6E) = v | (*(u16*)((u8*)arg0 + 0x6E) & 0xFE00);
            if (v == 0) {
                func_80800898_chfactorymagnet(arg0, 6);
            }
        }
        break;
    case 6:
        if (func_808012E4_chfactorymagnet(arg0, *(f32*)((u8*)arg0 + 0x2C)) != 0) {
            func_80800898_chfactorymagnet(arg0, 2);
        } else if (timer_reachedZero_dupe((f32*)((u8*)arg0 + 0x58)) != 0) {
            func_80800898_chfactorymagnet(arg0, 1);
        }
        break;
    case 7:
        if (flag_getValue(0x9DE) != 0) {
            func_80800898_chfactorymagnet(arg0, 8);
        }
        break;
    case 8:
        mem8 = actor_getAdditionalMem(arg0, 0);
        func_80801460_chfactorymagnet(arg0, mem8);
        _sumumbofx_entrypoint_14(mem8);
        if (_sumumbofx_entrypoint_27(mem8) != 0) {
            func_80800898_chfactorymagnet(arg0, 9);
        }
        break;
    case 9:
        mem9 = actor_getAdditionalMem(arg0, 0);
        func_80801460_chfactorymagnet(arg0, mem9);
        _sumumbofx_entrypoint_14(mem9);
        _sumumbofx_entrypoint_5(mem9, 3.0f);
        if (_sumumbofx_entrypoint_27(mem9) != 0) {
            func_80800898_chfactorymagnet(arg0, 0xB);
        }
        break;
    case 11:
        mem11 = actor_getAdditionalMem(arg0, 0);
        func_80801460_chfactorymagnet(arg0, mem11);
        _sumumbofx_entrypoint_14(mem11);
        timer_reachedValueInc((f32*)((u8*)arg0 + 0x58), 1.0f);
        if (_sumumbofx_entrypoint_27(mem11) != 0) {
            flag_setValueTrue(0x9DF);
            _chmrtannoy_entrypoint_0();
            _subaddiedialog_entrypoint_11(*(Unk80132ED0**)arg0, 0x1337, 4, arg0->position, 0xA3);
            func_80800898_chfactorymagnet(arg0, 0xC);
        }
        break;
    case 12:
        mem12 = actor_getAdditionalMem(arg0, 0);
        func_80801460_chfactorymagnet(arg0, mem12);
        _sumumbofx_entrypoint_14(mem12);
        func_80801368_chfactorymagnet((MagnetActor*)arg0);
        if (flag_getValue(0x1B8) != 0 || flag_getValue(0xA06) == 0 ||
            (func_800CEAA8(0) != 0 && (f32)func_800CEA84(0) < 5.0f)) {
            func_80800898_chfactorymagnet(arg0, 0xD);
        }
        break;
    case 13:
        mem13 = actor_getAdditionalMem(arg0, 0);
        func_80801460_chfactorymagnet(arg0, mem13);
        _sumumbofx_entrypoint_14(mem13);
        func_80801368_chfactorymagnet((MagnetActor*)arg0);
        if (_sumumbofx_entrypoint_27(mem13) != 0) {
            func_80800898_chfactorymagnet(arg0, 0xE);
        }
        break;
    case 14:
        if (func_808012E4_chfactorymagnet(arg0, *(f32*)((u8*)arg0 + 0x2C)) != 0 && flag_getValue(0x1B8) == 0) {
            flag_setValueFalse(0xA06);
            flag_setValueFalse(0x9DE);
            func_80800898_chfactorymagnet(arg0, 2);
        } else {
            *(f32*)((u8*)arg0 + 0x58) = *(f32*)((u8*)arg0 + 0x58) - time_getDelta() * 0.5f;
            if (*(f32*)((u8*)arg0 + 0x58) <= 0.0f) {
                func_80800898_chfactorymagnet(arg0, 0xF);
            }
        }
        break;
    case 15:
        if (timer_reachedZero_dupe((f32*)((u8*)arg0 + 0x1C)) != 0) {
            func_80800898_chfactorymagnet(arg0, 0x10);
        }
        break;
    case 16:
        if (func_800CEAA8(0) != 0) {
            func_800CE88C(0, 0);
        }
        if (flag_getValue(0x1B8) != 0) {
            if (timer_reachedValueInc((f32*)((u8*)arg0 + 0x58), 1.0f) != 0) {
                func_80800898_chfactorymagnet(arg0, 0x11);
            }
        } else if (timer_reachedValueInc((f32*)((u8*)arg0 + 0x58), 0.4f) != 0) {
            func_80800898_chfactorymagnet(arg0, 6);
        }
        flag_setValueFalse(0xA06);
        flag_setValueFalse(0x9DE);
        break;
    case 17:
        func_80103110(arg0, 0);
        if (timer_reachedZero_dupe((f32*)((u8*)arg0 + 0x18)) != 0) {
            *(f32*)((u8*)arg0 + 0x18) = rand_fBounded(2.0f, 20.0f);
            func_80108B04(arg0, 1);
        }
        break;
    case 10:
    default:
        break;
    }
    if (*(f32*)((u8*)arg0 + 0x34) != *(f32*)((u8*)arg0 + 0x58) && *(s32*)((u8*)arg0 + 0x3C) != 0) {
        func_80800FE8_chfactorymagnet(arg0);
    }
    func_80801B74_chfactorymagnet(arg0);
    *(f32*)((u8*)arg0 + 0x34) = *(f32*)((u8*)arg0 + 0x58);
}
#endif

void func_8080083C_chfactorymagnet(Actor* arg0)
{
    f32 sp24[3];

    ml_vec3f_copy(sp24, _subaddiefind_entrypoint_2(0x3FC, 0)->position);
    func_800F4EC8(character_getActiveIndex(), sp24, 500.0f, 0.0f, 200.0f);
}

void func_80800898_chfactorymagnet(Actor* arg0, s32 arg1)
{
    void* sp;

    switch (arg1) {
    case 1:
        *(f32*)((u8*)arg0 + 0x58) = 0.0f;
        func_8010A624(arg0);
        break;
    case 2:
        func_8010A63C(arg0);
        break;
    case 4:
        event_sendToActorsOfType(0x50F, 0xA, 0);
        *(f32*)((u8*)arg0 + 0x58) = 1.0f;
        *(f32*)((u8*)arg0 + 0x18) = 20.0f;
        if (flag_getValue(0x19E) == 0) {
            _capod_entrypoint_13(*(Unk80132ED0**)arg0, 0, 0, 0x850);
        }
        break;
    case 5:
        event_sendToActorsOfType(0x50F, 0x4F, 0);
        *(u16*)((u8*)arg0 + 0x6E) = (*(u16*)((u8*)arg0 + 0x6E) & 0xFE00) | 0x3C;
        if (((u32)*(u16*)((u8*)arg0 + 0x72) >> 10) == 4) {
            func_80801CD8_chfactorymagnet(arg0);
        }
        break;
    case 6:
        if (flag_getValue(0x19E) == 0) {
            flag_setValueTrue(0x19E);
        }
        break;
    case 8:
        sp = func_80800E40_chfactorymagnet(arg0);
        _capod_entrypoint_13(*(Unk80132ED0**)arg0, 0, 2, 0x10);
        flag_setValueTrue(0xA06);
        event_sendToActorsOfType(0x2B0, 0xBB, 0xA);
        _sumumbofx_entrypoint_15(sp, 3.0f);
        flag_setValueTrue(0x57E);
        func_8010A63C(arg0);
        break;
    case 9:
        _sumumbofx_entrypoint_18(actor_getAdditionalMem(arg0, 0), 3.0f);
        _chglowbo_entrypoint_6();
        break;
    case 11:
        _sumumbofx_entrypoint_17(actor_getAdditionalMem(arg0, 0), 2.0f);
        func_8010A63C(arg0);
        break;
    case 12:
        _sumumbofx_entrypoint_17(actor_getAdditionalMem(arg0, 0), 2.0f);
        break;
    case 13:
        _sumumbofx_entrypoint_16(actor_getAdditionalMem(arg0, 0), 4.0f);
        break;
    case 14:
        actor_getAdditionalMem(arg0, 0);
        _sumumbofx_entrypoint_1(arg0, 0);
        func_8010A800(arg0, 0);
        break;
    case 15:
        *(f32*)((u8*)arg0 + 0x1C) = 1.5f;
        break;
    case 17:
        func_8010A63C(arg0);
        *(f32*)((u8*)arg0 + 0x58) = 1.0f;
        *(f32*)((u8*)arg0 + 0x34) = 1.0f;
        *(f32*)((u8*)arg0 + 0x18) = rand_fBounded(2.0f, 20.0f);
        break;
    case 3:
    case 7:
    case 10:
    case 16:
    default:
        break;
    }
    func_80101FDC(arg0, arg1);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/magnet/func_80800B20_chfactorymagnet.s")
#else
// NONMATCHING: case dispatch is a chain of compares in a different layout (same cases); the stub address is _chfactorymagnet_entrypoint_0 as in the original; stack slots differ
s32 func_80800B20_chfactorymagnet(Actor* arg0, s32 arg1, s32 arg2)
{
    Actor* r;
    Actor* find;
    void* rv;
    f32 f30;
    f32 f1c;
    f32 sp40[3];
    f32 sp34[3];

    if (arg1 == 0xB)
    {
        if (arg2 == 2)
        {
            func_800CE8D8(0, 90.0f, 0x5A);
            func_800CE928(0, (void*)_chfactorymagnet_entrypoint_0, (s32)arg0->unk0);
            func_800CE88C(0, 1);
        }
        return 3;
    }
    if (arg1 == 0x30)
    {
        if ((s16)arg2 == 0x1337)
        {
            return 0x5A;
        }
        return 0;
    }
    if (arg1 == 0x3D)
    {
        if (arg2 == 0)
        {
            r = func_80108528(0x3F6, &D_80802910_chfactorymagnet, 0, &arg0);
            r->unk3C = arg0->unk0;
            arg0->unk3C = r->unk0;
            func_80801A9C_chfactorymagnet(arg0, NULL, sp40);
            r = func_80108528(0x50F, sp40, 0, &arg0);
            r->scale = arg0->scale;
            return 1;
        }
        if (arg2 == 1)
        {
            f30 = rand_fBounded(0.0f, 360.0f);
            func_80801A9C_chfactorymagnet(arg0, NULL, sp34);
            f1c = rand_fBounded(0.0f, 360.0f);
            ml_translateAngleDist_3D(sp34, f1c, f30, func_80103EAC(arg0));
            r = func_80108528(0x52F, sp34, 0, &arg0);
            r->scale = arg0->scale;
            r->rotation[1] = rand_fBounded(160.0f, 200.0f) + f30;
            r->rotation[0] = rand_fBounded(-20.0f, 20.0f);
            *(f32*)((u8*)r + 0x34) = rand_fBounded(0.5f, 1.25f);
            r->unk58 = *(f32*)((u8*)r + 0x34);
            return 1;
        }
        return 1;
    }
    if (arg1 == 0x4B)
    {
        func_80800898_chfactorymagnet(arg0, 7);
        return 1;
    }
    if (arg1 == 0x95)
    {
        find = _subaddiefind_entrypoint_2(0, 0);
        *((u8*)arg0 + 0x24) = 0;
        *((u8*)arg0 + 0x54) = 0;
        func_80801AE8_chfactorymagnet(arg0);
        if (find != NULL)
        {
            arg0->unk3C = find->unk0;
        }
        else
        {
            func_80108B04(arg0, 0);
            arg0->unk3C = NULL;
        }
        if (flag_getValue(0xA06))
        {
            rv = func_80800E40_chfactorymagnet(arg0);
            _sumumbofx_entrypoint_4(rv);
            _sumumbofx_entrypoint_3(rv, 10.0f);
            func_80800898_chfactorymagnet(arg0, 12);
            if (flag_getValue(0x1B8))
            {
                flag_setValueFalse(0xA06);
            }
            return 1;
        }
        if (flag_getValue(0x1B8))
        {
            func_80800898_chfactorymagnet(arg0, 0x11);
        }
        else
        {
            func_80800898_chfactorymagnet(arg0, 1);
        }
        return 1;
    }
    return 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/magnet/func_80800E40_chfactorymagnet.s")
#else
// NONMATCHING: the zeroed 3-word array sits at sp+44 instead of sp+40 (same frame size, same behaviour)
void* func_80800E40_chfactorymagnet(Actor* arg0)
{
    s32 sp28[3];
    void* mem;

    sp28[0] = 0;
    sp28[1] = 0;
    sp28[2] = 0;
    _sumumbofx_entrypoint_0(arg0, 0, 0x28, (s16)_chmumbopad_entrypoint_0(0xA));
    mem = actor_getAdditionalMem(arg0, 0);
    _sumumbofx_entrypoint_2(mem);
    _sumumbofx_entrypoint_25(mem, 0x8C, sp28);
    _sumumbofx_entrypoint_24(mem, 0x3F266666);
    func_8010A800(arg0, 2);
    _sumumbofx_entrypoint_28(mem, arg0->position, 0x44FA0000, 0x457A0000);
    return mem;
}
#endif

void func_80800EF0_chfactorymagnet(Actor* arg0, void* arg1)
{
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp3C;
    Vec3f sp30;
    void* m;

    sp3C = func_800F12D4(arg0->unk58, 0.25f, 1.0f, 0.0f, 1.0f);
    sp30 = D_8080291C_chfactorymagnet;
    m = actor_getAdditionalMem(arg0, 0);
    func_80801A9C_chfactorymagnet(arg0, sp4C, sp40);
    func_800EFE50(arg0->position, sp4C, sp40, sp3C);
    if (m != NULL)
    {
        _sumumbofx_entrypoint_9(m, arg1);
    }
    if (((u32)*(u16*)((u8*)arg0 + 0x72) >> 10) == 4)
    {
        func_808016A4_chfactorymagnet(arg0, arg1);
    }
    func_80101870(arg0, arg1);
    if (m != NULL)
    {
        _sumumbofx_entrypoint_8(m, arg1);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/magnet/func_80800FE8_chfactorymagnet.s")
#else
// NONMATCHING: the && conditions are branched in a different order; stack slots and register numbers differ
void func_80800FE8_chfactorymagnet(Actor* arg0)
{
    u8* p;
    s32 a6;
    s32 b;
    s32 t6;
    Actor* t;
    void* ptr;
    f32 f;
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp64[3];
    f32 sp58[3];

    p = (u8*)arg0;
    a6 = (0.25f < arg0->unk58) && (arg0->unk58 < 1.0f);
    t6 = *(s32*)(p + 0x70);
    p[0x24] = _subaddieaudioloop_entrypoint_7(p[0x24], p + 4, a6, &D_80802940_chfactorymagnet, t6 & 1);
    b = (0.0f < arg0->unk58) && (arg0->unk58 < 0.75f);
    p[0x54] = _subaddieaudioloop_entrypoint_7(p[0x54], p + 4, b, &D_80802940_chfactorymagnet, t6 & 1);

    if ((arg0->unk58 <= 0.0f) ? (0.0f < *(f32*)(p + 0x34)) : ((0.75f <= arg0->unk58) && (*(f32*)(p + 0x34) < 0.75f)))
    {
        ptr = func_800B53A4(4);
        t = func_80106790(arg0->unk3C);
        f = func_80103EF4(t);
        ml_vec3f_copy(sp4C, (f32*)((u8*)t + 4));
        ml_vec3f_copy(sp40, sp4C);
        sp4C[0] = sp4C[0] - f;
        sp40[0] = sp40[0] + f;
        ml_vec3f_copy(sp64, sp4C);
        ml_vec3f_copy(sp58, sp40);
        sp64[1] = sp64[1] + f * func_800138D0(t->rotation[0]);
        sp58[1] = sp58[1] + f * func_800138D0(t->rotation[0]);
        sp64[2] = sp64[2] + f * func_80013970(t->rotation[0]);
        sp58[2] = sp58[2] + f * func_80013970(t->rotation[0]);
        func_800BABB8(ptr, (f32*)((u8*)t + 4), 0, t->scale, &D_80802954_chfactorymagnet);
        func_800BA1D0(ptr, sp4C, sp64, 1);
        func_800BA1D0(ptr, sp64, sp58, 2);
        func_800BA1D0(ptr, sp58, sp40, 1);
        _subaddieaudioquick_entrypoint_2(arg0, (f32*)((u8*)t + 4), &D_80802934_chfactorymagnet);
    }
    if (1.0f <= arg0->unk58 && *(f32*)(p + 0x34) < 1.0f)
    {
        _subaddieaudioquick_entrypoint_2(arg0, p + 4, &D_8080294C_chfactorymagnet);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/magnet/func_808012E4_chfactorymagnet.s")
#else
// NONMATCHING: stack slot offsets for the local vec3f/spilled index, and where the return zero is set
s32 func_808012E4_chfactorymagnet(Actor* arg0, f32 arg1)
{
    Actor* a;
    f32 sp24[3];

    if (activePlayer_includedInTransformMask(0x40))
    {
        a = _subaddiefind_entrypoint_2(0x3FC, 0);
        character_getCoords(character_getActiveIndex(), sp24);
        if (func_800EFC7C(sp24, a->position) < arg1) {
            return 1;
        }
    }
    return 0;
}
#endif

void func_80801368_chfactorymagnet(MagnetActor* arg0)
{
    s32 r;

    if (arg0->unk1C < arg0->unk58)
    {
        r = timer_reachedValueDec(&arg0->unk58, arg0->unk1C);
    }
    else
    {
        r = timer_reachedValueInc(&arg0->unk58, arg0->unk1C);
    }
    if (r)
    {
        arg0->unk1C = rand_fBounded(0.0f, 1.0f);
    }
}

void chfactorymagnet_entrypoint_0(s32 arg0, s32 arg1)
{
    flag_setValueFalse(0xA06);
    if (map_getCurrent() != 0x107)
    {
        flag_setValueFalse(0x9DE);
    }
    if (flag_getValue(0x1B8) == 0)
    {
        _chmrtannoy_entrypoint_0();
        func_800C05B8(0x1338, 4, NULL, NULL, 0, 0, 0xA3);
    }
}

void func_80801460_chfactorymagnet(Actor* arg0, void* arg1)
{
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];
    f32 sp30;

    sp30 = func_800F12D4(arg0->unk58, 0.25f, 1.0f, 0.0f, 1.0f);
    func_80801A9C_chfactorymagnet(arg0, sp40, sp34);
    func_800EFE50(sp4C, sp40, sp34, sp30);
    _sumumbofx_entrypoint_7(arg1, func_80103EAC(arg0) * 0.6f, 0, 0x28, sp4C, 0, 0);
}

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    u8 unk18;
    u8 unk19;
} MagnetEntry;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/magnet/func_80801508_chfactorymagnet.s")
#else
// NONMATCHING: m spilled at sp+32 (orig sp+36); float literals from .rodata not R_ labels; unk10/unkC store order; add.s operand order
void func_80801508_chfactorymagnet(Actor* arg0, s32 arg1)
{
    MagnetEntry* ent;
    u8* m;

    m = actor_getAdditionalMem(arg0, 1);
    if (rand_f() < 0.2f)
    {
        ent = (MagnetEntry*)m + arg1;
        ent->unk19 = rand_iBounded(0, 3);
        ent->unk14 = rand_f() * 0.15f + 0.35f;
        ent->unk10 = ent->unkC = rand_fBounded(1.0f, 3.0f);
        ent->unk18 = (rand_f() < 0.5f) ? 1 : 2;
        if (rand_f() < 0.2f)
        {
            character_getCoords(character_getActiveIndex(), (f32*)ent);
            ent->unk0 = ent->unk0 + rand_fBounded(-100.0f, 100.0f);
            ent->unk4 = ent->unk4 + rand_fBounded(0.0f, 200.0f);
        }
        else
        {
            ent->unk0 = rand_fBounded(-2000.0f, 1500.0f);
            ent->unk4 = rand_fBounded(0.0f, 1600.0f);
            ent->unk8 = rand_fBounded(1200.0f, 1800.0f);
        }
    }
}
#endif

void func_800E2594(void*, void*);
void func_800E2588(s32);
void func_800E2720(void*, u8, s32, void*, f32*, s32);
void func_800E2A14(void*);
void* asset_load(s32);
void func_808019F4_chfactorymagnet(Actor*, f32*, f32*);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/magnet/func_808016A4_chfactorymagnet.s")
#else
// NONMATCHING: frame 8 bytes smaller, stack slots, mul operand order, store order of sp94 vec, .rodata vs R_ label
void func_808016A4_chfactorymagnet(Actor* arg0, void* arg1)
{
    f32 spC4[3];
    f32 spB8[3];
    f32 spA0[3];
    f32 sp94[3];
    f32 sp80[3];
    f32 sp74[3];
    MagnetEntry* mem;
    MagnetEntry* ent;
    s32 i;
    s32 alpha;
    f32 f2;

    mem = actor_getAdditionalMem(arg0, 1);
    func_808019F4_chfactorymagnet(arg0, spC4, spB8);
    func_800E2594(arg1, asset_load(0x9D8));
    for (i = 0, ent = mem; i != 20; i++, ent++) {
        if (ent->unk18 != 0) {
            if (timer_reachedZero_dupe(&ent->unkC)) {
                ent->unk18 = 0;
                continue;
            }
            f2 = func_800F12D4(ent->unkC, ent->unk10, 0.0f, 0.0f, 1.0f);
            if (f2 > 0.5f) {
                f2 = f2 - 0.5f;
                f2 = f2 + f2;
                alpha = 0xFF;
                func_800EFE50(spA0, (f32*)ent, (ent->unk18 == 1) ? spC4 : spB8, f2);
                sp94[2] = ml_map_f(ent->unkC, ent->unk10, 0.0f, 0.0f, 1.0f);
                sp94[0] = ent->unk14 * func_800138D0(sp94[2] * 720.0f);
                sp94[1] = ent->unk14 * func_80013970(sp94[2] * 360.0f);
            } else {
                ml_vec3f_copy(spA0, (ent->unk18 == 1) ? spC4 : spB8);
                sp94[2] = sp94[1] = sp94[0] = ent->unk14;
                alpha = (s32)(511.0f * f2);
            }
            func_800E2588(1);
            func_800E2720(arg1, ent->unk19, 0, spA0, sp94, alpha);
        } else {
            func_80801508_chfactorymagnet(arg0, i);
        }
    }
    func_800E2A14(arg1);
    func_800E2594(arg1, asset_load(0x9DF));
    for (; i < 30; i++, ent++) {
        if (ent->unk18 != 0) {
            if (timer_reachedZero_dupe(&ent->unkC)) {
                ent->unk18 = 0;
                continue;
            }
            f2 = func_800F12D4(ent->unkC, ent->unk10, 0.0f, 0.0f, 1.0f);
            func_800EFE50(sp80, (f32*)ent, (ent->unk18 == 1) ? spC4 : spB8, f2);
            sp74[2] = ent->unk14;
            sp74[0] = ent->unk14;
            sp74[1] = ent->unk14;
            func_800E2588(1);
            func_800E2720(arg1, 0, 0, sp80, sp74, 0xFF);
        } else {
            func_80801508_chfactorymagnet(arg0, i);
        }
    }
    func_800E2A14(arg1);
}
#endif

void func_808019F4_chfactorymagnet(Actor* arg0, f32* arg1, f32* arg2)
{
    f32 sp1C[3];

    ml_vec3f_assign_value(sp1C, arg0->scale * -195.0f, arg0->scale * 60.0f, arg0->scale * 390.0f);
    ml_vec3f_sum(arg1, arg0->position, sp1C);
    sp1C[0] = arg0->scale * 205.0f;
    ml_vec3f_sum(arg2, arg0->position, sp1C);
}

void func_80801A9C_chfactorymagnet(Actor* arg0, f32* arg1, f32* arg2)
{
    if (arg1 != NULL)
    {
        ml_vec3f_copy(arg1, D_8080298C_chfactorymagnet);
    }
    if (arg2 != NULL)
    {
        ml_vec3f_copy(arg2, D_80802998_chfactorymagnet);
    }
}

void func_80801AE8_chfactorymagnet(Actor* arg0)
{
    u8* m;

    m = actor_getAdditionalMem(arg0, 1);
    *(s32*)(m + 0x348) = func_800C8A98();
    *(s32*)(m + 0x34C) = func_800C8A98();
    func_800C8E54(*(s32*)(m + 0x348), 300.0f, 450.0f);
    func_800C8E54(*(s32*)(m + 0x34C), 300.0f, 450.0f);
    func_800C8FE0(*(s32*)(m + 0x348), 0);
    func_800C8FE0(*(s32*)(m + 0x34C), 0);
    func_800C8F64(*(s32*)(m + 0x348), 3);
    func_800C8F64(*(s32*)(m + 0x34C), 3);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/magnet/func_80801B74_chfactorymagnet.s")
#else
// NONMATCHING: the two rand results (sp20/sp24) sit at sp+40/44 instead of sp+32/36 (same frame size)
void func_80801B74_chfactorymagnet(Actor* arg0)
{
    Vec3f sp3C;
    Vec3f sp30;
    s32 sp24;
    s32 sp20;
    u8* m;

    sp3C = D_808029A4_chfactorymagnet;
    sp30 = D_808029B0_chfactorymagnet;
    m = actor_getAdditionalMem(arg0, 1);
    if (((u32)*(u16*)((u8*)arg0 + 0x72) >> 10) == 4)
    {
        func_800C8FE0(*(s32*)(m + 0x348), 1);
        func_800C8FE0(*(s32*)(m + 0x34C), 1);
        func_800C8CB8(*(s32*)(m + 0x348), &sp3C);
        func_800C8CB8(*(s32*)(m + 0x34C), &sp30);
        sp20 = rand_iBounded(0xE6, 0x100);
        sp24 = rand_iBounded(0, 0x29);
        func_800C8FB0(*(s32*)(m + 0x348), sp20, sp24, rand_iBounded(0xE6, 0x100));
        sp20 = rand_iBounded(0xE6, 0x100);
        sp24 = rand_iBounded(0, 0x29);
        func_800C8FB0(*(s32*)(m + 0x34C), sp20, sp24, rand_iBounded(0xE6, 0x100));
    }
    else
    {
        func_800C8FE0(*(s32*)(m + 0x348), 0);
        func_800C8FE0(*(s32*)(m + 0x34C), 0);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/magnet/func_80801CD8_chfactorymagnet.s")
#else
// NONMATCHING: register numbers (s4-s8 vs s5-s8 here), frame 176 vs 168 and the stack slots of the two vec3f arrays
void func_80801CD8_chfactorymagnet(Actor* arg0)
{
    f32 sp9C[3];
    f32 sp90[3];
    f32 sp78[3];
    MagnetEntry* e;
    u8* m;
    void* p;
    f32 f20;
    s32 i;

    m = actor_getAdditionalMem(arg0, 1);
    func_808019F4_chfactorymagnet(arg0, sp9C, sp90);
    for (i = 0; i < 20; i++)
    {
        e = (MagnetEntry*)m + i;
        if (e->unk18 == 0)
        {
            continue;
        }
        f20 = func_800F12D4(e->unkC, e->unk10, 0.0f, 0.0f, 1.0f);
        p = func_800B53A4(1);
        if (0.5f < f20)
        {
            f20 = f20 - 0.5f;
            f20 = f20 + f20;
            func_800EFE50(sp78, (f32*)e, (e->unk18 == 1) ? sp9C : sp90, f20);
        }
        else
        {
            ml_vec3f_copy(sp78, (e->unk18 == 1) ? sp9C : sp90);
        }
        func_800BAA9C(p, e->unk14);
        func_800BA5B0(p, e->unk19, e->unk19);
        func_800BABB8(p, sp78, 0, 1.0f, &D_808029BC_chfactorymagnet);
    }
}
#endif

void func_80801E84_chfactorymagnet(MagnetActor* arg0)
{
    if (arg0->unk82 != 0)
    {
        _sumumbofx_entrypoint_1(arg0, 0);
    }
}

extern ActorData D_80802A04_chfactorymagnet;
ActorData* chfactorymagnet_entrypoint_1()
{
    return &D_80802A04_chfactorymagnet;
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/magnet/func_80801EBC_chfactorymagnet.s")
#else
// NONMATCHING: 1.2f constant is .rodata+164 not the R_ label; idx at sp+52 (orig sp+48); mul.s operand order and lwc1/mfc1 scheduling
void func_80801EBC_chfactorymagnet(Actor* arg0)
{
    f32 sp3C[3];
    f32 s;
    s32 idx;
    f32 t;
    Actor* v;

    if (flag_getValue(0xA06))
    {
        s = func_80103EF4(arg0) * 1.2f;
        ml_vec3f_assign_value(sp3C, arg0->position[0], arg0->position[1] + s * 0.5f, arg0->position[2] - s);
        idx = character_getActiveIndex();
        t = func_80013970(arg0->rotation[0]);
        func_800F4D74(idx, sp3C, s, s * 0.5f, t * s + s);
    }
    v = func_80106790(arg0->unk3C);
    arg0->rotation[0] = func_800F12D4(v->unk58, 0.0f, 0.75f, 0.0f, 90.0f);
}
#endif

extern ActorData D_80802A4C_chfactorymagnet;
ActorData* chfactorymagnet_entrypoint_2()
{
    return &D_80802A4C_chfactorymagnet;
}
extern s32 D_80802A94_chfactorymagnet;
extern s32 D_80802AA4_chfactorymagnet;
void func_80018820(s32, f32, f32);
void func_800C31DC(s32, f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/magnet/func_80801FB8_chfactorymagnet.s")
#else
// NONMATCHING: spill slot sp+40 vs 44, temp regs, load scheduling, .rodata vs R_ label
void func_80801FB8_chfactorymagnet(Actor* arg0)
{
    u8* p;

    p = (u8*)arg0;
    switch ((u32)*(u16*)(p + 0x72) >> 10) {
    case 1:
        break;
    case 2:
        if (timer_reachedValueInc(&arg0->unk58, 0.5f)) {
            p[0x9B] = 0xFF;
            func_80101FDC(arg0, 3);
        }
        break;
    case 3:
        func_80018820(0, 2.0f, 0.5f);
        break;
    case 4:
        p[0x9B] = (u32)ml_map_f(arg0->unk58, 0.5f, 0.0f, 0.0f, 255.0f);
        if (timer_reachedZero_dupe(&arg0->unk58)) {
            p[0x65] = p[0x65] & 0xFFFE;
            func_80101FDC(arg0, 1);
        }
        break;
    }
    p[0x28] = _subaddieaudioloop_entrypoint_7(p[0x28], p + 4, arg0->unk58 != 0.0f, &D_80802A94_chfactorymagnet, *(s32*)(p + 0x70) & 1);
    p[0x2C] = _subaddieaudioloop_entrypoint_7(p[0x2C], p + 4, arg0->unk58 != 0.0f, &D_80802AA4_chfactorymagnet, *(s32*)(p + 0x70) & 1);
    if (arg0->unk58 == 0.0f) {
        p[0x65] = p[0x65] & 0xFFFE;
    } else {
        p[0x65] |= 1;
        p[0x9B] = (u32)ml_map_f(arg0->unk58, 0.5f, 0.0f, 255.0f, 0.0f);
        func_800C31DC(p[0x28], ml_map_f(arg0->unk58, 0.5f, 0.0f, 1.1f, 0.9f));
        func_800C31DC(p[0x2C], ml_map_f(arg0->unk58, 0.5f, 0.0f, 1.1f, 0.9f));
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/magnet/func_808022D8_chfactorymagnet.s")
#else
// NONMATCHING: temp registers t6/t7 vs t7/t8 around the 0x65 byte or
s32 func_808022D8_chfactorymagnet(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 0x1F:
        func_801015D0(arg0);
        func_800DF830(2);
        return 1;
    case 0xA:
        *(u8*)((u8*)arg0 + 0x65) |= 1;
        func_80101FDC(arg0, 2);
        func_800187B4(0, 1.0f, 2.0f, 0.5f);
        return 1;
    case 0x4F:
        func_80101FDC(arg0, 4);
        func_800187B4(0, 2.0f, 1.0f, 0.5f);
        return 1;
    default:
        return 0;
    }
}
#endif

extern ActorData D_80802AB4_chfactorymagnet;
ActorData* chfactorymagnet_entrypoint_3()
{
    return &D_80802AB4_chfactorymagnet;
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/magnet/func_80802390_chfactorymagnet.s")
#else
// NONMATCHING: dispatch on the state keeps a copy of the state (extra move, bnel instead of beq), frame 80 vs 72, andi 0xFE vs 0xFFFE on the byte (same result)
void func_80802390_chfactorymagnet(Actor* arg0)
{
    u8* p;
    Actor* a;
    s32 s;
    s32 v;
    f32 r;

    p = (u8*)arg0;
    s = (u32)*(u16*)(p + 0x72) >> 10;
    if (s == 1)
    {
        if (timer_reachedZero_dupe(&arg0->unk58))
        {
            a = _subaddiefind_entrypoint_2(0x3F5, 0);
            if (((u32)*(u16*)((u8*)a + 0x72) >> 10) == 0x11)
            {
                func_800BBCB8(p + 0x28, p + 0x18, 1.0f, 10, &D_80802AFC_chfactorymagnet);
                func_800BBCB8(p + 0x18, p + 0x28, 1.0f, 10, &D_80802AFC_chfactorymagnet);
                *(s32*)(p + 0x24) = func_800C8A98();
                func_800C8D4C(*(s32*)(p + 0x24), &D_80802B50_chfactorymagnet);
                func_800C8FE0(*(s32*)(p + 0x24), 1);
                func_800C8F64(*(s32*)(p + 0x24), 15);
                func_800C8CB8(*(s32*)(p + 0x24), (Vec3f*)(p + 4));
                func_800C8FB0(*(s32*)(p + 0x24), 0xC8, 0xC8, 0xFF);
                r = rand_fBounded(0.5f, 1.25f);
                *(f32*)(p + 0x34) = r;
                *(f32*)(p + 0x58) = r;
                func_80101FDC(arg0, 2);
                p[0x65] |= 1;
            }
            else
            {
                r = rand_fBounded(2.0f, 20.0f);
                *(f32*)(p + 0x34) = r;
                *(f32*)(p + 0x58) = r;
            }
        }
    }
    else if (s == 2)
    {
        if (timer_reachedZero_dupe(&arg0->unk58))
        {
            _subaddieaudioloop_entrypoint_2(arg0);
            func_800C8B84(*(s32*)(p + 0x24));
            *(s32*)(p + 0x24) = 0;
            func_80101FDC(arg0, 1);
            r = rand_fBounded(2.0f, 20.0f);
            *(f32*)(p + 0x34) = r;
            *(f32*)(p + 0x58) = r;
            p[0x65] &= 0xFE;
        }
        else
        {
            v = func_8001210C(1);
            func_800C8FB0(*(s32*)(p + 0x24), v ? 0xC8 : 0xA0, v ? 0xC8 : 0xA0, v ? 0xFF : 0xC8);
            _subaddieaudioloop_entrypoint_4(arg0, p + 4, 1, &D_80802B58_chfactorymagnet);
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/magnet/func_808025B4_chfactorymagnet.s")
#else
// NONMATCHING: the 0x95 loop is laid out differently (loop-end test, register and stack slots); the original keeps two dead float stores (sp50/sp54), this C only makes the two rand_f calls; the 0xFFFE mask is 0xFE
s32 func_808025B4_chfactorymagnet(Actor* arg0, s32 arg1, s32 arg2)
{
    u8* p;
    s32 sp60[20];
    s32 n;
    s32 i;
    s32 r;
    f32 f44;
    f32 spd;
    f32 sp48[3];

    p = (u8*)arg0;
    if (arg1 == 0x1F)
    {
        *(u8*)(p + 0x9B) = (u32)ml_map_f(arg0->unk58, *(f32*)(p + 0x34), 0.0f, 255.0f, 50.0f);
        func_801015D0(arg0);
        func_800DF744(1, 1);
        r = rand_iBounded(1, 5);
        func_800DF744(2, r);
        return 1;
    }
    if (arg1 == 0x95)
    {
        n = _gccubesearch_entrypoint_9(0x511, sp60, 0x14);
        if (n <= 0)
        {
            actor_mark_delete(arg0);
            return 0;
        }
        for (i = 0; i < n; i++)
        {
            if (_gspropctrl_entrypoint_8(sp60[i]) == (s32)(((u32)*(u16*)(p + 0x76)) >> 7))
            {
                f44 = func_80103EAC(arg0);
                rand_f();
                rand_f();
                _gspropctrl_entrypoint_11(sp60[i], (f32*)(p + 0x18));
                ml_vec3f_copy((f32*)(p + 0x28), (f32*)(p + 4));
                func_800F18FC((f32*)(p + 4), (f32*)(p + 0x18), sp48);
                *(f32*)(p + 0x44) = sp48[0];
                *(f32*)(p + 0x48) = sp48[1];
                spd = ml_vec3f_distance((f32*)(p + 0x28), (f32*)(p + 0x18)) / f44;
                *(f32*)(p + 0x38) = spd;
                ml_translateAngleDist_3D((f32*)(p + 4), sp48[0], sp48[1], -spd);
                p[0x65] &= 0xFE;
                *(f32*)(p + 0x34) = rand_fBounded(2.0f, 20.0f);
                *(f32*)(p + 0x58) = *(f32*)(p + 0x34);
                return 1;
            }
        }
        actor_mark_delete(arg0);
        return 0;
    }
    return 0;
}
#endif

void func_8080281C_chfactorymagnet(MagnetActor* arg0)
{
    if (arg0->unk24 != 0)
    {
        func_800C8B84(arg0->unk24);
    }
}

extern ActorData D_80802B68_chfactorymagnet;
ActorData* chfactorymagnet_entrypoint_4()
{
    return &D_80802B68_chfactorymagnet;
}
