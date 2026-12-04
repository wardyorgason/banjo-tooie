#include "common.h"

typedef struct {
    s16 unk0;
    u16 unk2;
    u16 unk4;
    u8 pad6[8];
} GcMapEntry;

extern GcMapEntry D_80800F10_gcmapDll[];
extern s16 D_80801BE8_gcmapDll[];

s32 map_getCurrent(void);
void *asset_load(s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapDll/func_80800000_gcmapDll.s")
#else
// NONMATCHING: same loads/branches, but IDO inverts the first test and hoists the loop's `jr ra`
GcMapEntry *func_80800000_gcmapDll(s32 arg0)
{
    GcMapEntry *entry;

    if (D_80800F10_gcmapDll[0].unk0 == 0) {
        return NULL;
    }
    entry = D_80800F10_gcmapDll;
    while (arg0 != entry->unk0) {
        if (entry[1].unk0 == 0) {
            return NULL;
        }
        entry++;
    }
    return entry;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapDll/gcmapDll_entrypoint_0.s")
#else
// NONMATCHING: IDO CSEs the table address into one register pair and hoists the `jr ra`;
// the original materialises it twice and uses beqzl
s32 gcmapDll_entrypoint_0(s32 arg0)
{
    s16 *p;
    s32 v;

    if (D_80800F10_gcmapDll[0].unk0 == 0) {
        return 0;
    }
    p = &D_80800F10_gcmapDll[0].unk0;
    v = *p;
    while (v != arg0) {
        v = p[7];
        p += 7;
        if (v == 0) {
            return 0;
        }
    }
    return 1;
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapDll/gcmapDll_entrypoint_1.s")

typedef struct {
    u8 pad0[0x10];
    s32 unk10;
    u8 pad14[0x18];
} GcMapSub;

void func_800B2198(s32, s32 *, s32 *);
void func_8080045C_gcmapDll(s32 arg0, s32 arg1, s32 *arg2, s32 *arg3)
{
    if (((GcMapSub *)arg0)[arg1].unk10 != 0) {
        func_800B2198(((GcMapSub *)arg0)[arg1].unk10, arg2, arg3);
        return;
    }
    switch (map_getCurrent()) {
    case 0x1A7:
        arg2[0] = -0x4650;
        arg2[1] = -0x1770;
        arg2[2] = -0x3E80;
        arg3[0] = 0xBB8;
        arg3[1] = 0x2EE0;
        arg3[2] = 0x3A98;
        break;
    case 0x1A8:
        arg2[0] = -0x4E20;
        arg2[1] = -0x1F40;
        arg2[2] = -0xBB8;
        arg3[0] = 0x1B58;
        arg3[1] = 0x7D0;
        arg3[2] = 0x3A98;
        break;
    case 0x1A9:
        arg2[0] = 0x3E8;
        arg2[1] = -0x2EE0;
        arg2[2] = -0x32C8;
        arg3[0] = 0x4268;
        arg3[1] = 0;
        arg3[2] = 0x2EE0;
        break;
    case 0x159:
        arg2[2] = -100;
        arg2[1] = -100;
        arg2[0] = -100;
        arg3[0] = 100;
        arg3[1] = 100;
        arg3[2] = 100;
        break;
    }
}

void ml_vec3i_copy(s32 *, s32 *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapDll/func_808005A8_gcmapDll.s")
#else
// NONMATCHING: same instructions and frame size; the two 3-word stack arrays sit 4 bytes higher
void func_808005A8_gcmapDll(u8 *arg0)
{
    s32 sp40[3];
    s32 sp34[3];
    s32 i;

    func_8080045C_gcmapDll((s32)arg0, 0, (s32 *)(arg0 + 0x180), (s32 *)(arg0 + 0x18C));
    ml_vec3i_copy((s32 *)(arg0 + 0x198), (s32 *)(arg0 + 0x180));
    ml_vec3i_copy((s32 *)(arg0 + 0x1A4), (s32 *)(arg0 + 0x18C));
    if (*(s32 *)(arg0 + 0x38) != 0) {
        func_8080045C_gcmapDll((s32)arg0, 1, sp40, sp34);
        for (i = 0; i < 3; i++) {
            if (sp40[i] < ((s32 *)(arg0 + 0x198))[i]) {
                ((s32 *)(arg0 + 0x198))[i] = sp40[i];
            }
            if (((s32 *)(arg0 + 0x198))[i + 3] < sp34[i]) {
                ((s32 *)(arg0 + 0x198))[i + 3] = sp34[i];
            }
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapDll/func_80800668_gcmapDll.s")
#else
// NONMATCHING: only prologue scheduling differs (sw s0/move s0,a1 come before sw s2)
void func_80800668_gcmapDll(s32 arg0, s16 *arg1, s32 arg2)
{
    s32 i;

    for (i = 0; i < arg2; i++, arg1 += 2) {
        func_800BF744(arg1[0], arg1[1]);
    }
}
#endif

extern s16 D_80801B98_gcmapDll[];
extern s16 D_80801BA0_gcmapDll[];
extern s16 D_80801BA8_gcmapDll[];
extern s16 D_80801BB0_gcmapDll[];
extern s16 D_80801BB8_gcmapDll[];
extern s16 D_80801BC8_gcmapDll[];
extern s16 D_80801BD8_gcmapDll[];
void func_80800668_gcmapDll(s32, s16 *, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapDll/gcmapDll_entrypoint_2.s")
#else
// NONMATCHING: only the jump table labels / .rodata offsets differ
void gcmapDll_entrypoint_2(s32 arg0)
{
    switch (map_getCurrent()) {
    case 0xA1:
    case 0xA2:
    case 0xA3:
    case 0xA4:
    case 0xA5:
    case 0xA6:
    case 0x18B:
        func_80800668_gcmapDll(arg0, D_80801B98_gcmapDll, 2);
        break;
    case 0xA7:
    case 0xAF:
    case 0x193:
        func_80800668_gcmapDll(arg0, D_80801BA0_gcmapDll, 2);
        break;
    case 0xB7:
    case 0xD9:
    case 0xEF:
    case 0x13E:
    case 0x13F:
    case 0x156:
    case 0x171:
    case 0x172:
    case 0x176:
        func_80800668_gcmapDll(arg0, D_80801BB0_gcmapDll, 2);
        break;
    case 0x134:
        func_80800668_gcmapDll(arg0, D_80801BA8_gcmapDll, 2);
        break;
    case 0x160:
        if (flag_getValue(0x360)) {
            func_80800668_gcmapDll(arg0, D_80801BC8_gcmapDll, 4);
        } else {
            func_80800668_gcmapDll(arg0, D_80801BB8_gcmapDll, 4);
        }
        break;
    case 0x18C:
        func_80800668_gcmapDll(arg0, D_80801BB8_gcmapDll, 4);
        break;
    case 0x18D:
        func_80800668_gcmapDll(arg0, D_80801BD8_gcmapDll, 4);
        break;
    case 0x194:
    case 0x195:
        func_80800668_gcmapDll(arg0, D_80801BC8_gcmapDll, 4);
        break;
    }
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapDll/gcmapDll_entrypoint_3.s")

typedef struct {
    u8 pad0[0x4];
    s32 unk4;
    s32 unk8;
    u8 padC[0x8];
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    u8 pad20[0x4];
    s32 unk24;
    u8 pad28[0x4];
} GcMapThing;

void _dbtex_entrypoint_1(s32);
void func_800B23E0(s32);
void _glidmake_entrypoint_4(s32);
void _rtlight_entrypoint_0(s32);
void _vpmodule_entrypoint_1(s32, s32);

void func_80800A94_gcmapDll(u8 *arg0, s32 arg1)
{
    GcMapThing *p;

    p = &((GcMapThing *)arg0)[arg1];
    if (p->unk24 != 0) {
        _dbtex_entrypoint_1(p->unk24);
        p->unk24 = 0;
    }
    if (p->unk14 != 0) {
        func_800B23E0(p->unk14);
    }
    if (p->unk4 != 0) {
        _glidmake_entrypoint_4(p->unk4);
    }
    if (p->unk8 != 0) {
        _rtlight_entrypoint_0(p->unk8);
        p->unk8 = 0;
    }
    if (p->unk1C != 0) {
        _vpmodule_entrypoint_1(p->unk1C, p->unk18);
        p->unk1C = 0;
    }
}

typedef struct {
    u8 pad0[0xC];
    s32 unkC;
    u8 pad10[0x28];
    s32 unk38;
    u8 pad3C[0x1E];
    u16 unk5A;
    u16 unk5C;
    u8 pad5E[0x19];
    u8 unk77;
    u8 pad78[0x100];
    s32 unk178;
    s32 unk17C;
} GcMapDllState;

void func_800D70F8(s32, s32);
s32 func_800D721C(s32, s32);
s32 func_800D6CEC(s32);
void func_800DBFD8(void *);
void _glzone_entrypoint_1(s32);
void _gcmapsects_entrypoint_16(s32);

void gcmapDll_entrypoint_4(GcMapDllState *arg0)
{
    s32 i;

    for (i = 0; i != 2; i++) {
        func_80800A94_gcmapDll((s32)arg0, i);
    }
    if (arg0->unkC != 0) {
        func_800D70F8(arg0->unk5A, 0);
        func_800D721C(arg0->unk5A, 0);
        func_800D6CEC(arg0->unk5A);
        arg0->unkC = 0;
    }
    if (arg0->unk38 != 0) {
        func_800D70F8(arg0->unk5C, 0);
        func_800D721C(arg0->unk5C, 0);
        func_800D6CEC(arg0->unk5C);
        arg0->unk38 = 0;
    }
    if (arg0->unk17C != 0) {
        _glzone_entrypoint_1(arg0->unk17C);
    }
    func_800DBFD8((void *)arg0->unk178);
    if (arg0->unk77 != 0) {
        _gcmapsects_entrypoint_16((s32)arg0);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapDll/gcmapDll_entrypoint_5.s")
#else
// NONMATCHING: only temporary register numbers differ ($t8/$t9/$t0 vs $t9/$t0)
s16 gcmapDll_entrypoint_5(void)
{
    s32 cur;
    s32 i;

    cur = map_getCurrent();
    i = 0;
    if (D_80801BE8_gcmapDll[0] != -1) {
        do {
            if (D_80801BE8_gcmapDll[i * 2] == cur) {
                break;
            }
            i++;
        } while (D_80801BE8_gcmapDll[i * 2] != -1);
    }
    return D_80801BE8_gcmapDll[i * 2 + 1];
}
#endif

void func_800D5B24(void);
void *func_800B27FC(void *);
s32 _dbtex_entrypoint_0(void *);

void gcmapDll_entrypoint_6(u8 *arg0, s32 arg1)
{
    GcMapEntry *entry;

    entry = func_80800000_gcmapDll(arg1);
    if (entry->unk2 != 0) {
        func_800D5B24();
        *(s32 *)(arg0 + 0x24) = _dbtex_entrypoint_0(func_800B27FC(asset_load(entry->unk2)));
    }
    if (entry->unk4 != 0) {
        func_800D5B24();
        *(s32 *)(arg0 + 0x50) = _dbtex_entrypoint_0(func_800B27FC(asset_load(entry->unk4)));
    }
}
