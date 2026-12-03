#include "common.h"

s32 _gleeprom_entrypoint_0();
s32 _glreflight_entrypoint_0();
void flag_setValueTrue(s32);

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/dbDll/func_80800000_gldbDll.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/dbDll/func_808000E8_gldbDll.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/dbDll/gldbDll_entrypoint_0.s")

void gldbDll_entrypoint_1(void) {
    s32 i;

    for (i = 0; i < 0x20; i += 8) {
        flag_setValueTrue(((_gleeprom_entrypoint_0() & (0xFF << i)) >> i) + 0x9C4);
    }
    for (i = 0; i < 0x20; i += 8) {
        flag_setValueTrue(((_glreflight_entrypoint_0() & (0xFF << i)) >> i) + 0x9C4);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/dbDll/gldbDll_entrypoint_2.s")
