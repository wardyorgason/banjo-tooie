#include "common.h"
#include "core2/1ED4E30.h"
#include "core2/1ED8C80.h"
#include "core2/1EB3750.h"
#include "core2/1EE4020.h"

void func_80800000_chdinoroargrill(Actor *arg0)
{
    ((f32 *)arg0->actorData)[4] = 0.0f;
    func_8010A800(arg0, 0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/roargrill/func_80800028_chdinoroargrill.s")

extern u8 D_80800250_chdinoroargrill[];

s32 func_80800124_chdinoroargrill(Actor *arg0, s32 arg1, s32 arg2)
{
    s32 ret;

    ret = 0;
    switch (arg1)
    {
    case 0xB:
        if (arg2 == 0x4C)
        {
            flag_setValueTrue(0xA22);
            actor_mark_delete(arg0);
        }
        return 3;
    case 0x1D:
    case 0x1E:
        if (D_80800250_chdinoroargrill[(s32)((f32 *)arg0->actorData)[4]] != 0)
        {
            if (arg1 == D_80800250_chdinoroargrill[(s32)((f32 *)arg0->actorData)[4]])
            {
                ((f32 *)arg0->actorData)[4] += 1.0f;
                if (D_80800250_chdinoroargrill[(s32)((f32 *)arg0->actorData)[4]] == 0)
                {
                    func_800FC63C(0x10, -1);
                }
            }
            else
            {
                ((f32 *)arg0->actorData)[4] = 0.0f;
            }
        }
        return 1;
    case 0x95:
        arg0->unk79_2 = 0;
        return 1;
    }
    return ret;
}

extern ActorData D_80800258_chdinoroargrill;
ActorData* chdinoroargrill_entrypoint_0()
{
    return &D_80800258_chdinoroargrill;
}
