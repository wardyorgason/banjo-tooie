#include "common.h"

extern Prop* B_80801590_chminisubgame[];
extern s32 D_808014B4_chminisubgame[];
extern s32 D_808014F0_chminisubgame[];
extern s32 D_80801534_chminisubgame[];
extern s32 D_80801578_chminisubgame[];
void* actor_getAdditionalMem(Actor*, u32);
void actor_mark_delete(Actor*);
s32 _gccubesearch_entrypoint_9(s32, Prop**, s32);
void _gspropctrl_entrypoint_11(Prop*, f32[3]);
void _susubgame_entrypoint_0(Actor*, void*, s32);
s32 _susubgame_entrypoint_2(Actor*, void*);
void _susubgame_entrypoint_4(Actor*, void*);
void _susubgame_entrypoint_5(Actor*, void*, s32, s32, s32);
void _susubgame_entrypoint_11(s32);
void activePlayer_getCoords(f32*);
s32 rand_iBounded(s32, s32);
f32 ml_vec3f_distance(f32[3], f32[3]);
s32 func_800B53A4(s32);
void func_800BA670(s32, s32);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
void func_800BA22C(s32, s32);
s32 func_80090270(void);
s32 flag_getValue(s32);
s32 func_800CEAD0(s32);
s32 func_800E1610(s32, f32, f32, f32*);
void func_800C4AF0(f32*, void*);
s32 func_800D24E8(s32, s32, s32);
s32 func_800D2054(s32, s32, s32);
void func_800BF99C(s32, s32, s32);
void func_80090708(s32);
s32 event_sendToActorsOfType(s32, s32, s32);
s32 func_800D395C();
s32 collectable_isSpawned(s32, s32);
s32 collectable_isCollected(s32, s32);
u32 func_800FDC28(u32);
void func_800FC6B0(u32);
s32 _subaddiedialog_entrypoint_11(Unk80132ED0*, u32, u32, f32*, u32);
void func_80101FDC(Actor*, u32);
int rand_percentChance(f32);
f32 rand_f(void);
void func_80108B04(Actor*, u32);
s32 timer_reachedZero_dupe(f32*);
f32 time_getDelta(void);
void func_800E3980(f32*);
void func_8010D600(f32*);
f32 func_80102D78(Actor*, f32*);
void func_80102BF8(Actor*, f32, f32, f32);
f32 func_80013970(f32);
s32 timer_reachedZero(f32*);
s32 func_8010C9B0(f32*, u32);
void func_80102424(Actor*, s32);
s32 func_8010CC10(f32*, f32);
void func_8010CCE0(void);
s32 func_8010CCEC(void);
s32 func_800F7A2C(s32, s32, f32*);
s32 actor_disableCollision(Actor*);
s32 _subaddiemulti_entrypoint_5(Unk80132ED0*);
void _chscorepoints_entrypoint_2(s32, s32, f32*, s32);
Actor* func_80106790(Unk80132ED0*);
s32 func_8010114C(Unk80132ED0*, s32, s32);
s32 func_80801058_chminisubgame(Actor*, s32, Unk80132ED0*);
void func_808011DC_chminisubgame(Actor*, s32, s32);
s32 func_80800AAC_chminisubgame(Actor*);
void func_80800A64_chminisubgame(Actor*, s32);
void func_80801248_chminisubgame(Actor*);

