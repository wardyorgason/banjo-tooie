#include "common.h"

void* actor_getAdditionalMem();
void _sumultiscore_entrypoint_6();
void func_808015EC_chfpsgame();
void func_80800FF4_chfpsgame();
void func_80801758_chfpsgame();
void func_808018E0_chfpsgame();
s32 character_getMaxCharacters();
s32 character_existsAtIndex();
void func_800F7F98();
extern ActorData D_808021A0_chfpsgame;

s32 _gcstatusDll_entrypoint_19(void);
s32 _gcstatusDll_entrypoint_16(s32);
s32 _gcstatusDll_entrypoint_17(void);
s32 _gcstatusDll_entrypoint_18(void);
s32 _gcstatusDll_entrypoint_14(void);
s32 _gcstatusDll_entrypoint_15(void);
s32 _gcstatusDll_entrypoint_13();
void _bsfirstp_entrypoint_4(void*, s32);
void _bsfirstp_entrypoint_5(void*, s32, s32);
void* character_getPlayerState(s32);
void _sumultiscore_entrypoint_3(void*);
void _sumultiscore_entrypoint_4(void*, s32, s32, s32);
s32 _sumultiscore_entrypoint_7(void*, Actor*, s32, s32);
void _sumultiscore_entrypoint_11(void*, Actor*, s32, f32);
s32 _sumultiscore_entrypoint_8(void*, s32, s32);
void _sumultiscore_entrypoint_12(void*, s32, s32);
void _scradar_entrypoint_0(void);
void _scradar_entrypoint_1(s32);
s32 func_80106790(s32);
f32 ml_vec3f_distance_sq(f32*, f32*);
s32 event_sendToActor(void*, s32, s32);
s32 func_800A4C68(void*);
s32 func_800C96CC(s32);
s32 func_800C9714(s32);
s32 character_getControllerIndex(s32);
void func_808013DC_chfpsgame(Actor*, s32, s32);
f32 time_getDelta(void);
int ml_timer_update(f32* timer, f32 delta);
void func_800FC660(s32);
s32 func_800EB854(void);
void func_80801B30_chfpsgame(Actor*, s32);
void func_80801A8C_chfpsgame(Actor*, f32);
s32 func_8010114C(void*, s32, s32);
ActorData* chfpsgame_entrypoint_0()
{
    return &D_808021A0_chfpsgame;
}
void func_8080000C_chfpsgame(Actor* arg0, s32 arg1, s32 arg2)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);

    if (arg2 != 0) {
        *(u32*)(mem + 0x4) |= 1 << arg1;
    } else {
        *(u32*)(mem + 0x4) &= ~(1 << arg1);
    }
}

s32 func_80800074_chfpsgame(Actor* arg0, s32 arg1)
{
    s32 ret;

    if ((*(u32*)((u8*)actor_getAdditionalMem(arg0, 0) + 0x4) & (1 << arg1)) != 0) {
        ret = 1;
    } else {
        ret = 0;
    }
    return ret;
}

s32 _gcstatusDll_entrypoint_11(void);
s32 func_80016BBC(s32, u16);
typedef s32 FpsGameKey;

s32 func_808000BC_chfpsgame(FpsGameKey arg0)
{
    s32 i;
    s32 flags = 0;
    s32 ret;

    for (i = 0; i < _gcstatusDll_entrypoint_11(); i++) {
        flags |= func_80016BBC(i, (u16)arg0);
    }
    if (flags) {
        ret = 1;
    } else {
        ret = 0;
    }
    return ret;
}

void func_80800138_chfpsgame(s32 arg0)
{
    s32 i;

    for (i = 0; i < character_getMaxCharacters(); i++) {
        if (character_existsAtIndex(i)) {
            func_800F7F98(i, arg0);
        }
    }
}

