#include "bs/statue.h"
#include "ba/anim.h"
#include "ba/yaw.h"

void func_80800130_bsstatue();
void func_8080054C_bsstatue();
s32 bs_getNextState(PlayerState*);
void baphysics_set_target_horizontal_velocity(PlayerState*, f32);
s32 func_800CEAA8(s32);
s32 func_800CEAD0(s32);
void func_8009E53C(PlayerState*, s32, f32);
void func_8009E5A4(PlayerState*, s32, s32);
void func_8009E55C(PlayerState*, s32, f32);
void baflag_clear(PlayerState*, s32);
s16 func_8009E6EC(PlayerState*);
s32 func_80099A58(PlayerState*);
void func_8009E830(PlayerState*, s32);
void func_808003B4_bsstatue(PlayerState*);
void func_808001FC_bsstatue(PlayerState*);
void func_8008E944(PlayerState*);
s32 _badialog_entrypoint_4(PlayerState*, s32, s32, s32);
void func_80800DB8_bsstatue(PlayerState*, s32);
void func_8009FFD8(PlayerState*, s32, s32, s32, s32);
void yaw_setVelocityBounded(PlayerState*, f32, f32);
void func_8009BA9C(PlayerState*, f32*);
void func_800FC660(s32);

int baanim_isAt(PlayerState *self, f32 timer);
s32 _badrone_entrypoint_31(PlayerState *self);
int baflag_isTrue(PlayerState *self, s32 id);
void baflag_set(PlayerState *self, s32 id);
void func_8009B7C0(PlayerState *);
void _bsdrone_entrypoint_0(PlayerState *self);
void _bsdrone_entrypoint_1(PlayerState *self);
void _bsdrone_entrypoint_2(PlayerState *self);
s32 _bsrest_entrypoint_13(PlayerState *self);
void _bsrest_entrypoint_14(PlayerState *self);
void _bsrest_entrypoint_16(PlayerState *self);
s32 _bsrest_entrypoint_20(PlayerState *self);
void bs_setState(PlayerState *self, s32 nextState);
void func_8009EBD0(void);
void func_800A05DC(PlayerState *);
void func_800CE88C(s32, s32);
void func_800CE8D8(s32, f32, s32);
s32 func_800CEAD0(s32);
s32 func_8001211C(void);
void func_80099B94(PlayerState*);
void func_8009BB24(PlayerState*, f32*);
int bakey_released(PlayerState*, s32);
s32 player_canFullJump(PlayerState*);
void baphysics_reset_gravity(PlayerState*);
s32 func_8008DF8C(PlayerState*, s32);
int player_isStable(PlayerState*);
void func_80800790_bsstatue(PlayerState*);
void baphysics_set_target_yaw(PlayerState*, f32);
f32 baphysics_get_target_horizontal_velocity(PlayerState*);
void baphysics_set_horizontal_velocity(PlayerState*, f32, f32);
void baphysics_set_vertical_velocity(PlayerState*, f32);
void baphysics_set_gravity(PlayerState*, f32);
f32 bastick_getAngleRelativeToBanjo(PlayerState*);
f32 bastick_distance(PlayerState*);
void func_800A2EAC(PlayerState*);
void func_80800BEC_bsstatue(PlayerState*);

extern s32 D_808015A0_bsstatue[];
extern s32 D_808015B0_bsstatue[];
extern s32 D_808015C0_bsstatue[];
extern s32 D_808015D0_bsstatue[];
extern s32 D_808015E0_bsstatue[];
extern s32 D_808015F0_bsstatue[];
extern s32 D_80801600_bsstatue[];
extern s32 D_80801610_bsstatue[];

s32 func_800CEA84(s32);
void func_808000C0_bsstatue(PlayerState *self, f32 arg1);

void func_80800000_bsstatue(PlayerState* self, s32 arg1)
{
    s32 v = func_800CEAA8(2);

    if ((v && !arg1) || (!v && arg1)) {
        func_800CE88C(2, arg1);
    }
}

