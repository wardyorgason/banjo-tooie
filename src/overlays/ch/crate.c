#include "common.h"

extern ActorData D_80800410_chcrate;
ActorData* chcrate_entrypoint_0()
{
    return &D_80800410_chcrate;
}
extern ActorData D_80800458_chcrate;
ActorData* chcrate_entrypoint_1()
{
    return &D_80800458_chcrate;
}
extern ActorData D_808004A0_chcrate;
ActorData* chcrate_entrypoint_2()
{
    return &D_808004A0_chcrate;
}
extern s32 func_80800380_chcrate(Actor *);
extern s32 flag_getValue(GameFlag);
extern void actor_mark_delete(Actor *);
void func_80800024_chcrate(Actor *arg0) {
    s32 flag;

    flag = func_80800380_chcrate(arg0);
    if (flag != 0 && flag_getValue(flag) != 0) {
        actor_mark_delete(arg0);
    }
}

extern void func_800EC398(Unk80132ED0 *, f32 *);
extern f32 func_800EC708(Unk80132ED0 *);
extern void _chexploder_entrypoint_4();
extern void func_80800104_chcrate(Actor *);

s32 func_80800064_chcrate(Actor *arg0, s32 arg1, Unk80132ED0 *arg2) {
    Unk80132ED0 *sp1C;

    switch (arg1) {
    case 0x40:
        sp1C = *(Unk80132ED0 **)&arg2;
        func_800EC398(sp1C, (f32 *)arg0->actorData);
        ((f32 *)arg0->actorData)[1] += func_800EC708(sp1C);
        _chexploder_entrypoint_4(arg0, *(s32 *)sp1C + 4, 4);
        break;
    case 0x90:
        func_80800104_chcrate(arg0);
        break;
    default:
        return 0;
    }
    return 1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/crate/func_80800104_chcrate.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/crate/chcrate_entrypoint_3.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/crate/func_80800380_chcrate.s")

extern s16 D_8080053C_chcrate[];
s32 func_808003AC_chcrate(s32 arg0) {
    s32 index;

    index = arg0 - 0x32;
    if (index > 0) {
        return D_8080053C_chcrate[index];
    }
    return 0;
}