s32 _gccubesearch_entrypoint_9(s32, Prop**, s32);
s32 map_getCurrent(void);
s32 _bsfirstp_entrypoint_3(s32, s32, s32);
Actor* func_801085CC(s32, Prop*, u32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fpsgame/func_8080019C_chfpsgame.s")
#else
// NONMATCHING: spill slot of v is 0x44 instead of 0x40; jtbl label vs .rodata
void func_8080019C_chfpsgame(Actor** arg0)
{
    Actor* act;
    Unk80132ED0* obj;
    Prop* props[0x1C];
    s32 count;
    s32 i;
    s32 map;
    s32 status;
    s32 v;
    Actor* spawned;

    act = *arg0;
    obj = act->unk0;
    count = _gccubesearch_entrypoint_9(0x2BA, props, 0x1C);
    map = map_getCurrent();
    status = _gcstatusDll_entrypoint_19();
    for (i = 0; i < count; i++) {
        switch (_bsfirstp_entrypoint_3(map, status, props[i]->unk6_7 - 0x32)) {
            case 0:
                v = 0;
                break;
            case 1:
                v = 0x1C8;
                break;
            case 2:
                v = 0x1C9;
                break;
            case 3:
                v = 0x1CA;
                break;
            case 4:
                v = 0x1CB;
                break;
            case 5:
                v = 0x1CC;
                break;
            case 6:
                v = 0x2B8;
                break;
            case 7:
                v = 0x1CD;
                break;
        }
        if (v != 0) {
            spawned = func_801085CC(v, props[i], props[i]->FlagOrRotation);
            spawned->unk74_7 = 0x33;
            act = (Actor*)func_80106790((s32)obj);
        }
    }
    *arg0 = act;
}
#endif

void func_808003D0_chfpsgame(Actor*, s32);
void func_80800CF8_chfpsgame(Actor*, s32);
void func_808004E0_chfpsgame(Actor*);
void func_808005B0_chfpsgame(Actor*);
void func_808006A8_chfpsgame(Actor*);
void func_8080075C_chfpsgame(Actor*);
void func_80801C5C_chfpsgame(Actor*);
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fpsgame/func_808002FC_chfpsgame.s")
#else
// NONMATCHING: switch-index register and store scheduling after _gcstatusDll_entrypoint_11; jtbl label vs .rodata
void func_808002FC_chfpsgame(Actor* arg0)
{
    s32* mem = actor_getAdditionalMem(arg0, 0);
    s32 state = _gcstatusDll_entrypoint_14();

    mem[1] = 0;
    func_80800CF8_chfpsgame(arg0, 0);
    func_80801C5C_chfpsgame(arg0);
    mem[0] = _gcstatusDll_entrypoint_11();
    switch (state) {
    case 1:
    case 4:
        func_808003D0_chfpsgame(arg0, state);
        break;
    case 3:
        func_808004E0_chfpsgame(arg0);
        break;
    case 2:
        func_808005B0_chfpsgame(arg0);
        break;
    case 6:
        func_808006A8_chfpsgame(arg0);
        break;
    case 5:
        func_8080075C_chfpsgame(arg0);
        break;
    }
}
#endif

void func_808003D0_chfpsgame(Actor* arg0, s32 arg1)
{
    s32* mem = actor_getAdditionalMem(arg0, 0);
    void* score = (u8*)mem + 0x14;
    s32 v;
    s32 i;
    void* player;
    s32 x;

    v = _gcstatusDll_entrypoint_19();
    for (i = 0; i < *mem; i++) {
        player = character_getPlayerState(i);
        x = _gcstatusDll_entrypoint_13(i);
        _bsfirstp_entrypoint_4(player, v);
        _bsfirstp_entrypoint_5(player, 1, x);
    }
    _sumultiscore_entrypoint_3(score);
    _sumultiscore_entrypoint_4(score, 1, 0, 1);
    _sumultiscore_entrypoint_4(score, 2, 1, 1);
    _sumultiscore_entrypoint_4(score, 3, 2, 1);
    _sumultiscore_entrypoint_4(score, 4, 3, 0);
}

void func_808004E0_chfpsgame(Actor* arg0)
{
    s32* mem = actor_getAdditionalMem(arg0, 0);
    void* score = (u8*)mem + 0x14;
    s32 i;
    void* player;
    s32 x;

    for (i = 0; i < *mem; i++) {
        player = character_getPlayerState(i);
        x = _gcstatusDll_entrypoint_13(i);
        _bsfirstp_entrypoint_4(player, 0);
        _bsfirstp_entrypoint_5(player, 3, x);
    }
    _sumultiscore_entrypoint_3(score);
    _sumultiscore_entrypoint_4(score, 2, 0, 1);
    _sumultiscore_entrypoint_4(score, 3, 2, 1);
}

void func_808005B0_chfpsgame(Actor* arg0)
{
    s32* mem = actor_getAdditionalMem(arg0, 0);
    void* score = (u8*)mem + 0x14;
    s32 v;
    s32 i;
    void* player;
    s32 x;

    v = _gcstatusDll_entrypoint_19();
    for (i = 0; i < *mem; i++) {
        player = character_getPlayerState(i);
        x = _gcstatusDll_entrypoint_13(i);
        _bsfirstp_entrypoint_4(player, v);
        _bsfirstp_entrypoint_5(player, 2, x);
    }
    _sumultiscore_entrypoint_3(score);
    _sumultiscore_entrypoint_4(score, 2, 0, 1);
    _sumultiscore_entrypoint_4(score, 3, 2, 1);
    _sumultiscore_entrypoint_4(score, 4, 3, 0);
}

void func_800A18C8(void*, s32);
void player_setCurrentHealth(void*, s32);
void _badeathmatch_entrypoint_11(void*, s32, s32);
void func_808006A8_chfpsgame(Actor* arg0)
{
    s32* mem = actor_getAdditionalMem(arg0, 0);
    void* score = (u8*)mem + 0x14;
    s32 i;
    void* player;

    for (i = 0; i < *mem; i++) {
        player = character_getPlayerState(i);
        func_800A18C8(player, 1);
        player_setCurrentHealth(player, 1);
        _badeathmatch_entrypoint_11(player, 1, 1);
    }
    _sumultiscore_entrypoint_3(score);
    _sumultiscore_entrypoint_4(score, 2, 0, 1);
}

s32 _badeathmatch_entrypoint_10(void*, s32, s32, s32);
void _badeathmatch_entrypoint_7(void*, s32);

void func_8080075C_chfpsgame(Actor* arg0)
{
    s32* mem = actor_getAdditionalMem(arg0, 0);
    void* score = (u8*)mem + 0x14;
    s32 v;
    s32 i;
    void* player;
    u8* e;

    v = _gcstatusDll_entrypoint_15();
    switch (*mem) {
        case 2:
            *(f32*)((u8*)mem + 0x10) = 6.0f;
            break;
        case 3:
            *(f32*)((u8*)mem + 0x10) = 4.0f;
            break;
        case 4:
            *(f32*)((u8*)mem + 0x10) = 2.0f;
            break;
    }
    *(f32*)((u8*)mem + 0xC) = *(f32*)((u8*)mem + 0x10);
    _sumultiscore_entrypoint_3(score);
    _sumultiscore_entrypoint_4(score, 2, 0, 1);
    _sumultiscore_entrypoint_4(score, 3, 2, 1);
    for (i = 0; i < *mem; i++) {
        player = character_getPlayerState(i);
        if (i == v) {
            _badeathmatch_entrypoint_10(player, 3, 0x19, 0x19);
            _badeathmatch_entrypoint_7(player, 3);
        } else {
            e = (u8*)score + i * 0x13C;
            _badeathmatch_entrypoint_10(player, 1, 1, -1);
            e[0x86] = 0;
        }
    }
}

void func_808008D4_chfpsgame(Actor* arg0)
{
    func_808015EC_chfpsgame(arg0);
    func_80800FF4_chfpsgame(arg0);
    func_80801758_chfpsgame(arg0);
    func_808018E0_chfpsgame(arg0);
}

void func_8080090C_chfpsgame(s32 arg0) 
{
}
void func_80800BCC_chfpsgame(Actor*, s32, s32);
void func_80801D40_chfpsgame(Actor*, s32, s32);
void func_80802020_chfpsgame(Actor*, s32, s32);
void func_8080019C_chfpsgame(Actor**);
void func_80800CF8_chfpsgame(Actor*, s32);
s32 character_getTransform(s32);
s32 _suegg_entrypoint_7(s32);
void _sumultiscore_entrypoint_5(void*, s32, s32, s32);
s32 _sumultiscore_entrypoint_9(void*, s32, s32, s32);
void func_800F7C0C(s32, s32, f32);
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fpsgame/func_80800914_chfpsgame.s")
#else
// NONMATCHING: frame 0x30 vs 0x38 (spill slots of the arg2 copies in cases 0x73/0x74 differ); jtbl label vs .rodata
s32 func_80800914_chfpsgame(Actor* arg0, s32 arg1, s32 arg2)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);
    s32 lo;
    s32 hi;
    s32 v73;
    s32 v74;

    switch (arg1) {
        case 0x49:
            func_8080019C_chfpsgame(&arg0);
            return 1;
        case 0x70:
            lo = arg2 & 0xF;
            hi = arg2 >> 4;
            switch (_gcstatusDll_entrypoint_14()) {
                case 5:
                    if (_gcstatusDll_entrypoint_15() == hi) {
                        func_800FC660(0x19);
                        func_80800BCC_chfpsgame(arg0, lo, hi);
                        *(f32*)(mem + 0xC) = *(f32*)(mem + 0x10);
                    } else {
                        *(s32*)(mem + 8) += 1;
                    }
                    break;
                case 3:
                    func_800FC660(0x19);
                    func_80800BCC_chfpsgame(arg0, lo, hi);
                    return 1;
                case 6:
                    func_80800BCC_chfpsgame(arg0, lo, hi);
                    if (character_getTransform(hi) == 0xC) {
                        *(s32*)(mem + 8) += 1;
                    }
                    break;
                default:
                    func_80800BCC_chfpsgame(arg0, lo, hi);
                    *(s32*)(mem + 8) += 1;
                    break;
            }
            break;
        case 0x71:
            if (_gcstatusDll_entrypoint_14() == 6) {
                func_800F7C0C(arg2, 0x83, 4.0f);
            } else {
                func_808013DC_chfpsgame(arg0, arg2, 1);
            }
            *(s32*)(mem + 8) -= 1;
            break;
        case 0x72:
            _sumultiscore_entrypoint_5(mem + 0x14, arg2 & 0xF, 3, (arg2 >> 4) & 0xF);
            return 1;
        case 0x73:
            v73 = arg2;
            func_80801D40_chfpsgame(arg0, _suegg_entrypoint_7(v73), v73);
            return 1;
        case 0x74:
            v74 = arg2;
            func_80802020_chfpsgame(arg0, _suegg_entrypoint_7(v74), v74);
            return 1;
        case 0x75:
            _sumultiscore_entrypoint_9(mem + 0x14, arg2 & 0xFFFF, 4, (arg2 >> 16) & 0xFFFF);
            return 1;
        case 0x2E:
            if (((s16*)&arg2)[0] == 0xCEC) {
                func_80800CF8_chfpsgame(arg0, 2);
            }
            return 1;
        default:
            return 0;
    }
    return 1;
}
#endif

