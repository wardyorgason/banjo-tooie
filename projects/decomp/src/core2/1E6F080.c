#include "core2/1E6F080.h"

extern f32 D_80124DFC;
extern f32 D_80124DF0;
extern f32 D_80126E38;
extern f32 D_80126E3C;
extern f32 D_80126E40;
extern f32 D_80126E44;
extern f32 D_80126E48;
extern f32 D_80126E4C;
extern f32 D_80126E50[];
extern f32 D_80126E5C[];
extern f32 D_80124DF4;
extern f32 D_80124DF8;
extern s16 D_80126D20[];
s32 func_800BED70(f32*, f32*, s16**, s32, f32);
void func_800967C8(f32*, f32*, f32*, f32*);
extern Unk80126E30 D_80126E30[];
s32 func_800BEAAC(f32*, f32*);
void func_800C68E8(UNKfunc_800C68A0_ARG0*, s32, f32);
void func_800D4584(ba_unknown_94_s*, f32*, f32*, f32*);
void func_800FB508(void*, void*);
void _bahitspline_entrypoint_2(PlayerState*);

s32 func_80095790() 
{
    return sizeof(ba_unknown_94_s);
}

void func_80095798(PlayerState* arg0) {
    s32 t1;
    s32 t2;
    f32 sp3C;
    f32 sp38;
    f32 temp_f0;
    f32 sp30;
    f32 var_f2;

    sp38 = func_800985B8(arg0);
    temp_f0 = func_8009864C(arg0);
    var_f2 = arg0->unk94->unk78[1];
    if (temp_f0 < var_f2) {
        arg0->unk94->unk78[1] = temp_f0;
        var_f2 = arg0->unk94->unk78[1];
    }
    if (var_f2 < sp38) {
        arg0->unk94->unk78[1] = sp38;
    }
    func_80098590(arg0, &sp3C);
    func_800F1E6C(arg0->unk94->unk78, &sp3C, &sp30);
    if (mlAbsF(func_800F1DCC(sp30, yaw_get(arg0))) > 1.0f) {
        yaw_setIdeal(arg0, sp30);
        yaw_applyIdeal(arg0);
    }
}

void func_80095870(PlayerState* arg0, f32* arg1, f32* arg2) {
    *arg1 = arg0->unk94->unk4;
    *arg2 = arg0->unk94->unk8;
}

s32 func_8009588C(PlayerState* arg0) {
    return arg0->unk94->unk14;
}

u8 func_80095898(PlayerState* arg0) {
    return arg0->unk94->unkA2;
}

s32 func_800958A4(PlayerState* arg0, f32 arg1, f32 arg2) {
    s32 var_v1;
    f32 sp28[3];
    f32 sp1C[3];

    player_getCoords(arg0, sp28);
    sp28[1] += arg1;
    if (func_800C6C94(sp28, arg2, sp1C, arg0->unk94->unk14) != 0) {
        var_v1 = 1;
    } else {
        var_v1 = 0;
    }
    return var_v1;
}

void func_8009590C(PlayerState* arg0, f32 arg1) {
    if (arg1 == 0.0f) {
        func_800C68A0(arg0->unk94->unk0, 56.0f);
        return;
    }
    func_800C68A0(arg0->unk94->unk0, arg1);
}

void func_80095964(PlayerState* arg0, s32 arg1) {
    if (arg1 != 0) {
        func_80095A08(arg0, 8, 1);
        func_80095A08(arg0, 4, 0);
        return;
    }
    func_80095A08(arg0, 8, 0);
    func_80095A08(arg0, 4, 1);
}

void func_800959C8(PlayerState* arg0, f32 arg1, f32 arg2) {
    arg0->unk94->unk64 = arg1;
    arg0->unk94->unk4 = arg0->unk94->unk64;
    arg0->unk94->unk68 = arg2;
    arg0->unk94->unk8 = arg0->unk94->unk68;
}

void func_800959FC(PlayerState* arg0, s32 arg1) {
    arg0->unk94->unk14 = arg1;
}

void func_80095A08(PlayerState* arg0, s32 arg1, s32 arg2) {
    ba_unknown_94_s* temp_v0;
    ba_unknown_94_s* temp_v0_2;

    if (arg2 != 0) {
        temp_v0 = arg0->unk94;
        temp_v0->unk14 |= arg1;
        return;
    }
    temp_v0_2 = arg0->unk94;
    temp_v0_2->unk14 &= ~arg1;
}

void func_80095A40(PlayerState* arg0) {
    func_800959C8(arg0, 80.0f, 35.0f);
}

