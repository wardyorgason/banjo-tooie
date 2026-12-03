#include "common.h"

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
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/minisubgame/func_80800018_chminisubgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/minisubgame/func_808000C8_chminisubgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/minisubgame/func_80800430_chminisubgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/minisubgame/func_80800484_chminisubgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/minisubgame/func_80800A64_chminisubgame.s")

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/minisubgame/func_80800BA8_chminisubgame.s")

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
s32 func_80801058_chminisubgame(Actor *, s32, Unk80132ED0 *);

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

s32 _subaddiemulti_entrypoint_5(Unk80132ED0 *);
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
extern s32 D_80801578_chminisubgame[];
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