void func_80800BCC_chfpsgame(Actor* arg0, s32 arg1, s32 arg2)
{
    s32* mem = actor_getAdditionalMem(arg0, 0);
    s32 v;
    s32 d;
    s32 i;

    v = _gcstatusDll_entrypoint_16(arg1);
    d = 1;
    if (arg2 >= 0) {
        if (_gcstatusDll_entrypoint_16(arg2) == v) {
            d = -1;
        }
    }
    if (v < 4) {
        _sumultiscore_entrypoint_7((u8*)mem + 0x14, arg1, 2, d);
        _sumultiscore_entrypoint_11((u8*)mem + 0x14, arg1, 2, 0.75f);
    } else {
        for (i = 0; i < *mem; i++) {
            if (_gcstatusDll_entrypoint_16(i) == v) {
                _sumultiscore_entrypoint_7((u8*)mem + 0x14, i, 2, d);
                _sumultiscore_entrypoint_11((u8*)mem + 0x14, i, 2, 0.75f);
            }
        }
    }
}

void func_80801814_chfpsgame(Actor*);
void func_808018B0_chfpsgame(Actor*);
void func_80801C9C_chfpsgame(Actor*);
void func_8010A828(Actor*, s32);
s32 character_getActiveIndex(void);
s32 character_getTransform(s32);
void func_800FDC28(s32);
void func_800FC6B0(s32);
void func_80101238(s32, s32);
s32 _sumultiscore_entrypoint_9(void*, s32, s32, s32);
s32 _sumultiscore_entrypoint_10(void*, s32);
void func_800AA20C(s32, s32);
void _gcfrontend_entrypoint_10(void);
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fpsgame/func_80800CF8_chfpsgame.s")
#else
// NONMATCHING: s0-s3 register colouring differs; case 5 loop index spilled to the stack in the original
void func_80800CF8_chfpsgame(Actor* arg0, s32 arg1)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);
    s32 i;
    s32 v;
    s32 best;
    u8* sm;
    s32 t;

    switch (arg1) {
        case 0:
            func_80800138_chfpsgame(1);
            break;
        case 1:
            func_8080000C_chfpsgame(arg0, 0, 0);
            break;
        case 2:
            func_80800138_chfpsgame(0);
            func_8010A828(arg0, 0x18);
            func_80801814_chfpsgame(arg0);
            t = character_getTransform(character_getActiveIndex());
            if (t == 6 || t == 0xC) {
                func_800FDC28(0xC);
            }
            break;
        case 3:
            *(f32*)(mem + 0x554) = 2.0f;
            func_8080000C_chfpsgame(arg0, 0, 1);
            break;
        case 4:
            func_80800138_chfpsgame(1);
            func_8080000C_chfpsgame(arg0, 0, 1);
            func_808018B0_chfpsgame(arg0);
            func_80801C9C_chfpsgame(arg0);
            func_80101238(0x78, 0);
            break;
        case 5:
            for (i = 0; i < *(s32*)mem; i++) {
                func_808013DC_chfpsgame(arg0, i, 4);
            }
            func_800FC6B0(0x16);
            t = character_getTransform(character_getActiveIndex());
            if (t == 6 || t == 0xC) {
                func_800FDC28(0);
            }
            break;
        case 6:
            sm = mem + 0x14;
            best = _sumultiscore_entrypoint_8(sm, 0, 2);
            *(f32*)(mem + 0x554) = 5.0f;
            _sumultiscore_entrypoint_4(sm, 5, 5, 2);
            for (i = 0; i < _gcstatusDll_entrypoint_11(); i++) {
                v = _sumultiscore_entrypoint_8(sm, i, 2);
                _sumultiscore_entrypoint_9(sm, i, 5, v);
                if (v != best && best < v) {
                    best = v;
                }
            }
            for (i = 0; i < _gcstatusDll_entrypoint_11(); i++) {
                if (_sumultiscore_entrypoint_8(sm, i, 2) == best) {
                    _sumultiscore_entrypoint_10(sm, i);
                }
            }
            break;
        case 7:
            for (i = 0; i < _gcstatusDll_entrypoint_11(); i++) {
                func_800AA20C(i, _sumultiscore_entrypoint_8(mem + 0x14, i, 2));
            }
            _gcfrontend_entrypoint_10();
            break;
    }
    *(s32*)(mem + 0x550) = arg1;
}
#endif

