#include "common.h"

typedef struct {
    u8 pad0[0xE];
    s16 unkE;
    u8 pad10[8];
    u32 unk18;
} CoasterPlayerMem;

s32 _sucoasterdata_entrypoint_4(s32 arg0);
void _sucoaster_entrypoint_6(Actor *, f32);
void _sucoaster_entrypoint_18(Actor *);
f32 _subaddiejoy_entrypoint_9(Actor *, f32 *, s32);
f32 func_80107C00(void);
f32 func_800F15F8(f32, f32, f32);
f32 func_800F2094(f32, f32);
void func_80102BF8(Actor *, f32, f32, f32);
s32 func_8010B990(Actor *, s32);

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/player/sucoasterplayer_entrypoint_0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/player/sucoasterplayer_entrypoint_1.s")

s32 sucoasterplayer_entrypoint_2(Actor *arg0, f32 arg1) {
    CoasterPlayerMem *mem = (CoasterPlayerMem *)actor_getAdditionalMem(arg0, 0);
    f32 dist;

    *(f32 *)((u8 *)arg0 + 0x24) = func_800F15F8(*(f32 *)((u8 *)arg0 + 0x24), (f32)mem->unkE, func_80107C00() * arg1);
    _sucoaster_entrypoint_18(arg0);
    dist = func_800F2094(arg0->unk54, arg0->rotation[1]);
    func_80102BF8(arg0, 0.3f, 1.0f, 1000.0f);
    if (100.0f <= dist) {
        return 1;
    }
    func_8010B990(arg0, 0x205025);
    return 1;
}

s32 sucoasterplayer_entrypoint_3(Actor *arg0) {
    CoasterPlayerMem *mem = (CoasterPlayerMem *)actor_getAdditionalMem(arg0, 0);
    f32 f;

    f = _subaddiejoy_entrypoint_9(arg0, &arg0->unk54, 1);
    _sucoaster_entrypoint_6(arg0, (f32)_sucoasterdata_entrypoint_4(mem->unk18 >> 28) * f);
    return f != 0.0f;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/player/func_8080076C_sucoasterplayer.s")