f32 func_80800050_bsstatue(PlayerState *self)
{
    return func_800CEA84(2);
}

s32 func_80800078_bsstatue(s32 arg0)
{
    return func_800CEAD0(0x2);
}

s32 func_8080009C_bsstatue(s32 arg0)
{
    return func_800CEAA8(0x2);
}

void func_808000C0_bsstatue(PlayerState *self, f32 arg1)
{
    func_800CE8D8(2, arg1, (s32)arg1);
    func_800CE88C(2, 1);
}

s32 func_80800104_bsstatue(PlayerState *self)
{
    return func_8001211C() == self->unk168.word;
}

s32 func_8009E74C(PlayerState *, s32);
void func_800947EC(PlayerState *, s32, s32);
void func_8009E474(PlayerState *);
void bastick_popZone(PlayerState *self);
void func_80095A40(PlayerState *);
void func_8009590C(PlayerState*, f32);
void func_800A4D6C(PlayerState*, f32, f32);
void func_80092864(PlayerState *, f32);
void func_80095964(PlayerState*, s32);
void func_800A25DC(PlayerState*, s32);
void func_800A2018(PlayerState *, s32);
void func_8009EB00(f32);

void func_80800130_bsstatue(self)
    PlayerState *self;
{
    if (!func_8009E74C(self, 7))
    {
        func_800947EC(self, 1, 0);
        func_8009E474(self);
        bastick_popZone(self);
        func_80095A40(self);
        func_8009590C(self, 0.0f);
        func_800A4D6C(self, 1.0f, 1.0f);
        func_80092864(self, 1.0f);
        func_80095964(self, 0);
        func_800A25DC(self, 1);
        func_800A2018(self, -1);
        func_8009EB00(func_80800050_bsstatue(self));
        func_80800000_bsstatue(self, 0);
    }
}

s32 func_8009E77C(PlayerState *, s32);
void func_8009E4AC(PlayerState *);
void bastick_pushZone(PlayerState *self);
void bastick_setZoneMax(PlayerState *self, s32 zone_id, f32 value);
void func_800959C8(PlayerState *, f32, f32);
f32 func_8009EA7C(void);

void func_808001FC_bsstatue(PlayerState *self)
{
    if (!func_8009E77C(self, 7))
    {
        baflag_clear(self, 0x40);
        func_8009E4AC(self);
        func_8009E55C(self, 0, 150.0f);
        func_8009E53C(self, 0, 80.0f);
        func_8009E55C(self, 1, 160.0f);
        func_8009E53C(self, 1, -90.0f);
        func_800A4D6C(self, 1.5f, 1.0f);
        bastick_pushZone(self);
        bastick_setZoneMax(self, 0, 0.12f);
        bastick_setZoneMax(self, 1, 1.0f);
        func_800959C8(self, 200.0f, 110.0f);
        func_8009590C(self, 200.0f);
        func_80092864(self, 3.5999908447265625f);
        if (!func_8080009C_bsstatue(self))
        {
            func_808000C0_bsstatue(self, func_8009EA7C());
        }
        func_80095964(self, 1);
        func_800A25DC(self, 0);
        func_800A2018(self, 0);
        func_800947EC(self, 1, 1);
        self->unk168.word = func_8001211C() - 1;
    }
}

void bsstatue_entrypoint_0(PlayerState *self)
{
    if (func_80800050_bsstatue(self) <= 1.0f)
    {
        baflag_set(self, 0x3F);
    }
}

void bsstatue_entrypoint_1(PlayerState *self)
{
    func_808000C0_bsstatue(self, 75.0f);
}

void func_808003B4_bsstatue(PlayerState* self)
{
    switch (func_8009E6EC(self)) {
    case 0x20:
    case 0x21:
    case 0x23:
    case 0x24:
    case 0x2D:
    case 0x2E:
    case 0x51:
    case 0x52:
        func_8009E830(self, 1);
        break;
    case 0x82:
        self->unk168.word = func_8001211C();
        func_8009E830(self, 2);
        break;
    default:
        func_80099B94(self);
        break;
    }
}