s32 func_800C954C(void);
s32 _subaddiedialog_entrypoint_11(s32, s32, s32, s32, s32);
void func_80800CF8_chfpsgame(Actor*, s32);
s32 func_8080121C_chfpsgame(Actor*);
s32 func_808012CC_chfpsgame(Actor*);
void func_8080135C_chfpsgame(Actor*);
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fpsgame/func_80800FF4_chfpsgame.s")
#else
// NONMATCHING: flag local at sp+0x2c instead of sp+0x28 (stack slot only)
void func_80800FF4_chfpsgame(Actor* arg0)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);
    s32 i;
    s32 flag;

    switch (*(u32*)(mem + 0x550)) {
        case 0:
            if (!func_800C954C()) {
                _subaddiedialog_entrypoint_11(*(s32*)arg0, 0xCEC, 0x22, 0, 0x6F);
                func_80800CF8_chfpsgame(arg0, 1);
            }
            break;
        case 2:
            func_8080135C_chfpsgame(arg0);
            if (func_8080121C_chfpsgame(arg0)) {
                func_80800CF8_chfpsgame(arg0, 4);
            } else if (func_808012CC_chfpsgame(arg0)) {
                func_80800CF8_chfpsgame(arg0, 3);
            }
            break;
        case 3:
            func_8080135C_chfpsgame(arg0);
            if (ml_timer_update((f32*)(mem + 0x554), time_getDelta())) {
                func_80800CF8_chfpsgame(arg0, 4);
            } else if (func_8080121C_chfpsgame(arg0)) {
                func_80800CF8_chfpsgame(arg0, 4);
            }
            break;
        case 4:
            if (*(s32*)(mem + 8) == 0) {
                func_80800CF8_chfpsgame(arg0, 5);
            }
            break;
        case 5:
            flag = 1;
            for (i = 0; i < *(s32*)mem; i++) {
                if (!func_800C96CC(func_800A4C68(character_getPlayerState(i)))) {
                    flag = 0;
                    break;
                }
            }
            if (flag) {
                func_80800CF8_chfpsgame(arg0, 6);
            }
        case 6:
            if (ml_timer_update((f32*)(mem + 0x554), time_getDelta())) {
                func_80800CF8_chfpsgame(arg0, 7);
            } else if (*(f32*)(mem + 0x554) < 4.5f && func_808000BC_chfpsgame(0xD000)) {
                func_80800CF8_chfpsgame(arg0, 7);
            }
            break;
        case 1:
            break;
    }
}
#endif

