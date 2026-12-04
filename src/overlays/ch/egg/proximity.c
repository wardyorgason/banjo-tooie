#include "ch/egg/proximity.h"
#include "ba/playerstate.h"

extern ActorData D_80800CE0_cheggproximity;

void _subaddiedraw25d_entrypoint_1(Actor*);
void* actor_getAdditionalMem(Actor*, u32);
s32 timer_reachedZero(f32*);
void func_80800874_cheggproximity(Actor*);
void func_80800AFC_cheggproximity(Actor*);
void func_80800718_cheggproximity(Actor*, s32);
s32 func_80800BF4_cheggproximity(Actor*);
s32 func_808000A8_cheggproximity(Actor*, s32, s32);
Actor* func_80106790(Unk80132ED0*);
s32 _gcegg_entrypoint_0(u32);
void _cheggsplode_entrypoint_1(Actor*, s32, s32);
void _suegg_entrypoint_4(Actor*, s32);
void _sueggmisc_entrypoint_2(s32, s32);
s32 event_sendToActorsOfType(s32, s32, s32);
void func_800F7664(u32, s32, s32);
void actor_mark_delete(Actor*);
f32 time_getDelta(void);
f32 ml_map_f(f32, f32, f32, f32, f32);
void _suegg_entrypoint_20(Actor*, s32*);
void ml_vec3f_copy(f32*, f32*);
void _fxegg_entrypoint_5(f32*, f32*, f32);
s32 character_getMaxCharacters();
PlayerState* character_getPlayerState(s32);
void _bamotor_entrypoint_0(PlayerState*, f32, f32);
s32 func_800F6438(u32);
s32 func_800F6CC8(u32);
void character_getCoords(s32, f32*);
f32 func_800EFC7C(f32*, f32*);

typedef struct {
    /* 0x00 */ s32 unk0[16];
    /* 0x40 */ s32 unk40[24];
    /* 0xA0 */ s32 unkA0;
} EggProxMem;

ActorData* cheggproximity_entrypoint_0()
{
    return &D_80800CE0_cheggproximity;
}
void _sueggmove_entrypoint_10(s32);
void _sueggmove_entrypoint_5(Actor*, s32);
void _sueggmove_entrypoint_6(Actor*, f32, f32);
void _sueggmove_entrypoint_7(Actor*, s32);
Actor* _suegg_entrypoint_11(s32, s32, s32);
void _suegg_entrypoint_1(Actor*, f32);
f32 func_80013B7C(f32, f32);

Actor* cheggproximity_entrypoint_1(s32 arg0, s32 arg1, f32* arg2, s32 arg3)
{
    Actor* a;

    _sueggmove_entrypoint_10(arg0);
    a = _suegg_entrypoint_11(0x160, arg1, arg3);
    a->scale = 0.25f;
    a->rotation[1] = func_80013B7C(arg2[0], arg2[2]);
    _sueggmove_entrypoint_5(a, 0);
    _sueggmove_entrypoint_6(a, 0.0f, -22000.0f);
    _sueggmove_entrypoint_7(a, (s32)arg2);
    _suegg_entrypoint_1(a, 30.0f);
    return a;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/egg/proximity/func_808000A8_cheggproximity.s")
#else
// NONMATCHING: temp register numbers only (lbu/ori/sb use t7/t8, original t8/t9)
s32 func_808000A8_cheggproximity(Actor* arg0, s32 arg1, s32 arg2)
{
    u8* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
    case 0x4F:
        actor_mark_delete(arg0);
        return 1;
    case 0x45:
    case 0x78:
        *(s32*)((u8*)actor_getAdditionalMem(arg0, 1) + 0xA4) = 1;
        break;
    case 0x40:
        func_80800718_cheggproximity(arg0, 6);
        mem[0x39] |= 0x80;
        break;
    default:
        return 0;
    }
    return 1;
}
#endif

