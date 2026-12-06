#include "common.h"

extern ActorData D_80800410_chcrate;
ActorData* chcrate_entrypoint_0()
{
    return &D_80800410_chcrate;
}
extern ActorData D_80800458_chcrate;
ActorData* chcrate_entrypoint_1()
{
    return &D_80800458_chcrate;
}
extern ActorData D_808004A0_chcrate;
ActorData* chcrate_entrypoint_2()
{
    return &D_808004A0_chcrate;
}
extern s32 func_80800380_chcrate(Actor *);
extern s32 flag_getValue(GameFlag);
extern void actor_mark_delete(Actor *);
void func_80800024_chcrate(Actor *arg0) {
    s32 flag;

    flag = func_80800380_chcrate(arg0);
    if (flag != 0 && flag_getValue(flag) != 0) {
        actor_mark_delete(arg0);
    }
}

extern void func_800EC398(Unk80132ED0 *, f32 *);
extern f32 func_800EC708(Unk80132ED0 *);
extern void _chexploder_entrypoint_4();
extern void func_80800104_chcrate(Actor *);

s32 func_80800064_chcrate(Actor *arg0, s32 arg1, Unk80132ED0 *arg2) {
    Unk80132ED0 *sp1C;

    switch (arg1) {
    case 0x40:
        sp1C = *(Unk80132ED0 **)&arg2;
        func_800EC398(sp1C, (f32 *)arg0->actorData);
        ((f32 *)arg0->actorData)[1] += func_800EC708(sp1C);
        _chexploder_entrypoint_4(arg0, *(s32 *)sp1C + 4, 4);
        break;
    case 0x90:
        func_80800104_chcrate(arg0);
        break;
    default:
        return 0;
    }
    return 1;
}

void* func_80101080(void);
Actor* func_80106790(Unk80132ED0 *);
void _chexploder_entrypoint_12(Actor*, s32);
s32 func_800BBCB8(f32*, f32*, f32, s32, s32*);
s32 func_801096C8(Actor *, s32);
void _subaddieaudioquick_entrypoint_2(Actor*, f32*, s32*);
void _chbaddiesetup_entrypoint_5(s32, s32, s32, s32, s32, s32);
void _chcrate_entrypoint_3();
void flag_setValueTrue(GameFlag);
void func_80101FDC(Actor*, u32);
void func_80103110(Actor*, u32);
s32 actor_disableCollision(Actor*);
void func_8010A624(Actor*);
extern s32 D_80800508_chcrate[];
extern s32 D_808004E8_chcrate[];
extern s32 D_808004F8_chcrate[];

void func_80800104_chcrate(Actor *arg0) {
    Actor *sp4C;
    s32 sp48;
    s32 sp44;
    s32 sp40;
    s32 sp3C;
    s32 sp38;
    s32 sp34;

    sp4C = func_80106790(func_80101080());
    sp48 = func_80800380_chcrate(arg0);
    _chexploder_entrypoint_12(sp4C, 0x32);
    func_800BBCB8(arg0->position, (f32 *)arg0->actorData, arg0->scale, 0xA, D_80800508_chcrate);
    func_801096C8(arg0, 0);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808004E8_chcrate);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808004F8_chcrate);
    if ((s32)arg0->unk74_7 >= 0x33) {
        sp44 = arg0->position[0];
        sp40 = arg0->position[1];
        sp3C = arg0->position[2];
        sp38 = arg0->rotation[1];
        sp34 = arg0->unk74_7;
        _chbaddiesetup_entrypoint_5((s32)_chcrate_entrypoint_3, *(s32 *)&sp44, *(s32 *)&sp40, *(s32 *)&sp3C, *(s32 *)&sp38, *(s32 *)&sp34);
    } else if (sp48 != 0) {
        flag_setValueTrue(sp48);
    }
    if (sp48 != 0) {
        actor_mark_delete(arg0);
        return;
    }
    func_80101FDC(arg0, 2);
    func_80103110(arg0, 0);
    actor_disableCollision(arg0);
    func_8010A624(arg0);
    arg0->unk64_16 = 0;
}

s32 func_808003AC_chcrate(s32 arg0);
Actor* func_80108474(u32, f32*, s32);
s32 collectable_isCollected(s32, s32);
void collectable_spawnItem(u32, s32, f32*, u32, void*);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/crate/chcrate_entrypoint_3.s")
#else
// NONMATCHING: one swc1 scheduled earlier; jump table label
void chcrate_entrypoint_3(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    f32 pos[3];
    Actor *actor;

    pos[0] = arg0;
    pos[1] = arg1;
    pos[2] = arg2;
    actor = NULL;
    switch (arg4) {
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x36:
    case 0x37:
    case 0x38:
    case 0x3A:
    case 0x3B:
        actor = func_80108474(func_808003AC_chcrate(arg4), pos, arg3);
        actor->unk74_7 = 0x32;
        break;
    case 0x39:
        if (!collectable_isCollected(6, 2)) {
            collectable_spawnItem(6, 2, pos, 3, NULL);
        }
        break;
    }
    if (actor) {
        actor->unk70_17 = 1;
    }
}
#endif

s32 func_80800380_chcrate(Actor *arg0) {
    if ((s32)arg0->unk74_7 < 0x32) {
        arg0 = (Actor *)(0x31 - arg0->unk74_7);
        return (s32)arg0 + 0xA40;
    }
    return 0;
}

extern s16 D_8080053C_chcrate[];
s32 func_808003AC_chcrate(s32 arg0) {
    s32 index;

    index = arg0 - 0x32;
    if (index > 0) {
        return D_8080053C_chcrate[index];
    }
    return 0;
}
