#include "common.h"
#include "ca/pod.h"
#include "core2/1EC3810.h"

void func_80800000_chintrocam(Actor *self) {
    self->unk6C_0 = map_getCurrent();
    _capod_entrypoint_13(self->unk0, NULL, (s32)self->rotation[1], 0x6822);
}

void func_80800054_chintrocam(s32 arg0) 
{
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/intro/cam/func_8080005C_chintrocam.s")

s32 func_808008EC_chintrocam(s32 arg0, s32 arg1, s32 arg2) 
{
    return 0;
}
extern ActorData D_80800A20_chintrocam;
ActorData* chintrocam_entrypoint_0()
{
    return &D_80800A20_chintrocam;
}
