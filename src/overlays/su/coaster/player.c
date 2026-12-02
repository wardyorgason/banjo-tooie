#include "common.h"

typedef struct {
    u8 pad0[0x18];
    u32 unk18;
} CoasterPlayerMem;

s32 _sucoasterdata_entrypoint_4(s32 arg0);
void _sucoaster_entrypoint_6(Actor *, f32);
f32 _subaddiejoy_entrypoint_9(Actor *, f32 *, s32);

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/player/sucoasterplayer_entrypoint_0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/player/sucoasterplayer_entrypoint_1.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/player/sucoasterplayer_entrypoint_2.s")

s32 sucoasterplayer_entrypoint_3(Actor *arg0) {
    CoasterPlayerMem *mem = (CoasterPlayerMem *)actor_getAdditionalMem(arg0, 0);
    f32 f;

    f = _subaddiejoy_entrypoint_9(arg0, &arg0->unk54, 1);
    _sucoaster_entrypoint_6(arg0, (f32)_sucoasterdata_entrypoint_4(mem->unk18 >> 28) * f);
    return f != 0.0f;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/player/func_8080076C_sucoasterplayer.s")
