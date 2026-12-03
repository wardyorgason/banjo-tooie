#include "su/coasterfly.h"

extern u8 D_80802280_sucoasterfly[];
void *actor_getAdditionalMem(Actor *, u32);
u32 character_getActiveIndex(void);
f32 func_800F5BF0(s32, f32 *);
void _suexpression_entrypoint_18(s32, s32);
Actor *func_80106790(Unk80132ED0 *);
s32 func_801021BC(Actor *, s32);
void func_808014AC_sucoasterfly(Actor *, s32);

typedef struct {
    u32 pad0 : 29;
    u32 unk2 : 1;
    u32 pad3 : 2;
} FlyFlags;

void *sucoasterfly_entrypoint_0(void)
{
    return D_80802280_sucoasterfly;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/fly/sucoasterfly_entrypoint_1.s")

void sucoasterfly_entrypoint_2(Actor* arg0)
{
    func_80802128_sucoasterfly(arg0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/fly/sucoasterfly_entrypoint_3.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/fly/sucoasterfly_entrypoint_4.s")

void func_80800EF0_sucoasterfly(Unk80132ED0 *arg0, Unk80132ED0 *arg1)
{
    Actor *actor;

    actor = func_80106790(arg0);
    if (arg1->unk24_22 == 0 && actor->unk70_10 == 6)
    {
        func_808014AC_sucoasterfly(actor, 7);
    }
}

void func_80800F44_sucoasterfly(Unk80132ED0 *arg0, s32 arg1)
{
    Actor *actor;

    actor = func_80106790(arg0);
    if (actor->unk70_10 != 0xA && !((FlyFlags *)((u8 *)actor + 0x78))->unk2)
    {
        if (func_801021BC(actor, 0xA))
        {
            func_808014AC_sucoasterfly(actor, 0xA);
        }
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/fly/func_80800FA8_sucoasterfly.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/fly/func_80801108_sucoasterfly.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/fly/func_808014AC_sucoasterfly.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/fly/func_8080181C_sucoasterfly.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/fly/func_808018BC_sucoasterfly.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/fly/func_808019A0_sucoasterfly.s")

void func_80801A80_sucoasterfly(Actor *arg0)
{
    func_800F5BF0(character_getActiveIndex(), (f32 *)arg0->actorData);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/fly/func_80801AB0_sucoasterfly.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/fly/func_80801B90_sucoasterfly.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/fly/func_80801C44_sucoasterfly.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/fly/func_80801CD0_sucoasterfly.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/fly/func_80801DD0_sucoasterfly.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/fly/func_80801E5C_sucoasterfly.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/fly/func_80801FE4_sucoasterfly.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/fly/func_80802080_sucoasterfly.s")

void func_80802128_sucoasterfly(Actor* arg0) 
{
    if (actor_getAdditionalMem(arg0,1) != 0)
    {
        _suexpression_entrypoint_8(arg0, 1);
    }
}
void func_8080215C_sucoasterfly(Actor *arg0)
{
    if (actor_getAdditionalMem(arg0, 1) != NULL)
    {
        _suexpression_entrypoint_18((s32)actor_getAdditionalMem(arg0, 1), 1);
    }
}

f32 *sucoasterfly_entrypoint_5(Actor *arg0)
{
    return (f32 *)((u8 *)actor_getAdditionalMem(arg0, 0) + 0x1C);
}

void sucoasterfly_entrypoint_6()
{
    func_80101870();
}