extern ActorData D_80801424_chminisubgame;
ActorData* chminisubgame_entrypoint_0()
{
    return &D_80801424_chminisubgame;
}
extern ActorData D_8080146C_chminisubgame;
ActorData* chminisubgame_entrypoint_1()
{
    return &D_8080146C_chminisubgame;
}
void func_80800018_chminisubgame(Actor* arg0)
{
    void* mem;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    arg0->actorData[6] = _gccubesearch_entrypoint_9(0x1C0, B_80801590_chminisubgame, 0x3C);
    for (i = 0; i < (s32)arg0->actorData[6]; i++) {
        _gspropctrl_entrypoint_11(B_80801590_chminisubgame[i], (f32*)((u8*)mem + i * 0xC));
    }
    _susubgame_entrypoint_0(arg0, (u8*)mem + 0x30C, 0);
    _susubgame_entrypoint_11(0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/minisubgame/func_808000C8_chminisubgame.s")
#else
// NONMATCHING: register allocation, stack slots and scheduling in the dialog-id chains; floats read from .rodata instead of the R_ labels
void func_808000C8_chminisubgame(Actor* arg0)
{
    s32 dlgType;
    s32 dlgUnk;
    s32 dlgId;
    s32 r2054;
    void* mem;
    void* mem5;
    s32 v;
    s32 idx;
    s16 pair[2];
    f32 f;

    switch (arg0->unk70_10) {
    case 2:
        func_800D24E8(0xFC, arg0->actorData[4], 0);
        if (func_800CEAD0(0) != 0) {
            dlgUnk = 4;
            r2054 = func_800D2054(0, 0x88, arg0->actorData[4]);
            mem = actor_getAdditionalMem(arg0, 0);
            func_800BF99C(0, 0x5AA, 1);
            func_80090708(2);
            _susubgame_entrypoint_5(arg0, (u8*)mem + 0x30C, 5, 1, 0);
            event_sendToActorsOfType(0x4AE, 0x3E, 0);
            if (func_800D395C() != 0) {
                if (r2054 == 1) {
                    dlgId = 0x104A;
                    dlgType = 0x16;
                } else if (r2054 == 0) {
                    dlgId = 0x104B;
                    dlgType = 0x17;
                } else {
                    dlgId = 0x104C;
                    dlgType = 0x17;
                }
            } else if (collectable_isSpawned(0x1F, 1) == 0 && (s32)arg0->actorData[4] >= 0x3C) {
                dlgId = 0x1030;
                dlgUnk = 0x44;
                dlgType = 0x16;
            } else {
                dlgUnk = 6;
                if (collectable_isSpawned(0x1F, 1) == 0) {
                    if (arg0->actorData[4] == 0) {
                        dlgId = 0x1034;
                        dlgType = 0x17;
                    } else if (arg0->actorData[4] == 1) {
                        dlgId = 0x1046;
                        dlgType = 0x17;
                    } else {
                        dlgId = 0x1032;
                        dlgType = 0x17;
                    }
                } else if (r2054 == 1) {
                    dlgId = 0x1031;
                    dlgType = 0x16;
                } else if (arg0->actorData[4] == 0) {
                    dlgId = 0x1034;
                    dlgType = 0x17;
                } else {
                    dlgId = 0x1033;
                    dlgType = 0x17;
                }
            }
            func_800FDC28(0);
            func_800FC6B0(dlgType);
            _subaddiedialog_entrypoint_11(arg0->unk0, dlgId, dlgUnk, NULL, 0x22);
            func_80101FDC(arg0, 3);
            break;
        }
        /* FALLTHROUGH */
    case 1:
        if ((s32)arg0->actorData[5] < 0xF) {
            if (rand_percentChance(0.2f) != 0) {
                idx = func_80800AAC_chminisubgame(arg0);
                v = 0;
                f = rand_f();
                if (f < 0.1666666f) {
                    v = 2;
                } else if (f < 0.5f) {
                    v = 1;
                }
                if (idx != -1) {
                    pair[0] = v;
                    pair[1] = idx;
                    func_80108B04(arg0, *(u32*)pair);
                }
            }
        }
        break;
    case 5:
        if (collectable_isCollected(0x1F, 1) != 0) {
            if (timer_reachedZero_dupe((f32*)((u8*)arg0 + 0x18)) != 0) {
                mem5 = actor_getAdditionalMem(arg0, 0);
                func_80090708(2);
                _susubgame_entrypoint_5(arg0, (u8*)mem5 + 0x30C, 5, 1, 0);
                _subaddiedialog_entrypoint_11(arg0->unk0, 0xCEB, 0x46, NULL, 0x22);
                func_80101FDC(arg0, 3);
            }
        }
        break;
    }
}
#endif

void func_80800430_chminisubgame(Actor* arg0)
{
    void* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    _susubgame_entrypoint_11(0);
    if (_susubgame_entrypoint_2(arg0, (u8*)mem + 0x30C) != 0) {
        _susubgame_entrypoint_4(arg0, (u8*)mem + 0x30C);
    }
}

typedef struct {
    u16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} MiniSubEntry;
extern MiniSubEntry D_80801400_chminisubgame[];
void ml_vec3f_copy(f32*, f32*);
Actor* func_80108528(s32, f32[3], s32, Actor**);
s32 _susubgame_entrypoint_3(Actor*, s32, s32, u32);
void func_80103140(Actor*, u32, u16);
f32 rand_fBounded(f32, f32);
void _subaddiefade_entrypoint_2(Actor*);
s32 func_800D211C(s32);
void _capod_entrypoint_19(f32*);
void _susubgame_entrypoint_6(Actor*, void*, s32, s32, s32);
void flag_setValueTrue(s32);
void func_80800BA8_chminisubgame(Actor*, s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/minisubgame/func_80800484_chminisubgame.s")
#else
// NONMATCHING: register allocation / spills of idx, a and the &arg2 pointer, scheduling, branch-likely, store order of 0x2C/0x58
s32 func_80800484_chminisubgame(Actor* arg0, s32 arg1, s32 arg2)
{
    void* mem;
    Actor* other;
    s32 idx;
    s32 a;
    f32 vecA[3];
    f32 vecB[3];
    s16 np[2];

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
        case 0x95:
            if (collectable_isSpawned(0x1F, 1) != 0 && collectable_isCollected(0x1F, 1) == 0) {
                func_80101FDC(arg0, 5);
                *(f32*)((u8*)arg0 + 0x18) = 0.5f;
                return 1;
            }
            func_80090708(2);
            flag_setValueTrue(0);
            if (func_800D395C() != 0) {
                _susubgame_entrypoint_5(arg0, (u8*)mem + 0x30C, 5, 1, 0);
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x1049, 6, NULL, 0x22);
                return 1;
            }
            if (flag_getValue(0x6E5) != 0) {
                _susubgame_entrypoint_5(arg0, (u8*)mem + 0x30C, 5, 1, 0);
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x102D, 6, NULL, 0x22);
                return 1;
            }
            _susubgame_entrypoint_6(arg0, (u8*)mem + 0x30C, 5, 0x20, 0);
            _subaddiedialog_entrypoint_11(arg0->unk0, (collectable_isSpawned(0x1F, 1) == 0) ? 0x102C : 0x102D, 6, NULL, 0x22);
            return 1;
        case 0x3D:
            a = ((s16*)&arg2)[0];
            idx = ((s16*)&arg2)[1];
            if (idx < 0) {
                ml_vec3f_copy(vecA, arg0->position);
            } else {
                ml_vec3f_copy(vecA, (f32*)((u8*)mem + idx * 12));
                *((u8*)mem + idx + 0x2D0) = 1;
                arg0->actorData[5] = arg0->actorData[5] + 1;
            }
            other = func_80108528(0x4AE, vecA, 0, &arg0);
            other->unk3C = arg0->unk0;
            if (idx >= 0) {
                func_800E3980(vecB);
                *(f32*)((u8*)other + 0x48) = func_80102D78(arg0, vecB);
            }
            other->unk6C_0 = a;
            *(s32*)((u8*)other + 0x34) = idx;
            func_80103140(other, D_80801400_chminisubgame[a].unk0, 0);
            *(f32*)((u8*)other + 0x24) = rand_fBounded((f32)D_80801400_chminisubgame[a].unk2, (f32)D_80801400_chminisubgame[a].unk4);
            *(f32*)((u8*)other + 0x2C) = other->unk58 = rand_fBounded((f32)D_80801400_chminisubgame[a].unk6, (f32)D_80801400_chminisubgame[a].unk8);
            *(f32*)((u8*)other + 0x30) = other->position[1];
            *(f32*)((u8*)other + 0x28) = 0.0f;
            other->unk50 = (f32)D_80801400_chminisubgame[a].unkA;
            if (idx < 0) {
                arg0->unk3C = other->unk0;
            }
            if (idx >= 0 || other->unk6C_0 == 2) {
                _subaddiefade_entrypoint_2(other);
            }
            return 1;
        case 0x2E:
            func_80800BA8_chminisubgame(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
            return 1;
        case 0x30:
            switch (((s16*)&arg2)[0]) {
                case 0x1032:
                    return arg0->actorData[4];
                case 0x102C:
                    return 0x3C;
                case 0x1033:
                case 0x104C:
                    if (((s16*)&arg2)[1] == 0) {
                        return arg0->actorData[4];
                    }
                    break;
            }
            return func_800D211C(0x88);
        case 0x2F:
            idx = ((s16*)&arg2)[1];
            np[0] = idx - 1;
            np[1] = -1;
            if (idx == 3) {
                _susubgame_entrypoint_6(arg0, (u8*)mem + 0x30C, 9, 0xA0, 0);
            }
            func_80108B04(arg0, *(u32*)np);
            if (arg0->unk3C != NULL) {
                func_8010114C(arg0->unk3C, 0x3E, 0);
                arg0->unk3C = NULL;
            }
            return 1;
        case 0xE:
            if (arg2 == 9 && arg0->unk3C != NULL) {
                _capod_entrypoint_19(func_80106790(arg0->unk3C)->position);
            }
            return 3;
        case 0xB:
            if (arg2 == 1) {
                func_80090708(0);
                _susubgame_entrypoint_4(arg0, (u8*)mem + 0x30C);
                func_80101FDC(arg0, 5);
                *(f32*)((u8*)arg0 + 0x18) = 0.5f;
                return 4;
            }
            return 3;
        case 0x57:
            return _susubgame_entrypoint_3(arg0, (s32)((u8*)mem + 0x30C), arg2 & 0xFFFF, ((u32)arg2 & 0xFFFF0000) >> 16);
        case 0x96:
            if (func_800D395C() == 0) {
                return 0;
            }
            func_800BF99C(0, 0x5AA, 1);
            event_sendToActorsOfType(0x4AE, 0x3E, 0);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0xCEB, 0x46, NULL, 0x22);
            func_80101FDC(arg0, 3);
            return 1;
        default:
            return 0;
    }
}
#endif

