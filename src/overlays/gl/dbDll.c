#include "common.h"

s32 _gleeprom_entrypoint_0();
s32 _glreflight_entrypoint_0();
void flag_setValueTrue(s32);
s32 func_800D5DB8(s32);
u8 *func_800D5A6C(s32);
void rom_dma_read(u8 *, u8 *, u32);
void *heap_alloc(s32 size);
void heap_free(void *mem);
s32 func_8001C2AC(u8 *, u8 *);
void func_808000E8_gldbDll(u8 *, s32, s32);

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/dbDll/func_80800000_gldbDll.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/dbDll/func_808000E8_gldbDll.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/dbDll/gldbDll_entrypoint_0.s")
#else
// NONMATCHING: scheduling of move s0,v0 / move a2,v0 around the first beqz
void *gldbDll_entrypoint_0(s32 arg0, s32 *arg1) {
    s32 v;
    s32 alloc_size;
    s32 *buf;

    alloc_size = v = func_800D5DB8(arg0);
    if (v & 1) {
        alloc_size = v + 1;
    }
    buf = heap_alloc(alloc_size);
    rom_dma_read((u8 *)buf, func_800D5A6C(arg0), alloc_size);
    func_808000E8_gldbDll((u8 *)buf, arg0 - 0x955, v);
    v = *buf;
    v = (v >> 16) << 4;
    *arg1 = v;
    v = (s32)heap_alloc(v);
    func_8001C2AC((u8 *)buf, (u8 *)v);
    heap_free(buf);
    return (void *)v;
}
#endif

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
