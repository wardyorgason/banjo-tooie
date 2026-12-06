#include "ba/setup.h"

s32 _gemarkersDll_entrypoint_1();
s32 _gccubesearch_entrypoint_14(s32, s32);
s32 func_800A9C98();
void ml_vec3f_copy(f32 *, f32 *);
s32 func_800C6A7C(f32 *, f32 *, f32 *, s32);
s32 map_getCurrent(void);
s32 func_800EA090(void);
int func_800DB9B0(void);
s32 flag_getValue(s32);
void func_800A0FF0(PlayerState *);
s32 player_getTransformation(PlayerState *);
void func_80800140_basetup(f32 *);
PlayerState *character_getPlayerState(s32);
s32 _badata_entrypoint_35(PlayerState *);
s32 func_800EA068(s32);
u8 func_8009E958(void);
s32 ability_getValue(s32);
void func_800A3544(PlayerState *, s32);
void bs_setState(PlayerState *, s32);
s32 _bashoes_entrypoint_1(PlayerState *);
void _bashoes_entrypoint_6(PlayerState *, s32);
s32 func_800F40EC(PlayerState *);
f32 func_8009E97C(void);
f32 func_8009E988(void);
void bastatetimer_set(PlayerState *, s32, f32);
s32 func_8009EA64(void);
u8 func_8009EA20(void);
s32 _badata_entrypoint_33(PlayerState *);
void func_80800008_basetup(PlayerState *);
void func_80800080_basetup(PlayerState *);
void func_8009EB18(s32);
void func_8009E9D8(s32);
s32 bs_getSplitStatus(void);
s32 func_8008DAA8(PlayerState *);
s32 bs_getCurrentState(PlayerState *);
u32 character_getActiveIndex(void);
s32 character_includedInTransformMask(s32, s32);
s32 player_isSplitUp(PlayerState *);
void func_800F457C(PlayerState *, s32);
s32 _badrone_entrypoint_29(PlayerState *);
s32 func_800F8DA8(s32);
void func_800F8D50(s32, s32);
void func_800F8128(s32);
void func_808002D4_basetup(PlayerState *);
s32 _glcutDll_entrypoint_1(void);
s32 func_800F99FC(void);
s32 func_800F99E8(void);
u8 func_800F8B7C(void);
f32 func_800F8A50(void);
void _plcamera_entrypoint_13(s32, f32);
s32 func_800F89E4(s32, f32 *);
void func_800F452C(PlayerState *, f32 *);
void yaw_setIdeal(PlayerState *, f32);
void yaw_applyIdeal(PlayerState *);
s32 func_808006F0_basetup();
s32 func_8080071C_basetup(s32);
s32 func_80800534_basetup(PlayerState *);
s32 func_80800778_basetup(PlayerState *);
s32 _gclevel_entrypoint_4(s32);
void func_800F44DC(PlayerState *, s32);
s32 _sudeathmatch_entrypoint_0(s32, f32 *, f32 *);
void func_8009EB0C(f32);
u8 func_8009E994(void);
void player_setTransformation(PlayerState *, s32);
void func_80092778(PlayerState *);
void _gspropctrl_entrypoint_11(s32, f32 *);
s32 _gspropctrl_entrypoint_12(s32);
s32 _gspropctrl_entrypoint_13(s32);
u8 func_8009EA4C(void);
s32 func_8009EAD0(s32);
void func_800F497C(s32);
void func_800F49D4(s32, void *, s32);
void func_800F4A8C(s32, f32 *, f32);
extern void _basetup_entrypoint_1();
extern u8 D_8012762C;

s32 basetup_entrypoint_0() 
{
    return 0x4;
}