void func_80800164_cheggproximity(Actor* arg0)
{
    s32 v;

    v = *(u16*)((u8*)arg0 + 0x78) & 3;
    if (arg0->alpha != 0xFF) {
        arg0->unk79_0 = 1;
    }
    _subaddiedraw25d_entrypoint_1(arg0);
    arg0->unk79_0 = v;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/egg/proximity/func_808001CC_cheggproximity.s")
#else
// NONMATCHING: registers f20/f22 swapped, both local arrays 8 bytes higher on the stack, float literal in .rodata instead of R_80800CA0_cheggproximity
void func_808001CC_cheggproximity(Actor* arg0)
{
    f32 pos[3];
    f32 tmp[3];
    f32 t;
    u8* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    *(f32*)(mem + 0x28) -= time_getDelta();
    t = ml_map_f(*(f32*)(mem + 0x30), 0.0f, 2.0f, 0.0333f, 0.1f);
    _suegg_entrypoint_20(arg0, (s32*)tmp);
    while (*(f32*)(mem + 0x28) <= 0.0f) {
        *(f32*)(mem + 0x28) += t;
        ml_vec3f_copy(pos, arg0->position);
        _fxegg_entrypoint_5(arg0->position, tmp, arg0->scale);
    }
}
#endif

void cheggproximity_entrypoint_2(Unk80132ED0* arg0)
{
    Actor* actor;
    s32 egg;
    s32 v;

    actor = func_80106790(arg0);
    v = *(s16*)((u8*)actor_getAdditionalMem(actor, 0) + 0x3A);
    egg = _gcegg_entrypoint_0(arg0->unk24_22);
    _cheggsplode_entrypoint_1((Actor*)&actor, v, egg);
    _suegg_entrypoint_4(actor, 0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/egg/proximity/func_80800330_cheggproximity.s")
#else
// NONMATCHING: register numbering only (t0 vs t9 chain), jtbl label
typedef struct {
    u8 pad0[0x38];
    u32 unk38_hi : 8;
    u32 unk38_23 : 1;
    u32 unk38_22 : 1;
    u32 unk38_0 : 22;
} EggProxFlags;

s32 _suegg_entrypoint_8(Actor*);
void _chbaddiesetup_entrypoint_1(s32*, s32);
void _cheggproximity_entrypoint_2(Unk80132ED0*);
void func_8080048C_cheggproximity(Actor*, u8*);
void func_80800510_cheggproximity(Actor*, u8*);
void func_80800588_cheggproximity(Actor*, u8*);
void func_808005EC_cheggproximity(Actor*, u8*);
void func_80800650_cheggproximity(Actor*, s32);
void func_808006A4_cheggproximity(Actor*, u8*);

void func_80800330_cheggproximity(Actor* arg0)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);

    switch (arg0->unk70_10) {
        case 1:
            if (_suegg_entrypoint_8(arg0) == 0) {
                func_8080048C_cheggproximity(arg0, mem);
            }
            break;
        case 2:
            if (_suegg_entrypoint_8(arg0) == 0) {
                func_80800510_cheggproximity(arg0, mem);
            }
            break;
        case 3:
            func_80800588_cheggproximity(arg0, mem);
            break;
        case 4:
            func_808005EC_cheggproximity(arg0, mem);
            break;
        case 5:
            func_80800650_cheggproximity(arg0, (s32)mem);
            break;
        case 6:
            func_808006A4_cheggproximity(arg0, mem);
            break;
        default:
            break;
    }
    if (((s8*)mem)[0x39] < 0) {
        if (((EggProxFlags*)mem)->unk38_22 == 0) {
            if (*(s32*)((u8*)actor_getAdditionalMem(arg0, 1) + 0xA8) != 0) {
                event_sendToActorsOfType(0x2C4, 0x74, (s32)arg0->unk0);
            }
            if (arg0->unk70_10 == 6) {
                _chbaddiesetup_entrypoint_1((s32*)_cheggproximity_entrypoint_2, (s32)arg0->unk0);
            } else {
                actor_mark_delete(arg0);
            }
        }
    }
}
#endif

void func_808001CC_cheggproximity(Actor*);
s32 ml_vec3f_is_zero(f32*);
void _suegg_entrypoint_16(Actor*);
s32 _suegg_entrypoint_14(Actor*);

void func_8080048C_cheggproximity(Actor* arg0, u8* arg1)
{
    if (ml_vec3f_is_zero((f32*)((u8*)arg0 + 0x28))) {
        func_80800718_cheggproximity(arg0, 3);
        return;
    }
    func_808001CC_cheggproximity(arg0);
    _suegg_entrypoint_16(arg0);
    if (0.1999969482421875f < *(f32*)(arg1 + 0x30)) {
        func_80800718_cheggproximity(arg0, 2);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/egg/proximity/func_80800510_cheggproximity.s")
#else
// NONMATCHING: only the register numbers of the last three instructions differ (t6/t7 vs t7/t8)
void func_80800510_cheggproximity(Actor* arg0, u8* arg1)
{
    s32 v;

    if (ml_vec3f_is_zero((f32*)((u8*)arg0 + 0x28))) {
        func_80800718_cheggproximity(arg0, 3);
        return;
    }
    func_808001CC_cheggproximity(arg0);
    _suegg_entrypoint_16(arg0);
    v = _suegg_entrypoint_14(arg0);
    if (v != 0) {
        arg1[0x39] |= 0x80;
    }
}
#endif

void func_80800588_cheggproximity(Actor* arg0, u8* arg1)
{
    u8* mem;

    mem = actor_getAdditionalMem(arg0, 1);
    if (*(s32*)(mem + 0xA4) != 0) {
        return;
    }
    func_80800874_cheggproximity(arg0);
    if (func_80800BF4_cheggproximity(arg0) != 0) {
        return;
    }
    if (timer_reachedZero((f32*)(arg1 + 0x30)) != 0) {
        func_80800718_cheggproximity(arg0, 4);
    }
}

void func_808005EC_cheggproximity(Actor* arg0, u8* arg1)
{
    u8* mem;

    mem = actor_getAdditionalMem(arg0, 1);
    if (*(s32*)(mem + 0xA4) != 0) {
        return;
    }
    func_80800874_cheggproximity(arg0);
    if (func_80800BF4_cheggproximity(arg0) != 0) {
        return;
    }
    if (timer_reachedZero((f32*)(arg1 + 0x30)) != 0) {
        func_80800718_cheggproximity(arg0, 5);
    }
}

void func_80800650_cheggproximity(Actor* arg0, s32 arg1)
{
    func_80800874_cheggproximity(arg0);
    func_80800AFC_cheggproximity(arg0);
    if (arg0->alpha < 0x79) {
        func_80800718_cheggproximity(arg0, 6);
    } else {
        arg0->alpha -= 8;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/egg/proximity/func_808006A4_cheggproximity.s")
#else
// NONMATCHING: only the register numbers of the last three instructions differ (t2/t3 vs t3/t4)
void func_808006A4_cheggproximity(Actor* arg0, u8* arg1)
{
    EggProxMem* mem;
    s32 idx;

    mem = actor_getAdditionalMem(arg0, 1);
    idx = mem->unkA0;
    func_80800874_cheggproximity(arg0);
    func_80800AFC_cheggproximity(arg0);
    if (mem->unk40[idx] == 1) {
        arg1[0x39] |= 0x80;
    }
}
#endif

void func_80101FDC(Actor*, u32);
s32 actor_enableCollision(Actor*);
void _suegg_entrypoint_23(Actor*);
void func_8010D930(s32, s32, f32*, s32*);
extern s32 D_80800D28_cheggproximity[];

void func_80800718_cheggproximity(Actor* arg0, s32 arg1)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);
    EggProxMem* mem2 = actor_getAdditionalMem(arg0, 1);
    s32 i;

    func_80101FDC(arg0, arg1);
    switch (arg1) {
        case 1:
            *(s32*)((u8*)mem2 + 0xA8) = 0;
            break;
        case 2:
            _sueggmove_entrypoint_6(arg0, -3000.0f, -22000.0f);
            break;
        case 3:
            actor_enableCollision(arg0);
            *(s32*)((u8*)mem2 + 0xA8) = 1;
            _suegg_entrypoint_23(arg0);
            *(f32*)(mem + 0x30) = 1.0f;
            event_sendToActorsOfType(0x2C4, 0x73, (s32)arg0->unk0);
            break;
        case 4:
            *(f32*)(mem + 0x30) = 3.5f;
            break;
        case 5:
            for (i = 0; i < 8; i++) {
                mem2->unk40[i + 8] = -1;
                mem2->unk40[i] = -1;
            }
            func_8010D930(4, arg0->unk70_0, arg0->position, D_80800D28_cheggproximity);
            break;
        case 6:
        default:
            break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/egg/proximity/func_80800874_cheggproximity.s")
#else
// NONMATCHING: registers (t4 vs v0, s4/s6 swapped), coords array 12 bytes higher on the stack, float literals in .rodata instead of R_80800CD8/R_80800CDC, one extra branch in the original
void func_80800874_cheggproximity(Actor* arg0)
{
    u8* mem0;
    u8* mem1;
    f32 coords[3];
    f32 dy;
    f32 dist;
    s32 best;
    s32 i;
    s32 state;
    s32 prev;

    mem0 = actor_getAdditionalMem(arg0, 0);
    mem1 = actor_getAdditionalMem(arg0, 1);
    best = -1;
    i = 0;
    if (character_getMaxCharacters() > 0) {
        do {
            state = -1;
            if (((((u32)*(u16*)((u8*)arg0 + 0x72)) >> 10) != 3) || (i != *(s16*)(mem0 + 0x3A))) {
                if (*(s32*)(mem1 + 0xA4) == 0) {
                    if (func_800F6438(i) != 0 && func_800F6CC8(i) == 0) {
                        character_getCoords(i, coords);
                        dist = func_800EFC7C(coords, arg0->position);
                        *(f32*)(mem1 + i * 4 + 0x20) = dist;
                        dy = coords[1] - arg0->position[1];
                        *(f32*)(mem1 + i * 4) = dy;
                        if (160000.0f < dist) {
                            state = -1;
                        } else if (90000.0f < dist) {
                            state = 0;
                        } else {
                            state = 2;
                            if (3600.0f < dist) {
                                state = 1;
                            }
                        }
                        switch (state) {
                        case 2:
                            if (-dy < 175.0f) {
                                if (dy < 100.0f) {
                                    break;
                                }
                            }
                            state = 1;
                        case 1:
                            if (-dy < 300.0f) {
                                if (dy < 300.0f) {
                                    break;
                                }
                            }
                            state = 0;
                        case 0:
                            if (-dy < 400.0f) {
                                if (dy < 400.0f) {
                                    break;
                                }
                            }
                            state = -1;
                            break;
                        }
                        if (state != -1) {
                            if (best < 0) {
                                best = i;
                            } else if (*(f32*)(mem1 + i * 4 + 0x20) < *(f32*)(mem1 + best * 4 + 0x20)) {
                                best = i;
                            }
                        }
                    }
                    prev = *(s32*)(mem1 + i * 4 + 0x40);
                    *(s32*)(mem1 + i * 4 + 0x40) = state;
                    *(s32*)(mem1 + i * 4 + 0x60) = prev;
                }
            }
            i++;
        } while (i < character_getMaxCharacters());
    }
    *(s32*)(mem1 + 0xA0) = best;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/egg/proximity/func_80800AFC_cheggproximity.s")
#else
// NONMATCHING: only the operand order of one addu differs (original addu s0,s2,t7; ours addu s0,t7,s2)
s32 character_getMaxCharacters();
PlayerState* character_getPlayerState(s32);
void _bamotor_entrypoint_0(PlayerState*, f32, f32);

void func_80800AFC_cheggproximity(Actor* arg0)
{
    u8* mem;
    s32 i;
    u8* p;

    mem = actor_getAdditionalMem(arg0, 1);
    if (*(s32*)(mem + 0xA4) != 0) {
        return;
    }
    for (i = 0; i < character_getMaxCharacters(); i++) {
        p = mem + i * 4;
        if (*(s32*)(p + 0x40) != -1) {
            if (*(s32*)(p + 0x60) == -1) {
                *(f32*)(p + 0x80) = 1.0f;
                _bamotor_entrypoint_0(character_getPlayerState(i), 1.0f, 0.25f);
            } else if (timer_reachedZero((f32*)(p + 0x80))) {
                *(f32*)(p + 0x80) = 1.0f;
                _bamotor_entrypoint_0(character_getPlayerState(i), 1.0f, 0.25f);
            }
        }
    }
}
#endif

s32 func_80800BF4_cheggproximity(Actor* arg0)
{
    u8* mem;
    s32 idx;

    mem = actor_getAdditionalMem(arg0, 1);
    idx = *(s32*)(mem + 0xA0);
    if (idx >= 0 && *(s32*)(mem + 0x40 + idx * 4) == 2) {
        mem = actor_getAdditionalMem(arg0, 1);
        if (*(s32*)(mem + 0xA8) != 0) {
            event_sendToActorsOfType(0x2C4, 0x74, *(s32*)arg0);
        }
        func_800F7664(idx, 0x45, 1);
        _sueggmisc_entrypoint_2((s32)((u8*)arg0 + 4), 6);
        actor_mark_delete(arg0);
        return 1;
    }
    return 0;
}
