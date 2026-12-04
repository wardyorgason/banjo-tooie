#include "bs/mum/cast.h"
#include "ba/anim.h"
#include "ba/data.h"
#include "ch/jujubagfx.h"
#include "core2/1EB3750.h"

#ifndef NONMATCHINGS
s32 func_80800000_bsmumcast(PlayerState *self, s32);
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/mum/cast/func_80800000_bsmumcast.s")
#else
// Decomp failure
#endif

void bsmumcast_entrypoint_0(PlayerState *self) {
    func_8008E95C(self);
    func_800A0DA0(self, 0);
    func_800A0DAC(self, 1);
    _bsmum_entrypoint_1(self);
}

void bsmumcast_entrypoint_1(PlayerState *self) {
    f32 sp24[3];

    _bsmum_entrypoint_2(self);
    func_8008E944(self);
    func_80099A7C(self, sp24);
    func_800A00CC(self, sp24);
    self->unk15C.word = 0;
    if (func_8009EA20() != 0) {
        func_80800000_bsmumcast(self, 4);
        return;
    }
    func_80800000_bsmumcast(self, 1);
}

void bsmumcast_entrypoint_2(PlayerState *self) {
    switch (func_8009E6EC(self)) {
        case 0x16:
        case 0x17:
        case 0x18:
        case 0x19:
        case 0x1A:
        case 0x1B:
        case 0x1F:
        case 0x20:
        case 0x21:
        case 0x22:
        case 0x23:
        case 0x24:
        default:
            func_80099B94(self);
            break;
        case 0x15:
        case 0x1C:
        case 0x1D:
        case 0x1E:
        case 0x25:
        case 0x43:
            break;
    }
}

void bsmumcast_entrypoint_3(PlayerState *self) {
    s32 next = 0;

    switch (self->unk15C.word) {
        case 0:
            break;
        case 1:
            if (baanim_isStopped(self)) {
                func_80800000_bsmumcast(self, 2);
            }
            if (baanim_isAt(self, 0.3608f)) {
                func_800A0DAC(self, 0);
                func_800A0DA0(self, 1);
            }
            if (baanim_isAt(self, 0.5f)) {
                _chjujubagfx_entrypoint_2();
            }
            break;
        case 2:
            if (flag_getValue(0x9DF)) {
                func_80800000_bsmumcast(self, 3);
            }
            break;
        case 3:
            if (baanim_isAt(self, 0.3608f)) {
                func_800A0DAC(self, 1);
                func_800A0DA0(self, 0);
            }
            if (baanim_isAt(self, 0.2f)) {
                flag_setValueTrue(0x9F3);
            }
            if (baanim_isStopped(self)) {
                if (func_8008E124(self)) {
                    next = _badata_entrypoint_32(self);
                } else {
                    next = 0xE5;
                }
            }
            break;
        case 4:
            func_80800000_bsmumcast(self, 3);
            break;
    }
    bs_setState(self, next);
}

s32 bsmumcast_entrypoint_4(s32 idx) {
    return D_808004A0_bsmumcast[idx];
}
