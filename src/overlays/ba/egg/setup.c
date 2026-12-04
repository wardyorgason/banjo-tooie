#include "ba/egg/setup.h"
#include "ch/baddiesetup.h"
#include "core2/1E75920.h"
#include "core2/1E77A20.h"
#include "core2/1E9A960.h"
#include "core2/1EB5980.h"
#include "core2/1EC8070.h"
#include "core2/1ECE0B0.h"
#include "core2/1EE7080.h"
#include "core1/1E2B200.h"

typedef struct {
    f32 unk0[3];
    f32 unkC[3];
    f32 unk18[3];
    u8 unk24;
} BaEggSetupData;

typedef struct {
    u8 pad0[0x70];
    BaEggSetupData *unk70;
} BaEggSetupPlayer;

#define EGGDATA(ps) (((BaEggSetupPlayer *)(ps))->unk70)

void func_80094C0C(PlayerState *);
void func_800F3E84(PlayerState *, f32 *);
void baeggsetup_entrypoint_3(s32, s32, f32 *, f32 *, f32 *);
extern s32 _baeggsetup_entrypoint_1[];
extern s32 _baeggsetup_entrypoint_4[];
extern s32 D_80800860_baeggsetup[];

s32 baeggsetup_entrypoint_0() 
{
    return 0x28;
}

s32 func_80800008_baeggsetup(PlayerState *arg0) {
    return !func_8009E674(arg0, 2);
}

void _cheggnormal_entrypoint_1(f32 *, f32 *, f32 *, s32);
void _cheggfire_entrypoint_1(f32 *, f32 *, f32 *, s32);
void _cheggice_entrypoint_1(f32 *, f32 *, f32 *, s32);
void _chegggrenade_entrypoint_2(f32 *, f32 *, f32 *, s32);
void _chegggolden_entrypoint_1(f32 *, f32 *, f32 *, s32);
void _bababykaz_entrypoint_13(PlayerState *);
void _cheggclockwork_entrypoint_1(f32 *, f32 *, f32 *, s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/egg/setup/baeggsetup_entrypoint_1.s")
#else
// NONMATCHING: s2/s3 hold array addresses and stack offsets differ; jtbl label
void baeggsetup_entrypoint_1(s32 arg0) {
    PlayerState *ps;
    f32 sp54[3];
    f32 sp48[3];
    f32 sp3C[3];

    ps = character_getPlayerState(arg0);
    ml_vec3f_copy(sp54, EGGDATA(ps)->unk0);
    ml_vec3f_copy(sp3C, EGGDATA(ps)->unkC);
    ml_vec3f_copy(sp48, EGGDATA(ps)->unk18);
    switch (EGGDATA(ps)->unk24) {
    case 1:
        _cheggnormal_entrypoint_1(sp54, sp3C, sp48, arg0);
        break;
    case 2:
        _cheggfire_entrypoint_1(sp54, sp3C, sp48, arg0);
        break;
    case 3:
        _cheggice_entrypoint_1(sp54, sp3C, sp48, arg0);
        break;
    case 4:
        _chegggrenade_entrypoint_2(sp54, sp3C, sp48, arg0);
        break;
    case 5:
        _bababykaz_entrypoint_13(ps);
        _cheggclockwork_entrypoint_1(sp54, sp3C, sp48, arg0, func_80800008_baeggsetup(ps));
        break;
    case 7:
        _chegggolden_entrypoint_1(sp54, sp3C, sp48, arg0);
        break;
    case 6:
        break;
    default:
        break;
    }
}
#endif

void baeggsetup_entrypoint_2(PlayerState *arg0, s32 arg1, f32 arg2, f32 arg3) {
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];
    f32 sp28[3];

    func_80094C0C(arg0);
    player_getCoords(arg0, sp28);
    sp28[1] += arg2;
    ml_vec3f_copy(sp4C, sp28);
    func_800F3E84(arg0, sp40);
    sp40[1] = ml_normalizeAngle_f(sp40[1] + 180.0f);
    ml_vec3f_getVecFromYaw(sp34, sp40[1], arg3);
    ml_vec3f_add(sp28, sp34);
    sp40[1] += rand_f() * 6.0f - 3.0f;
    ml_vec3f_getVecFromYaw(sp34, sp40[1], 200.0f);
    sp34[1] = rand_f() * 20.0f + 700.0f;
    ml_vec3f_copy(EGGDATA(arg0)->unk0, sp4C);
    ml_vec3f_copy(EGGDATA(arg0)->unkC, sp28);
    ml_vec3f_copy(EGGDATA(arg0)->unk18, sp34);
    EGGDATA(arg0)->unk24 = arg1;
    _chbaddiesetup_entrypoint_1(_baeggsetup_entrypoint_1, arg0->unk184);
}

