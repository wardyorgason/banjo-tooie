#include "bs/drone/waitbabykaz.h"
#include "ba/playerstate.h"
#include "ba/anim.h"
#include "ba/data.h"
#include "core2/1E77A20.h"
#include "core2/1E72EA0.h"
#include "core2/1E78BF0.h"
#include "core2/1ECE0B0.h"
#include "pl/su.h"

void bsdronewaitbabykaz_entrypoint_0(s32 arg0) {}

void bsdronewaitbabykaz_entrypoint_1(PlayerState *self) {
    f32 duration;
    AssetId anim_id;

    _badata_entrypoint_3(self, &anim_id, &duration);
    baanim_playForDuration_loopSmooth(self, anim_id, duration);
    func_8009FFD8(self, 1, 1, 3, 2);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/drone/waitbabykaz/bsdronewaitbabykaz_entrypoint_2.s")
#else
// NONMATCHING: jump table label/rodata position only
void bsdronewaitbabykaz_entrypoint_2(PlayerState *self) {
    s32 character;

    switch (func_8009E6EC(self)) {
    case 0x20:
    case 0x21:
    case 0x24:
    case 0x2D:
    case 0x2E:
    case 0x2F:
    case 0x4E:
    case 0x51:
    case 0x52:
    case 0x59:
    case 0x5A:
    case 0x5B:
    case 0x5C:
        func_80099B94(self);
        character = _character_findCharOfTransform(TRANSFORM_11_CLOCKWORK);
        if (character != -1) {
            func_800F7B9C(character, 0x87);
        }
        func_8009E830(self, 2);
        break;
    case 0x6B:
        func_80099B94(self);
        break;
    case 0x15:
    case 0x1C:
    case 0x1D:
    case 0x1E:
        break;
    default:
        func_80099B94(self);
        break;
    }
}
#endif

void bsdronewaitbabykaz_entrypoint_3(PlayerState *self) {
    s32 next_state = 0;

    if (_character_findCharOfTransform(0x11) == -1) {
        next_state = _badata_entrypoint_34(self);
    }
    bs_setState(self, next_state);
}
