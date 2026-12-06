#include "common.h"
#include "su/baddieDll.h"
#include "su/baddiesect.h"
#include "core2/1EDB4D0.h"
#include "core2/1EE1510.h"
#include "core2/1EB3750.h"
#include "core2/1EA9160.h"
#include "core2/1EDC7B0.h"
#include "core2/1E93440.h"
#include "ch/exploder.h"
#include "core2/1EC8070.h"
#include "su/baddieaudioquick.h"
#include "core2/1EB5980.h"

extern s32 D_808009B4_chlagoonbits[];
extern s32 D_808009CC_chlagoonbits[];
void *func_80101080(void);
void func_80800730_chlagoonbits(Actor *arg0, s32 arg1);
void func_808005D0_chlagoonbits(Actor *arg0, s32 arg1);
extern s32 D_808009E4_chlagoonbits[];
extern s32 D_808009FC_chlagoonbits[];
extern s32 D_80800A64_chlagoonbits[];
extern s32 D_80800A30_chlagoonbits[];

extern s32 D_808007D0_chlagoonbits[];
extern f32 D_80800A88_chlagoonbits[];
extern f32 D_80800A7C_chlagoonbits[];

void func_8080023C_chlagoonbits(Actor *arg0);

extern ActorData D_80800804_chlagoonbits;
ActorData* chlagoonbits_entrypoint_0()
{
    return &D_80800804_chlagoonbits;
}
extern ActorData D_8080084C_chlagoonbits;
ActorData* chlagoonbits_entrypoint_1()
{
    return &D_8080084C_chlagoonbits;
}
extern ActorData D_80800894_chlagoonbits;
ActorData* chlagoonbits_entrypoint_2()
{
    return &D_80800894_chlagoonbits;
}
extern ActorData D_808008DC_chlagoonbits;
ActorData* chlagoonbits_entrypoint_3()
{
    return &D_808008DC_chlagoonbits;
}
extern ActorData D_80800924_chlagoonbits;
ActorData* chlagoonbits_entrypoint_4()
{
    return &D_80800924_chlagoonbits;
}
extern ActorData D_8080096C_chlagoonbits;
ActorData* chlagoonbits_entrypoint_5()
{
    return &D_8080096C_chlagoonbits;
}
void func_80800048_chlagoonbits(s32 arg0) 
{
}
void func_80800050_chlagoonbits(Actor *arg0)
{
    if (flag_getValue((arg0->unk6C_9 == 0x368) ? 0xCB : 0xCC)) {
        actor_mark_delete(arg0);
    }
}

void func_808000A4_chlagoonbits(s32 arg0) 
{
}
void func_808000AC_chlagoonbits(Actor *arg0)
{
    arg0->actorData[4] = _subaddiesect_entrypoint_1(arg0);
    if (flag_getValue(0xCF)) {
        func_80108B04(arg0, 0);
        func_80101FDC(arg0, 3);
        arg0->unk64_16 = 0;
    }
}

void func_80800108_chlagoonbits(Actor *arg0)
{
    s32 v;
    s32 id;

    arg0->actorData[4] = _subaddiesect_entrypoint_1(arg0);
    func_80102FDC(arg0, 0.6f);
    if (!func_800DA9E4(0xD0, 1)) {
        flag_setMultipleValue(0xD1, rand_iBounded(0, 4), 2);
    }
    v = flag_getMultipleValue(0xD1, 2);
    id = arg0->unk74_7 - 0x32;
    if (flag_getValue(0x45) || v != id) {
        if (v == id && !collectable_isCollected(0x14, 0)) {
            collectable_spawnItem(0x14, 0, arg0->position, 3, NULL);
        }
        actor_mark_delete(arg0);
    } else {
        _subaddiesect_entrypoint_2(arg0, arg0->actorData[4], 1);
    }
}

void func_808001F4_chlagoonbits(Actor *arg0)
{
    if (arg0->unk70_10 == 2 && _subaddieDll_entrypoint_6(arg0, 0xB)) {
        func_8080023C_chlagoonbits(arg0);
    }
}

void func_808002CC_chlagoonbits(Actor *arg0);
void func_80800360_chlagoonbits(Actor *arg0);
void func_8080041C_chlagoonbits(Actor *arg0);
void func_808004B0_chlagoonbits(Actor *arg0);
void func_80800548_chlagoonbits(Actor *arg0);

void func_8080023C_chlagoonbits(Actor *arg0)
{
    switch (arg0->unk6C_9) {
    case 0x366:
        func_808002CC_chlagoonbits(arg0);
        break;
    case 0x367:
    case 0x368:
        func_80800360_chlagoonbits(arg0);
        break;
    case 0x369:
        func_8080041C_chlagoonbits(arg0);
        break;
    case 0x36C:
        func_808004B0_chlagoonbits(arg0);
        break;
    case 0x36D:
        func_80800548_chlagoonbits(arg0);
        break;
    }
}