void func_80800A64_chminisubgame(Actor* arg0, s32 arg1)
{
    void* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    arg0->actorData[5] = arg0->actorData[5] - 1;
    *(u8*)((u8*)mem + arg1 + 0x2D0) = 2;
}

typedef struct {
    f32 pos[60][3];
    u8 flag[60];
} MiniSubMem;

void *actor_getAdditionalMem(Actor *, u32);
void activePlayer_getCoords(f32 *);
s32 rand_iBounded(s32, s32);
f32 ml_vec3f_distance(f32 a[3], f32 b[3]);

s32 func_80800AAC_chminisubgame(Actor *arg0)
{
    MiniSubMem *mem;
    f32 plyr[3];
    s32 i;
    s32 r;

    mem = actor_getAdditionalMem(arg0, 0);
    activePlayer_getCoords(plyr);
    for (i = 0; i < *(s32 *)((u8 *)arg0 + 0x30); i++) {
        r = rand_iBounded(0, *(s32 *)((u8 *)arg0 + 0x30));
        if (ml_vec3f_distance(mem->pos[r], plyr) > 1200.0f) {
            if (mem->flag[r] == 2) {
                mem->flag[r] = 0;
            } else if (mem->flag[r] == 0) {
                return r;
            }
        }
    }
    return -1;
}