void func_80800474_bsstatue(PlayerState *self)
{
    if (_badrone_entrypoint_31(self))
    {
        func_80800000_bsstatue(self, 1);
    }
    _bsdrone_entrypoint_2(self);
    func_80800130_bsstatue(self);
}

void func_808004B4_bsstatue(PlayerState *self)
{
    func_808001FC_bsstatue(self);
    _bsdrone_entrypoint_0(self);
    if (_badrone_entrypoint_31(self))
    {
        func_80800000_bsstatue(self, 0);
    }
}

void func_808004F4_bsstatue(PlayerState *self)
{
    s32 next;

    next = 0;
    _bsdrone_entrypoint_1(self);
    if (func_80800078_bsstatue(self))
    {
        next = 0xFD;
    }
    bs_setState(self, next);
}

s32 bsstatue_entrypoint_2(s32 arg0)
{
    return D_808015A0_bsstatue[arg0];
}

void func_8080054C_bsstatue(PlayerState* self, s32 arg1)
{
    AnimCtrl* anim;

    anim = baanim_getAnimCtrlPtr(self);
    self->unk15C.bytes[0] = arg1;
    switch (arg1) {
    case 1:
        anctrl_reset(anim);
        anctrl_setIndex(anim, 0x1EF);
        anctrl_setDuration(anim, 1.2f);
        anctrl_setSubrange(anim, 0.0f, 0.2833f);
        anctrl_setPlaybackType(anim, 1);
        anctrl_start(anim);
        func_8009FFD8(self, 1, 1, 3, 6);
        baphysics_set_target_horizontal_velocity(self, 0.0f);
        if (bastick_distance(self) != 0.0f) {
            yaw_setIdeal(self, bastick_getAngleRelativeToBanjo(self));
        }
        break;
    case 2:
        baanim_setEndAndDuration(self, 0.4656f, 0.8f);
        baphysics_set_target_yaw(self, yaw_getIdeal(self));
        func_80800BEC_bsstatue(self);
        baphysics_set_horizontal_velocity(self, yaw_getIdeal(self), baphysics_get_target_horizontal_velocity(self));
        baphysics_set_vertical_velocity(self, 710.0f);
        baphysics_set_gravity(self, -2400.0f);
        break;
    case 3:
        baanim_setEndAndDuration(self, 0.5456f, 8.0f);
        break;
    case 4:
        func_8009E55C(self, 2, 250.0f);
        func_8009E53C(self, 2, -180.0f);
        func_8009E5A4(self, 2, 2);
        baflag_set(self, 0x2D);
        baanim_setEndAndDuration(self, 1.0f, 1.2f);
        break;
    case 5:
        func_800A2EAC(self);
        baflag_clear(self, 0x2D);
        func_8009E55C(self, 2, 0.0f);
        baphysics_set_target_horizontal_velocity(self, 0.0f);
        break;
    case 0:
        baphysics_reset_gravity(self);
        baflag_clear(self, 0x2D);
        break;
    }
}

void func_80800BEC_bsstatue(PlayerState *self);
f32 bastick_getZonePosition(PlayerState *self);
s32 bastick_getZone(PlayerState *self);
f32 ml_mapNormal_f(f32 value, f32 min, f32 max);

void func_80800790_bsstatue(PlayerState *self)
{
    if (baflag_isTrue(self, 0xF))
    {
        func_8009B7C0(self);
    }
    else
    {
        func_80800BEC_bsstatue(self);
    }
}

void func_808007D4_bsstatue(PlayerState* self)
{
    func_80800130_bsstatue(self);
    func_8080054C_bsstatue(self, 0);
    if (bs_getNextState(self) == 0xF9) {
        baphysics_set_target_horizontal_velocity(self, 0.0f);
    }
}

void func_8080081C_bsstatue(PlayerState *self)
{
    func_808001FC_bsstatue(self);
    self->unk15C.bytes[0] = 0;
    func_8080054C_bsstatue(self, 1);
}