s32 func_80801ADC_chfpsgame(Actor* arg0);
s32 func_8080121C_chfpsgame(Actor* arg0)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);
    s32 v = _gcstatusDll_entrypoint_18();
    s32 i;

    if (func_80801ADC_chfpsgame(arg0)) {
        return 1;
    }
    if (v != 0) {
        for (i = 0; i < _gcstatusDll_entrypoint_11(); i++) {
            if (_sumultiscore_entrypoint_8(mem + 0x14, i, 2) == v) {
                return 1;
            }
        }
    }
    return 0;
}

s32 _badeathmatch_entrypoint_9(void*, s32);
s32 func_808012CC_chfpsgame(Actor* arg0)
{
    s32 i;
    s32 count;

    if (_gcstatusDll_entrypoint_14() == 3) {
        count = 0;
        for (i = 0; i < _gcstatusDll_entrypoint_11(); i++) {
            count += _badeathmatch_entrypoint_9(character_getPlayerState(i), 1);
        }
        return (count != 0) ? 0 : 1;
    } else {
        return 0;
    }
}

s32 _gcstatusDll_entrypoint_14(void);
void func_80800BCC_chfpsgame(Actor*, s32, s32);
void func_8080135C_chfpsgame(Actor* arg0)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);

    if (_gcstatusDll_entrypoint_14() == 5) {
        if (ml_timer_update((f32*)(mem + 0xC), time_getDelta())) {
            func_800FC660(0xE);
            *(f32*)(mem + 0xC) = *(f32*)(mem + 0x10);
            func_80800BCC_chfpsgame(arg0, _gcstatusDll_entrypoint_15(), -1);
        }
    }
}

