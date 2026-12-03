#include "common.h"
#include "core2/1ED8C80.h"
#include "core2/1EDED00.h"

extern ActorData D_80800770_chbabydino;
ActorData* chbabydino_entrypoint_0()
{
    return &D_80800770_chbabydino;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/babydino/func_8080000C_chbabydino.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/babydino/func_8080011C_chbabydino.s")

void func_8080028C_chbabydino(Actor* arg0) 
{
    _suexpression_entrypoint_8(arg0, 1);
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/babydino/func_808002AC_chbabydino.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/babydino/func_808003BC_chbabydino.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/babydino/func_80800448_chbabydino.s")

s32 func_808005A0_chbabydino(Actor* arg0, s32 arg1) {
    func_80105834(arg0);
    if (func_80105A5C(arg0)) {
        if (arg1 != 0) {
            actor_mark_delete(arg0);
        }
        return 0;
    }
    return 1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/babydino/func_808005F0_chbabydino.s")
