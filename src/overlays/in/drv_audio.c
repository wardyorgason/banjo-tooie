#include "common.h"
#include "core2/1E9A960.h"

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/in/drv_audio/func_80800000_indrv_audio.s")

extern s16 D_80801478_indrv_audio[];

void func_808000BC_indrv_audio(s32 arg0, s16 *arg1)
{
    u8 id;

    id = func_800C4350(0, 0, D_80801478_indrv_audio);
    func_800C4350(id, 0, arg1);
    func_800C3BDC(id);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/in/drv_audio/indrv_audio_entrypoint_0.s")