void func_800C968C(s32, s32);
void _bainvisible_entrypoint_8(void*, s32, f32, f32);
void _bainvisible_entrypoint_3(void*);
void func_800A38F0(void*, s32, s32);
void func_800F44DC(void*, s32);
void func_80093370(void*, s32);
void func_8009337C(void*, s32);
s32 _sudeathmatch_entrypoint_0(s32, f32*, f32*);
void func_800F832C(s32, f32*);
void func_800F8294(s32, f32*);
s32 player_getMaxHealth(void*);
void func_800F7C0C(s32, s32, f32);
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fpsgame/func_808013DC_chfpsgame.s")
#else
// NONMATCHING: arg1/mem/arg2 kept on the stack in the original instead of s1 (register vs stack only)
void func_808013DC_chfpsgame(Actor* arg0, s32 arg1, s32 arg2)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);
    void* player = character_getPlayerState(arg1);
    f32 a[3];
    f32 b[3];
    s32 v;

    switch (arg2) {
        case 1:
            func_800C968C(func_800A4C68(player), 0x13);
            _bainvisible_entrypoint_8(player, 1, 0.0f, 1.0f);
            _bainvisible_entrypoint_8(player, 2, 1.0f, 0.01f);
            break;
        case 2:
            func_800A38F0(player, 0, 0);
            func_800F44DC(player, 0);
            func_80093370(player, 0);
            *(f32*)(mem + arg1 * 8 + 0x534) = 5.0f;
            break;
        case 3:
            func_800C968C(func_800A4C68(player), 0x12);
            if (_sudeathmatch_entrypoint_0(arg1, a, b)) {
                func_800F832C(arg1, b);
                func_800F8294(arg1, a);
            }
            player_setCurrentHealth(player, player_getMaxHealth(player));
            func_800A38F0(player, 1, 1);
            _bainvisible_entrypoint_3(player);
            func_80093370(player, 1);
            func_8009337C(player, 1);
            func_800F44DC(player, 1);
            func_800F7C0C(arg1, 0x83, 0.0f);
            func_800F7F98(arg1, 1);
            break;
        case 0:
            func_800F7F98(arg1, 0);
            break;
        case 4:
            v = *(s32*)(mem + arg1 * 8 + 0x530);
            if (v == 0 || v == 3) {
                func_800C968C(func_800A4C68(player), 0x13);
            }
            break;
        default:
            break;
    }
    *(s32*)(mem + arg1 * 8 + 0x530) = arg2;
}
#endif

typedef struct {
    /* 0x000 */ u8 pad0[0x530];
    /* 0x530 */ s32 unk530;
    /* 0x534 */ f32 unk534;
} FpsGamePlayer;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fpsgame/func_808015EC_chfpsgame.s")
#else
// NONMATCHING: register colouring (s2/s3 swap) and delay-slot/branch-likely filling only
void func_808015EC_chfpsgame(Actor* arg0)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);
    u8* s;
    void* player;
    s32 i;

    for (i = 0; i < _gcstatusDll_entrypoint_11(); i++) {
        player = character_getPlayerState(i);
        s = mem + i * 8;
        switch (*(s32*)(s + 0x530)) {
            case 1:
                if (func_800C96CC(func_800A4C68(player))) {
                    func_808013DC_chfpsgame(arg0, i, 2);
                }
                break;
            case 2:
                if (!func_80800074_chfpsgame(arg0, 0)) {
                    if (ml_timer_update((f32*)(s + 0x534), time_getDelta())
                        || func_80016BBC(character_getControllerIndex(i), 0xD000)) {
                        func_808013DC_chfpsgame(arg0, i, 3);
                    }
                }
                break;
            case 3:
                if (func_800C9714(func_800A4C68(player))) {
                    func_808013DC_chfpsgame(arg0, i, 0);
                }
                break;
        }
    }
}
#endif

void func_80801758_chfpsgame(Actor* arg0)
{
    _sumultiscore_entrypoint_6((u8*)actor_getAdditionalMem(arg0, 0) + 0x14);
}

void func_80801780_chfpsgame(Actor* arg0, s32 arg1)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);

    switch (func_800EB854()) {
        case 3:
            _sumultiscore_entrypoint_12(mem + 0x14, arg1, 1);
            _scradar_entrypoint_0();
            _scradar_entrypoint_1(arg1);
            break;
        case 4:
            func_80801B30_chfpsgame(arg0, arg1);
            _sumultiscore_entrypoint_12(mem + 0x14, arg1, 2);
            break;
    }
}

typedef struct {
    /* 0x000 */ u8 unk0[0x558];
    /* 0x558 */ u8 unk558;
    /* 0x559 */ u8 unk559;
    /* 0x55A */ u8 unk55A[2];
    /* 0x55C */ f32 unk55C;
    /* 0x560 */ f32 unk560;
    /* 0x564 */ f32 unk564;
} FpsGameMem;

