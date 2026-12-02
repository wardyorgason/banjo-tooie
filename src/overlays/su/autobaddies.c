#include "common.h"

s32 flag_getValue(s32 index);
int func_800DB9B0(void);
void _suquiz_entrypoint_27(void);
s32 _chlensflare_entrypoint_0(void);
void _chbaddiesetup_entrypoint_8();
void _chbaddiesetup_entrypoint_4(void*, s32, s32, s32, s32);

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/autobaddies/suautobaddies_entrypoint_0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/autobaddies/suautobaddies_entrypoint_1.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/autobaddies/func_80800104_suautobaddies.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/autobaddies/func_80800194_suautobaddies.s")

void func_80800258_suautobaddies(void)
{
    if (flag_getValue(0x6B6) && func_800DB9B0())
    {
        _suquiz_entrypoint_27();
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/autobaddies/func_80800298_suautobaddies.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/autobaddies/suautobaddies_entrypoint_2.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/autobaddies/func_8080036C_suautobaddies.s")

void func_808003DC_suautobaddies(void)
{
    if (_chlensflare_entrypoint_0())
    {
        _chbaddiesetup_entrypoint_4(_chbaddiesetup_entrypoint_8, 0x3FE, 0, 0, 0);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/autobaddies/suautobaddies_entrypoint_3.s")
