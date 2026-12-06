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

typedef struct {
    u8 pad0[0x1A];
    u16 unk1A_15 : 11;
    u16 unk1A_4 : 5;
} LocalUnk80132ED0;

void func_800EC398(Unk80132ED0 *, f32 *);
void _chexploder_entrypoint_4(Actor*, s16*, s32);

s32 func_808000A0_charea51gate(Actor *arg0, s32 arg1, Unk80132ED0 *arg2)
{
    Unk80132ED0 *p;
    f32 sp30[3];
    s32 sp2C;
    s32 pad;

    switch (arg1)
    {
    case 0x3E:
        sp2C = 1;
        p = *(Unk80132ED0 **)&arg2;
        func_800EC398(p, sp30);
        if (p->unk24_22 == 0)
        {
            if (!character_includedInTransformMask(((LocalUnk80132ED0 *)p)->unk1A_15, 0x8000))
            {
                func_800F79DC(((LocalUnk80132ED0 *)p)->unk1A_15, 5, arg0->unk0);
            }
            else
            {
                sp2C = func_8001210C(3) == 0;
            }
        }
        if (sp2C)
        {
            _chelectricfence_entrypoint_1(arg0, sp30);
        }
        return 1;
    case 0x40:
        _chexploder_entrypoint_4(arg0, &arg2->unk0->unk4, 2);
        return 1;
    case 0x90:
        func_80800228_charea51gate(arg0);
        return 1;
    case 0x95:
        sp2C = func_800F6438(character_getActiveIndex()) != 0 &&
               character_includedInTransformMask(character_getActiveIndex(), 0x8000) == 0;
        if (sp2C)
        {
            func_80109EF4(arg0, 1);
        }
        else
        {
            func_80109F08(arg0, 1);
        }
        break;
    default:
        return 0;
    }
    return 1;
}

void func_80800228_charea51gate(Actor *arg0)
{
    Actor *a;

    a = func_80106790(func_80101080());
    _chexploder_entrypoint_12(a, 0x3C);
    _subaddieaudioquick_entrypoint_2(arg0, (f32 *)((u8 *)arg0 + 0x4), &D_808002D8_charea51gate);
    actor_mark_delete(arg0);
    flag_setValueTrue(0xA7);
}
