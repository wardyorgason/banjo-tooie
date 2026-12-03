#include "common.h"
#include "gc/level.h"
#include "gc/cubesearch.h"
#include "core2/1EC8070.h"
#include "core2/1ECE0B0.h"
#include "core2/1EE5DF0.h"

s32 _gccubesearch_entrypoint_13(f32*, s32, f32*);
s32 func_800F7F00(s32, f32*, f32*, f32, s32, s32, f32);
void func_80800000_chclimbbase(Actor*, f32*);
s32 func_808000FC_chclimbbase(void);


#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/climbbase/func_80800000_chclimbbase.s")

s32 func_808000FC_chclimbbase(void) {
    if (_gclevel_entrypoint_4(0x80) != 0) {
        return 2;
    }
    return 1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/climbbase/func_80800128_chclimbbase.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/climbbase/func_80800200_chclimbbase.s")

extern ActorData D_808003D0_chclimbbase;
ActorData* chclimbbase_entrypoint_0()
{
    return &D_808003D0_chclimbbase;
}
extern ActorData D_80800418_chclimbbase;
ActorData* chclimbbase_entrypoint_1()
{
    return &D_80800418_chclimbbase;
}
