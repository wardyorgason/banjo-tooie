#include "common.h"
#include "core2/1ED8C80.h"

extern ActorData D_80800460_chlifeforcespell;
void _sumumbofx_entrypoint_9(void *, s32);
void _sumumbofx_entrypoint_8(void *, s32);
ActorData* chlifeforcespell_entrypoint_0()
{
    return &D_80800460_chlifeforcespell;
}
extern Vec3f D_808004A8_chlifeforcespell;
void _sumumbofx_entrypoint_0(void *, s32, s32, s16);
void _sumumbofx_entrypoint_2(void *);
void _sumumbofx_entrypoint_25(void *, s32, f32 *);
void _sumumbofx_entrypoint_24(void *, s32);
void _sumumbofx_entrypoint_15(void *, s32);
void _sumumbofx_entrypoint_20(void *, s32);
s16 _chmumbopad_entrypoint_0(s32);

void func_8080000C_chlifeforcespell(Actor *arg0)
{
    Vec3f sp2C;
    void *temp;

    sp2C = D_808004A8_chlifeforcespell;
    _sumumbofx_entrypoint_0(arg0, 1, 0x14, _chmumbopad_entrypoint_0(0xD));
    temp = actor_getAdditionalMem(arg0, 1);
    _sumumbofx_entrypoint_2(temp);
    _sumumbofx_entrypoint_25(temp, 0x96, sp2C.f);
    _sumumbofx_entrypoint_24(temp, 0x3F333333);
    _sumumbofx_entrypoint_15(temp, 0x40000000);
    _sumumbofx_entrypoint_20(temp, 0x40400000);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lifeforcespell/func_808000C8_chlifeforcespell.s")

void func_8080028C_chlifeforcespell(Actor *arg0, s32 arg1)
{
    _sumumbofx_entrypoint_9(actor_getAdditionalMem(arg0, 1), arg1);
    _sumumbofx_entrypoint_8(actor_getAdditionalMem(arg0, 1), arg1);
}

Actor *func_80108528(s32, f32[3], s32, Actor **);
Unk80132ED0 *chlifeforcespell_entrypoint_1(Actor **arg0, f32 *arg1, s32 arg2, f32 arg3, s32 arg4)
{
    Actor *temp_v0;

    temp_v0 = func_80108528(0x45C, arg1, 0, arg0);
    *(f32 *)&temp_v0->actorData[3] = (f32)arg2;
    temp_v0->unk6C_0 = arg4;
    *(f32 *)&temp_v0->actorData[4] = arg3;
    temp_v0->unk58 = 1.85f;
    temp_v0->unk3C = (*arg0)->unk0;
    return temp_v0->unk0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lifeforcespell/chlifeforcespell_entrypoint_2.s")
