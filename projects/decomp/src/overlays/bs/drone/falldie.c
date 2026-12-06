#include "bs/drone/falldie.h"
#include "ba/anim.h"
#include "ba/data.h"
#include "ba/sudie.h"
#include "core2/1E6B900.h"
#include "core2/1E6F080.h"
#include "core2/1E72180.h"
#include "core2/1E72EA0.h"
#include "core2/1E77A20.h"
#include "core2/1E78BF0.h"
#include "core2/1E7D460.h"
#include "core2/1ED4E30.h"
#include "core2/anctrl.h"

typedef struct {
    u8 pad0[0x190];
    s32 unk190;
} BsDroneFallDieState;

void func_80800000_bsdronefalldie(PlayerState *self, s32 arg1)
{
    if (arg1 == 2) {
        _basudie_entrypoint_0(self);
    }
    ((BsDroneFallDieState *)self)->unk190 = arg1;
}

void bsdronefalldie_entrypoint_0(PlayerState *self)
{
    func_800961AC(self, 1);
    func_80092880(self, 1);
}

void bsdronefalldie_entrypoint_1(PlayerState *self)
{
    s32 pad;
    f32 sp38;
    f32 sp34;
    f32 sp30;
    s32 sp2C;
    AnimCtrl *anctrl;

    _basudie_entrypoint_1(self);
    anctrl = baanim_getAnimCtrlPtr(self);
    _badata_entrypoint_6(self, &sp2C, &sp30, &sp34, &sp38);
    if (sp34 == sp38) {
        anctrl_reset(anctrl);
        anctrl_setIndex(anctrl, sp2C);
        anctrl_setDuration(anctrl, sp30);
        anctrl_setStart(anctrl, sp34);
        anctrl_setSubrange(anctrl, sp34, sp38);
        anctrl_setPlaybackType(anctrl, 1);
        anctrl_start(anctrl);
    } else {
        anctrl_reset(anctrl);
        anctrl_setIndex(anctrl, sp2C);
        anctrl_setDuration(anctrl, sp30);
        anctrl_setSubrange(anctrl, sp34, sp38);
        anctrl_setPlaybackType(anctrl, 4);
        anctrl_start(anctrl);
    }
    func_8009FFD8(self, 1, 1, 3, 2);
    func_800961AC(self, 6);
    func_800A0180(self);
    func_800A4DFC(self, 5);
    func_80098B4C(self, 0);
    func_80092880(self, 0);
    ((BsDroneFallDieState *)self)->unk190 = 0;
    func_80800000_bsdronefalldie(self, 1);
}

void bsdronefalldie_entrypoint_2(PlayerState *self)
{
    if (func_8009E6EC(self) != 0x91) {
        func_80099AA8(self);
    }
}

void bsdronefalldie_entrypoint_3(PlayerState *self)
{
    switch (((BsDroneFallDieState *)self)->unk190) {
    case 1:
        if (!func_800FCCD4(_badata_entrypoint_16())) {
            func_80800000_bsdronefalldie(self, 2);
        }
        break;
    case 2:
        break;
    }
}
