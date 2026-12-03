#include "common.h"

extern s32 flag_getValue(s32 index);
extern void actor_mark_delete(Actor*);
extern void func_80105A9C(Actor*, f32);
extern void func_80102FDC(Actor*, f32);

extern ActorData D_80800410_chgobiwitchy;
ActorData* chgobiwitchy_entrypoint_0()
{
    return &D_80800410_chgobiwitchy;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gobi/witchy/func_8080000C_chgobiwitchy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gobi/witchy/func_80800104_chgobiwitchy.s")

void func_808001C8_chgobiwitchy(Actor* arg0) 
{
    _suexpression_entrypoint_8(arg0, 1);
}
typedef struct {
    u8 pad[0x95];
    u8 unk95;
} ChGobiWitchyLocal;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gobi/witchy/func_808001E8_chgobiwitchy.s")
#else
// NONMATCHING: temp registers one lower (t6/t7 vs original t7/t8) for the byte OR
void func_808001E8_chgobiwitchy(Actor* arg0)
{
    if (flag_getValue(0x97)) {
        actor_mark_delete(arg0);
    } else {
        func_80105A9C(arg0, 500.0f);
        func_80102FDC(arg0, 0.25f);
        ((ChGobiWitchyLocal*)arg0)->unk95 |= 1;
    }
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gobi/witchy/func_8080024C_chgobiwitchy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gobi/witchy/func_808002DC_chgobiwitchy.s")
