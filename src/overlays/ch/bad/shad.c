#include "common.h"

extern ActorData D_80800A10_chbadshad;
ActorData* chbadshad_entrypoint_0()
{
    return &D_80800A10_chbadshad;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bad/shad/func_8080000C_chbadshad.s")

extern s32 func_8001211C(void);
extern void func_8080082C_chbadshad(Actor*);
void func_80800090_chbadshad(Actor* arg0)
{
    if (arg0->unk64_17) {
        return;
    }
    if (*(s32*)((u8*)arg0 + 0x18) < func_8001211C() - 1) {
        func_8080082C_chbadshad(arg0);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bad/shad/func_808000E0_chbadshad.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bad/shad/func_8080028C_chbadshad.s")

extern Actor* func_80800664_chbadshad(Actor*, f32*, f32);
void chbadshad_entrypoint_1(Actor* arg0, f32* arg1, f32 arg2)
{
    Actor* a = func_80800664_chbadshad(arg0, arg1, arg2);
    if (a != NULL) {
        a->scale = arg2;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bad/shad/chbadshad_entrypoint_2.s")

extern void chbadshad_entrypoint_1(Actor*, f32*, f32);
extern void chbadshad_entrypoint_2(Actor*, s32, f32, f32*);
void chbadshad_entrypoint_3(Actor* arg0, f32* arg1, s32 arg2, f32 arg3, s16* arg4)
{
    s32 state;

    if (*arg4 != -1) {
        state = arg0->unk70_10;
        do {
            if (state == *arg4) {
                chbadshad_entrypoint_2(arg0, arg2, arg3, NULL);
                return;
            }
            arg4++;
        } while (*arg4 != -1);
    }
    chbadshad_entrypoint_1(arg0, arg1, arg3);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bad/shad/chbadshad_entrypoint_4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bad/shad/func_80800664_chbadshad.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bad/shad/func_8080078C_chbadshad.s")

extern Actor* func_80106790(Unk80132ED0*);
extern void actor_mark_delete(Actor*);
void func_8080082C_chbadshad(Actor* arg0)
{
    Actor* a;

    if (arg0->unk40 != NULL) {
        a = func_80106790(arg0->unk40);
        a->unk40 = NULL;
    }
    actor_mark_delete(arg0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bad/shad/func_8080086C_chbadshad.s")
