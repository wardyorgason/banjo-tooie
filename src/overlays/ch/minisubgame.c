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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/minisubgame/func_80800EC8_chminisubgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/minisubgame/func_80801058_chminisubgame.s")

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
