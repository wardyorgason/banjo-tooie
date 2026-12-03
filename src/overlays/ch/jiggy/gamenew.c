#include "common.h"

extern Actor *func_80106790(Unk80132ED0 *);
extern void func_80102424(Actor *, s32);
extern void *actor_getAdditionalMem(Actor *, u32);
extern void ml_vec3f_copy(f32 dst[3], f32 src[3]);

extern ActorData D_80803D44_chjiggygamenew;
ActorData* chjiggygamenew_entrypoint_0()
{
    return &D_80803D44_chjiggygamenew;
}
s32 func_8080000C_chjiggygamenew(Unk80132ED0 *arg0)
{
    return func_80106790(arg0)->actorData[2];
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/func_80800030_chjiggygamenew.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/func_80800158_chjiggygamenew.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/func_8080020C_chjiggygamenew.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/func_80800368_chjiggygamenew.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/func_80800424_chjiggygamenew.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/func_808004E0_chjiggygamenew.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/func_808006E0_chjiggygamenew.s")

s32 func_808007BC_chjiggygamenew(Unk80132ED0 *arg0)
{
    return func_80106790(arg0)->actorData[4] == 5;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/func_808007E4_chjiggygamenew.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/func_80800834_chjiggygamenew.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/func_80800AF8_chjiggygamenew.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/func_80800B88_chjiggygamenew.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/func_80800CC0_chjiggygamenew.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/func_808019E0_chjiggygamenew.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/func_80801C20_chjiggygamenew.s")

typedef struct {
    u8 pad0[4];
    u16 unk4;
    u8 pad6[0x12];
} ChJiggyGameNewEntry;

int func_80801CB0_chjiggygamenew(s32 arg0, s32 arg1, ChJiggyGameNewEntry *arg2)
{
    return arg2[arg1].unk4 == 0x6B54 || arg2[arg1].unk4 == 0xC;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/func_80801CE8_chjiggygamenew.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/func_80801E4C_chjiggygamenew.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/func_80801EE8_chjiggygamenew.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/func_80802030_chjiggygamenew.s")

void func_8080245C_chjiggygamenew(s32 arg0) 
{
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/func_80802464_chjiggygamenew.s")

void func_808024C8_chjiggygamenew(s32 arg0)
{
    func_800E4208();
    func_800E44FC(arg0);
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/func_808024F0_chjiggygamenew.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/func_80802858_chjiggygamenew.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/chjiggygamenew_entrypoint_1.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/chjiggygamenew_entrypoint_2.s")

extern ActorData D_80803E50_chjiggygamenew;
ActorData* chjiggygamenew_entrypoint_3()
{
    return &D_80803E50_chjiggygamenew;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/func_80802E80_chjiggygamenew.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/func_80802F3C_chjiggygamenew.s")

void func_80803564_chjiggygamenew(s32 arg0) 
{
}
void func_8080356C_chjiggygamenew(Unk80132ED0 *arg0)
{
    func_80102424(func_80106790(arg0), 8);
}

void func_80803598_chjiggygamenew(Unk80132ED0 *arg0)
{
    func_80102424(func_80106790(arg0), 7);
}

void func_808035C4_chjiggygamenew(Unk80132ED0 *arg0, f32 *arg1)
{
    ml_vec3f_copy(arg1, (f32 *)((u8 *)actor_getAdditionalMem(func_80106790(arg0), 0) + 0xC));
}

void func_808035FC_chjiggygamenew(Unk80132ED0 *arg0, f32 *arg1)
{
    f32 *mem = actor_getAdditionalMem(func_80106790(arg0), 0);
    arg1[0] = mem[6];
    arg1[1] = mem[7];
}

s32 func_8080363C_chjiggygamenew(Unk80132ED0 *arg0)
{
    return func_80106790(arg0)->unk70_10 == 1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/func_80803668_chjiggygamenew.s")

extern ActorData D_80803EBC_chjiggygamenew;
ActorData* chjiggygamenew_entrypoint_4()
{
    return &D_80803EBC_chjiggygamenew;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/func_8080377C_chjiggygamenew.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/func_80803928_chjiggygamenew.s")
