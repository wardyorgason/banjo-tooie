#include "bs/drone/look.h"
#include "ba/fpctrl.h"
#include "ba/data.h"
#include "bs/state.h"
#include "core2/1E72EA0.h"
#include "core2/1ECA640.h"

s32 _bafpctrl_entrypoint_6(PlayerState *self);
void _bafpctrl_entrypoint_13(PlayerState *self, s32);
u8 func_800A3404(PlayerState *self);
void func_800A4EC8(PlayerState *self);

void bsdronelook_entrypoint_0(PlayerState *self) {
    if (_bafpctrl_entrypoint_4(self) == 2) {
        _bafpctrl_entrypoint_13(self, 1);
    }
    if (_bafpctrl_entrypoint_6(self)) {
        func_800A4EC8(self);
        _bafpctrl_entrypoint_17(self);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/drone/look/bsdronelook_entrypoint_1.s")

f32 bsdronelook_entrypoint_2(f32 arg0) {
    if (180.0f < arg0) {
        return ml_max_f(292.0f, arg0);
    }
    if (arg0 < -65.0f) {
        return ml_max_f(-65.0f, arg0);
    }
    return ml_min_f(70.0f, arg0);
}

void bsdronelook_entrypoint_3(PlayerState *self) {
    s32 next_state = 0;

    if (_bafpctrl_entrypoint_4(self) != 3 && !func_800A3404(self)) {
        next_state = _badata_entrypoint_34(self);
    }
    bs_setState(self, next_state);
}

void bsdronelook_entrypoint_4(PlayerState *self) {
    func_80099B94(self);
}
