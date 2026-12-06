#include "common.h"
#include "core2/1EB3750.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED4E30.h"
#include "core2/1ED8C80.h"
#include "fx/sparkle.h"
#include "gc/egg.h"

s32 _gcegg_entrypoint_1(s32);
s32 _gcegg_entrypoint_3(s32);
s32 _gcegg_entrypoint_4(s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/eggmisc/sueggmisc_entrypoint_0.s")
#else
// NONMATCHING: jump table label/rodata position only
s32 sueggmisc_entrypoint_0(Unk80132ED0 *arg0) {
    if (!arg0->unk18_16) {
        return 0;
    }
    switch ((s32)arg0->unk24_22) {
    case 0x16D:
    case 0x26C:
    case 0x26D:
    case 0x26E:
        return 1;
    case 0x26F:
    case 0x270:
        return arg0->unk24_22 == actor_getActorData(func_80106790(arg0))->unk0;
    default:
        return 0;
    }
}
#endif

void sueggmisc_entrypoint_2(f32 *arg0, s32 arg1);

void sueggmisc_entrypoint_1(Actor *this) {
    s32 egg;
    s32 item;
    u32 character;

    egg = _gcegg_entrypoint_1(this->unk6C_9);
    sueggmisc_entrypoint_2(this->position, egg);
    character = character_getActiveIndex();
    item = _gcegg_entrypoint_5(egg);
    func_800F7664(character, item, 1);
    actor_mark_delete(this);
}

void sueggmisc_entrypoint_2(f32 *arg0, s32 arg1) {
    _fxsparkle_entrypoint_1(arg0, _gcegg_entrypoint_4(arg1));
    func_800FC660(_gcegg_entrypoint_3(arg1));
}

void sueggmisc_entrypoint_3(void) {
    flag_setValueTrue(FLAG3_A31_UNK);
}
