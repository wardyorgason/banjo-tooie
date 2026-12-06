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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapDll/gcmapDll_entrypoint_1.s")
#else
// NONMATCHING: the two vpmodule zero-store tails are duplicated (extra b + sw zero) instead of merged
typedef struct {
    u8 pad0[4];
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    u8 pad20[0x10];
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3C;
    s32 unk40;
    s32 unk44;
    s32 unk48;
    u8 pad4C[0xE];
    u16 unk5A;
    u16 unk5C;
    u8 pad5E[6];
    u8 unk64;
    u8 unk65;
} GcMapObj;

void gcmapDll_entrypoint_1(GcMapObj *arg0)
{
    s32 sp34[3];
    s32 light;

    func_800C87DC(sp34);
    light = (arg0->unkC && func_800A946C() < 3) ? func_800B27BC(arg0->unkC) : 0;
    if (light) {
        _dblight_entrypoint_0(light, arg0->unk10, sp34);
        _dblight_entrypoint_1(light, arg0->unk10, func_800B27A0(arg0->unkC));
    }
    if (light) {
        arg0->unk8 = _rtlight_entrypoint_1(light, arg0->unk10, func_800B27A0(arg0->unkC));
    } else {
        arg0->unk8 = 0;
    }
    light = (arg0->unk38 && func_800A946C() < 3) ? func_800B27BC(arg0->unk38) : 0;
    if (light) {
        _dblight_entrypoint_0(light, arg0->unk3C, sp34);
        _dblight_entrypoint_1(light, arg0->unk3C, func_800B27A0(arg0->unk38));
    }
    if (light) {
        arg0->unk34 = _rtlight_entrypoint_1(light, arg0->unk3C, func_800B27A0(arg0->unk38));
    } else {
        arg0->unk34 = 0;
    }
    if (arg0->unkC && func_800A946C() < 3) {
        arg0->unk18 = func_800B2868(arg0->unkC);
        if (arg0->unk18) {
            arg0->unk1C = _vpmodule_entrypoint_0(arg0->unk18, arg0->unk10, sp34);
        } else {
            arg0->unk1C = 0;
        }
    } else {
        arg0->unk1C = 0;
    }
    if (arg0->unk38 && func_800A946C() < 3) {
        arg0->unk44 = func_800B2868(arg0->unk38);
        if (arg0->unk44) {
            arg0->unk48 = _vpmodule_entrypoint_0(arg0->unk44, arg0->unk3C, sp34);
        } else {
            arg0->unk48 = 0;
        }
    } else {
        arg0->unk48 = 0;
    }
    if (arg0->unkC && arg0->unk18 == 0 && arg0->unk8 == 0) {
        func_800B2464(arg0->unk10, sp34, arg0->unk10);
    }
    if (arg0->unk38 && arg0->unk44 == 0 && arg0->unk34 == 0) {
        func_800B2464(arg0->unk3C, sp34, arg0->unk3C);
    }
    if ((arg0->unkC && func_800A946C() < 3) ? func_800B274C(arg0->unkC) : 0) {
        arg0->unk4 = _glidmake_entrypoint_5(arg0->unk5A, 0);
    } else {
        arg0->unk4 = 0;
    }
    if (arg0->unk4) {
        _idworldmake_entrypoint_0(arg0->unk4, 1);
    }
    if ((arg0->unk38 && func_800A946C() < 3) ? func_800B274C(arg0->unk38) : 0) {
        arg0->unk30 = _glidmake_entrypoint_5(arg0->unk5C, 0);
    } else {
        arg0->unk30 = 0;
    }
    if (arg0->unk30) {
        _idworldmake_entrypoint_0(arg0->unk30, 1);
    }
    if (arg0->unk10 && arg0->unk64) {
        arg0->unk14 = func_800B2400(arg0->unk10, 1);
    } else {
        arg0->unk14 = 0;
    }
    if (arg0->unk3C && arg0->unk65) {
        arg0->unk40 = func_800B2400(arg0->unk3C, 1);
    } else {
        arg0->unk40 = 0;
    }
    if (arg0->unk4 && arg0->unk14) {
        _glid_entrypoint_6(arg0->unk4, arg0->unk14);
    }
    if (arg0->unk30 && arg0->unk40) {
        _glid_entrypoint_6(arg0->unk30, arg0->unk40);
    }
}
#endif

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