void func_808002CC_chlagoonbits(Actor *arg0)
{
    f32 sp24[3];
    ml_vec3f_copy(sp24, arg0->position);
    ml_translateAngleDist(sp24, arg0->rotation[1], -100.0f);
    _chexploder_entrypoint_3(arg0, sp24, 0xE);
    func_800BBCB8(arg0->position, sp24, 0.8f, 5, D_808007D0_chlagoonbits);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808009B4_chlagoonbits);
    flag_setValueTrue(0xCE);
}

void func_80800360_chlagoonbits(Actor *arg0)
{
    s32 flag;
    f32 sp30[3];

    if (arg0->unk6C_9 == 0x368) {
        flag = 0xCB;
    } else {
        flag = 0xCC;
    }
    ml_vec3f_copy(sp30, arg0->position);
    ml_translateAngleDist(sp30, arg0->rotation[1], -100.0f);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808009CC_chlagoonbits);
    func_800BBCB8(arg0->position, sp30, 0.8f, 5, D_808007D0_chlagoonbits);
    _chexploder_entrypoint_3(arg0, sp30, 0xE);
    flag_setValueTrue(flag);
}

void func_8080041C_chlagoonbits(Actor *arg0)
{
    f32 sp24[3];
    ml_vec3f_copy(sp24, arg0->position);
    sp24[1] -= 100.0f;
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808009E4_chlagoonbits);
    func_800BBCB8(arg0->position, sp24, 0.8f, 5, D_808009FC_chlagoonbits);
    _chexploder_entrypoint_3(arg0, sp24, 0xE);
    flag_setValueTrue(0xCD);
}

void func_808004B0_chlagoonbits(Actor *arg0)
{
    f32 *pos;

    pos = arg0->position;
    _chexploder_entrypoint_3(arg0, pos, 7);
    _subaddieaudioquick_entrypoint_2(arg0, pos, D_80800A64_chlagoonbits);
    func_800BBCB8(pos, pos, 2.0f, 6, D_80800A30_chlagoonbits);
    func_80108B04(arg0, 0);
    func_80101FDC(arg0, 3);
    arg0->unk64_16 = 0;
    flag_setValueTrue(0xCF);
}

void func_80800548_chlagoonbits(Actor *arg0)
{
    f32 *pos;

    pos = arg0->position;
    collectable_spawnItem(0x14, 0, pos, 1, NULL);
    _chexploder_entrypoint_3(arg0, pos, 7);
    func_800BBCB8(pos, pos, 0.8f, 5, D_808007D0_chlagoonbits);
    flag_setValueTrue(0x45);
    actor_mark_delete(arg0);
}

void func_808005D0_chlagoonbits(Actor *arg0, s32 arg1)
{
    if (arg0->unk70_10 == 3) {
        actor_mark_delete(arg0);
    }
    if (arg1 == 0) {
        func_80102FDC(func_80108474(0x156, D_80800A88_chlagoonbits, 0), 0.9f);
        func_80102FDC(func_80108474(0x157, D_80800A7C_chlagoonbits, 0), 0.9f);
    }
}

s32 func_80800658_chlagoonbits(Actor *arg0, s32 arg1, s32 arg2)
{
    Actor *actor;

    switch (arg1) {
        case 0x40:
            func_80800730_chlagoonbits(arg0, *(s32 *)&arg2);
            break;
        case 0x3D:
            func_808005D0_chlagoonbits(arg0, *(s32 *)&arg2);
            break;
        case 0x90:
            actor = func_80106790(func_80101080());
            switch (*(s32 *)&arg2) {
                case 0x761:
                    _chexploder_entrypoint_6(actor, 500.0f, 600.0f);
                    _chexploder_entrypoint_7(actor, -500.0f, -400.0f);
                    break;
                case 0x786:
                    _chexploder_entrypoint_12(actor, 0x32);
                    break;
            }
            break;
        default:
            return 0;
    }
    return 1;
}

void func_80800730_chlagoonbits(Actor *arg0, s32 arg1)
{
    if (arg0->unk6C_9 == 0x369) {
        if (_subaddieDll_entrypoint_5(arg0, arg1)) {
            func_80103110(arg0, 1);
            func_80101FDC(arg0, 2);
        } else {
            func_8080023C_chlagoonbits(arg0);
        }
    } else {
        func_8080023C_chlagoonbits(arg0);
    }
}
