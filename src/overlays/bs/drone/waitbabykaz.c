#include "bs/drone/waitbabykaz.h"
#include "ba/playerstate.h"
#include "ba/anim.h"
#include "ba/data.h"
#include "core2/1E77A20.h"
#include "core2/1E78BF0.h"
#include "pl/su.h"

void bsdronewaitbabykaz_entrypoint_0(s32 arg0) {}

void bsdronewaitbabykaz_entrypoint_1(PlayerState *self) {
    f32 duration;
    AssetId anim_id;

    _badata_entrypoint_3(self, &anim_id, &duration);
    baanim_playForDuration_loopSmooth(self, anim_id, duration);
    func_8009FFD8(self, 1, 1, 3, 2);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/bs/drone/waitbabykaz/bsdronewaitbabykaz_entrypoint_2.s")

void bsdronewaitbabykaz_entrypoint_3(PlayerState *self) {
    s32 next_state = 0;

    if (_character_findCharOfTransform(0x11) == -1) {
        next_state = _badata_entrypoint_34(self);
    }
    bs_setState(self, next_state);
}
