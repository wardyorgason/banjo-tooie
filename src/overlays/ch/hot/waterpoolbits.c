#include "common.h"
#include "ch/switch.h"
#include "core2/1ECBCC0.h"

extern s32 D_80800A50_chhotwaterpoolbits;

extern ActorData D_80800930_chhotwaterpoolbits;
ActorData* chhotwaterpoolbits_entrypoint_0()
{
    return &D_80800930_chhotwaterpoolbits;
}
extern ActorData D_80800978_chhotwaterpoolbits;
ActorData* chhotwaterpoolbits_entrypoint_1()
{
    return &D_80800978_chhotwaterpoolbits;
}
extern ActorData D_808009C0_chhotwaterpoolbits;
ActorData* chhotwaterpoolbits_entrypoint_2()
{
    return &D_808009C0_chhotwaterpoolbits;
}
extern ActorData D_80800A08_chhotwaterpoolbits;
ActorData* chhotwaterpoolbits_entrypoint_3()
{
    return &D_80800A08_chhotwaterpoolbits;
}
void func_80800030_chhotwaterpoolbits(Actor *arg0)
{
    s32 temp;

    temp = _chswitch_entrypoint_7(arg0, 0x167);
    _chswitch_entrypoint_8(arg0, 0x200);
    if (temp != 0) {
        _chswitch_entrypoint_9(arg0);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hot/waterpoolbits/func_80800078_chhotwaterpoolbits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hot/waterpoolbits/func_80800124_chhotwaterpoolbits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hot/waterpoolbits/func_808001A8_chhotwaterpoolbits.s")

void func_80800204_chhotwaterpoolbits(Actor *arg0)
{
    ml_vec3i_copy_dupe((s32*)((u8*)arg0 + 0x28), &D_80800A50_chhotwaterpoolbits);
    ((f32*)arg0->actorData)[1] = 0.0f;
    ((f32*)arg0->actorData)[0] = 127.0f;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hot/waterpoolbits/func_8080024C_chhotwaterpoolbits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hot/waterpoolbits/func_808003E0_chhotwaterpoolbits.s")

extern void _glid_entrypoint_0(s32, s32, void*, Unk80132ED0*);
extern void _chhotwaterpoolbits_entrypoint_4();

void func_80800528_chhotwaterpoolbits(Actor *arg0)
{
    s32 temp;

    temp = func_800BEA88(1);
    if (temp != 0) {
        _glid_entrypoint_0(temp, 0xA, _chhotwaterpoolbits_entrypoint_4, arg0->unk0);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hot/waterpoolbits/chhotwaterpoolbits_entrypoint_4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hot/waterpoolbits/func_808006BC_chhotwaterpoolbits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hot/waterpoolbits/func_80800718_chhotwaterpoolbits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hot/waterpoolbits/chhotwaterpoolbits_entrypoint_5.s")