void _susubgame_entrypoint_6(Actor*, void*, s32, s32, s32);
void flag_setValueTrue(s32);
void flag_setValueFalse(s32);
void func_800D2770(s32, s32);
void func_8009055C(s32, s32);
void func_800CE8D8(s32, f32, s32);
void func_800CE88C(s32, s32);
void _gcfrontend_entrypoint_9(s32);
void _gcfrontend_entrypoint_10();
void _gcfrontend_entrypoint_11();
void collectable_spawnItem(u32, s32, f32*, u32, Unk80132ED0*);
u32 _gcgoto_entrypoint_1(u32, u32);

void func_80800BA8_chminisubgame(Actor* arg0, s32 arg1, s32 arg2)
{
    void* mem;
    s32 dlgId;
    s32 dlgUnk;
    s32 gotoA;
    s32 gotoB;

    mem = actor_getAdditionalMem(arg0, 0);
    dlgUnk = 4;
    dlgId = 0;
    switch (arg1) {
        case 0x102C:
        case 0x102D:
        case 0x1049:
            _susubgame_entrypoint_5(arg0, (u8*)mem + 0x30C, 5, 1, 0);
            if (flag_getValue(0x6E5) != 0 || func_800D395C() != 0) {
                dlgId = 0xCEC;
            } else {
                dlgId = 0x102E;
                dlgUnk = 0x46;
            }
            break;
        case 0x102E:
            if (arg2 == 1) {
                dlgId = 0x102F;
                dlgUnk = 0x46;
                _susubgame_entrypoint_6(arg0, (u8*)mem + 0x30C, 0xD, 0x20, 0);
            } else {
                dlgId = 0xCEC;
            }
            break;
        case 0x102F:
            if (arg0->unk3C != NULL) {
                func_8010114C(arg0->unk3C, 0x3E, 0);
                arg0->unk3C = NULL;
            }
            dlgId = 0xCEC;
            _susubgame_entrypoint_5(arg0, (u8*)mem + 0x30C, 5, 1, 0);
            break;
        case 0xCEC:
            _susubgame_entrypoint_4(arg0, (u8*)mem + 0x30C);
            arg0->actorData[5] = 0;
            arg0->actorData[4] = 0;
            func_800D2770(0xFC, 0);
            func_800FDC28(0xC);
            func_8009055C(0x85, 1);
            func_80090708(0);
            func_80101FDC(arg0, 2);
            func_800CE8D8(0, 60.0f, 0x3C);
            func_800CE88C(0, 1);
            _gcfrontend_entrypoint_9(0x6A);
            flag_setValueTrue(0x6E5);
            flag_setValueFalse(0);
            func_800BF99C(0, 0x5AA, 0);
            break;
        case 0x1030:
            collectable_spawnItem(0x1F, 1, NULL, 1, NULL);
            _susubgame_entrypoint_6(arg0, (u8*)mem + 0x30C, 1, 0, 0);
            break;
        case 0x1031:
        case 0x1032:
        case 0x1033:
        case 0x1034:
        case 0x104A:
        case 0x104B:
        case 0x104C:
            dlgId = 0xCEB;
            dlgUnk = 0x46;
            break;
        case 0xCEB:
            if (func_800D395C() != 0) {
                if (arg2 == 1) {
                    _gcfrontend_entrypoint_11();
                } else {
                    _gcfrontend_entrypoint_10();
                }
            } else {
                if (arg2 == 1) {
                    gotoA = 0x181;
                    gotoB = 1;
                } else {
                    gotoA = 0x1A9;
                    gotoB = 0x1B;
                }
                func_8009055C(0x85, 0);
                func_80090708(0);
                func_80101FDC(arg0, 4);
                _gcgoto_entrypoint_1(gotoA, gotoB);
            }
            break;
        case 0x1035:
        case 0x1036:
        case 0x1037:
        case 0x1038:
        case 0x1039:
        case 0x103A:
        case 0x103B:
        case 0x103C:
        case 0x103D:
        case 0x103E:
        case 0x103F:
        case 0x1040:
        case 0x1041:
        case 0x1042:
        case 0x1043:
        case 0x1044:
        case 0x1045:
        case 0x1046:
        case 0x1047:
        case 0x1048:
        default:
            break;
    }
    if (dlgId != 0) {
        _subaddiedialog_entrypoint_11(arg0->unk0, dlgId, dlgUnk, NULL, 0x22);
    }
}