void func_8080084C_bsstatue(PlayerState* self)
{
    s32 ret;
    f32 sp20[3];

    ret = 0;
    bsstatue_entrypoint_0(self);
    func_8009BB24(self, sp20);
    if ((bakey_released(self, 8) && 0.0f < sp20[1]) || !player_canFullJump(self)) {
        baphysics_reset_gravity(self);
    }
    switch (self->unk15C.bytes[0]) {
    case 1:
        if (baanim_isStopped(self)) {
            func_8080054C_bsstatue(self, 2);
        }
        break;
    case 2:
        func_80800790_bsstatue(self);
        if (baanim_isStopped(self)) {
            func_8080054C_bsstatue(self, 3);
        }
        break;
    case 3:
        func_80800790_bsstatue(self);
        if (func_8008DF8C(self, 0x5A)) {
            func_8080054C_bsstatue(self, 4);
        }
        break;
    case 4:
        func_80800790_bsstatue(self);
        if (player_isStable(self)) {
            func_8080054C_bsstatue(self, 5);
        }
        break;
    case 5:
        if (baanim_isStopped(self)) {
            ret = 0xF9;
        }
        break;
    }
    bs_setState(self, ret);
}

s32 bsstatue_entrypoint_3(s32 arg0)
{
    return D_808015B0_bsstatue[arg0];
}

void func_808009C0_bsstatue(PlayerState* self)
{
    func_8009E53C(self, 2, 0.0f);
    func_8009E5A4(self, 2, 3);
    func_8009E55C(self, 2, 0.0f);
    baflag_clear(self, 0x2B);
    func_80800130_bsstatue(self);
}

void func_80800A24_bsstatue(PlayerState *self)
{
    func_808001FC_bsstatue(self);
    func_8009E55C(self, 2, 110.0f);
    func_8009E5A4(self, 2, 3);
    baanim_playForDuration_onceSmooth(self, 0x1F0, 1.3f);
    func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 2, BA_PHYSICS_2_NORMAL);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
}

void func_8009DBB0(PlayerState*, s32, f32, f32, s32);
int baanim_isStopped(PlayerState *self);

void func_80800AA8_bsstatue(PlayerState *self)
{
    s32 next;

    next = 0;
    bsstatue_entrypoint_0(self);
    if (baanim_isAt(self, 0.05f))
    {
        func_8009DBB0(self, 0x4A1, 0.88f, 0.92f, 7000);
    }
    if (baanim_isAt(self, 0.4f))
    {
        func_8009DBB0(self, 0x632, 0.6f, 0.65f, 12000);
    }
    if (baanim_isAt(self, 0.85f))
    {
        func_8009DBB0(self, 0x4A1, 0.94f, 0.98f, 6000);
    }
    if (baanim_isAt(self, 0.5f))
    {
        baflag_clear(self, 0x2B);
    }
    if (baanim_isAt(self, 0.3597f))
    {
        baflag_set(self, 0x2B);
    }
    if (baanim_isStopped(self))
    {
        next = 0xF9;
    }
    bs_setState(self, next);
}

s32 bsstatue_entrypoint_4(s32 arg0)
{
    return D_808015C0_bsstatue[arg0];
}

void func_80800BEC_bsstatue(PlayerState *self)
{
    f32 pos = bastick_getZonePosition(self);

    switch (bastick_getZone(self)) {
        case 0:
            baphysics_set_target_horizontal_velocity(self, 0.0f);
            break;
        case 1:
            baphysics_set_target_horizontal_velocity(self, ml_mapNormal_f(pos, 100.0f, 650.0f));
            break;
    }
}

void func_80800C64_bsstatue(PlayerState *self)
{
    func_80800000_bsstatue(self, 1);
    _bsrest_entrypoint_14(self);
    func_80800130_bsstatue(self);
}