void func_80095A64(PlayerState* arg0) {
    arg0->unk50 = 0;
}

void func_80095A6C(s32 arg0, PlayerState* arg1) {
    arg1->unk50 = arg0;
}

void func_80095A74(PlayerState* arg0, s32 arg1) {
    if (map_getCurrent() == 0xB8) {
        if (arg1 != 0) {
            func_80095A08(arg0, 8, 1);
            return;
        }
        func_80095A08(arg0, 8, 0);
    }
}

void func_80095AD0(PlayerState* arg0) {
    u8 temp_v0;

    arg0->unk94->unkA3 = 0;
    temp_v0 = arg0->unk94->unkA3;
    arg0->unk94->unk54 = temp_v0;
    arg0->unk94->atSurface = temp_v0;
    arg0->unk94->unk18[0] = temp_v0;
    arg0->unk94->unk56 = temp_v0;
    arg0->unk94->touchingWater = temp_v0;
    func_800959FC(arg0, 0x400005);
    arg0->unk94->unk0 = func_800C5A38();
    ml_vec3f_clear(arg0->unk94->unk90);
    ml_vec3f_clear(arg0->unk94->unk78);
    ml_vec3f_clear(arg0->unk94->unk84);
    ml_vec3f_clear(arg0->unk94->unk44);
    arg0->unk94->unk1C = 0;
    arg0->unk94->unkA2 = 0;
    func_80095A40(arg0);
    arg0->unk94->unk4 = arg0->unk94->unk64;
    arg0->unk94->unk8 = arg0->unk94->unk68;
    func_80096254(arg0, 1);
    func_8009590C(arg0, 0.0f);
    arg0->unk94->unk9C = 0;
    func_800961AC(arg0, 1);
    baflag_clear(arg0, BA_FLAG_1_ON_FLIGHT_PAD);
    baflag_clear(arg0, BA_FLAG_2_ON_SPRING_PAD);
    arg0->unk94->unkC = func_80095A6C;
    arg0->unk94->unk10 = func_80095A64;
    arg0->unk94->unkA4 = 0;
}

void func_80095C10(PlayerState* arg0) {
    func_800C5BA4(arg0->unk94->unk0);
}

