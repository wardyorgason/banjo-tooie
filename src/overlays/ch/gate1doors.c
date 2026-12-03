#include "common.h"

void func_80103110(Actor*, u32);
Actor* func_80106790(Unk80132ED0 *);
s32 actor_disableCollision(Actor*);
void flag_setValueTrue(s32);

s32 func_80800000_chgate1doors(Actor *arg0, s32 arg1, f32 arg2)
{
    Actor *other;

    switch (arg1) {
    case 0x40:
        other = func_80106790(arg0->unk3C);
        if ((s32)arg0->unk70_10 < 3) {
            func_80103110(arg0, 1);
        }
        if ((s32)other->unk70_10 < 3) {
            func_80103110(other, 1);
        }
        actor_disableCollision(arg0);
        actor_disableCollision(other);
        flag_setValueTrue(0xB1);
        break;
    default:
        return 0;
    }
    return 1;
}

s32 flag_getValue(s32);
s32 actor_disableCollision(Actor*);
void func_80101FDC(Actor*, u32);
Actor* _subaddiefind_entrypoint_0(f32*, s32 propId, s32, s32);

void func_808000A4_chgate1doors(Actor *arg0)
{
    Actor *other;

    if (flag_getValue(0xB1)) {
        arg0->rotation[1] = 90.0f;
        actor_disableCollision(arg0);
        func_80101FDC(arg0, 3);
        return;
    }
    other = _subaddiefind_entrypoint_0(arg0->position, 0x129, -1, 0);
    if (other != NULL) {
        other->unk3C = arg0->unk0;
        arg0->unk3C = other->unk0;
    }
}

void ml_vec3f_getVecFromYaw(f32[3], f32, f32);
void ml_vec3f_add(f32[3], f32[3]);
void func_80102B2C(Actor*, f32);
s32 func_80102CF4(Actor*, f32);
void func_80109748(f32*, s32, s32, s32, f32, s32, s32, s32);
void _subaddieDll_entrypoint_4(Actor*, u32);
void _subaddieaudioloop_entrypoint_2(Actor*);
s32 _subaddieaudioloop_entrypoint_4(Actor*, f32*, u32, u32*);
void _subaddieaudioquick_entrypoint_2(Actor*, f32[3], s32*);
extern s32 D_80800480_chgate1doors[];
extern s32 D_80800494_chgate1doors[];
extern u32 D_808004A8_chgate1doors[];

void func_80800128_chgate1doors(Actor *arg0)
{
    f32 sp3C[3];

    switch (arg0->unk70_10) {
    case 1:
        if (flag_getValue(0xB1)) {
            ml_vec3f_getVecFromYaw(sp3C, arg0->rotation[1] - 180.0f, 400.0f);
            ml_vec3f_add(sp3C, arg0->position);
            func_80109748(sp3C, 8, -40, 100, 2.15f, 0xB4, 0x3C, 0x50);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800480_chgate1doors);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800494_chgate1doors);
            func_80101FDC(arg0, 2);
            _subaddieDll_entrypoint_4(arg0, 1);
            arg0->unk74_30 = 0;
            arg0->unk58 = 0.0f;
        }
        break;
    case 2:
        arg0->unk54 = 90.0f;
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_808004A8_chgate1doors);
        if (func_80102CF4(arg0, 2.0f)) {
            func_80101FDC(arg0, 3);
            func_80103110(arg0, 0);
            _subaddieaudioloop_entrypoint_2(arg0);
        } else {
            func_80102B2C(arg0, 1.0f);
        }
        break;
    case 3:
        break;
    }
}

void func_808002B0_chgate1doors(Actor *arg0)
{
    Actor *other;

    if (flag_getValue(0xB1)) {
        arg0->rotation[1] = -90.0f;
        actor_disableCollision(arg0);
        func_80101FDC(arg0, 3);
        return;
    }
    other = _subaddiefind_entrypoint_0(arg0->position, 0x128, -1, 0);
    if (other != NULL) {
        other->unk3C = arg0->unk0;
        arg0->unk3C = other->unk0;
    }
}

void ml_vec3f_getVecFromYaw(f32[3], f32, f32);
void ml_vec3f_add(f32[3], f32[3]);
void func_80102B2C(Actor*, f32);
s32 func_80102CF4(Actor*, f32);
void func_80109748(f32*, s32, s32, s32, f32, s32, s32, s32);

void func_80800334_chgate1doors(Actor *arg0)
{
    f32 sp34[3];

    switch (arg0->unk70_10) {
    case 1:
        if (flag_getValue(0xB1)) {
            ml_vec3f_getVecFromYaw(sp34, arg0->rotation[1], 400.0f);
            ml_vec3f_add(sp34, arg0->position);
            func_80109748(sp34, 8, -40, 100, 2.15f, 0xB4, 0x3C, 0x50);
            func_80101FDC(arg0, 2);
            func_80103110(arg0, 1);
        }
        break;
    case 2:
        arg0->unk54 = -90.0f;
        if (func_80102CF4(arg0, 2.0f)) {
            func_80101FDC(arg0, 3);
            func_80103110(arg0, 0);
        } else {
            func_80102B2C(arg0, 1.0f);
        }
        break;
    case 3:
        break;
    }
}

extern ActorData D_808004B8_chgate1doors;
ActorData* chgate1doors_entrypoint_0()
{
    return &D_808004B8_chgate1doors;
}
extern ActorData D_80800500_chgate1doors;
ActorData* chgate1doors_entrypoint_1()
{
    return &D_80800500_chgate1doors;
}