s32 _gcstatusDll_entrypoint_17(void);
void func_80801814_chfpsgame(Actor* arg0)
{
    FpsGameMem* mem = actor_getAdditionalMem(arg0, 0);
    s32 v = _gcstatusDll_entrypoint_17();

    if (v) {
        mem->unk55A[0] = v;
        mem->unk55A[1] = 0;
        mem->unk55C = v * 60.0f + 0.99f;
        func_80801A8C_chfpsgame(arg0, 10.99f);
    } else {
        mem->unk55C = 0.0f;
        func_80801A8C_chfpsgame(arg0, 0);
    }
    mem->unk560 = mem->unk55C;
}

void func_808018B0_chfpsgame(Actor* arg0)
{
    FpsGameMem* mem = actor_getAdditionalMem(arg0, 0);
    mem->unk558 = 0;
    mem->unk559 = 0;
    mem->unk55C = 0.0f;
}

s32 ml_min_i(s32, s32);
s32 ml_max_i(s32, s32);
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fpsgame/func_808018E0_chfpsgame.s")
#else
// NONMATCHING: frame 0x38 vs 0x30 (sp20 at 0x24 vs 0x20); .rodata vs R_ float labels
void func_808018E0_chfpsgame(Actor* arg0)
{
    FpsGameMem* mem = actor_getAdditionalMem(arg0, 0);
    f32 t;
    f32 fsecs;
    s32 secs;
    s32 sp20;

    if (mem->unk55C == 0.0f) {
        return;
    }
    ml_timer_update(&mem->unk560, time_getDelta());
    t = mem->unk560 * 0.016666668f;
    secs = t;
    fsecs = secs;
    mem->unk55A[0] = (s32)fsecs;
    mem->unk55A[1] = (s32)((t - fsecs) * 60.0f);
    if (mem->unk558 != 0) {
        sp20 = (s32)(time_getDelta() * 256.0f);
        if (ml_timer_update(&mem->unk564, time_getDelta()) != 0) {
            func_80801A8C_chfpsgame(arg0, 0.0f);
        }
        if (mem->unk564 > 1.0f) {
            mem->unk559 = ml_min_i(mem->unk559 + sp20 * 4, 0xFF);
        } else if (mem->unk564 < 0.5f) {
            mem->unk559 = ml_max_i(mem->unk559 - sp20 * 2, 0);
        }
    } else {
        if (mem->unk560 < 10.99f) {
            func_80801A8C_chfpsgame(arg0, 60.0f);
            return;
        }
        if (mem->unk55A[1] == 0) {
            func_80801A8C_chfpsgame(arg0, 2.5f);
        }
    }
}
#endif

void func_80801A8C_chfpsgame(Actor* arg0, f32 arg1)
{
    FpsGameMem* mem = actor_getAdditionalMem(arg0, 0);

    mem->unk564 = arg1;
    if (arg1 != 0.0f) {
        mem->unk558 = 1;
    } else {
        mem->unk558 = 0;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fpsgame/func_80801ADC_chfpsgame.s")
#else
// NONMATCHING: move v1,zero / c.eq.s scheduled before the `addiu sp,sp,24` frame teardown
s32 func_80801ADC_chfpsgame(Actor* arg0)
{
    FpsGameMem* mem = actor_getAdditionalMem(arg0, 0);
    s32 ret;

    if ((mem->unk55C != 0.0f) && (mem->unk560 == 0.0f)) {
        ret = 1;
    } else {
        ret = 0;
    }
    return ret;
}
#endif

void _fxdialog_entrypoint_1(s32, s32);
void _fxdialog_entrypoint_2(f32);
void _fxdialog_entrypoint_4(s32, s32, s32, f32, f32, s32, s32);
void graphics_resetTextParams(void);
void graphics_setTextAlpha(s32);
void graphics_setTextFont(s32);
void graphics_setTextColors(u8, u8, u8);
void func_800B7F14(s32);
void func_800B8E28(s32, s32, s32, char*);
void func_800B811C(s32);
int sprintf(char*, const char*, ...);
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fpsgame/func_80801B30_chfpsgame.s")
#else
// NONMATCHING: frame 0x40 vs 0x48 (frac slot 0x38 vs 0x34, buf 0x30 vs 0x40); string .rodata vs R_ label
void func_80801B30_chfpsgame(Actor* arg0, s32 arg1)
{
    FpsGameMem* mem = actor_getAdditionalMem(arg0, 0);
    f32 frac;
    char buf[8];

    if (mem->unk558 == 0) {
        return;
    }
    frac = mem->unk560 * 0.5f;
    frac = frac - (s32)frac;
    _fxdialog_entrypoint_1(0x8F, 0x72);
    _fxdialog_entrypoint_2(0.75f);
    _fxdialog_entrypoint_4(arg1, 0xB4F, (s32)(frac * 20.0f), 0.0f, 0.0f, mem->unk559, 0);
    graphics_resetTextParams();
    graphics_setTextAlpha(mem->unk559);
    graphics_setTextFont(3);
    graphics_setTextColors(0xFF, 0xFF, 0xFF);
    func_800B7F14(arg1);
    sprintf(buf, "%d:%02d", mem->unk55A[0], mem->unk55A[1]);
    func_800B8E28(arg1, 0x99, 0x72, buf);
    func_800B811C(arg1);
}
#endif

void func_80801C5C_chfpsgame(Actor* arg0)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);
    *(s32*)(mem + 0x5BC) = 0;
    *(s32*)(mem + 0x5C0) = 0;
    *(s32*)(mem + 0x610) = 0;
    *(s32*)(mem + 0x614) = 0;
    *(s32*)(mem + 0x664) = 0;
    *(s32*)(mem + 0x668) = 0;
    *(s32*)(mem + 0x568) = 0;
    *(s32*)(mem + 0x56C) = 0;
}

