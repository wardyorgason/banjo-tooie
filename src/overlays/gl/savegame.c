#include "common.h"

typedef struct {
    void* unk0;
    u8* unk4[4];
    s16 unk14;
    s8 unk16;
} glsavegameStruct;

extern glsavegameStruct D_80127614;

s32 _glgamedata_entrypoint_3(u8*, s32, s32*, s32*);

void func_80800000_glsavegame()
{
    heap_alloc(0x1C0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/savegame/func_80800020_glsavegame.s")

s32 func_808000CC_glsavegame(u8* arg0)
{
    s32 sp1C;
    s32 sp18;

    if (_glgamedata_entrypoint_3(arg0, 2, &sp1C, &sp18))
    {
        return arg0[sp1C] - 1;
    }
    return -1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/savegame/glsavegame_entrypoint_0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/savegame/func_808002E0_glsavegame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/savegame/func_8080036C_glsavegame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/savegame/glsavegame_entrypoint_1.s")

s32 glsavegame_entrypoint_2(s32 arg0)
{
    return D_80127614.unk4[arg0][0] != 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/savegame/glsavegame_entrypoint_3.s")

u8* glsavegame_entrypoint_4(s32 arg0)
{
    return D_80127614.unk4[arg0];
}

s32 glsavegame_entrypoint_5() 
{
    return 0x1;
}

void glsavegame_entrypoint_6(u8* arg0)
{
    *arg0 = D_80127614.unk16 + 1;
}

void func_808004B8_glsavegame(s32 arg0)
{
    D_80127614.unk16 = arg0;
}

void func_808004C4_glsavegame(void)
{
    D_80127614.unk16 = -1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/savegame/glsavegame_entrypoint_7.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/savegame/glsavegame_entrypoint_8.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/savegame/glsavegame_entrypoint_9.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/savegame/glsavegame_entrypoint_10.s")