void _cheggnormal_entrypoint_2(f32 *, f32 *, f32 *, s32);
void _cheggfire_entrypoint_2(f32 *, f32 *, f32 *, s32);
void _cheggice_entrypoint_2(f32 *, f32 *, f32 *, s32);
void _chegggrenade_entrypoint_3(f32 *, f32 *, f32 *, s32);
void _bababykaz_entrypoint_13(PlayerState *);
void _cheggclockwork_entrypoint_1(f32 *, f32 *, f32 *, s32, s32);
void _chegggolden_entrypoint_2(f32 *, f32 *, f32 *, s32);
void _cheggproximity_entrypoint_1(f32 *, f32 *, f32 *, s32);
s32 func_80800008_baeggsetup(PlayerState *arg0);

void baeggsetup_entrypoint_3(s32 arg0, s32 arg1, f32 *arg2, f32 *arg3, f32 *arg4) {
    PlayerState *ps;

    ps = character_getPlayerState(arg0);
    switch (arg1) {
    case 1:
        _cheggnormal_entrypoint_2(arg2, arg3, arg4, arg0);
        break;
    case 2:
        _cheggfire_entrypoint_2(arg2, arg3, arg4, arg0);
        break;
    case 3:
        _cheggice_entrypoint_2(arg2, arg3, arg4, arg0);
        break;
    case 4:
        _chegggrenade_entrypoint_3(arg2, arg3, arg4, arg0);
        break;
    case 5:
        _bababykaz_entrypoint_13(ps);
        _cheggclockwork_entrypoint_1(arg2, arg3, arg4, arg0, func_80800008_baeggsetup(ps));
        break;
    case 7:
        _chegggolden_entrypoint_2(arg2, arg3, arg4, arg0);
        break;
    case 6:
        _cheggproximity_entrypoint_1(arg2, arg3, arg4, arg0);
        break;
    default:
        break;
    }
}

void baeggsetup_entrypoint_4(s32 arg0) {
    BaEggSetupData *egg;

    egg = EGGDATA(character_getPlayerState(arg0));
    baeggsetup_entrypoint_3(arg0, egg->unk24, egg->unk0, egg->unkC, egg->unk18);
}

void baeggsetup_entrypoint_5(PlayerState *arg0, s32 arg1, f32 arg2, f32 arg3) {
    f32 sp44[3];
    f32 sp38[3];
    f32 sp2C[3];
    f32 sp20[3];

    func_80094C0C(arg0);
    player_getCoords(arg0, sp20);
    sp20[1] += arg2;
    ml_vec3f_copy(sp44, sp20);
    func_800F3E84(arg0, sp38);
    ml_vec3f_getVecFromYaw(sp2C, sp38[1], arg3);
    ml_vec3f_add(sp20, sp2C);
    sp38[1] = sp38[1];
    ml_vec3f_getVecFromYaw(sp2C, sp38[1], 800.0f);
    sp2C[1] = 0.0f;
    ml_vec3f_copy(EGGDATA(arg0)->unk0, sp44);
    ml_vec3f_copy(EGGDATA(arg0)->unkC, sp20);
    ml_vec3f_copy(EGGDATA(arg0)->unk18, sp2C);
    EGGDATA(arg0)->unk24 = arg1;
    _chbaddiesetup_entrypoint_1(_baeggsetup_entrypoint_4, arg0->unk184);
}