typedef struct {
    f32 unk18[3];
    f32 unk24;
    f32 unk28;
    f32 unk2C;
    f32 unk30;
    s32 unk34;
} MiniSubLocal;

#define MSLOCAL(a) ((MiniSubLocal *)&(a)->actorData)

void func_800E3980(f32 *);
void func_80102424(Actor *, s32);
void func_80102BF8(Actor *, f32, f32, f32);
f32 func_80102D78(Actor *, f32 *);
void func_8010D600(f32 *);
f32 time_getDelta(void);
f32 func_80013970(f32);
s32 timer_reachedZero(f32 *);
s32 func_8010C9B0(f32 *, u32);
s32 flag_getValue(s32);

void func_80800EC8_chminisubgame(Actor *arg0)
{
    f32 sp34[3];
    f32 sp28[3];

    switch (arg0->unk70_10) {
        case 3:
            if (MSLOCAL(arg0)->unk34 >= 0) {
                func_800E3980(sp34);
                arg0->unk54 = func_80102D78(arg0, sp34);
                func_80102BF8(arg0, 0.1f, 4.0f, 180.0f);
            }
            if (!flag_getValue(0)) {
                func_80102424(arg0, 1);
            }
            break;
        case 1:
            if (arg0->unk58 < 5.0f) {
                func_80102424(arg0, 2);
            }
        case 2:
            func_8010D600(sp28);
            arg0->unk54 = func_80102D78(arg0, sp28);
            func_80102BF8(arg0, 0.1f, 4.0f, 180.0f);
            MSLOCAL(arg0)->unk28 += (240.0f + (arg0->unk58 / MSLOCAL(arg0)->unk2C) * -120.0f) * time_getDelta();
            arg0->position[1] = func_80013970(MSLOCAL(arg0)->unk28) * arg0->unk50 + MSLOCAL(arg0)->unk30;
            if (timer_reachedZero(&arg0->unk58) || func_8010C9B0(arg0->position, (s32)MSLOCAL(arg0)->unk24)) {
                func_80801058_chminisubgame(arg0, 0x3E, NULL);
            }
            break;
    }
}

