#include "common.h"

extern ActorData D_80800648_chloggo;
ActorData* chloggo_entrypoint_0()
{
    return &D_80800648_chloggo;
}
extern ActorData D_80800690_chloggo;
ActorData* chloggo_entrypoint_1()
{
    return &D_80800690_chloggo;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/loggo/func_80800018_chloggo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/loggo/func_808000AC_chloggo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/loggo/func_808001B8_chloggo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/loggo/func_80800398_chloggo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/loggo/func_80800460_chloggo.s")

extern s32 _glcutDll_entrypoint_20();
extern void actor_mark_delete(Actor*);

void func_808004F8_chloggo(Actor* arg0)
{
    if (_glcutDll_entrypoint_20()) {
        actor_mark_delete(arg0);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/loggo/func_80800528_chloggo.s")