f32 func_80095C34(f32 arg0, f32 arg1, f32 arg2) {
    if (arg1 < arg0) {
        arg1 = ml_min_f(arg0, arg1 + arg2);
    } else if (arg0 < arg1) {
        arg1 = ml_max_f(arg0, arg1 - arg2);
    }
    return arg1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E6F080/func_80095C94.s")
#else
// NONMATCHING: stack slots of the three spilled temporaries (0x2C/0x34/0x38 in the original), .rodata vs jtbl_80124DC0
void func_80095C94(PlayerState* arg0) {
    f32 sp5C[3];
    f32 sp50[3];
    f32 sp44[3];
    f32 sp40;
    f32 sp34;
    f32 sp2C;
    f32 sp30;
    s32 var_a1;
    UNKfunc_800C68A0_ARG0* sp38;

    arg0->unk94->unkA4 = 1;
    arg0->unk94->unk50 = 0;
    if (func_80091E80(arg0, 4) == 0) {
        return;
    }
    if (func_8008E454(arg0) == 0) {
        return;
    }
    player_getCoords(arg0, sp5C);
    if (func_800BEAAC(sp5C, &sp40) != 0) {
        func_800C68E8(arg0->unk94->unk0, 1, sp40);
    } else {
        func_800C68E8(arg0->unk94->unk0, 0, sp40);
    }
    arg0->unk94->atSurface = 0;
    arg0->unk94->unk54 = 0;
    arg0->unk94->unk55 = 0;
    arg0->unk94->unk1C = 0;
    arg0->unk94->unk18[0] = arg0->unk94->unk56;
    func_800CB840(1, arg0->unk184);
    arg0->unk94->unk4 = func_80095C34(arg0->unk94->unk64, arg0->unk94->unk4, 1.0f);
    arg0->unk94->unk8 = func_80095C34(arg0->unk94->unk68, arg0->unk94->unk8, 1.0f);
    switch (arg0->unk94->unk9C) {
    case 1:
    case 3:
    case 4:
    case 9:
        player_getCoords(arg0, arg0->unk94->unk78);
        func_8009C15C(arg0, arg0->unk94->unk84);
        if (arg0->unk94->unk9C == 3) {
            sp38 = arg0->unk94->unk0;
            if (func_800C670C(sp38) != 0) {
                sp34 = func_800C67D8(sp38);
                sp30 = func_800A0E58(arg0);
                if ((sp34 - sp30) < arg0->unk94->unk78[1]) {
                    arg0->unk94->unk78[1] = sp34 - sp30;
                    arg0->unk94->atSurface = 1;
                    baphysics_set_vertical_velocity(arg0, 1.0f);
                }
            }
        }
        ml_getdiff_vec3f((f32*)arg0->unk94->unk58, arg0->unk94->unk78, arg0->unk94->unk84);
        func_800D4584(arg0->unk94, arg0->unk94->unk84, arg0->unk94->unk78, (f32*)arg0->unk94->unk58);
        player_setCoords(arg0, arg0->unk94->unk78);
        break;
    case 5:
        player_getCoords(arg0, arg0->unk94->unk78);
        func_8009C15C(arg0, arg0->unk94->unk84);
        ml_getdiff_vec3f((f32*)arg0->unk94->unk58, arg0->unk94->unk78, arg0->unk94->unk84);
        func_800D4584(arg0->unk94, arg0->unk94->unk84, arg0->unk94->unk78, (f32*)arg0->unk94->unk58);
        func_80095798(arg0);
        player_setCoords(arg0, arg0->unk94->unk78);
        break;
    case 7:
        func_800978A4(arg0);
        break;
    case 8:
        func_80096768(arg0);
        break;
    case 10:
        _bahitspline_entrypoint_2(arg0);
    case 2:
    case 6:
        arg0->unk94->unk54 = 0;
        arg0->unk94->unk55 = 0;
        arg0->unk94->unk56 = 0;
        break;
    default:
        break;
    }
    if (func_800C670C(arg0->unk94->unk0) != 0) {
        sp2C = func_800C67D8(arg0->unk94->unk0);
        arg0->unk94->touchingWater = arg0->unk94->unk78[1] < sp2C;
    }
    if (func_80096530(arg0) != 0) {
        arg0->unk94->unk56 = 1;
    }
    if (arg0->unk94->touchingWater != 0
        && arg0->unk94->unk78[1] < (func_800C67D8(arg0->unk94->unk0) - func_800A0E58(arg0))) {
        func_80096254(arg0, 3);
        if (arg0->unk94->unk56 != 0) {
            if (baphysics_get_vertical_velocity(arg0) < 0.0f) {
                baphysics_set_vertical_velocity(arg0, -1.0f);
            }
        }
    } else if (arg0->unk94->unk56 != 0) {
        func_80096260(arg0);
        if (baphysics_get_vertical_velocity(arg0) < 0.0f) {
            if ((func_80096628(arg0) & 0x8000) == 0) {
                baphysics_set_vertical_velocity(arg0, -1.0f);
            }
        }
    } else {
        func_80096254(arg0, 1);
    }
    if (arg0->unk94->unkA2 != 0) {
        player_setCoords(arg0, sp5C);
    }
    func_800CB870();
    if (arg0->unk94->unk54 != 0) {
        arg0->unk94->unkA3 = ml_min_i(arg0->unk94->unkA3 + 1, 3);
    } else {
        arg0->unk94->unkA3 = 0;
    }
    func_8009C15C(arg0, sp44);
    player_getCoords(arg0, sp50);
    ml_getdiff_vec3f(arg0->unk94->unk90, sp50, sp44);
    var_a1 = arg0->unk94->unk1C;
    if (var_a1 != 0) {
        func_800FB508(arg0->unk94->unk6C, (void*)var_a1);
        arg0->unk94->unk1C = (s32)arg0->unk94->unk6C;
    }
    baflag_clear(arg0, BA_FLAG_1_ON_FLIGHT_PAD);
    baflag_clear(arg0, BA_FLAG_2_ON_SPRING_PAD);
    if (arg0->unk94->unk50 != 0) {
        if (player_isStable(arg0) != 0) {
            func_8010114C(arg0->unk94->unk50, 0x91, arg0->unk184);
        }
    }
}
#endif

void func_800961A0(PlayerState* arg0, s32 arg1) {
    arg0->unk94->unkA2 = (u8) arg1;
}

void func_800961AC(PlayerState* arg0, s32 arg1) {
    switch (arg0->unk94->unk9C) {
    case 7:
        func_80097858(arg0);
        break;
    case 0xA:
        _bahitspline_entrypoint_0(arg0);
        break;
    }
    arg0->unk94->unk9C = arg1;
    switch (arg1) {
    case 7:
        func_8009788C(arg0);
        break;
    case 0xA:
        _bahitspline_entrypoint_1((s32) arg0);
        break;
    }
}

void func_80096254(PlayerState* arg0, s32 arg1) {
    arg0->unk94->unkA8 = arg1;
}

void func_80096260(PlayerState* arg0) {
    if (func_800C84B0(func_80096628(arg0)) == 0x18) {
        func_80096254(arg0, 4);
    } else {
        func_80096254(arg0, 2);
    }
}

void func_800962B0(PlayerState* arg0, s32 arg1) {
    func_800C68D4(arg0->unk94->unk0, arg1);
}

f32 func_800962D4(PlayerState* arg0) {
    f32 sp1C;

    sp1C = player_getCoordVertical(arg0);
    return sp1C - func_800C6784(arg0->unk94->unk0);
}

f32 func_8009630C(PlayerState* arg0) {
    f32 temp;
    f32 sp20;
    f32 sp1C;

    sp1C = player_getCoordVertical(arg0);
    sp20 = func_800C6784(arg0->unk94->unk0);
    return sp1C - ml_max_f(temp = sp20, func_800C67D8(arg0->unk94->unk0));
}

//Get the height of the ground beneath the player's feet
f32 player_getGroundHeight(PlayerState* arg0) {
    return func_800C6784(arg0->unk94->unk0);
}

s32 func_80096388(PlayerState* arg0) {
    return arg0->unk94->unk9C;
}

void func_80096394(PlayerState* arg0, f32* arg1) {
    ml_vec3f_copy(arg1, arg0->unk94->unk90);
}

void func_800963C0(PlayerState* arg0, f32 arg1[3]) {
    func_800C675C(arg0->unk94->unk0, arg1);
}

f32 func_800963E4(PlayerState* arg0) {
    f32 sp1C[3];

    func_800963C0(arg0, sp1C);
    return func_80013A7C(sp1C[1]);
}

s32 func_8009640C(PlayerState* arg0) {
    ba_unknown_94_s* temp_v1;
    s32 var_v0;

    temp_v1 = arg0->unk94;
    var_v0 = (u32)temp_v1->unk18[0] < 1;
    if (var_v0 != 0) {
        var_v0 = temp_v1->unk18[0x3E] != 0;
        return temp_v1->unk18[0x3E] != 0;
    }
}

s32 func_80096434(PlayerState* arg0) {
    return arg0->unk94->unk74;
}

void func_80096440(PlayerState* arg0, f32* arg1) {
    ml_vec3f_copy(arg1, arg0->unk94->unk44);
}

void func_8009646C(PlayerState* arg0, f32 arg1[3][3]) {
    s32 i;

    for (i = 0; i < 3; i++) {
        ml_vec3f_copy(arg1[i], arg0->unk94->unk20[i]);
    }
}

s32 func_800964D0(PlayerState* arg0) {
    return arg0->unk94->unkA8;
}

//Get the water level beneath or above the player
f32 player_getWaterHeight(PlayerState* arg0) {
    return func_800C67D8(arg0->unk94->unk0);
}

s32 player_atWaterSurface(PlayerState* arg0) {
    return arg0->unk94->atSurface;
}

s32 func_8009650C(PlayerState* arg0) {
    return (s32) arg0->unk94->unk55;
}

s32 func_80096518(PlayerState* arg0) {
    return (s32) arg0->unk94->unk56;
}

s32 player_touchingWater(PlayerState* arg0) {
    return arg0->unk94->touchingWater;
}

s32 func_80096530(PlayerState* arg0) {
    return arg0->unk94->unkA3 == 3;
}

s32 func_80096544(PlayerState* arg0) {
    return func_800C670C(arg0->unk94->unk0);
}

s32 func_80096568(PlayerState* arg0, s32 arg1) {
    return arg1 == (func_800C6744(arg0->unk94->unk0) & 0x1F00);
}

s32 func_8009659C(PlayerState* arg0, s32 arg1) {
    return func_800C6744(arg0->unk94->unk0) & arg1;
}

s32 func_800965C8(PlayerState* arg0) {
    return arg0->unk94->unkA4;
}

Unk80132ED0* func_800965D4(PlayerState* arg0) {
    return arg0->unk94->unk50;
}

void func_800965E0(PlayerState* arg0, void* arg1) {
    func_800C67F8(arg0->unk94->unk0, arg1);
}

void func_80096604(PlayerState* arg0, f32 arg1[3][3]) {
    func_800C6840(arg0->unk94->unk0, arg1);
}

s32 func_80096628(PlayerState* arg0) {
    return func_800C6744(arg0->unk94->unk0);
}

s32 func_8009664C(PlayerState* arg0) {
    return func_800C674C(arg0->unk94->unk0);
}

s32 func_80096670(PlayerState* arg0) {
    return func_800C67C8(arg0->unk94->unk0);
}

s32 func_80096694(PlayerState* a0)
{
    return func_800C84B0(func_80096628(a0));
}

s32 func_800966BC(PlayerState* arg0) {
    return func_800C67E0(arg0->unk94->unk0);
}

void func_800966E0(PlayerState* arg0) {
    func_800C67E8(arg0->unk94->unk0);
}

void func_80096704(PlayerState* arg0) {
    func_800C5B84(arg0->unk94->unk0);
}

void func_80096728(PlayerState* arg0) {
    if (arg0->unk94->unk0 != 0) {
        arg0->unk94->unk0 = func_800C5BC4(arg0->unk94->unk0);
    }
}

void func_80096768(PlayerState* arg0) {
    f32 sp1C[3];

    player_getCoords(arg0, sp1C);
    func_800D4D5C(sp1C, arg0->unk94);
}

void func_8009679C(PlayerState* arg0) {
    func_800C68DC(arg0->unk94->unk0);
}

s32 func_800967C0() 
{
    return 0x28;
}

void func_800967C8(f32* arg0, f32* arg1, f32* arg2, f32* arg3) {
    f32 sp94;
    s32 pad2[2];
    f32 temp_f2;
    f32 sp7C[3];
    f32 temp_f0_2;
    f32 sp6C[3];
    f32 sp60[3];
    s32 pad;
    f32 sp50[3];
    f32 sp44[3];
    f32 sp38[3];
    f32 sp2C[3];
    s32 i;
    f32 sp24;

    ml_getdiff_vec3f(sp38, arg1, arg0);
    ml_vec3f_assign_value(sp50, 0.0f, 1.0f, 0.0f);
    ml_vec3f_assign_value(sp44, sp38[0], 0.0f, sp38[2]);
    ml_vec3f_normalizeMagnitude(sp44);
    ml_vec3f_cross_product(sp60, sp44, sp50);
    sp94 = ml_vec3f_dot_product(arg3, sp60);
    if (sp94 > 0.0f || sp94 == 0.0f) {
        return;
    }

    sp24 = ml_vec3f_dot_product(sp60, arg0);
    temp_f0_2 = ml_vec3f_dot_product(sp60, arg2);
    temp_f2 = (sp24 - temp_f0_2) / sp94;
    if (temp_f0_2 < sp24) {
        return;
    }

    for (i = 0; i < 3; i++) {
        sp7C[i] = arg2[i] + (arg3[i] * temp_f2);
    }
    ml_vec3f_assign_value(sp6C, sp38[0], 0.0f, sp38[2]);
    ml_vec3f_normalizeMagnitude(sp6C);
    ml_vec3f_assign_value(sp2C, sp7C[0] - arg0[0], 0.0f, sp7C[2] - arg0[2]);
    temp_f2 = ml_vec3f_dot_product(sp2C, sp6C);
    if (temp_f2 < 0.0f) {
        return;
    }

    if (ml_vec3f_magnitude(sp38) < temp_f2) {
        return;
    }

    if (func_800BEE40(arg0, arg1, sp60, 0.028f) == 0) {
        return;
    }

    temp_f0_2 = ml_vec3f_distance(arg2, sp7C);
    temp_f2 = D_80126E30[0].unk4;
    if (temp_f2 < temp_f0_2) {
        return;
    }

    if (temp_f0_2 < temp_f2) {
        D_80126E30[0].unk0 = 0;
    }
    D_80126E30[D_80126E30[0].unk0].unk4 = temp_f0_2;
    ml_vec3f_copy(&D_80126E30[D_80126E30[0].unk0].unk8.pos.x, arg0);
    ml_vec3f_copy(&D_80126E30[D_80126E30[0].unk0].unk14.pos.x, arg1);
    ml_vec3f_copy(&D_80126E30[D_80126E30[0].unk0].unk20.pos.x, sp60);
    ml_vec3f_copy(&D_80126E30[D_80126E30[0].unk0].unk2C, sp7C);
    D_80126E30[0].unk0 = (s32) (D_80126E30[0].unk0 + 1);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E6F080/func_80096ACC.s")
#else
// NONMATCHING: stack layout/frame size, s-register assignment in the vertex loop, lui scheduling
s32 func_80096ACC(f32* arg0, f32* arg1, s32 arg2, s32 arg3) {
    s16* spB4;
    f32 spA4[3];
    f32 sp98[3];
    f32 sp8C[3];
    f32 sp68[3][3];
    f32 sp5C;
    s16* base;
    s16* s4;
    s16* p;
    f32* q;
    s32 i;
    s32 j;

    ml_getdiff_vec3f(sp8C, arg1, arg0);
    for (i = 0; i < 3; i++) {
        if (arg0[i] < arg1[i]) {
            spA4[i] = arg0[i];
        } else {
            spA4[i] = arg1[i];
        }
    }
    for (i = 0; i < 3; i++) {
        if (arg1[i] < arg0[i]) {
            sp98[i] = arg0[i];
        } else {
            sp98[i] = arg1[i];
        }
    }
    sp98[1] += 100.0f;
    base = D_80126D20;
    spB4 = base;
    if (func_800BED70(spA4, sp98, &spB4, 15, D_80124DF0) == 0) {
        return 0;
    }
    D_80126E30[0].unk0 = 0;
    D_80126E30[0].unk4 = D_80124DF4;
    for (s4 = base; s4 < spB4; s4 += 9) {
        p = s4;
        q = sp68[0];
        for (j = 0; j != 18; j += 6) {
            ml_vec3s_to_vec3f(q, p);
            q += 3;
            p += 3;
        }
        func_800967C8(sp68[0], sp68[1], arg0, sp8C);
        func_800967C8(sp68[1], sp68[2], arg0, sp8C);
        func_800967C8(sp68[2], sp68[0], arg0, sp8C);
    }
    if (D_80124DF8 == D_80126E30[0].unk4) {
        return 0;
    }
    ml_vec3f_copy((f32*)arg2, D_80126E5C);
    ml_vec3f_copy((f32*)arg3, D_80126E50);
    sp5C = mlAbsF(D_80126E38 - D_80126E44);
    if (mlAbsF(D_80126E40 - D_80126E4C) < sp5C) {
        ((f32*)arg2)[1] = ml_map_f(((f32*)arg2)[0], D_80126E38, D_80126E44, D_80126E3C, D_80126E48);
    } else {
        ((f32*)arg2)[1] = ml_map_f(((f32*)arg2)[2], D_80126E40, D_80126E4C, D_80126E3C, D_80126E48);
    }
    return 1;
}
#endif

s32 func_80096DD4(s32 arg0, s32 arg1, f32* arg2, f32* arg3) {
    f32 sp24[3];
    f32 sp18[3];

    ml_vec3f_copy(sp24, arg2);
    ml_vec3f_copy(sp18, arg3);
    if (func_80096ACC(sp24, sp18, arg0, arg1) == 0) {
        return 0;
    }
    return 1;
}

s32 func_80096E30(ba_unknown_98_s* arg0, f32* arg1, f32* arg2, f32 arg3, f32 arg4, f32 arg5) {
    s32 var_v1;
    f32 spB8[3];
    f32 spAC[3];
    f32 spA0[3];
    f32 sp94[3];
    f32 sp88[3];
    f32 sp7C[3];
    f32 sp70[3];
    f32 sp64[3];
    f32 sp58[3];
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];
    f32 sp28[3];
    f32 sp1C[3];

    ml_getScaledVec3f(sp28, arg0->unk0, arg4);
    ml_vec3f_sum(sp1C, arg2, sp28);
    ml_getScaledVec3f(sp28, arg0->unk0, arg3);
    func_800EF934(sp7C, sp28, -arg5);
    func_800EF934(sp34, sp28, arg5);
    ml_vec3f_assign_value(sp88, sp28[2], sp28[1], -sp28[0]);
    ml_vec3f_assign_value(sp40, -sp28[2], sp28[1], sp28[0]);
    ml_vec3f_set_length(sp88, 30.0f);
    ml_vec3f_set_length(sp40, 30.0f);
    ml_vec3f_sum(sp94, sp1C, sp88);
    ml_vec3f_sum(sp4C, sp1C, sp40);
    ml_vec3f_sum(spB8, sp94, sp7C);
    ml_vec3f_sum(sp70, sp4C, sp34);
    if (func_80096DD4((s32)spA0, (s32)spAC, sp94, spB8) == 0) {
        return 0;
    }
    if (func_80096DD4((s32)sp58, (s32)sp64, sp4C, sp70) == 0) {
        return 1;
    }
    if (ml_vec3f_dot_product(spAC, sp64) <= D_80124DFC) {
        return 4;
    }
    func_800EFE50(arg1, spA0, sp58, 0.5f);
    ml_vec3f_sum(arg0->unk0, spAC, sp64);
    ml_vec3f_apply_scale(arg0->unk0, -0.5f);
    ml_vec3f_normalizeMagnitude(arg0->unk0);
    if (ml_vec3f_is_equal(spAC, sp64) != 0) {
        var_v1 = 2;
    } else {
        var_v1 = 3;
    }
    return var_v1;
}

s32 func_8009700C(PlayerState* arg0, f32* arg1, f32* arg2, f32 arg3, f32 arg4) {
    f32 sp2C[3];
    f32 sp20[3];

    ml_vec3f_assign_value(sp20, arg2[0], arg2[1] + arg3, arg2[2]);
    ml_vec3f_assign_value(sp2C, arg2[0], arg2[1] + arg4, arg2[2]);
    if (func_800C6A7C(sp20, sp2C, arg1, 0x420025) != 0) {
        return 1;
    }
    return 0;
}

s32 func_800970A4(f32* arg0, f32* arg1, f32 arg2) {
    s32 var_v1;
    f32 sp28[3];
    f32 sp1C[3];

    ml_vec3f_scaled_sum(sp28, arg0, arg1, arg2);
    if (func_800C6A7C(arg0, sp28, sp1C, 0x420025) != 0) {
        var_v1 = 1;
    } else {
        var_v1 = 0;
    }
    return var_v1;
}

s32 func_80097104(PlayerState* arg0, f32* arg1, f32 arg2) {
    f32 sp6C[3];
    f32 sp60[3];
    f32 sp54[3];
    f32 sp48[3];
    f32 sp3C[3];
    f32 sp30[3];
    f32 sp18;
    f32 sp28;
    f32 sp1C[3];

    ml_getScaledVec3f(sp6C, arg0->unk98->unk0, arg2);
    ml_getdiff_vec3f(sp60, arg1, sp6C);
    ml_vec3f_assign_value(sp48, 0.0f, 1.0f, 0.0f);
    ml_vec3f_cross_product(sp3C, arg0->unk98->unk0, sp48);
    ml_getScaledVec3f(sp30, sp3C, -1.0f);
    func_8009BB24(arg0, sp1C);
    sp1C[1] = 0.0f;
    ml_vec3f_normalizeMagnitude(sp1C);
    sp28 = ml_vec3f_dot_product(sp3C, sp1C);
    ml_vec3f_assign_value(sp54, sp60[0], sp60[1] - 50.0f, sp60[2]);
    if (0.0f < sp28) {
        sp18 = arg2 + 4.0f;
        if (func_800970A4(sp60, sp3C, sp18) != 0) {
            return 0;
        }
        if (func_800970A4(sp54, sp3C, sp18) != 0) {
            return 0;
        }
    }
    if (sp28 < 0.0f) {
        sp18 = -(arg2 + 4.0f);
        if (func_800970A4(sp60, sp3C, sp18) != 0) {
            return 0;
        }
        if (func_800970A4(sp54, sp3C, sp18) != 0) {
            return 0;
        }
    }
    return 1;
}

s32 func_800972BC(PlayerState* arg0, f32* arg1) {
    f32 temp_f0;
    f32 sp60;
    f32 sp5C;
    f32 sp50[3];
    f32 sp44[3];
    f32 sp38[3];
    f32 sp2C[3];

    ml_vec3f_copy(sp50, arg1);
    func_80095870(arg0, &sp5C, &sp60);
    sp50[1] = sp50[1] + (sp5C - sp60);
    if (arg0->unk98->unk24 != 0) {
        temp_f0 = 15.0f;
    } else {
        temp_f0 = 0.0f;
    }
    switch (func_80096E30(arg0->unk98, sp44, sp50, sp60 + 30.0f, -sp60 * 0.5f, temp_f0)) {
    case 0:
        arg0->unk98->unk25 = 2;
        return 0;
    case 1:
        arg0->unk98->unk25 = 3;
        return 0;
    case 4:
        arg0->unk98->unk25 = 3;
        return 0;
    case 2:
        arg0->unk98->unk24 = 1;
        break;
    case 3:
        arg0->unk98->unk24 = 0;
        break;
    }
    ml_vec3f_copy(arg0->unk98->unkC, sp44);
    if (func_80097104(arg0, sp44, sp60) == 0) {
        return 0;
    }
    ml_getScaledVec3f(sp2C, arg0->unk98->unk0, sp60 + -18.0f);
    ml_getdiff_vec3f(sp50, sp44, sp2C);
    sp50[1] = (sp44[1] - sp5C) + -43.0f;
    if (func_8009700C(arg0, sp38, sp50, sp60 * 0.75f + sp5C, -50.0f) != 0) {
        if (0.0f < sp38[1]) {
            arg0->unk98->unk25 = 4;
        } else {
            arg0->unk98->unk25 = 5;
        }
        return 0;
    }
    ml_vec3f_copy(arg0->unk98->unk18, sp50);
    arg0->unk98->unk25 = 1;
    return 1;
}


f32 func_800974FC(PlayerState* arg0) {
    f32 sp1C;

    func_800F1EA4((f32*)arg0->unk98, &sp1C);
    return sp1C;
}

u8 func_80097524(PlayerState* arg0) {
    return arg0->unk98->unk25;
}

s32 func_80097530(PlayerState* arg0) {
    f32 sp54;
    f32 sp50;
    f32 sp44[3];
    f32 sp38[3];
    f32 sp2C[3];
    f32 sp20[3];

    func_80095870(arg0, &sp50, &sp54);
    ml_getScaledVec3f(sp2C, arg0->unk98->unk0, 25.0f);
    ml_vec3f_add(sp2C, arg0->unk98->unkC);
    ml_vec3f_assign_value(sp44, sp2C[0], sp2C[1] + 6.0f, sp2C[2]);
    ml_vec3f_assign_value(sp38, sp2C[0], sp2C[1] + sp50 + sp54 + 5.0f, sp2C[2]);
    if (func_800C6A7C(sp44, sp38, sp20, 0x420025) != 0) {
        return 0;
    }
    ml_vec3f_assign_value(sp44, sp2C[0], sp2C[1] + sp50, sp2C[2]);
    if (func_800C6C94(sp44, sp54 + 5.0f, sp20, 0x420025) != 0) {
        return 0;
    }
    ml_vec3f_assign_value(sp44, sp2C[0], (sp2C[1] + sp50) - (sp54 * 0.75f), sp2C[2]);
    if (func_800C6C94(sp44, sp54 + 5.0f, sp20, 0x420025) != 0) {
        return 0;
    }
    return 1;
}

s32 func_800976DC(PlayerState* arg0) {
    f32 sp74;
    f32 sp70;
    f32 sp64[3];
    f32 sp58[3];
    f32 sp4C[3];
    f32 sp28[3][3];
    ba_unknown_98_s* temp_v0;

    if (bastatetimer_isActive(arg0, BA_STATE_TIMER_ID_7_UNKNOWN) != 0) {
        return 0;
    }
    if (func_8009650C(arg0) == 0) {
        return 0;
    }
    func_80096440(arg0, sp58);
    if ((0.028f < sp58[1]) && (sp58[1] < 0.98f)) {
        return 0;
    }
    player_getCoords(arg0, sp64);
    func_80095870(arg0, &sp70, &sp74);
    sp64[1] = sp64[1] + sp70;
    func_8009646C(arg0, sp28);
    func_800F0410(sp4C, sp28[0], sp64);
    ml_getdiff_vec3f(arg0->unk98->unk0, sp4C, sp64);
    arg0->unk98->unk0[1] = 0.0f;
    ml_vec3f_normalizeMagnitude(arg0->unk98->unk0);
    temp_v0 = arg0->unk98;
    if ((temp_v0->unk0[0] == 0.0f) && (temp_v0->unk0[2] == 0.0f)) {
        return 0;
    }
    temp_v0->unk24 = 1;
    player_getCoords(arg0, sp64);
    if (func_800972BC(arg0, sp64) == 0) {
        return 0;
    }
    return func_800972BC(arg0, arg0->unk98->unk18);
}

void func_80097858(PlayerState* arg0) {
    arg0->unk98->unk24 = 1;
    bastatetimer_set(arg0, 7, 0.2f);
}

void func_8009788C(PlayerState* arg0) {
    arg0->unk98->unk24 = 1;
    arg0->unk98->unk26 = 1;
}

void func_800978A4(PlayerState* arg0) {
    f32 sp3C[3];
    f32 sp30[3];
    f32 sp24[3];

    func_8009C15C(arg0, sp3C);
    if (arg0->unk98->unk26 != 0) {
        arg0->unk98->unk26 = 0;
        ml_vec3f_copy(sp30, arg0->unk98->unk18);
    } else {
        player_getCoords(arg0, sp30);
    }
    ml_vec3f_copy(sp24, arg0->unk98->unk0);
    if (func_800972BC(arg0, sp30) != 0) {
        ml_vec3f_copy(sp30, arg0->unk98->unk18);
        baphysics_set_vertical_velocity(arg0, 1.0f);
    } else {
        ml_vec3f_copy(sp30, sp3C);
        ml_vec3f_copy(arg0->unk98->unk0, sp24);
    }
    player_setCoords(arg0, sp30);
}
