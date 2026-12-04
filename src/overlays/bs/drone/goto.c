#include "bs/drone/goto.h"
#include "ba/playerstate.h"
#include "ba/anim.h"
#include "ba/move/goto.h"
void func_8009B7C0();
void func_8009BB24(PlayerState *, f32[3]);
#include "ba/yaw.h"
#include "bs/state.h"
#include "core2/1ECB0F0.h"

typedef struct {
    u8 pad0[0x190];
    s32 unk190;
    s32 unk194;
    s32 unk198;
} BsDroneGotoState;

#define GS(self) ((BsDroneGotoState *)(self))

void func_800961A0(PlayerState *, s32);
void _badata_entrypoint_1(PlayerState *self, AssetId *assetId, f32 *arg2);
s32 _badata_entrypoint_14(PlayerState *self);
s32 _badata_entrypoint_32(PlayerState *self);
s32 _badata_entrypoint_34(PlayerState *self);
void _badrone_entrypoint_6(PlayerState *self);
s32 _badrone_entrypoint_7(PlayerState *self);
void _badrone_entrypoint_8(PlayerState *self, f32 *arg1, f32 *arg2, f32 *arg3);
s32 _badrone_entrypoint_9(PlayerState *self);
int player_isStable(PlayerState *);
int player_inWater(PlayerState *);
s32 func_8008E124(PlayerState *);
void func_8009FFD8(PlayerState *, s32, s32, s32, s32);
void func_80091E48(PlayerState *, s32);
void func_80091E6C(PlayerState *);
void _gcgoto_entrypoint_14(s32);
void func_8009FF00(PlayerState *);
s32 func_80095898(PlayerState *);
void _bamovegoto_entrypoint_9(PlayerState *, s32);
void _bamovegoto_entrypoint_10(PlayerState *, s32);
void func_80800150_bsdronegoto(PlayerState *self);
void func_8080032C_bsdronegoto(PlayerState *self);

void func_80800000_bsdronegoto(PlayerState *self, s32 arg1) {
    switch (GS(self)->unk190) {
        case 1:
            func_80800148_bsdronegoto((s32)self);
            break;
        case 2:
            func_8080032C_bsdronegoto(self);
            break;
    }
    GS(self)->unk190 = arg1;
    switch (arg1) {
        case 1:
            func_808000C0_bsdronegoto();
            break;
        case 2:
            func_80800150_bsdronegoto(self);
            break;
    }
}

s32 func_8080009C_bsdronegoto(PlayerState *self) {
    return player_getTransformation(self) != 0x12;
}

void func_808000C0_bsdronegoto()
{
    func_8009B7C0();
}

void func_808000E0_bsdronegoto(PlayerState *self) {
    s32 tmp;

    func_8009B7C0(self);
    tmp = func_8080009C_bsdronegoto(self) && player_inWater(self);
    if (tmp || player_isStable(self)) {
        func_80800000_bsdronegoto(self, 2);
    }
}

void func_80800148_bsdronegoto(s32 arg0) {}

void func_80800150_bsdronegoto(PlayerState *self) {
    f32 sp3C;
    f32 sp38;
    f32 sp2C[3];
    AssetId sp3C_anim;

    _badata_entrypoint_1(self, &sp3C_anim, &sp3C);
    baanim_playForDuration_loopSmooth(self, sp3C_anim, sp3C);
    _badrone_entrypoint_8(self, sp2C, &sp3C, &sp38);
    _bamovegoto_entrypoint_0(self);
    _bamovegoto_entrypoint_12(self, sp2C);
    if (sp3C != 0.0f) {
        _bamovegoto_entrypoint_9(self, 1);
        _bamovegoto_entrypoint_7(self, sp3C);
    } else {
        _bamovegoto_entrypoint_9(self, 2);
        _bamovegoto_entrypoint_8(self, sp38);
    }
    func_8009FFD8(self, 1, 1, 3, 0);
    GS(self)->unk198 = func_80095898(self);
    if (_badrone_entrypoint_7(self)) {
        func_800961A0(self, 0);
        _bamovegoto_entrypoint_10(self, 1);
    } else {
        func_800961A0(self, 1);
    }
    _bamovegoto_entrypoint_13(self);
}

void func_8080026C_bsdronegoto(PlayerState *self) {
    f32 sp34;
    f32 sp28[3];

    func_8009BB24(self, sp28);
    if (func_800F1EA4(sp28, &sp34)) {
        yaw_setIdeal(self, sp34);
    }
    func_8009FF00(self);
    if (_bamovegoto_entrypoint_4(self)) {
        if (GS(self)->unk194 == 0) {
            GS(self)->unk194++;
            if (_badrone_entrypoint_9(self) == 1) {
                bs_setState(self, func_8008E124(self) ? _badata_entrypoint_32(self) : _badata_entrypoint_34(self));
            }
            _badrone_entrypoint_6(self);
        }
    }
}

void func_8080032C_bsdronegoto(PlayerState *self) {
    func_800961A0(self, GS(self)->unk198);
}

void bsdronegoto_entrypoint_0(PlayerState *self) {
    GS(self)->unk190 = 0;
    GS(self)->unk194 = 0;
    _gcgoto_entrypoint_14(1);
    func_80091E48(self, 0x3F);
    if (!player_isStable(self) && _badata_entrypoint_14(self)) {
        func_80800000_bsdronegoto(self, 1);
    } else {
        func_80800000_bsdronegoto(self, 2);
    }
}

void bsdronegoto_entrypoint_1(PlayerState *self) {
    switch (GS(self)->unk190) {
        case 1:
            func_808000E0_bsdronegoto(self);
            break;
        case 2:
            func_8080026C_bsdronegoto(self);
            break;
    }
}

void bsdronegoto_entrypoint_2(PlayerState *self) {
    func_80800000_bsdronegoto(self, 0);
    func_80091E6C(self);
    _gcgoto_entrypoint_14(0);
}

void bsdronegoto_entrypoint_3(PlayerState *self) {
    if (GS(self)->unk194) {
        func_80099B94(self);
        return;
    }
    switch (func_8009E6EC(self)) {
        case 0x56:
        case 0x5D:
        case 0x61:
        case 0x62:
        case 0x63:
        case 0x95:
        case 0x96:
            func_80099B94(self);
            break;
        case 0x8F:
            _bamovegoto_entrypoint_1(self);
            func_8009E830(self, 2);
            break;
        default:
            func_80099AA8(self);
            break;
    }
}
