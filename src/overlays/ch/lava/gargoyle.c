#include "common.h"

/* prototypes for this unit */
s32 func_800BBCB8(f32[3], f32[3], f32, s32, s32*);
void chlavagargoyle_entrypoint_1(s32, f32*);
extern s32 D_80800ED8_chlavagargoyle;

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lava/gargoyle/func_80800000_chlavagargoyle.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lava/gargoyle/func_80800054_chlavagargoyle.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lava/gargoyle/func_80800394_chlavagargoyle.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lava/gargoyle/func_8080064C_chlavagargoyle.s")

extern ActorData D_80800D7C_chlavagargoyle;
ActorData* chlavagargoyle_entrypoint_0()
{
    return &D_80800D7C_chlavagargoyle;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lava/gargoyle/func_808006EC_chlavagargoyle.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lava/gargoyle/func_8080099C_chlavagargoyle.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lava/gargoyle/func_80800A2C_chlavagargoyle.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lava/gargoyle/func_80800B8C_chlavagargoyle.s")

void chlavagargoyle_entrypoint_1(s32 arg0, f32* arg1)
{
    func_800BBCB8(arg1, 0, 1.0f, 1, &D_80800ED8_chlavagargoyle);
}

extern ActorData D_80800F20_chlavagargoyle;
ActorData* chlavagargoyle_entrypoint_2()
{
    return &D_80800F20_chlavagargoyle;
}
