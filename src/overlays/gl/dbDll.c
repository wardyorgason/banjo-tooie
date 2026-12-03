#include "common.h"

s32 _gleeprom_entrypoint_0();
s32 _glreflight_entrypoint_0();
void flag_setValueTrue(s32);
void flag_setValue(s32, s32);
extern s32 D_80079D70[];
OSMesgQueue *func_80016928(void);
void func_80016934(s32 arg0);
void cic_send_challenge(u8 *, OSMesgQueue *);
void cic_read_response(OSMesgQueue *);
void func_8001E170(u8 *);
s32 func_800D5DB8(s32);
u8 *func_800D5A6C(s32);
void rom_dma_read(u8 *, u8 *, u32);
void *heap_alloc(s32 size);
void heap_free(void *mem);
s32 func_8001C2AC(u8 *, u8 *);
void func_808000E8_gldbDll(u8 *, s32, s32);

void func_80800000_gldbDll(u8 *arg0, s32 arg1) {
    OSMesgQueue *mq;
    u8 buf[16];
    s32 i;
    u16 t;

    mq = func_80016928();
    for (i = 0; i < 14; i += 2) {
        t = (arg1 >> i) | (arg1 << (16 - i));
        buf[i] = t;
        buf[i + 1] = t & 0xFF00;
    }
    buf[14] = 0;
    buf[15] = 2;
    for (i = 0; i < 16; i++) {
        arg0[i] = 0;
    }
    func_80016934(5);
    cic_send_challenge(buf, mq);
    osRecvMesg(mq, NULL, OS_MESG_BLOCK);
    cic_read_response(mq);
    osRecvMesg(mq, NULL, OS_MESG_BLOCK);
    func_8001E170(arg0);
    func_80016934(0);
}

void func_808000E8_gldbDll(u8 *arg0, s32 arg1, s32 arg2) {
    u8 key[16];
    s32 i;

    func_80800000_gldbDll(key, arg1);
    for (i = 0; i < arg2; i++) {
        arg0[i] = arg0[i] ^ key[i % 14];
    }
}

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

void gldbDll_entrypoint_2(void) {
    u32 e;
    u32 v;
    s32 i;

    e = _gleeprom_entrypoint_0();
    v = D_80079D70[0x1EC / 4] | _glreflight_entrypoint_0() | e;
    for (i = 0; i < 8; i++) {
        flag_setValue(i + 0x648, (v & (1 << i)) >> i);
    }
    for (i = 8; i < 16; i++) {
        flag_setValue(i + 0x658, (v & (1 << i)) >> i);
    }
    for (i = 16; i < 24; i++) {
        flag_setValue(i + 0x670, (v & (1 << i)) >> i);
    }
    for (i = 24; i < 32; i++) {
        flag_setValue(i + 0x680, (v & (1 << i)) >> i);
    }
}