void func_80800008_basetup(PlayerState* arg0)
{
    s32 map;
    s32 unk;

    map = map_getCurrent();
    unk = func_800EA090();
    if (func_800DB9B0() == 0) {
        if ((map == 0x13A && unk == 0xE) || (map == 0x136 && unk == 0x1B)) {
            if (flag_getValue(0x327) != 0) {
                func_800A0FF0(arg0);
            }
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/setup/func_80800080_basetup.s")
#else
// NONMATCHING: order only - the 0xB transform test is scheduled after the first block
void func_80800080_basetup(PlayerState *arg0)
{
    s32 shoe;
    s32 transform;

    shoe = _bashoes_entrypoint_1(arg0);
    if (func_800F40EC(arg0) == 0) {
        return;
    }
    transform = player_getTransformation(arg0);
    if (transform == 1) {
        if (shoe == 2 || shoe == 3 || shoe == 4 || shoe == 5) {
            _bashoes_entrypoint_6(arg0, 1);
        }
        return;
    }
    if (transform == 0xB) {
        if (shoe == 3 || shoe == 4 || shoe == 5) {
            _bashoes_entrypoint_6(arg0, 2);
        }
    }
}
#endif

void func_80800140_basetup(f32 *arg0)
{
    f32 sp24[3];
    f32 sp18[3];

    ml_vec3f_copy(sp18, arg0);
    arg0[1] -= 1000.0f;
    func_800C6A7C(sp18, arg0, sp24, 0x420025);
}

void func_80800194_basetup(PlayerState *arg0, f32 *arg1, f32 *arg2)
{
    s32 transform;
    s32 map;
    s32 unk;

    transform = player_getTransformation(arg0);
    map = map_getCurrent();
    unk = func_800EA090();
    if (func_800DB9B0() == 0) {
        if ((map == 0x112 && unk == 0xF) || (map == 0x116 && unk == 2)) {
            if (transform == 0x12) {
                func_80800140_basetup(arg1);
                func_80800140_basetup(arg2);
            }
        }
    }
}

void basetup_entrypoint_1(s32 arg0, s32 arg1)
{
    PlayerState *state;
    s32 var_s0;
    s32 var_v1;

    state = character_getPlayerState(arg1);
    var_s0 = _badata_entrypoint_35(state);
    var_v1 = func_800EA068(8);
    switch (func_8009E958()) {
    case 1:
        if (var_v1 != 0) {
            if (ability_getValue(0x15) != 0) {
                var_s0 = 0xC8;
            }
        }
        break;
    case 9:
        if (var_v1 != 0) {
            var_s0 = 0xCB;
        } else {
            var_s0 = 0xC9;
        }
        break;
    }
    func_800A3544(state, 0);
    bs_setState(state, var_s0);
}

void func_808002D4_basetup(PlayerState *arg0)
{
    bastatetimer_set(arg0, 2, func_8009E97C());
    bastatetimer_set(arg0, 3, func_8009E988());
    if (func_8009EA64() != 0) {
        bs_setState(arg0, _badata_entrypoint_33(arg0));
    } else if (func_8009EA20() != 0) {
        bs_setState(arg0, 0x11E);
    } else {
        func_80800008_basetup(arg0);
        bs_setState(arg0, _badata_entrypoint_35(arg0));
    }
    func_80800080_basetup(arg0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/setup/func_80800394_basetup.s")
#else
// NONMATCHING: sltiu compare materialisation + spill slots only (same logic)
void func_80800394_basetup(PlayerState *arg0)
{
    s32 split;
    s32 unk30;
    s32 transform;
    s32 transform2;
    s32 state;
    s32 idx;
    s32 ret;

    split = (bs_getSplitStatus() == 3);
    unk30 = func_8008DAA8(arg0);
    transform = player_getTransformation(arg0);
    state = bs_getCurrentState(arg0);
    if (unk30 != 0) {
        if (state == 0) {
            func_808002D4_basetup(arg0);
        }
    } else {
        if (state == 0) {
            func_808002D4_basetup(arg0);
        }
    }
    if (unk30 == 0) {
        transform2 = player_getTransformation(arg0);
        idx = character_getActiveIndex();
        if (character_includedInTransformMask(idx, 0x10000)) {
            if (player_isSplitUp(arg0) && transform2 == 0xA) {
                func_800F457C(arg0, 2);
            } else {
                bs_setState(arg0, _badrone_entrypoint_29(arg0));
            }
        } else if (split) {
            bs_setState(arg0, 0xED);
        } else {
            func_800F457C(arg0, 2);
        }
        if (func_800F8DA8(transform2)) {
            func_800F8D50(arg0->unk184, transform2);
        }
    } else {
        ret = 0;
        if (transform == 0xB) {
            if (split) {
                ret = 1;
            }
        } else if (transform == 0xE) {
            ret = 1;
        } else if (transform == 0x11) {
            ret = 1;
        }
        if (ret != 0) {
            func_800F8128(arg0->unk184);
        }
    }
}
#endif

s32 func_80800534_basetup(PlayerState *arg0)
{
    f32 sp2C[3];

    if (func_800DB9B0() != 0 || _glcutDll_entrypoint_1() != 0) {
        func_80800394_basetup(arg0);
        return 1;
    }
    if (func_8008DAA8(arg0) == 0) {
        func_80800394_basetup(arg0);
        if (func_800F99FC() == 0 && func_800F99E8() == 0 && func_800F8B7C() != 0 && player_isSplitUp(arg0) != 0) {
            _plcamera_entrypoint_13(arg0->unk184, func_800F8A50());
        }
        return 1;
    }
    if (func_800F99FC() != 0) {
        if (player_getTransformation(arg0) == 0xA) {
            func_808002D4_basetup(arg0);
        }
        return 1;
    }
    if (func_800F99E8() != 0) {
        func_80800394_basetup(arg0);
        return 1;
    }
    if (func_800F8B7C() != 0 && player_isSplitUp(arg0) != 0) {
        func_800F89E4(player_getTransformation(arg0), sp2C);
        func_800F452C(arg0, sp2C);
        yaw_setIdeal(arg0, func_800F8A50());
        yaw_applyIdeal(arg0);
        _plcamera_entrypoint_13(arg0->unk184, func_800F8A50());
        func_80800394_basetup(arg0);
        return 1;
    }
    if (func_8009EA64() != 0) {
        func_80800394_basetup(arg0);
        return 1;
    }
    return 0;
}

s32 func_808006F0_basetup() 
{
    return _gccubesearch_entrypoint_14(_gemarkersDll_entrypoint_1(), 0);
}

s32 func_8080071C_basetup(s32 arg0)
{
    s32 a2 = 0x52;

    if (func_800A9C98() != 0) {
        return 0;
    }
    if (arg0 > 0) {
        if (arg0 < 0x29) {
            a2 = arg0 + 0x52;
        }
    }
    return _gccubesearch_entrypoint_14(a2, 0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/setup/func_80800778_basetup.s")
#else
// NONMATCHING: register allocation/spill slot only ($s0 vs 28(sp)), same logic
s32 func_80800778_basetup(PlayerState *arg0)
{
    s32 s0;

    s0 = func_8009E958();
    switch (s0) {
    case 1:
        if (func_800EA068(8) != 0) {
            if (ability_getValue(0x15) != 0) {
                s0 = 9;
            }
        }
        break;
    case 9:
        if (map_getCurrent() == 0x116) {
            func_8009EB18(0);
            s0 = 1;
        }
        break;
    }
    if (func_800EA068(0x40) != 0) {
        switch (map_getCurrent()) {
        case 0x182:
            s0 = 0xC;
            break;
        case 0x188:
            s0 = 6;
            break;
        default:
            s0 = 9;
            break;
        }
        func_8009E9D8(s0);
    }
    return s0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/setup/basetup_entrypoint_2.s")
#else
// NONMATCHING: stack slots of sp28/sp2C shifted by 4 (frame size same), .rodata vs R_ label
void basetup_entrypoint_2(PlayerState *arg0)
{
    s32 b;
    s32 c;
    s32 a;
    f32 sp50[3];
    f32 yaw;
    f32 sp40[3];
    s32 trans;
    f32 sp2C[3];
    f32 sp28;

    if (player_getTransformation(arg0) == 4 || _gclevel_entrypoint_4(1) != 0) {
        func_800F44DC(arg0, 0);
        return;
    }
    if (func_80800534_basetup(arg0) != 0) {
        return;
    }
    a = func_800EA090();
    b = func_808006F0_basetup(a);
    if (b != 0) {
        c = func_8080071C_basetup(a);
    } else {
        if (_sudeathmatch_entrypoint_0(arg0->unk184, sp50, sp40) != 0) {
            yaw = sp40[1];
        } else if (b == 0) {
            func_800F44DC(arg0, 0);
            return;
        }
        c = 0;
    }
    trans = func_80800778_basetup(arg0);
    if (trans == 9) {
        _bashoes_entrypoint_6(arg0, 1);
        func_8009EB0C(0.0f);
        if (c != 0 && func_8009E994() == 0) {
            trans = func_8009E958();
        } else {
            func_800A3544(arg0, D_8012762C == 0x1B ? 1 : 0);
        }
    }
    player_setTransformation(arg0, trans);
    func_80092778(arg0);
    func_800F44DC(arg0, 0);
    if (b != 0) {
        _gspropctrl_entrypoint_11(b, sp50);
        yaw = (f32)_gspropctrl_entrypoint_12(b);
    }
    func_800F44DC(arg0, 1);
    **(s32 **)((u8 *)arg0 + 0x100) = -1;
    if (func_8009EA4C() == 2) {
        if (func_800EA068(8) != 0 && ability_getValue(0x15) != 0) {
            func_8009EAD0(1);
        } else {
            yaw = yaw + 180.0f;
        }
    }
    yaw_setIdeal(arg0, yaw);
    yaw_applyIdeal(arg0);
    if (c != 0) {
        sp28 = 1.0f;
        if (func_800EA068(4) != 0) {
            sp28 = (f32)_gspropctrl_entrypoint_13(c) * 0.1f;
        }
        _gspropctrl_entrypoint_11(c, sp2C);
        func_80800194_basetup(arg0, sp2C, sp50);
        func_800F452C(arg0, sp2C);
        func_808002D4_basetup(arg0);
        func_800F497C(arg0->unk184);
        func_800F49D4(arg0->unk184, _basetup_entrypoint_1, arg0->unk184);
        func_800F4A8C(arg0->unk184, sp50, sp28);
    } else {
        func_800F452C(arg0, sp50);
        func_808002D4_basetup(arg0);
    }
}
#endif

void basetup_entrypoint_3(s32 arg0) {}

void basetup_entrypoint_4(s32 arg0) {}
