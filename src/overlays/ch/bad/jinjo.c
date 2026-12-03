#include "common.h"
#include "core2/1ED8C80.h"
#include "core2/1E9A960.h"
#include "core2/1EDB4D0.h"
#include "su/baddieaudioquick.h"

#include "core2/1EAD060.h"
#include "core2/1EB5980.h"
#include "core2/1EC8070.h"
#include "su/baddierouteDll.h"

extern ActorData D_80801288_chbadjinjo;
extern s16 D_80801384_chbadjinjo[];
extern f32 func_80800278_chbadjinjo();
ActorData* chbadjinjo_entrypoint_0()
{
    return &D_80801288_chbadjinjo;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bad/jinjo/func_8080000C_chbadjinjo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bad/jinjo/func_8080010C_chbadjinjo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bad/jinjo/func_808001B0_chbadjinjo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bad/jinjo/func_80800278_chbadjinjo.s")

void func_80800358_chbadjinjo(Actor *arg0)
{
    u8 *p;

    p = actor_getAdditionalMem(arg0, 0);
    if (func_800D395C() != 0) {
        actor_mark_delete(arg0);
        return;
    }
    _subaddierouteDll_entrypoint_3(arg0, p, arg0->position);
    ((f32 *)arg0->actorData)[3] = 0.0f;
    ((f32 *)arg0->actorData)[5] = 0.0f;
    ml_vec3f_copy((f32 *)(p + 0x10), arg0->position);
    p[0x24] = rand_iBounded(0, 9);
    ((f32 *)arg0->actorData)[6] = func_80800278_chbadjinjo();
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bad/jinjo/func_808003EC_chbadjinjo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bad/jinjo/func_8080059C_chbadjinjo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bad/jinjo/func_80800C90_chbadjinjo.s")

void func_80800DF0_chbadjinjo(s32 arg0) 
{
}
s16 func_80800DF8_chbadjinjo(Actor *arg0)
{
    u8 *p = actor_getAdditionalMem(arg0, 0);

    return D_80801384_chbadjinjo[p[0x24]];
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bad/jinjo/func_80800E28_chbadjinjo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bad/jinjo/func_80800F7C_chbadjinjo.s")

void func_80801090_chbadjinjo(Actor *arg0, s16 *arg1);

void func_80801054_chbadjinjo(Actor *arg0, s16 *arg1, f32 arg2)
{
    if (func_80101E14(arg0, arg2) != 0) {
        func_80801090_chbadjinjo(arg0, arg1);
    }
}

void func_80801090_chbadjinjo(Actor *arg0, s16 *arg1)
{
    if (arg0->unk5F == 0) {
        arg0->unk5F = _subaddieaudioquick_entrypoint_1(arg0, arg0->position);
        func_800C330C(arg0->unk5F, 3);
    }
    func_800C3058(arg0->unk5F, 0x55F0);
    func_800C31DC(arg0->unk5F, 1.0f);
    func_800C4350(arg0->unk5F, arg0->position, arg1);
    func_800C3BDC(arg0->unk5F);
}

void func_80801118_chbadjinjo(Actor *arg0)
{
    u8 a1 = arg0->unk5F;

    if ((a1 != 0) && (func_800C3D78(a1) == 0)) {
        func_800C2FDC(arg0->unk5F);
        arg0->unk5F = 0;
    }
}
