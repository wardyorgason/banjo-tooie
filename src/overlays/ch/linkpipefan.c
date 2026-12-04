#include "common.h"

void func_800FFA88(Unk80132ED0*);
s32 flag_getValue(s32 index);

void func_80800000_chlinkpipefan(Actor* arg0)
{
    s32 idx;

    idx = arg0->unk74_7;
    if ((idx < 0x33) || (idx >= 0x3A)) {
        func_800FFA88(arg0->unk0);
        idx = arg0->unk74_7;
    }
    if (flag_getValue(idx + 0x15C)) {
        func_800FFA88(arg0->unk0);
    }
    *(f32*)((u8*)arg0 + 0x34) = 1.5f;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/linkpipefan/func_80800080_chlinkpipefan.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/linkpipefan/func_808003B4_chlinkpipefan.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/linkpipefan/chlinkpipefan_entrypoint_0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/linkpipefan/func_80800638_chlinkpipefan.s")

extern ActorData D_808009C8_chlinkpipefan;
ActorData* chlinkpipefan_entrypoint_1()
{
    return &D_808009C8_chlinkpipefan;
}