void func_80800C98_bsstatue(PlayerState *self)
{
    func_808001FC_bsstatue(self);
    _bsrest_entrypoint_16(self);
    func_80800000_bsstatue(self, 0);
}

void func_80800CCC_bsstatue(PlayerState *self)
{
    s32 next;

    next = 0;
    if (_bsrest_entrypoint_20(self))
    {
        next = _bsrest_entrypoint_13(self);
    }
    bs_setState(self, next);
}

s32 bsstatue_entrypoint_5(s32 arg0)
{
    return D_808015D0_bsstatue[arg0];
}

void func_80800D20_bsstatue(PlayerState* self)
{
    if (func_8009E6EC(self) == 0x81) {
        if (func_80099A58(self) == 0x11E8) {
            self->unk164.word++;
        }
        func_8009E830(self, 2);
    } else {
        func_808003B4_bsstatue(self);
    }
}

void func_80800D84_bsstatue(PlayerState *self)
{
    func_800A05DC(self);
    func_8009EBD0();
    baflag_set(self, 0x40);
}

void func_80800DB8_bsstatue(PlayerState *self, s32 arg1)
{
    self->unk15C.bytes[0] = arg1;
    switch (arg1)
    {
        case 1:
            baanim_playForDuration_loopSmooth(self, 0x1EE, 6.5f);
            func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 2, BA_PHYSICS_2_NORMAL);
            baphysics_set_target_horizontal_velocity(self, 0.0f);
            func_8009BA9C(self, NULL);
            self->unk164.word = 0;
            break;
        case 2:
            baanim_playForDuration_onceSmooth(self, 0x1F1, 2.0f);
            func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 2, BA_PHYSICS_2_NORMAL);
            baphysics_set_target_horizontal_velocity(self, 0.0f);
            func_8009BA9C(self, NULL);
            func_800FC660(0x17);
            break;
        case 3:
            func_80800D84_bsstatue(self);
            break;
    }
}

void func_80800EAC_bsstatue(s32 arg0)
{
    func_8008E95C();
    func_80800130_bsstatue(arg0);
}

void func_80800ED4_bsstatue(PlayerState* self)
{
    func_808001FC_bsstatue(self);
    func_8008E944(self);
    if (_badialog_entrypoint_4(self, 0x11E8, 4, 0x51) != 0) {
        func_80800DB8_bsstatue(self, 1);
    } else {
        func_80800DB8_bsstatue(self, 2);
    }
}

void func_8080147C_bsstatue(PlayerState *self);

void func_80800F3C_bsstatue(PlayerState *self)
{
    func_8080147C_bsstatue(self);
    switch (self->unk15C.bytes[0]) {
        case 1:
            if (self->unk164.word != 0) {
                func_80800DB8_bsstatue(self, 2);
            }
            break;
        case 2:
            if (baanim_isAt(self, 0.9f)) {
                func_80800DB8_bsstatue(self, 3);
            }
            break;
    }
}

s32 bsstatue_entrypoint_6(s32 arg0)
{
    return D_808015E0_bsstatue[arg0];
}

void func_80800FCC_bsstatue()
{
    func_80800130_bsstatue();
}

void func_80800FEC_bsstatue(PlayerState* self)
{
    func_808001FC_bsstatue(self);
    baanim_playForDuration_onceSmooth(self, 0x1F1, 2.0f);
    func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 2, BA_PHYSICS_2_NORMAL);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    func_8009BA9C(self, NULL);
    func_800FC660(0x17);
}

void func_80801060_bsstatue(PlayerState *self)
{
    func_8080147C_bsstatue(self);
    if (baanim_isAt(self, 0.9f))
    {
        func_80800D84_bsstatue(self);
    }
}

s32 bsstatue_entrypoint_7(s32 arg0)
{
    return D_808015F0_bsstatue[arg0];
}

void func_808010B4_bsstatue()
{
    func_80800130_bsstatue();
}