typedef struct {
    s32 unk0;
    u8 pad4[0x8];
    s32 unkC;
    s32 unk10;
    s32 unk14;
    u8 pad18[0x8];
    s32 unk20;
    u8 pad24[0x4];
    u8 unk28;
    u8 unk29;
    u8 unk2A;
    u8 unk2B;
    s32 unk2C;
    u8 pad30[0x8];
    s32 unk38;
    s32 unk3C;
    s32 unk40;
    u8 pad44[0x8];
    s32 unk4C;
    u8 pad50[0x4];
    u8 unk54;
    u8 unk55;
    u8 unk56;
    u8 unk57;
    u8 pad58[0x2];
    u16 unk5A;
    u16 unk5C;
    u8 pad5E[0x19];
    u8 unk77;
    u8 unk78[0x100];
    s32 unk178;
    s32 unk17C;
    u8 pad180[0x30];
    s32 unk1B0;
} GcMapState;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} GcMapVec4;

s32 func_800B2720(void *);
s32 func_800B284C(void *);
s32 _glzone_entrypoint_0(s32);
void _gcmapsects_entrypoint_15(s32);
void func_808005A8_gcmapDll(u8 *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapDll/gcmapDll_entrypoint_3.s")
#else
// NONMATCHING: the 15-iteration clear loop is unrolled (original is rolled), temp register numbers
void gcmapDll_entrypoint_3(GcMapState *arg0)
{
    GcMapEntry *entry;
    GcMapVec4 *p;
    s32 i;

    p = (GcMapVec4 *)&arg0->unk78[0];
    i = 0;
    do {
        i += 4;
        p++;
        p->unk4 = 0;
        p->unk8 = 0;
        p->unkC = 0;
        p->unk0 = 0;
    } while (i != 0x3C);
    func_800BF744(1, 0);
    gcmapDll_entrypoint_2((s32)arg0);
    arg0->unk78[0xF] = 0xFF;
    arg0->unk78[0xE] = 0xFF;
    arg0->unk78[0xD] = 0xFF;
    arg0->unk17C = 0;
    entry = func_80800000_gcmapDll(map_getCurrent());
    rare_memcpy((u8 *)arg0 + 0x58, entry, 0xE);
    arg0->unk55 = 0;
    arg0->unk29 = 0;
    arg0->unk40 = 0;
    arg0->unk14 = 0;
    if (arg0->unk5A != 0) {
        arg0->unkC = (s32)asset_load(arg0->unk5A);
        func_800D70D0(1);
        func_800D71F4(1);
        arg0->unk0 = func_800B2720((void *)arg0->unkC);
        arg0->unk10 = func_800B2840((void *)arg0->unkC);
        arg0->unk20 = func_800B284C((void *)arg0->unkC);
        if (arg0->unk20 != 0) {
            if (func_800EA068(0x80) != 0) {
                arg0->unk17C = _glzone_entrypoint_0(arg0->unk20);
            }
        }
    } else {
        arg0->unkC = 0;
        arg0->unk0 = 0;
        arg0->unk10 = 0;
        arg0->unk20 = 0;
    }
    arg0->unk1B0 = 0;
    if (arg0->unk5C != 0) {
        arg0->unk38 = (s32)asset_load(arg0->unk5C);
        func_800D70D0(1);
        func_800D71F4(1);
        arg0->unk2C = func_800B2720((void *)arg0->unk38);
        arg0->unk3C = func_800B2840((void *)arg0->unk38);
        arg0->unk4C = func_800B284C((void *)arg0->unk38);
    } else {
        arg0->unk38 = 0;
        arg0->unk2C = 0;
        arg0->unk3C = 0;
        arg0->unk4C = 0;
    }
    arg0->unk178 = (s32)func_800DBFF8();
    if (arg0->unkC != 0) {
        arg0->unk28 = func_800D731C(arg0->unk5A);
    } else {
        arg0->unk28 = 0;
    }
    if (arg0->unk38 != 0) {
        arg0->unk54 = func_800D731C(arg0->unk5C);
    } else {
        arg0->unk54 = 0;
    }
    if (arg0->unk0 != 0) {
        arg0->unk2A = 1;
    } else {
        arg0->unk2A = 0;
    }
    if (arg0->unk2C != 0) {
        arg0->unk56 = 1;
    } else {
        arg0->unk56 = 0;
    }
    _gcmapsects_entrypoint_15((s32)arg0);
    func_808005A8_gcmapDll((u8 *)arg0);
    arg0->unk57 = 1;
    arg0->unk2B = 1;
}
#endif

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