void baeggsetup_entrypoint_6(PlayerState *arg0, s32 arg1, f32 *arg2, f32 *arg3, f32 *arg4) {
    func_80094C0C(arg0);
    ml_vec3f_copy(EGGDATA(arg0)->unk0, arg2);
    ml_vec3f_copy(EGGDATA(arg0)->unkC, arg3);
    ml_vec3f_copy(EGGDATA(arg0)->unk18, arg4);
    EGGDATA(arg0)->unk24 = arg1;
    _chbaddiesetup_entrypoint_1(_baeggsetup_entrypoint_4, arg0->unk184);
}

void baeggsetup_entrypoint_7(PlayerState *arg0, s32 *arg1) {
    _chbaddiesetup_entrypoint_1(arg1, arg0->unk184);
}

void func_8009DAAC(s32 *, f32 *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/egg/setup/baeggsetup_entrypoint_8.s")
#else
// NONMATCHING: sp18 array slot 28 vs 24, jtbl label
void baeggsetup_entrypoint_8(PlayerState *arg0, s32 arg1) {
    s32 sp2C;
    f32 sp28;
    f32 sp18[3];

    sp28 = 1.0f;
    sp2C = 0;
    switch (arg1) {
    case 1:
        sp2C = 0x443E;
        break;
    case 2:
        sp2C = 0x4590;
        break;
    case 3:
        sp2C = 0x4597;
        break;
    case 4:
        sp2C = 0x4591;
        break;
    case 5:
        sp2C = 0x458F;
        break;
    case 6:
        sp2C = 0x458F;
        break;
    case 7:
        sp2C = 0x443E;
        break;
    }
    if (sp2C != 0) {
        player_getCoords(arg0, sp18);
        func_8009DAAC(&sp2C, &sp28);
        func_800C4B64(sp28);
        func_800C4B70(0x7FFF);
        func_800C4B7C(sp2C);
        func_8010D930(0xB, -1, sp18, D_80800860_baeggsetup);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/egg/setup/baeggsetup_entrypoint_9.s")
#else
// NONMATCHING: sp18 array slot 28 vs 24, jtbl/float rodata labels
void baeggsetup_entrypoint_9(PlayerState *arg0) {
    s32 sp2C;
    f32 sp28;
    f32 sp18[3];

    sp28 = 1.4f;
    sp2C = 0;
    switch (func_80094510(arg0)) {
    case 1:
        sp2C = 0x42B;
        break;
    case 2:
        sp2C = 0x42B;
        break;
    case 3:
        sp2C = 0x42B;
        break;
    case 4:
        sp2C = 0x42B;
        break;
    case 5:
        sp2C = 0x42B;
        break;
    case 6:
        sp2C = 0x42B;
        break;
    case 7:
        sp2C = 0x42B;
        break;
    }
    if (sp2C != 0) {
        player_getCoords(arg0, sp18);
        func_8009DAAC(&sp2C, &sp28);
        func_800C4B64(sp28);
        func_800C4B70(0x6D60);
        func_800C4B7C(sp2C);
        func_8010D930(0xB, -1, sp18, D_80800860_baeggsetup);
    }
}
#endif

void baeggsetup_entrypoint_10(PlayerState *arg0) {
    f32 sp1C[3];

    player_getCoords(arg0, sp1C);
    func_800C4B64(1.0f);
    func_800C4B70(0x7FFF);
    func_800C4B7C(0x4A5);
    func_8010D930(0xA, -1, sp1C, D_80800860_baeggsetup);
}
