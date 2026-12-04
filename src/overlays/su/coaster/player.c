#include "common.h"
#include "su/baddieDll.h"
#include "su/baddiefade.h"
#include "core2/1EB5980.h"
#include "core2/1EE06E0.h"

s32 _sucoaster_entrypoint_9(Actor *, s32, s32);
void _sucoaster_entrypoint_10(Actor *, s32);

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

void sucoasterplayer_entrypoint_1(Actor *arg0) {
    if (arg0->unk64_29 == 0) {
        if (arg0->unk70_10 == 0xC) {
            return;
        }
        if (arg0->unk70_25 == 0) {
            return;
        }
        if (arg0->unk70_4 == 0) {
            return;
        }
        if (_subaddieDll_entrypoint_3(arg0)) {
            if (arg0->unk70_10 == 2) {
                _sucoaster_entrypoint_9(arg0, rand_percentChance(0.5f) ? 2 : 3, 7);
            }
        } else if (func_80107070(arg0, 1) == 0) {
            _subaddiefade_entrypoint_3(arg0);
            _sucoaster_entrypoint_10(arg0, 0xE);
        }
        arg0->unk14 |= 0x80000;
    } else {
        arg0->unk14 &= ~0x80000;
        switch (arg0->unk70_10) {
            case 5:
            case 6:
            case 7:
            case 10:
                _sucoaster_entrypoint_9(arg0, 2, 6);
                break;
            case 4:
                _sucoaster_entrypoint_9(arg0, 3, 6);
                break;
            case 8:
            case 9:
            default:
                break;
        }
    }
    arg0->unk54 = arg0->rotation[1];
}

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

typedef struct {
    u8 pad0[0x18];
    u32 unk18;
} PlayerArg;

typedef struct {
    u8 pad0[0x4A];
    u16 unk4A;
} CoasterDataEntry;

CoasterDataEntry *_sucoasterdata_entrypoint_1(s32 arg0);
s32 _sucoaster_entrypoint_9(Actor *, s32, s32);
s32 func_80016B30(s32, s32);

s32 func_8080076C_sucoasterplayer(Actor *arg0, PlayerArg *arg1) {
    if (_sucoasterdata_entrypoint_1(arg1->unk18 >> 28)->unk4A != 0
        && func_80016B30((*(u32 *)((u8 *)arg0 + 0x64) << 3) >> 30, 1) == 1) {
        return _sucoaster_entrypoint_9(arg0, 9, 6);
    }
    return 0;
}