Actor *func_80106790(Unk80132ED0 *);
void _chscorepoints_entrypoint_2(s32, s32, f32 *, s32);
s32 func_8010114C(Unk80132ED0 *, s32, s32);
s32 actor_disableCollision(Actor *);
s32 func_8010CC10(f32 *, f32);
void func_8010CCE0(void);
s32 func_8010CCEC(void);
s32 func_800F7A2C(s32, s32, f32 *);
void actor_mark_delete(Actor *);
void func_80800A64_chminisubgame(Actor *, s32);
s32 flag_getValue(s32);
void func_80801248_chminisubgame(Actor *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/minisubgame/func_80801058_chminisubgame.s")
#else
// NONMATCHING: register allocation only (n/p/arg0 spills and position CSE placement)
s32 func_80801058_chminisubgame(Actor *arg0, s32 arg1, Unk80132ED0 *arg2)
{
    Actor *other;
    Unk80132ED0 *p;
    s32 v;
    s32 n;
    s32 h;

    other = NULL;
    switch (arg1) {
        case 0x29:
        case 0x2A:
            break;
        case 0x40:
            p = arg2;
            v = _subaddiemulti_entrypoint_5(arg2);
            n = arg0->unk6C_0 + 1;
            other = func_80106790(arg0->unk3C);
            *(s32 *)((u8 *)other + 0x28) += n;
            _chscorepoints_entrypoint_2(n, v, arg0->position, 1);
            if (p->unk18_16) {
                func_8010114C(p, 0x98, 0);
            }
        case 0x3E:
            if (other == NULL) {
                other = func_80106790(arg0->unk3C);
            }
            actor_disableCollision(arg0);
            if (!flag_getValue(0) && func_8010CC10(arg0->position, *(f32 *)((u8 *)arg0 + 0x24))) {
                func_8010CCE0();
                for (h = func_8010CCEC(); h != -1; h = func_8010CCEC()) {
                    func_800F7A2C(h, 7, arg0->position);
                }
            }
            func_80801248_chminisubgame(arg0);
            if (*(s32 *)((u8 *)arg0 + 0x34) >= 0) {
                func_80800A64_chminisubgame(other, *(s32 *)((u8 *)arg0 + 0x34));
            }
            actor_mark_delete(*(Actor **)&arg0);
            break;
        default:
            return 0;
    }
    return 1;
}
#endif

s32 func_800B53A4(s32);
void func_800BA670(s32, s32);
s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
void func_800BA22C(s32, s32);
extern s32 D_808014B4_chminisubgame[];

void func_808011DC_chminisubgame(Actor *arg0, s32 arg1, s32 arg2)
{
    s32 v;

    v = func_800B53A4(arg2);
    func_800BA670(v, arg1);
    func_800BABB8(v, arg0->position, arg0->position, arg0->scale, D_808014B4_chminisubgame);
    func_800BA22C(v, arg2);
}

s32 func_80090270(void);
s32 flag_getValue(s32);
s32 func_800CEAD0(s32);
s32 func_800E1610(s32, f32, f32, f32 *);
void func_800C4AF0(f32 *, void *);
extern s32 D_808014F0_chminisubgame[];
extern s32 D_80801534_chminisubgame[];

void func_80801248_chminisubgame(Actor *arg0)
{
    if (!func_80090270()) {
        if (flag_getValue(0) || !func_800CEAD0(0)) {
            func_800E1610(0, 20.0f, 0.6f, arg0->position);
            func_800C4AF0(arg0->position, D_80801578_chminisubgame);
        }
    }
    func_808011DC_chminisubgame(arg0, arg0->unk6C_0 * 3 + 0x9A4, 2);
    func_808011DC_chminisubgame(arg0, arg0->unk6C_0 * 3 + 0x9A5, 6);
    func_808011DC_chminisubgame(arg0, arg0->unk6C_0 * 3 + 0x9A6, 4);
    func_800BABB8(0, arg0->position, NULL, 1.0f, D_808014F0_chminisubgame);
    func_800BABB8(0, arg0->position, NULL, 1.0f, D_80801534_chminisubgame);
}
