#include "common.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDB4D0.h"
#include "core2/1EB5980.h"
#include "core2/1EC8070.h"
#include "su/baddieaudioquick.h"
#include "su/baddiejoy.h"
#include "su/baddierouteDll.h"
#include "core2/1E9A960.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} NewShovelMem;

extern s32 D_808010B0_chnewshovel;
extern s32 D_80801064_chnewshovel;
s32 func_80107B70(Actor*, f32*);

extern ActorData D_80800FB4_chnewshovel;
ActorData* chnewshovel_entrypoint_0()
{
    return &D_80800FB4_chnewshovel;
}
void func_808007F8_chnewshovel(Actor*, s32);
void func_8080000C_chnewshovel(Actor* arg0)
{
    void* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    _subaddierouteDll_entrypoint_3(arg0, mem, arg0->position);
    func_808007F8_chnewshovel(arg0, 0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/newshovel/func_8080004C_chnewshovel.s")

void func_80800310_chnewshovel(Actor* arg0) 
{
    _suexpression_entrypoint_8(arg0, 1);
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/newshovel/func_80800330_chnewshovel.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/newshovel/func_80800570_chnewshovel.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/newshovel/func_80800610_chnewshovel.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/newshovel/func_808006B0_chnewshovel.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/newshovel/func_808007F8_chnewshovel.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/newshovel/func_80800930_chnewshovel.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/newshovel/func_80800A50_chnewshovel.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/newshovel/func_80800B5C_chnewshovel.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/newshovel/func_80800BC0_chnewshovel.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/newshovel/func_80800C58_chnewshovel.s")

void func_80800CC4_chnewshovel(Actor* arg0)
{
    func_800C4B7C(rand_percentChance(0.5f) ? 0x517 : 0x518);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80801064_chnewshovel);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/newshovel/func_80800D18_chnewshovel.s")

void func_80101074(void*);
s32 func_80800DC8_chnewshovel(Actor* arg0)
{
    func_80101074(&D_808010B0_chnewshovel);
    return 2;
}

