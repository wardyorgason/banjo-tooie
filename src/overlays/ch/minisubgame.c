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
void func_800D2054(s32, s32, s32);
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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/minisubgame/func_808000C8_chminisubgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/minisubgame/func_80800430_chminisubgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/minisubgame/func_80800484_chminisubgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/minisubgame/func_80800A64_chminisubgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/minisubgame/func_80800AAC_chminisubgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/minisubgame/func_80800BA8_chminisubgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/minisubgame/func_80800EC8_chminisubgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/minisubgame/func_80801058_chminisubgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/minisubgame/func_808011DC_chminisubgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/minisubgame/func_80801248_chminisubgame.s")
