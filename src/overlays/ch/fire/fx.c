#include "common.h"

/* prototypes */
void chfirefx_entrypoint_2(Actor*, f32, f32, s32, s32);
void func_8080116C_chfirefx(Actor*, Actor*);
void func_80800AA8_chfirefx(Actor*);
s32 _subaddielink_entrypoint_4(s32*);
void _subaddielink_entrypoint_1(s32*, s32);
void func_80103110(Actor*, u32);
void* actor_getAdditionalMem(Actor*, u32);

/* chfirefx memory block layout (guess: see notes) */
typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ u8 unk8[0x10];
    /* 0x18 */ s32 unk18;
} ChFireFxMem;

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

void func_80800E9C_chfirefx(Actor *arg0)
{
    Actor *mem;
    s32 temp;

    mem = actor_getAdditionalMem(arg0, 0);
    temp = _subaddielink_entrypoint_4((s32 *)((u8 *)mem + 0x18));
    if (temp == 0 || arg0->unk70_10 != 2) {
        func_80800AA8_chfirefx(arg0);
    } else {
        func_8080116C_chfirefx((Actor *)temp, arg0);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/fx/func_80800F00_chfirefx.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/fx/func_80800F7C_chfirefx.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/fx/func_8080116C_chfirefx.s")
#else
// NONMATCHING: register numbers only ($t6/$t7/$t8 in the index arithmetic)
void func_8080116C_chfirefx(Actor *arg0, Actor *arg1)
{
    ChFireFxMem *mem;
    s32 idx;
    s32 val;

    mem = actor_getAdditionalMem(arg0, 0);
    idx = mem->unk4;
    val = arg1->unk0;
    mem->unk4 = idx + 1;
    _subaddielink_entrypoint_1((s32 *)((u8 *)mem + 8 + idx * 8), val);
    func_80103110(arg0, 1);
}
#endif
