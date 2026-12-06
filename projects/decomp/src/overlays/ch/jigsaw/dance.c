#include "common.h"
#include "core2/anctrl.h"
#include "core2/1E691A0.h"
#include "core2/1EA1DA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EE5DF0.h"

void func_800C8B84(s32);
s32 collectable_getSpecialColorIdx_DUPE(s32, s32);
s32 func_800C8A98(void);
void func_800CF9E4(s32, s32, s32);
void func_800C8CB8(s32, f32[3]);

void func_80800000_chjigsawdance(Actor* arg0)
{
    s32 idx;

    idx = collectable_getSpecialColorIdx_DUPE((s32)arg0->unk50, 1);
    if (idx != -1)
    {
        arg0->unk6C_0 = func_800C8A98();
        func_800CF9E4((s32)arg0->unk50, 1, arg0->unk6C_0);
        func_800C8CB8(arg0->unk6C_0, arg0->position);
    }
    else
    {
        arg0->unk6C_0 = 0;
    }
}

void func_808000AC_chjigsawdance(Actor* arg0)
{
    if (arg0->unk6C_0 != 0)
    {
        func_800C8B84(arg0->unk6C_0);
        arg0->unk6C_0 = 0;
    }
}

AnimCtrl *func_8008FD20(void);

void func_808000F0_chjigsawdance(Actor *arg0) {
    AnimCtrl *sp3C;
    AnimCtrl *anim;
    f32 sp2C[3];

    if (arg0->unk6C_0 != 0) {
        if (func_80101F24(arg0) > 0.85f) {
            func_800C8B84(arg0->unk6C_0);
            arg0->unk6C_0 = 0;
        } else {
            func_8008FE94(7, sp2C);
            func_800C8CB8(arg0->unk6C_0, sp2C);
        }
    }
    switch (arg0->unk70_10) {
    case 1:
        break;
    case 2:
        func_8010D254(arg0->position);
        arg0->rotation[1] = func_80090010();
        sp3C = func_8008FD20();
        anim = func_80104248(arg0);
        anctrl_setSmoothTransition(anim, 0);
        anctrl_setIndex(anim, anctrl_getIndex(sp3C));
        anctrl_setStart(anim, anctrl_getAnimTimer(sp3C));
        anctrl_setDuration(anim, 1000.0f);
        anctrl_start(anim);
        break;
    case 3:
        sp3C = func_8008FD20();
        anim = func_80104248(arg0);
        anctrl_setSmoothTransition(anim, 0);
        anctrl_setStart(anim, anctrl_getAnimTimer(sp3C));
        anctrl_setDuration(anim, 1000.0f);
        anctrl_start(anim);
        break;
    case 4:
        func_8010D254(arg0->position);
        arg0->rotation[1] = func_80090010();
        sp3C = func_8008FD20();
        anim = func_80104248(arg0);
        anctrl_setSmoothTransition(anim, 0);
        anctrl_setStart(anim, anctrl_getAnimTimer(sp3C));
        anctrl_setDuration(anim, 1000.0f);
        anctrl_start(anim);
        break;
    }
}

void chjigsawdance_entrypoint_0(Actor* arg0, s32 arg1)
{
    arg0->unk50 = arg1;
}

void chjigsawdance_entrypoint_1(Actor* arg0, s32 arg1)
{
    AnimCtrl *anim;

    switch (arg1)
    {
    case 3:
        if (arg0->unk70_10 == 1)
        {
            func_80101FDC(arg0, 2);
            anctrl_setPlaybackType(func_80104248(arg0), 1);
        }
        break;
    case 2:
        func_80101FDC(arg0, 3);
        break;
    case 1:
        func_80101FDC(arg0, 4);
        break;
    case 4:
        func_8010D254(arg0->position);
        arg0->rotation[1] = func_80090010();
        anim = func_80104248(arg0);
        anctrl_setSmoothTransition(anim, 0);
        anctrl_setStart(anim, anctrl_getAnimTimer(func_8008FD20()));
        anctrl_setDuration(anim, 1000.0f);
        anctrl_start(anim);
        break;
    case 5:
        if (arg0->unk6C_0 != 0)
        {
            func_800C8B84(arg0->unk6C_0);
            arg0->unk6C_0 = 0;
        }
        func_800FFA88(arg0->unk0);
        break;
    default:
        break;
    }
}

extern ActorData D_80800488_chjigsawdance;
ActorData* chjigsawdance_entrypoint_2()
{
    return &D_80800488_chjigsawdance;
}
