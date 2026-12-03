#include "common.h"

/* prototypes */
extern void chfirefx_entrypoint_2(Actor*, f32, f32, s32, s32);

extern ActorData D_80801200_chfirefx;
ActorData* chfirefx_entrypoint_0()
{
    return &D_80801200_chfirefx;
}
extern ActorData D_80801248_chfirefx;
ActorData* chfirefx_entrypoint_1()
{
    return &D_80801248_chfirefx;
}
void func_80800018_chfirefx(Actor *arg0)
{
    s32 v;

    v = 0xD;
    if (arg0->unk74_6) {
        v = 0x2D;
    }
    arg0->unk74_6 = 0;
    chfirefx_entrypoint_2(arg0, arg0->scale, (f32)((u32)(*(u16 *)((u8 *)arg0 + 0x76)) >> 7), (s32)arg0->rotation[1], v);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/fx/chfirefx_entrypoint_2.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/fx/chfirefx_entrypoint_3.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/fx/chfirefx_entrypoint_4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/fx/chfirefx_entrypoint_5.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/fx/chfirefx_entrypoint_6.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/fx/func_80800884_chfirefx.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/fx/func_80800AA8_chfirefx.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/fx/func_80800C18_chfirefx.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/fx/func_80800E9C_chfirefx.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/fx/func_80800F00_chfirefx.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/fx/func_80800F7C_chfirefx.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/fx/func_8080116C_chfirefx.s")
