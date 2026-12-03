#include "common.h"
#include "core2/1EB3750.h"
#include "core2/1EB5980.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDFED0.h"
#include "core2/1EE4020.h"
#include "ch/exploder.h"
#include "ch/electricfence.h"
#include "su/baddieaudioquick.h"

extern ActorData D_80800290_charea51gate;

void func_80104004(Actor *, f32 *, f32 *);
void _chelectricfence_entrypoint_2(Actor *, f32 *, f32 *);
void func_80800228_charea51gate(Actor *);

extern s32 D_808002D8_charea51gate;

ActorData* charea51gate_entrypoint_0()
{
    return &D_80800290_charea51gate;
}

void func_8080000C_charea51gate(Actor *arg0)
{
    func_80104004(arg0, (f32 *)((u8 *)arg0 + 0x18), (f32 *)((u8 *)arg0 + 0x28));
    *(f32 *)((u8 *)arg0 + 0x30) = *(f32 *)((u8 *)arg0 + 0x20) + 40.0f;
    func_8010A800(arg0, 2);
}

void func_80800054_charea51gate(Actor *arg0)
{
    if (!arg0->unk7C_12) {
        return;
    }
    if (rand_percentChance(0.15f)) {
        _chelectricfence_entrypoint_2(arg0, (f32 *)((u8 *)arg0 + 0x18), (f32 *)((u8 *)arg0 + 0x28));
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/area51gate/func_808000A0_charea51gate.s")

void func_80800228_charea51gate(Actor *arg0)
{
    Actor *a;

    a = func_80106790(func_80101080());
    _chexploder_entrypoint_12(a, 0x3C);
    _subaddieaudioquick_entrypoint_2(arg0, (f32 *)((u8 *)arg0 + 0x4), &D_808002D8_charea51gate);
    actor_mark_delete(arg0);
    flag_setValueTrue(0xA7);
}
