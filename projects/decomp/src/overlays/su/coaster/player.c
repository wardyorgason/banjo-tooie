#include "common.h"
#include "su/baddieDll.h"
#include "su/baddiefade.h"
#include "core2/1EB5980.h"
#include "core2/1EE06E0.h"

s32 _sucoaster_entrypoint_9(Actor *, s32, s32);
void _sucoaster_entrypoint_10(Actor *, s32);
void _sucoaster_entrypoint_11(Actor *, f32);
s32 _sucoaster_entrypoint_16(Actor *, s32);
void _sucoaster_entrypoint_19(Actor *);
s32 _sucoasterdata_entrypoint_2(s32);
s32 _sucoasterdata_entrypoint_3(s32);
void _sucoasterhit_entrypoint_1(Actor *);
s32 _sucoasterhit_entrypoint_2(Actor *);
s32 func_801021BC(Actor *, s32);
s32 func_80016B54(s32, s32);
s32 func_80101DDC(Actor *);
s32 sucoasterplayer_entrypoint_2(Actor *, f32);
s32 sucoasterplayer_entrypoint_3(Actor *);
struct PlayerArg;
s32 func_8080076C_sucoasterplayer(Actor *, struct PlayerArg *);

typedef struct {
    u8 pad0[0xC];
    s16 unkC;
    s16 unkE;
    u8 pad10[8];
    union {
        u32 unk18;
        struct {
            u32 unk18_28 : 4;
            u32 unk18_22 : 6;
            u32 unk18_21 : 1;
            u32 unk18_0 : 21;
        };
    };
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

void sucoasterplayer_entrypoint_0(Actor *arg0) {
    CoasterPlayerMem *mem = (CoasterPlayerMem *)actor_getAdditionalMem(arg0, 0);

    switch (arg0->unk70_10) {
        case 2:
            if (func_8080076C_sucoasterplayer(arg0, (struct PlayerArg *)mem) == 0) {
                if (sucoasterplayer_entrypoint_3(arg0)) {
                    if ((f32)_sucoasterdata_entrypoint_2(mem->unk18 >> 28) * ((f32)mem->unkC * 0.00390625f) <= (f32)mem->unkE) {
                        _sucoaster_entrypoint_9(arg0, 3, 6);
                    }
                } else if (func_801021BC(arg0, 7)) {
                    if (func_80016B54((*(u32 *)((u8 *)arg0 + 0x64) << 3) >> 30, 1) == 1) {
                        _sucoaster_entrypoint_9(arg0, 7, 6);
                    }
                }
            }
            sucoasterplayer_entrypoint_2(arg0, 30.0f);
            break;
        case 3:
            _sucoaster_entrypoint_11(arg0, (f32)_sucoasterdata_entrypoint_2(mem->unk18 >> 28));
            if (func_8080076C_sucoasterplayer(arg0, (struct PlayerArg *)mem) == 0) {
                if (sucoasterplayer_entrypoint_3(arg0)) {
                    if ((f32)_sucoasterdata_entrypoint_3(mem->unk18 >> 28) * ((f32)mem->unkC * 0.00390625f) < (f32)mem->unkE) {
                        _sucoaster_entrypoint_9(arg0, 8, 6);
                    }
                    if ((f32)mem->unkE < (f32)_sucoasterdata_entrypoint_2(mem->unk18 >> 28) * ((f32)mem->unkC * 0.00390625f)) {
                        _sucoaster_entrypoint_9(arg0, 2, 6);
                    }
                } else {
                    _sucoaster_entrypoint_9(arg0, 2, 6);
                }
            }
            sucoasterplayer_entrypoint_2(arg0, 30.0f);
            break;
        case 8:
            _sucoaster_entrypoint_11(arg0, (f32)_sucoasterdata_entrypoint_3(mem->unk18 >> 28));
            if (func_8080076C_sucoasterplayer(arg0, (struct PlayerArg *)mem) == 0) {
                if (sucoasterplayer_entrypoint_3(arg0)) {
                    if ((f32)mem->unkE <= (f32)_sucoasterdata_entrypoint_3(mem->unk18 >> 28) * ((f32)mem->unkC * 0.00390625f)) {
                        _sucoaster_entrypoint_9(arg0, 3, 6);
                    }
                } else {
                    _sucoaster_entrypoint_9(arg0, 3, 6);
                }
            }
            sucoasterplayer_entrypoint_2(arg0, 30.0f);
            break;
        case 9:
            _sucoaster_entrypoint_19(arg0);
            _subaddiejoy_entrypoint_9(arg0, &arg0->unk54, 1);
            func_80102BF8(arg0, 0.3f, 1.0f, 1000.0f);
            sucoasterplayer_entrypoint_2(arg0, 30.0f);
            _sucoaster_entrypoint_16(arg0, 1);
            _sucoaster_entrypoint_16(arg0, 6);
            if (mem->unk18_21 == 0 && _sucoaster_entrypoint_16(arg0, 5)) {
                _sucoasterhit_entrypoint_2(arg0);
            }
            if (func_80101DDC(arg0)) {
                _sucoaster_entrypoint_9(arg0, 3, 6);
            }
            break;
        case 11:
            _sucoaster_entrypoint_16(arg0, 2);
            if (func_80101DDC(arg0)) {
                _sucoaster_entrypoint_9(arg0, 3, 6);
            }
            break;
        case 12:
        case 13:
        case 18:
            *((u8 *)arg0 + 0x64) = *((u8 *)arg0 + 0x64) & 0xFFFE;
            break;
        case 15:
            _sucoasterhit_entrypoint_1(arg0);
            break;
        case 7:
            _sucoaster_entrypoint_19(arg0);
            sucoasterplayer_entrypoint_3(arg0);
            _sucoaster_entrypoint_16(arg0, 0);
            func_80102BF8(arg0, 0.3f, 1.0f, 1000.0f);
            if (func_80101DDC(arg0)) {
                _sucoaster_entrypoint_9(arg0, 2, 6);
            }
            break;
        case 4:
        case 5:
        case 6:
        case 10:
        case 14:
        case 16:
        case 17:
        default:
            break;
    }
}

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

typedef struct PlayerArg {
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