void func_808010D4_bsstatue(PlayerState* self)
{
    func_808001FC_bsstatue(self);
    baanim_playForDuration_loopSmooth(self, 0x1EE, 6.5f);
    func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_3_BOUNDED, 1, BA_PHYSICS_2_NORMAL);
    yaw_setVelocityBounded(self, 300.0f, 3.5f);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
}

int bainput_should_enter_first_person(PlayerState *self);
s32 _badrone_entrypoint_24(PlayerState *self);
int bakey_pressed(PlayerState *self, s32 id);

void func_80801144_bsstatue(PlayerState *self)
{
    s32 next;

    next = 0;
    bsstatue_entrypoint_0(self);
    if (bainput_should_enter_first_person(self))
    {
        next = _badrone_entrypoint_24(self);
    }
    if (bastick_getZone(self) == 1)
    {
        next = 0xFA;
    }
    if (bakey_pressed(self, 9))
    {
        if (func_80800104_bsstatue(self))
        {
            next = 0xF8;
        }
        else
        {
            next = 0xFC;
        }
    }
    if (bakey_pressed(self, 8))
    {
        next = 0xFB;
    }
    if (func_80800078_bsstatue(self))
    {
        next = 0xFD;
    }
    bs_setState(self, next);
}

s32 bsstatue_entrypoint_8(s32 arg0)
{
    return D_80801600_bsstatue[arg0];
}

void func_80801218_bsstatue()
{
    func_80800130_bsstatue();
}

void func_80801238_bsstatue(PlayerState *self)
{
    func_808001FC_bsstatue(self);
    baanim_playForDuration_loopSmooth(self, 0x1E5, 1.38f);
    func_8009FFD8(self, 2, 3, 1, 2);
    yaw_setVelocityBounded(self, 300.0f, 3.5f);
    baanim_setDurationRange(self, 0.3f, 4.0f);
    func_8008C9F0(self, 100.0f, 650.0f, 2.0f, 0.9f);
    func_8008CA30(self, 1.0f);
    self->unk160.word = 0;
}

void func_800A2D2C(PlayerState *, f32, s32);
void func_8009DB04(PlayerState *, s32, f32, s32);
f32 rand_f(void);
f32 rand_fBounded(f32, f32);
s32 func_8009BCD4(PlayerState *, f32);

void func_808012E8_bsstatue(PlayerState *self)
{
    s32 next;

    next = 0;
    bsstatue_entrypoint_0(self);
    func_800A2D2C(self, 0.4917f, 3);
    func_800A2D2C(self, 0.9917f, 4);
    if (baanim_isAt(self, 0.4917f) || baanim_isAt(self, 0.9917f))
    {
        if (self->unk160.word == 0 && rand_f() < 0.55f)
        {
            self->unk160.word = 1;
            func_8009DB04(self, 0x4A1, rand_fBounded(0.88f, 0.96f), 5000);
        }
        else
        {
            self->unk160.word = 0;
        }
    }
    func_80800BEC_bsstatue(self);
    if (bastick_getZone(self) == 0 && func_8009BCD4(self, 3.0f))
    {
        next = 0xF9;
    }
    if (bakey_pressed(self, 9))
    {
        if (func_80800104_bsstatue(self))
        {
            next = 0xF8;
        }
        else
        {
            next = 0xFC;
        }
    }
    if (bakey_pressed(self, 8))
    {
        next = 0xFB;
    }
    if (func_80800078_bsstatue(self))
    {
        next = 0xFD;
    }
    bs_setState(self, next);
}

s32 bsstatue_entrypoint_9(s32 arg0)
{
    return D_80801610_bsstatue[arg0];
}

void func_8080147C_bsstatue(PlayerState *self)
{
    if (baanim_isAt(self, 0.16f))
    {
        func_8009DB04(self, 0x632, 0.8f, 12000);
    }
    if (baanim_isAt(self, 0.39f))
    {
        func_8009DB04(self, 0x632, 0.7f, 16000);
    }
    if (baanim_isAt(self, 0.74f))
    {
        func_8009DB04(self, 0x632, 0.6f, 20000);
    }
}