typedef struct {
    s32 unk0;
    s32 unk4;
} FpsGameItem;

typedef struct {
    s32 count;
    FpsGameItem items[10];
} FpsGameGroup;

typedef struct {
    u8 pad0[0x568];
    FpsGameGroup groups[4];
} FpsGameMem2;

void func_80801C9C_chfpsgame(Actor* arg0)
{
    FpsGameMem2* mem = actor_getAdditionalMem(arg0, 0);
    FpsGameGroup* g;
    s32 i;

    for (i = 0; i < 4; i++) {
        g = &mem->groups[i];
        while (g->count != 0) {
            func_8010114C((void*)g->items[--g->count].unk0, 0x45, 0);
        }
    }
}

void func_80801DF0_chfpsgame(Actor*, s32, s32);
void func_80801F34_chfpsgame(Actor*, s32);
s32 func_8001211C(void);
void func_80801D40_chfpsgame(Actor* arg0, s32 arg1, s32 arg2)
{
    FpsGameMem2* mem = actor_getAdditionalMem(arg0, 0);
    FpsGameGroup* g = &mem->groups[arg1];
    FpsGameItem* it;

    func_80801DF0_chfpsgame(arg0, arg1, arg2);
    if (g->count >= 10) {
        func_80801F34_chfpsgame(arg0, arg1);
    }
    it = &g->items[g->count];
    it->unk0 = arg2;
    it->unk4 = func_8001211C();
    g->count++;
}

void func_80801DF0_chfpsgame(Actor* arg0, s32 arg1, s32 arg2)
{
    FpsGameMem2* mem = actor_getAdditionalMem(arg0, 0);
    Actor* self = (Actor*)func_80106790(arg2);
    FpsGameGroup* g;
    Actor* actor;
    s32 i;
    s32 j;
    s32 found = 0;

    for (i = 0; i < *(s32*)mem; i++) {
        g = &mem->groups[i];
        for (j = 0; j < g->count; j++) {
            actor = (Actor*)func_80106790(g->items[j].unk0);
            if (ml_vec3f_distance_sq(&self->position[0], &actor->position[0]) < 90000.0f) {
                found = 1;
                event_sendToActor(actor, 0x40, 0);
            }
        }
    }
    if (found) {
        event_sendToActor(self, 0x40, 0);
    }
}

void func_80801F34_chfpsgame(Actor* arg0, s32 arg1)
{
    FpsGameMem2* mem = actor_getAdditionalMem(arg0, 0);
    FpsGameGroup* g = &mem->groups[arg1];
    s32* p;
    u32 best;
    s32 idx;
    s32 i;

    best = func_8001211C();
    for (i = 0; i < g->count; i++) {
        if (g->items[i].unk4 < best) {
            best = g->items[i].unk4;
            idx = i;
        }
    }
    p = (s32*)((u8*)g + idx * 8);
    func_8010114C((void*)p[1], 0x4F, 0);
    g->count--;
    p[1] = ((s32*)((u8*)g + g->count * 8))[1];
    p[2] = ((s32*)((u8*)g + g->count * 8))[2];
}

void func_80802020_chfpsgame(Actor* arg0, s32 arg1, s32 arg2)
{
    FpsGameMem2* mem = actor_getAdditionalMem(arg0, 0);
    FpsGameGroup* g;
    s32 i;

    mem->groups[arg1].count--;
    g = &mem->groups[arg1];
    for (i = 0; i < g->count; i++) {
        if (g->items[i].unk0 == arg2) {
            g->items[i].unk0 = g->items[g->count].unk0;
            g->items[i].unk4 = g->items[g->count].unk4;
            return;
        }
    }
}
