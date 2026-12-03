#include "common.h"

extern Prop* B_80801590_chminisubgame[];
extern s32 D_808014B4_chminisubgame[];
extern s32 D_808014F0_chminisubgame[];
extern s32 D_80801534_chminisubgame[];
extern s32 D_80801578_chminisubgame;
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
s32 _subaddiemulti_entrypoint_5(Actor*);
void _chscorepoints_entrypoint_2(s32, s32, f32*, s32);
Actor* func_80106790(Unk80132ED0*);
s32 func_8010114C(Unk80132ED0*, s32, s32);
void func_80801058_chminisubgame(Actor*, s32, s32);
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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/minisubgame/func_80800484_chminisubgame.s")

void func_80800A64_chminisubgame(Actor* arg0, s32 arg1)
{
    void* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    arg0->actorData[5] = arg0->actorData[5] - 1;
    *(u8*)((u8*)mem + arg1 + 0x2D0) = 2;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/minisubgame/func_80800AAC_chminisubgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/minisubgame/func_80800BA8_chminisubgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/minisubgame/func_80800EC8_chminisubgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/minisubgame/func_80801058_chminisubgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/minisubgame/func_808011DC_chminisubgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/minisubgame/func_80801248_chminisubgame.s")
