#include "common.h"

typedef struct {
    u8 pad0[0x68];
    u8 *unk68;
} Mapsects;

typedef struct {
    u8 pad0[0x4C];
    u8 unk4C;
    u8 pad4D[0x58 - 0x4D];
} MapsectsSect;

u8 *func_800BF704(void);
void *heap_alloc(s32 size);

s32 func_800E4AF0(s32);
s32 func_800E4BB8(s32);
s32 func_800E3E8C(s32, f32);
s32 func_800E3D0C(f32 *, f32 *);
void func_800BF774(void);
void func_800DF830(s32);
void func_800DF440(s32);
f32 func_800DF428(f32);
void func_800DF7DC(s32);
void func_800DF818(s32);
void func_800DF4B0(s32);
void *func_800DE448(f32 *, f32 *, f32, f32 *, s32);
void _idworldmake_entrypoint_2(s32);
void _glidmake_entrypoint_4(s32);
void _idworldmake_entrypoint_0(s32, s32);
s32 _glidmake_entrypoint_5(s32, s32);
void _glid_entrypoint_5(s32, s32);
void *func_800B274C(void *);

void ml_vec3f_copy(f32 *, f32 *);
void ml_vec3f_subtract(f32 *, f32 *);
void ml_vec3f_add(f32 *, f32 *);
void ml_vec3f_sum(f32 *, f32 *, f32 *);
void ml_vec3f_apply_scale(f32 *, f32);
f32 ml_vec3f_distance(f32 *, f32 *);
extern f32 D_808029B0_gcmapsects[];
void func_808003F4_gcmapsects(void *, s32);
void func_8080035C_gcmapsects(void *, s32);

void gcmapsects_entrypoint_1(s32, s32);
void gcmapsects_entrypoint_2(s32, s32);
void gcmapsects_entrypoint_3(s16, s16);
s32 gcmapsects_entrypoint_21(u8 *, s32, s32, s32, f32);
s32 gcmapsects_entrypoint_6(u8 *, f32 *, f32 *);
s32 gcmapsects_entrypoint_20(u8 *, s32, s32, s32, s32, f32);
void gcmapsects_entrypoint_19(u8 *, s32);
s32 gcmapsects_entrypoint_7(u8 *);
void gcmapsects_entrypoint_8(u8 *);
void gcmapsects_entrypoint_10(u32);
void gcmapsects_entrypoint_11(s32, s32);
void gcmapsects_entrypoint_12(s32);
void gcmapsects_entrypoint_13(s32);
void gcmapsects_entrypoint_14(s32);
s32 gcmapsects_entrypoint_24(void *);
void func_80800C54_gcmapsects(u8 *);
void func_80801724_gcmapsects(u8 *, s32);
void func_80801554_gcmapsects(u8 *);
void func_80800A08_gcmapsects(u8 *, s32);
void func_80800B58_gcmapsects(u8 *);
void func_808005D0_gcmapsects(u8 *, s32, s32);

void func_80801640_gcmapsects(u8 *);
s32 func_80800DC8_gcmapsects(u8 *, s32, f32 *);
s32 func_80801320_gcmapsects(u8 *, s32, f32 *);
s32 func_80801174_gcmapsects(u8 *, s32);
void func_808013C0_gcmapsects(u8 *, s32);
void func_800E3980(f32 *);
void _gcmapsects_lagoontop_entrypoint_0(void);
void _gcmapsects_lagoonmid_entrypoint_0(void);
void _gcmapsects_lagoonbot_entrypoint_0(void);
void _dbtex_entrypoint_1(void *);
void func_800BFF4C(void);
void func_800BFF28(void);
void func_800BF4DC(s32, s32);
s32 func_800D6B0C(s32);
void func_800D62E4();
u32 character_getActiveIndex(void);
void func_800F4CC0(s32);
void func_800F4CEC(s32, u32);
int position_isWithinRangeOf(f32 *, f32, f32 *);
int func_800EFED0(f32 *, f32 *, f32 *);
void heap_free(void *);
void *asset_load(s32);
void *func_800B2720(u8 *);
s32 func_800B2840(void *);
s32 func_800AD894(s32, s32, s32, s32, s32, f32 *, f32);
s32 func_800AD2C8(s32, s32, s32, s32, f32 *, s32, s32, f32);
void *func_800B27FC(void *);
s32 _dbtex_entrypoint_0(void *);
s32 func_800D6CEC(s32);
s32 func_800D73CC(s32);
void func_800D5B24(void);
s32 func_800AD1AC(void *, void *, f32 *, s32, f32, s32, f32, s32, s32);
s32 func_800AC848(void *, void *, f32 *, s32, f32, s32, s32, f32, s32, s32, s32);
s32 func_800AB868(void *, void *, f32 *, s32, f32, s32, s32, s32, s32);
s32 func_800D70F8(s32, s32);
s32 func_800DB9B0(void);
s32 func_800E488C(s32);

typedef struct {
    u8 pad0[0xC];
    f32 unkC[3];
    f32 unk18[3];
    f32 unk24[3];
    f32 unk30;
    f32 unk34;
    u8 unk38[4];
    u8 unk3C[4];
    u16 unk40;
    u16 unk42;
    u8 *unk44;
    u8 *unk48;
    u32 unk4C;
    u8 pad50[8];
} MapsectsSectFull;

typedef struct {
    u8 pad0[0x4C];
    u32 unk4C_31 : 1;
    u32 unk4C_30 : 1;
    u32 unk4C_29_0 : 30;
    u8 pad50[8];
} MapsectsSectBits;

typedef struct {
    u8 pad0[0x4C];
    u8 unk4C;
    u8 pad4D[0xB];
} MapsectsSectByte;

typedef struct {
    u8 pad0[0x4C];
    u32 unk4C;
} MapsectsSectWord;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapsects/gcmapsects_entrypoint_0.s")
#else
// NONMATCHING: register numbers and instruction order only (same operations, 2 extra addu)
void gcmapsects_entrypoint_0(s16 arg0, s16 arg1, f32 *arg2, f32 *arg3, f32 *arg4, f32 arg5) {
    u8 *base;
    s32 off;

    base = func_800BF704();
    off = (((base[0x77] << 2) - base[0x77]) << 2) - base[0x77];
    off *= 8;
    ml_vec3f_copy((f32 *)(((Mapsects *)base)->unk68 + off + 0xC), arg2);
    ml_vec3f_copy((f32 *)(((Mapsects *)base)->unk68 + off + 0x18), arg3);
    ml_vec3f_copy((f32 *)(((Mapsects *)base)->unk68 + off + 0x24), arg4);
    ml_vec3f_subtract((f32 *)(((Mapsects *)base)->unk68 + off + 0xC), D_808029B0_gcmapsects);
    ml_vec3f_add((f32 *)(((Mapsects *)base)->unk68 + off + 0x18), D_808029B0_gcmapsects);
    ml_vec3f_sum((f32 *)(((Mapsects *)base)->unk68 + off + 0x24),
        (f32 *)(((Mapsects *)base)->unk68 + off + 0xC),
        (f32 *)(((Mapsects *)base)->unk68 + off + 0x18));
    ml_vec3f_apply_scale((f32 *)(((Mapsects *)base)->unk68 + off + 0x24), 0.5f);
    *(f32 *)(((Mapsects *)base)->unk68 + off + 0x30) =
        ml_vec3f_distance((f32 *)(((Mapsects *)base)->unk68 + off + 0x24),
            (f32 *)(((Mapsects *)base)->unk68 + off + 0xC));
    *(u16 *)(((Mapsects *)base)->unk68 + off + 0x40) = arg0;
    *(u16 *)(((Mapsects *)base)->unk68 + off + 0x42) = arg1;
    ((Mapsects *)base)->unk68[off + 0x38] = 0xFF;
    ((Mapsects *)base)->unk68[off + 0x39] = 0xFF;
    ((Mapsects *)base)->unk68[off + 0x3A] = 0xFF;
    ((Mapsects *)base)->unk68[off + 0x3B] = 0xFF;
    ((Mapsects *)base)->unk68[off + 0x3C] = 0xFF;
    ((Mapsects *)base)->unk68[off + 0x3D] = 0xFF;
    ((Mapsects *)base)->unk68[off + 0x3E] = 0xFF;
    ((Mapsects *)base)->unk68[off + 0x3F] = 0xFF;
    ((Mapsects *)base)->unk68[off + 0x4C] &= 0xFF7F;
    ((Mapsects *)base)->unk68[off + 0x4C] &= 0xFFBF;
    ((Mapsects *)base)->unk68[off + 0x4C] &= 0xFFDF;
    ((Mapsects *)base)->unk68[off + 0x4C] &= 0xFFEF;
    ((Mapsects *)base)->unk68[off + 0x4C] |= 0x8;
    ((Mapsects *)base)->unk68[off + 0x4C] |= 0x1;
    *(u8 **)(((Mapsects *)base)->unk68 + off + 0x44) = NULL;
    *(u8 **)(((Mapsects *)base)->unk68 + off + 0x48) = NULL;
    *(f32 *)(((Mapsects *)base)->unk68 + off + 0x34) = arg5;
    *(s32 *)(((Mapsects *)base)->unk68 + off + 0x50) = 0;
    *(s32 *)(((Mapsects *)base)->unk68 + off + 0x54) = 0;
    base[0x77] = base[0x77] + 1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapsects/func_80800250_gcmapsects.s")
#else
// NONMATCHING: register numbers, stack slots (32(sp) vs 36(sp)) and delay-slot nop only
void func_80800250_gcmapsects(u8 *arg0, s32 arg1) {
    s32 off;
    void *asset;

    off = (((arg1 << 2) - arg1) << 2) - arg1;
    off *= 8;
    if (*(u8 **)(((Mapsects *)arg0)->unk68 + off + 0x44) == NULL) {
        if (*(u16 *)(((Mapsects *)arg0)->unk68 + off + 0x40) != 0) {
            asset = asset_load(*(u16 *)(((Mapsects *)arg0)->unk68 + off + 0x40));
            if (func_800B27FC(asset) != NULL) {
                *(u8 **)(((Mapsects *)arg0)->unk68 + off + 0x44) = (u8 *)_dbtex_entrypoint_0(func_800B27FC(asset));
            }
            func_800D6CEC(*(u16 *)(((Mapsects *)arg0)->unk68 + off + 0x40));
        }
    }
    if (*(u8 **)(((Mapsects *)arg0)->unk68 + off + 0x48) == NULL) {
        if (*(u16 *)(((Mapsects *)arg0)->unk68 + off + 0x42) != 0) {
            asset = asset_load(*(u16 *)(((Mapsects *)arg0)->unk68 + off + 0x42));
            if (func_800B27FC(asset) != NULL) {
                *(u8 **)(((Mapsects *)arg0)->unk68 + off + 0x48) = (u8 *)_dbtex_entrypoint_0(func_800B27FC(asset));
            }
            func_800D6CEC(*(u16 *)(((Mapsects *)arg0)->unk68 + off + 0x42));
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapsects/func_8080035C_gcmapsects.s")
#else
// NONMATCHING: registers and offset spill slot only (28(sp) vs 24(sp))
void func_8080035C_gcmapsects(void *arg0, s32 arg1) {
    s32 off;

    off = (((arg1 << 2) - arg1) << 2) - arg1;
    off *= 8;
    if (*(u8 **)(((Mapsects *)arg0)->unk68 + off + 0x44) != NULL) {
        _dbtex_entrypoint_1(*(u8 **)(((Mapsects *)arg0)->unk68 + off + 0x44));
        *(u8 **)(((Mapsects *)arg0)->unk68 + off + 0x44) = NULL;
    }
    if (*(u8 **)(((Mapsects *)arg0)->unk68 + off + 0x48) != NULL) {
        _dbtex_entrypoint_1(*(u8 **)(((Mapsects *)arg0)->unk68 + off + 0x48));
        *(u8 **)(((Mapsects *)arg0)->unk68 + off + 0x48) = NULL;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapsects/func_808003F4_gcmapsects.s")
#else
// NONMATCHING: register numbers, instruction order and one store-forwarded byte load (0x4C) only
void func_808003F4_gcmapsects(void *arg0, s32 arg1) {
    s32 off;
    s32 i;

    off = (((arg1 << 2) - arg1) << 2) - arg1;
    off *= 8;
    ((Mapsects *)arg0)->unk68[off + 0x4C] &= 0xFFDF;
    ((Mapsects *)arg0)->unk68[off + 0x4C] &= 0xFF7F;
    if ((s32)(*(u32 *)(((Mapsects *)arg0)->unk68 + off + 0x4C) << 3) < 0) {
        func_800D70F8(*(u16 *)(((Mapsects *)arg0)->unk68 + off + 0x40), 0);
        ((Mapsects *)arg0)->unk68[off + 0x4C] &= 0xFFEF;
    }
    if (func_800D73CC(*(u16 *)(((Mapsects *)arg0)->unk68 + off + 0x40)) != 0) {
        func_800D6CEC(*(u16 *)(((Mapsects *)arg0)->unk68 + off + 0x40));
    }
    if (*(u16 *)(((Mapsects *)arg0)->unk68 + off + 0x42) != 0) {
        if (func_800D73CC(*(u16 *)(((Mapsects *)arg0)->unk68 + off + 0x42)) != 0) {
            func_800D70F8(*(u16 *)(((Mapsects *)arg0)->unk68 + off + 0x42), 0);
            func_800D6CEC(*(u16 *)(((Mapsects *)arg0)->unk68 + off + 0x42));
        }
    }
    if (func_800E4AF0(*(u16 *)(((Mapsects *)arg0)->unk68 + off + 0x40)) != 0) {
        func_800E4BB8(*(u16 *)(((Mapsects *)arg0)->unk68 + off + 0x40));
    }
    i = 0;
    do {
        if (*(s32 *)(((Mapsects *)arg0)->unk68 + off + i + 0x50) != 0) {
            _idworldmake_entrypoint_2(*(s32 *)(((Mapsects *)arg0)->unk68 + off + i + 0x50));
            _glidmake_entrypoint_4(*(s32 *)(((Mapsects *)arg0)->unk68 + off + i + 0x50));
            *(s32 *)(((Mapsects *)arg0)->unk68 + off + i + 0x50) = 0;
        }
        i += 4;
    } while (i != 8);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapsects/func_808005D0_gcmapsects.s")
#else
// NONMATCHING: register allocation, index * 0x58 kept in a register vs re-materialised with multu, loop guards (slti/bnez vs li/bne, beqzl vs beqz); same loads, stores, offsets and calls in the same order
void func_808005D0_gcmapsects(u8 *arg0, s32 arg1, s32 arg2) {
    s32 i;
    s32 off2;
    s32 j;
    s32 p;
    s32 id;
    void *x;

    if (arg2 == 0) {
        for (j = 0; j < 8; j += 4) {
            p = *(s32 *)(((Mapsects *)arg0)->unk68 + arg1 * 0x58 + j + 0x50);
            if (p != 0) {
                _idworldmake_entrypoint_2(p);
                _glidmake_entrypoint_4(*(s32 *)(((Mapsects *)arg0)->unk68 + arg1 * 0x58 + j + 0x50));
                *(s32 *)(((Mapsects *)arg0)->unk68 + arg1 * 0x58 + j + 0x50) = 0;
            }
        }
        return;
    }
    off2 = 0;
    for (i = 0; i < 2; i++) {
        id = *(u16 *)(((Mapsects *)arg0)->unk68 + arg1 * 0x58 + off2 + 0x40);
        if (id != 0 && (arg0[0x81] & (1 << i)) && *(s32 *)(((Mapsects *)arg0)->unk68 + arg1 * 0x58 + i * 4 + 0x50) == 0) {
            if (i != 0) {
                x = asset_load(id);
            } else {
                x = (void *)arg2;
            }
            if (func_800B274C(x) != 0) {
                *(s32 *)(((Mapsects *)arg0)->unk68 + arg1 * 0x58 + i * 4 + 0x50) =
                    _glidmake_entrypoint_5(id, (s32)(((Mapsects *)arg0)->unk68 + arg1 * 0x58));
            } else {
                *(s32 *)(((Mapsects *)arg0)->unk68 + arg1 * 0x58 + i * 4 + 0x50) = 0;
            }
            p = *(s32 *)(((Mapsects *)arg0)->unk68 + arg1 * 0x58 + i * 4 + 0x50);
            if (p != 0) {
                _idworldmake_entrypoint_0(p, 2);
            }
        }
        off2 += 2;
    }
    for (j = 0; j < 8; j += 4) {
        p = *(s32 *)(((Mapsects *)arg0)->unk68 + arg1 * 0x58 + j + 0x50);
        if (p == 0) {
            continue;
        }
        if (j != 0) {
            x = asset_load(*(u16 *)(((Mapsects *)arg0)->unk68 + arg1 * 0x58 + 0x42));
        } else {
            x = (void *)arg2;
        }
        _glid_entrypoint_5(p, func_800B2840(x));
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapsects/gcmapsects_entrypoint_1.s")
#else
// NONMATCHING: register allocation only (index in $v1/$a0 instead of $t7/$v1)
void gcmapsects_entrypoint_1(s32 arg0, s32 arg1) {
    u8 *temp_v1;

    temp_v1 = ((Mapsects *)func_800BF704())->unk68 + (((((s16)arg0 << 2) - (s16)arg0) << 2) - (s16)arg0) * 8;
    temp_v1[0x4C] = ((arg1 << 3) & 8) | (temp_v1[0x4C] & 0xFFF7);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapsects/gcmapsects_entrypoint_2.s")
#else
// NONMATCHING: register numbers only in the byte read-modify-write
void gcmapsects_entrypoint_2(s32 arg0, s32 arg1) {
    s16 idx;
    MapsectsSect *sect;

    idx = arg0;
    sect = (MapsectsSect *)((Mapsects *)func_800BF704())->unk68 + idx;
    sect->unk4C = (arg1 & 1) | (sect->unk4C & 0xFFFE);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapsects/gcmapsects_entrypoint_3.s")
#else
// NONMATCHING: register allocation only (counter $a0 vs $v1, ptr $v1 vs $a0)
void gcmapsects_entrypoint_3(s16 arg0, s16 arg1) {
    u8 *base;
    u8 *p;
    s32 i;

    base = func_800BF704();
    p = ((Mapsects *)base)->unk68 + (((((arg0 << 2) - arg0) << 2) - arg0) * 8);
    for (i = 0; i < 4; i++) {
        if (p[i + 0x38] == 0xFF) {
            p[i + 0x38] = arg1;
            break;
        }
    }
    p = ((Mapsects *)base)->unk68 + (((((arg1 << 2) - arg1) << 2) - arg1) * 8);
    for (i = 0; i < 4; i++) {
        if (p[i + 0x38] == 0xFF) {
            p[i + 0x38] = arg0;
            break;
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapsects/func_80800A08_gcmapsects.s")
#else
// NONMATCHING: register numbers and instruction order only (s2 init moved across blez)
void func_80800A08_gcmapsects(u8 *arg0, s32 arg1) {
    s32 i;
    s32 off;

    i = 0;
    off = 0;
    for (; i < arg0[0x77]; i++, off += 0x58) {
        if ((s32)(*(u32 *)(((Mapsects *)arg0)->unk68 + off + 0x4C) << 2) < 0 || arg1 != 0) {
            if (*(u16 *)(((Mapsects *)arg0)->unk68 + off + 0x40) != 0) {
                if (func_800D73CC(*(u16 *)(((Mapsects *)arg0)->unk68 + off + 0x40)) == 0) {
                    func_800D5B24();
                    asset_load(*(u16 *)(((Mapsects *)arg0)->unk68 + off + 0x40));
                    func_800D70F8(*(u16 *)(((Mapsects *)arg0)->unk68 + off + 0x40), 1);
                    *(u8 *)(((Mapsects *)arg0)->unk68 + off + 0x4C) |= 0x10;
                }
            }
            if (*(u16 *)(((Mapsects *)arg0)->unk68 + off + 0x42) != 0) {
                if (func_800D73CC(*(u16 *)(((Mapsects *)arg0)->unk68 + off + 0x42)) == 0) {
                    func_800D5B24();
                    asset_load(*(u16 *)(((Mapsects *)arg0)->unk68 + off + 0x42));
                    func_800D70F8(*(u16 *)(((Mapsects *)arg0)->unk68 + off + 0x42), 1);
                }
            }
        }
        func_80800250_gcmapsects(arg0, i);
    }
    if (func_800DB9B0() == 0) {
        arg0[0x78] = 1;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapsects/func_80800B58_gcmapsects.s")
#else
// NONMATCHING: temporary register numbers only (same instruction sequence)
void func_80800B58_gcmapsects(u8 *arg0) {
    s32 i;
    s32 off;

    off = 0;
    i = 0;
    for (; i < arg0[0x77]; i++, off += 0x58) {
        if ((s32)(*(u32 *)(((Mapsects *)arg0)->unk68 + off + 0x4C) << 2) < 0) {
            if (func_800D73CC(*(u16 *)(((Mapsects *)arg0)->unk68 + off + 0x40)) == 0) {
                if (func_800E488C(*(u16 *)(((Mapsects *)arg0)->unk68 + off + 0x40)) != 0) {
                    asset_load(*(u16 *)(((Mapsects *)arg0)->unk68 + off + 0x40));
                    func_800D70F8(*(u16 *)(((Mapsects *)arg0)->unk68 + off + 0x40), 1);
                    *(u8 *)(((Mapsects *)arg0)->unk68 + off + 0x4C) |= 0x10;
                } else {
                    *(u8 *)(((Mapsects *)arg0)->unk68 + off + 0x4C) &= 0xFF7F;
                    *(u8 *)(((Mapsects *)arg0)->unk68 + off + 0x4C) &= 0xFFBF;
                }
            }
        }
    }
}
#endif

void func_80800C54_gcmapsects(u8 *arg0) {
    s32 i;

    i = 0;
    while (i < arg0[0x77]) {
        func_808003F4_gcmapsects(arg0, i);
        func_8080035C_gcmapsects(arg0, i);
        i++;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapsects/gcmapsects_entrypoint_4.s")
#else
// NONMATCHING: instruction order only (i=0 move hoisted out of the blez delay slot)
s32 gcmapsects_entrypoint_4(u8 *arg0) {
    u8 *base;
    s32 i;
    s32 off;

    base = func_800BF704();
    if (base[0x77] == 0) {
        return -1;
    }
    for (i = 0, off = 0; i < base[0x77]; i++, off += 0x58) {
        if (func_800EFED0((f32 *)(((Mapsects *)base)->unk68 + off + 0xC),
                (f32 *)(((Mapsects *)base)->unk68 + off + 0x18), (f32 *)arg0) != 0) {
            return i;
        }
    }
    return -1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapsects/gcmapsects_entrypoint_5.s")
#else
// NONMATCHING: register allocation only (base kept in $a1 instead of $v1)
s32 gcmapsects_entrypoint_5(s32 arg0) {
    u8 *base;
    MapsectsSectFull *sect;

    if (arg0 == -1) {
        return 1;
    }
    base = func_800BF704();
    if (base[0x77] == 0) {
        return 1;
    }
    sect = &((MapsectsSectFull *)((Mapsects *)base)->unk68)[arg0];
    return (sect->unk4C << 1) >> 31;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapsects/func_80800DC8_gcmapsects.s")
#else
// NONMATCHING: frame size (56 vs 40), stack slots, register numbers and order only
s32 func_80800DC8_gcmapsects(u8 *arg0, s32 arg1, f32 *arg2) {
    s32 off;
    s32 i;
    s32 ret;
    u8 idx;

    off = (((arg1 << 2) - arg1) << 2) - arg1;
    off *= 8;
    ret = -1;
    if (position_isWithinRangeOf((f32 *)(((Mapsects *)arg0)->unk68 + off + 0x24),
            *(f32 *)(((Mapsects *)arg0)->unk68 + off + 0x30), arg2)) {
        if (func_800EFED0((f32 *)(((Mapsects *)arg0)->unk68 + off + 0xC),
                (f32 *)(((Mapsects *)arg0)->unk68 + off + 0x18), arg2)) {
            ((Mapsects *)arg0)->unk68[off + 0x4C] |= 0x80;
            ((Mapsects *)arg0)->unk68[off + 0x4C] |= 0x20;
            ((Mapsects *)arg0)->unk68[off + 0x4C] |= 0x40;
            if ((s32)(*(u32 *)(((Mapsects *)arg0)->unk68 + off + 0x4C) << 4) < 0) {
                arg0[0x7B] = 1;
            }
            if (*(u8 *)(((Mapsects *)arg0)->unk68 + off + 0x4C) & 1) {
                arg0[0x7E] = 1;
            }
            for (i = 0; i < 4; i++) {
                idx = *(u8 *)(((Mapsects *)arg0)->unk68 + off + 0x38 + i);
                if (idx == 0xFF) {
                    break;
                }
                ((Mapsects *)arg0)->unk68[idx * 0x58 + 0x4C] |= 0x80;
                idx = *(u8 *)(((Mapsects *)arg0)->unk68 + off + 0x38 + i);
                ((Mapsects *)arg0)->unk68[idx * 0x58 + 0x4C] |= 0x20;
            }
            ret = arg1;
        }
    }
    return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapsects/gcmapsects_entrypoint_6.s")
#else
// NONMATCHING: branch-likely vs plain branch, register numbers, frame size (56 vs 72) and order only
s32 gcmapsects_entrypoint_6(u8 *arg0, f32 *arg1, f32 *arg2) {
    s32 off;
    s32 i;
    s32 flag;
    s32 ret;
    f32 best;
    f32 f0;

    best = -1.0f;
    flag = 1;
    if (*(s16 *)(arg0 + 0x74) != -1) {
        off = (((*(s16 *)(arg0 + 0x74) << 2) - *(s16 *)(arg0 + 0x74)) << 2) - *(s16 *)(arg0 + 0x74);
        off *= 8;
        if (func_800EFED0((f32 *)(((Mapsects *)arg0)->unk68 + off + 0xC),
                (f32 *)(((Mapsects *)arg0)->unk68 + off + 0x18), arg1) != 0) {
            flag = 0;
            f0 = *(f32 *)(((Mapsects *)arg0)->unk68 + off + 0x34);
            if (f0 != -1.0f) {
                if (best < f0) {
                    best = f0;
                } else if (best == -1.0f) {
                    best = f0;
                }
            }
        }
    }
    if (flag != 0) {
        for (i = 0, off = 0; i < arg0[0x77]; i++, off += 0x58) {
            if (position_isWithinRangeOf((f32 *)(((Mapsects *)arg0)->unk68 + off + 0x24),
                    *(f32 *)(((Mapsects *)arg0)->unk68 + off + 0x30), arg1) != 0) {
                if (func_800EFED0((f32 *)(((Mapsects *)arg0)->unk68 + off + 0xC),
                        (f32 *)(((Mapsects *)arg0)->unk68 + off + 0x18), arg1) != 0) {
                    f0 = *(f32 *)(((Mapsects *)arg0)->unk68 + off + 0x34);
                    if (f0 != -1.0f) {
                        if (best < f0) {
                            best = f0;
                        } else if (best == -1.0f) {
                            best = f0;
                        }
                    }
                }
            }
        }
    }
    ret = 0;
    if (best != -1.0f) {
        ret = 1;
        if (best - 2000.0f < arg1[1] && arg1[1] < best + 2000.0f) {
            ret = 0;
        } else {
            *arg2 = best;
        }
    }
    return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapsects/func_80801174_gcmapsects.s")
#else
// NONMATCHING: frame size (56 vs 40), register numbers, instruction order and result in $v1 vs $v0 only
s32 func_80801174_gcmapsects(u8 *arg0, s32 arg1) {
    s32 off;
    s32 i;
    s32 ret;
    u8 idx;

    off = (((arg1 << 2) - arg1) << 2) - arg1;
    off *= 8;
    ret = 0;
    if (!(*(u32 *)(((Mapsects *)arg0)->unk68 + off + 0x4C) >> 31)) {
        if (func_800E3E8C((s32)(((Mapsects *)arg0)->unk68 + off + 0x24),
                *(f32 *)(((Mapsects *)arg0)->unk68 + off + 0x30))) {
            if (func_800E3D0C((f32 *)(((Mapsects *)arg0)->unk68 + off + 0xC),
                    (f32 *)(((Mapsects *)arg0)->unk68 + off + 0x18))) {
                ((Mapsects *)arg0)->unk68[off + 0x4C] |= 0x80;
                ((Mapsects *)arg0)->unk68[off + 0x4C] |= 0x20;
                if ((s32)(*(u32 *)(((Mapsects *)arg0)->unk68 + off + 0x4C) << 4) < 0) {
                    arg0[0x7B] = 1;
                }
                if (*(u8 *)(((Mapsects *)arg0)->unk68 + off + 0x4C) & 1) {
                    arg0[0x7E] = 1;
                }
                for (i = 0; i < 4; i++) {
                    idx = *(u8 *)(((Mapsects *)arg0)->unk68 + off + 0x38 + i);
                    if (idx == 0xFF) {
                        break;
                    }
                    ((Mapsects *)arg0)->unk68[idx * 0x58 + 0x4C] |= 0x80;
                    idx = *(u8 *)(((Mapsects *)arg0)->unk68 + off + 0x38 + i);
                    ((Mapsects *)arg0)->unk68[idx * 0x58 + 0x4C] |= 0x20;
                }
                ret = 1;
            }
        }
    } else {
        ret = 1;
    }
    return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapsects/func_80801320_gcmapsects.s")
#else
// NONMATCHING: register choice (offset in v1 vs a3) and where arg0 is spilled
s32 func_80801320_gcmapsects(u8 *arg0, s32 arg1, f32 *arg2) {
    if (((MapsectsSectBits *)((Mapsects *)arg0)->unk68)[arg1].unk4C_30 != 0) {
        return 1;
    }
    if (position_isWithinRangeOf(((MapsectsSectFull *)((Mapsects *)arg0)->unk68)[arg1].unk24,
            ((MapsectsSectFull *)((Mapsects *)arg0)->unk68)[arg1].unk30, arg2) != 0) {
        ((MapsectsSectByte *)((Mapsects *)arg0)->unk68)[arg1].unk4C |= 0x20;
        ((MapsectsSectByte *)((Mapsects *)arg0)->unk68)[arg1].unk4C |= 0x40;
    } else {
        return 0;
    }
    return 1;
}
#endif

void func_808013C0_gcmapsects(u8 *arg0, s32 arg1) {
    u8 idx;
    s32 i;

    if (((MapsectsSectBits *)((Mapsects *)arg0)->unk68)[arg1].unk4C_30 != 0) {
        i = 0;
        do {
            idx = ((MapsectsSectFull *)((Mapsects *)arg0)->unk68)[arg1].unk3C[i];
            if (idx == 0xFF) {
                break;
            }
            ((MapsectsSectByte *)((Mapsects *)arg0)->unk68)[idx].unk4C &= 0xFF7F;
            i++;
        } while (i != 4);
    }
}

s32 gcmapsects_entrypoint_7(u8 *arg0) {
    u8 *base;
    s32 i;
    s32 off;

    base = func_800BF704();
    i = *(s16 *)(base + 0x74);
    if (i != -1) {
        if (func_800EFED0((f32 *)(((Mapsects *)base)->unk68 + i * 0x58 + 0xC),
                (f32 *)(((Mapsects *)base)->unk68 + i * 0x58 + 0x18), (f32 *)arg0) != 0) {
            return i;
        }
    }
    i = 0;
    off = 0;
    for (; i < base[0x77]; i++, off += 0x58) {
        if (position_isWithinRangeOf((f32 *)(((Mapsects *)base)->unk68 + off + 0x24),
                *(f32 *)(((Mapsects *)base)->unk68 + off + 0x30),
                (f32 *)arg0) != 0) {
            if (func_800EFED0((f32 *)(((Mapsects *)base)->unk68 + off + 0xC),
                    (f32 *)(((Mapsects *)base)->unk68 + off + 0x18), (f32 *)arg0) != 0) {
                return i;
            }
        }
    }
    return -1;
}

void gcmapsects_entrypoint_8(u8 *arg0) {
    arg0[0x78] = 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapsects/func_80801554_gcmapsects.s")
#else
// NONMATCHING: sp38 at 60(sp) vs 56(sp) only
void func_80801554_gcmapsects(u8 *arg0) {
    f32 sp38[3];
    s32 i;
    s32 result;
    s32 r;

    activePlayer_getCoords(sp38);
    if (func_80090128() == 0) {
        return;
    }
    if (arg0[0x80] == 0) {
        result = -1;
        for (i = 0; i < arg0[0x77]; i++) {
            r = func_80800DC8_gcmapsects(arg0, i, sp38);
            if (r != -1) {
                result = r;
            }
        }
        *(s16 *)(arg0 + 0x74) = result;
        arg0[0x82] = 1;
    } else {
        for (i = 0; i < arg0[0x77]; i++) {
            func_80801320_gcmapsects(arg0, i, sp38);
        }
    }
}
#endif

void func_80801640_gcmapsects(u8 *arg0) {
    s32 i;
    f32 sp30[3];

    func_800E3980(sp30);
    if (arg0[0x80] == 0) {
        for (i = 0; i < arg0[0x77]; i++) {
            func_80800DC8_gcmapsects(arg0, i, sp30);
        }
    } else {
        for (i = 0; i < arg0[0x77]; i++) {
            func_80801174_gcmapsects(arg0, i);
            func_80801320_gcmapsects(arg0, i, sp30);
        }
        for (i = 0; i < arg0[0x77]; i++) {
            func_808013C0_gcmapsects(arg0, i);
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapsects/func_80801724_gcmapsects.s")
#else
// NONMATCHING: scheduling only (arg1 reloaded from spill, $sb$ delay slot placement)
void func_80801724_gcmapsects(u8 *arg0, s32 arg1) {
    u8 *p;

    p = arg0;
    if (p[0x7F] != 1 && p[0x7F] == 2) {
        func_800F4CC0(character_getActiveIndex());
    }
    p[0x7F] = arg1;
    if ((arg1 & 0xFF) != 1 && (arg1 & 0xFF) == 2) {
        func_800F4CEC(character_getActiveIndex(), 0x77);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapsects/gcmapsects_entrypoint_9.s")
#else
// NONMATCHING: register allocation only (arg0 $s1 vs $s0, loop offset $s0 vs $s1)
void gcmapsects_entrypoint_9(u8 *arg0) {
    s32 i;
    s32 off;

    arg0[0x7B] = arg0[0x79];
    arg0[0x7E] = arg0[0x7D];
    for (i = 0, off = 0; i < arg0[0x77]; i++, off += 0x58) {
        ((Mapsects *)arg0)->unk68[off + 0x4C] &= 0xFF7F;
        ((Mapsects *)arg0)->unk68[off + 0x4C] &= 0xFFBF;
        ((Mapsects *)arg0)->unk68[off + 0x4C] =
            ((((*(u32 *)(((Mapsects *)arg0)->unk68 + off + 0x4C) << 2) >> 31) << 2) & 4) |
                (((Mapsects *)arg0)->unk68[off + 0x4C] & 0xFFFB);
        ((Mapsects *)arg0)->unk68[off + 0x4C] =
            ((arg0[0x83] << 5) & 0x20) |
                (((Mapsects *)arg0)->unk68[off + 0x4C] & 0xFFDF);
    }
    switch (arg0[0x7F]) {
    case 1:
        if (func_800DB9B0() != 0) {
            func_80801724_gcmapsects(arg0, 2);
        }
        break;
    case 2:
        if (func_800DB9B0() == 0) {
            func_80801724_gcmapsects(arg0, 1);
        }
        break;
    }
    switch (arg0[0x7F]) {
    case 1:
        func_80801554_gcmapsects(arg0);
        func_80801640_gcmapsects(arg0);
        break;
    case 2:
        arg0[0x78] = 0;
        break;
    }
    if (*(void **)(arg0 + 0x6C) != NULL) {
        ((void (*)(u8 *)) * (void **)(arg0 + 0x6C))(arg0);
    }
    for (i = 0, off = 0; i < arg0[0x77]; i++, off += 0x58) {
        if (!((s32)(*(u32 *)(((Mapsects *)arg0)->unk68 + off + 0x4C) << 2) < 0)) {
            func_808003F4_gcmapsects(arg0, i);
        }
    }
    if (arg0[0x78] == 0) {
        func_80800A08_gcmapsects(arg0, arg0[0x83]);
    } else {
        func_80800B58_gcmapsects(arg0);
    }
    for (i = 0, off = 0; i < arg0[0x77]; i++, off += 0x58) {
        if ((s32)(*(u32 *)(((Mapsects *)arg0)->unk68 + off + 0x4C) << 2) < 0) {
            func_808005D0_gcmapsects(arg0, i,
                func_800D6B0C(*(u16 *)(((Mapsects *)arg0)->unk68 + off + 0x40)));
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapsects/gcmapsects_entrypoint_10.s")
#else
// NONMATCHING: spill slot only (sp+24 vs sp+28)
void gcmapsects_entrypoint_10(u32 arg0) {
    s32 a0;
    u8 *base;

    base = func_800BF704();
    if (arg0 != 0) {
        a0 = arg0 & 0xFF;
        base[0x76] = arg0;
        ((Mapsects *)base)->unk68 = heap_alloc(a0 * 88);
    }
}
#endif

void gcmapsects_entrypoint_11(s32 arg0, s32 arg1) {
    u8 *temp_v0;

    temp_v0 = func_800BF704();
    temp_v0[0x79] = arg0;
    temp_v0[0x7D] = arg1;
}

void gcmapsects_entrypoint_12(s32 arg0) {
    u8 *temp_v0;
    s32 sp18;

    sp18 = arg0;
    temp_v0 = func_800BF704();
    *(s32 *)(temp_v0 + 0x6C) = sp18;
}

void gcmapsects_entrypoint_13(s32 arg0) {
    u8 *temp_v0;

    temp_v0 = func_800BF704();
    temp_v0[0x80] = arg0;
}

void gcmapsects_entrypoint_14(s32 arg0) {
    u8 *temp_v0;

    temp_v0 = func_800BF704();
    temp_v0[0x81] = arg0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapsects/gcmapsects_entrypoint_15.s")
#else
// NONMATCHING: delay-slot filling (i = 0 hoisted into beqzl slot) and temp register numbers only
void gcmapsects_entrypoint_15(u8 *arg0) {
    s32 i;
    s32 off;

    *(void **)(arg0 + 0x68) = NULL;
    arg0[0x77] = 0;
    arg0[0x76] = 0;
    arg0[0x78] = 0;
    arg0[0x7C] = 0;
    arg0[0x7B] = 1;
    arg0[0x7E] = 1;
    arg0[0x7A] = 1;
    arg0[0x7F] = 3;
    *(s16 *)(arg0 + 0x74) = -1;
    arg0[0x82] = 0;
    *(s32 *)(arg0 + 0x6C) = 0;
    arg0[0x79] = 0;
    arg0[0x7D] = 0;
    arg0[0x80] = 0;
    arg0[0x81] = 0;
    *(f32 *)(arg0 + 0x70) = 0.0f;
    switch (map_getCurrent()) {
    case 0x1A7:
        _gcmapsects_lagoontop_entrypoint_0();
        arg0[0x83] = 1;
        break;
    case 0x1A8:
        _gcmapsects_lagoonmid_entrypoint_0();
        arg0[0x83] = 1;
        break;
    case 0x1A9:
        _gcmapsects_lagoonbot_entrypoint_0();
        arg0[0x83] = 1;
        break;
    }
    if (arg0[0x77] != 0) {
        func_80801724_gcmapsects(arg0, 1);
    }
    for (i = 0, off = 0; i < arg0[0x77]; i++, off += 0x58) {
        *(u8 *)(((Mapsects *)arg0)->unk68 + off + 0x4C) &= 0xFF7F;
        *(u8 *)(((Mapsects *)arg0)->unk68 + off + 0x4C) |= 0x40;
        *(u8 *)(((Mapsects *)arg0)->unk68 + off + 0x4C) =
            (*(u8 *)(((Mapsects *)arg0)->unk68 + off + 0x4C) & 0xFFFB) |
            ((((*(u32 *)(((Mapsects *)arg0)->unk68 + off + 0x4C) << 2) >> 31) << 2) & 4);
        *(u8 *)(((Mapsects *)arg0)->unk68 + off + 0x4C) =
            (*(u8 *)(((Mapsects *)arg0)->unk68 + off + 0x4C) & 0xFFDF) | ((arg0[0x83] << 5) & 0x20);
    }
    func_80800A08_gcmapsects(arg0, arg0[0x83]);
}
#endif

void gcmapsects_entrypoint_16(u8 *arg0) {
    if (arg0[0x77] != 0 || arg0[0x76] != 0) {
        func_80800C54_gcmapsects(arg0);
        heap_free(((Mapsects *)arg0)->unk68);
        ((Mapsects *)arg0)->unk68 = NULL;
        arg0[0x77] = 0;
        arg0[0x76] = 0;
        arg0[0x78] = 0;
        arg0[0x7B] = 1;
        arg0[0x7E] = 1;
        arg0[0x7C] = 0;
        arg0[0x7F] = 3;
        *(f32 *)(arg0 + 0x70) = 0.0f;
    }
}

void gcmapsects_entrypoint_17(u8 *arg0) {
    func_80801640_gcmapsects(arg0);
    if (arg0[0x7A] != arg0[0x7B]) {
        if (arg0[0x7B] != 0) {
            func_800BFF4C();
        } else {
            func_800BFF28();
        }
        arg0[0x7A] = arg0[0x7B];
    }
    func_800BF4DC(1, arg0[0x7E]);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapsects/gcmapsects_entrypoint_18.s")
#else
// NONMATCHING: loop bound hoisted out of the loop (original recomputes arg0[0x77]*0x58 each test), register numbers, beqzl vs beqz on the id==0 test, .rodata vs R_808029A0_gcmapsects; same calls in the same order
void gcmapsects_entrypoint_18(u8 *arg0, s32 arg1) {
    s32 off;
    u16 id;
    void *asset;
    s32 model;
    s32 d;
    u8 *sect;

    for (off = 0; off < arg0[0x77] * 0x58; off += 0x58) {
        sect = ((Mapsects *)arg0)->unk68 + off;
        if (!(*(u32 *)(sect + 0x4C) >> 31)) {
            continue;
        }
        id = *(u16 *)(sect + 0x40);
        if (id == 0) {
            continue;
        }
        asset = asset_load(id);
        if (asset == NULL) {
            continue;
        }
        model = func_800B2840(asset);
        func_800BF774();
        func_800DF830(1);
        d = func_800D731C(id);
        if (d != 0) {
            func_800DF7E8(d & 0xFF);
        }
        func_800DF7DC(*(s32 *)(((Mapsects *)arg0)->unk68 + off + 0x44));
        func_800DF818(model);
        func_800DF440(0);
        func_800DF428(29999.0f);
        func_800DF4B0(2);
        if (func_800DE448((f32 *)(((Mapsects *)arg0)->unk68 + off), NULL, 1.0f, NULL, (s32)asset) == NULL) {
            func_800D62E4(*(u16 *)(((Mapsects *)arg0)->unk68 + off + 0x40));
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapsects/gcmapsects_entrypoint_19.s")
#else
// NONMATCHING: frame size, register numbers, loop bound hoisted out (original recomputes it) and .rodata vs R_ label
void gcmapsects_entrypoint_19(u8 *arg0, s32 arg1) {
    s32 off;
    void *asset;
    s32 s3;

    for (off = 0; off < arg0[0x77] * 0x58; off += 0x58) {
        if (*(u32 *)(((Mapsects *)arg0)->unk68 + off + 0x4C) >> 31) {
            if (*(u16 *)(((Mapsects *)arg0)->unk68 + off + 0x42) != 0) {
                asset = asset_load(*(u16 *)(((Mapsects *)arg0)->unk68 + off + 0x42));
                if (asset != NULL) {
                    s3 = func_800B2840(asset);
                    func_800BF774();
                    func_800DF830(2);
                    func_800DF440(0);
                    func_800DF428(29999.0f);
                    func_800DF7DC(*(s32 *)(((Mapsects *)arg0)->unk68 + off + 0x48));
                    func_800DF818(s3);
                    func_800DF4B0(2);
                    if (func_800DE448((f32 *)(((Mapsects *)arg0)->unk68 + off), NULL, 1.0f, NULL, (s32)asset) == NULL) {
                        func_800D62E4(*(u16 *)(((Mapsects *)arg0)->unk68 + off + 0x42));
                    }
                }
            }
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapsects/gcmapsects_entrypoint_20.s")
#else
// NONMATCHING: branch-likely, register numbers, stack slots and order only
s32 gcmapsects_entrypoint_20(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, f32 arg5) {
    s32 i;
    s32 off;
    MapsectsSectFull *sect;
    void *asset;
    void *p;

    i = 0;
    off = 0;
    sect = (MapsectsSectFull *)((Mapsects *)arg0)->unk68;
    if (arg0[0x77] != 0) {
        do {
            if ((s32)(sect->unk4C << 1) < 0) {
                asset = asset_load(sect->unk40);
                p = func_800B2720(asset);
                return func_800AD2C8(p, (void *)func_800B2840(asset), arg1, arg2,
                    (f32 *)(((Mapsects *)arg0)->unk68 + off), arg3, arg4, arg5);
            }
            i++;
            sect++;
            off += 0x58;
        } while (i < arg0[0x77]);
    }
    return 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapsects/gcmapsects_entrypoint_21.s")
#else
// NONMATCHING: branch-likely, register numbers, stack slots and order only
s32 gcmapsects_entrypoint_21(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4) {
    s32 i;
    s32 off;
    MapsectsSectFull *sect;
    void *asset;
    void *p;

    i = 0;
    off = 0;
    sect = (MapsectsSectFull *)((Mapsects *)arg0)->unk68;
    if (arg0[0x77] != 0) {
        do {
            if ((s32)(sect->unk4C << 1) < 0) {
                asset = asset_load(sect->unk40);
                p = func_800B2720(asset);
                return func_800AD894(p, (void *)func_800B2840(asset), arg1, arg2, arg3,
                    (f32 *)(((Mapsects *)arg0)->unk68 + off), arg4);
            }
            i++;
            sect++;
            off += 0x58;
        } while (i < arg0[0x77]);
    }
    return 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapsects/gcmapsects_entrypoint_22.s")
#else
// NONMATCHING: register allocation ($s0/$s1 asset and loop offset), entry-block layout and delay slot only
s32 gcmapsects_entrypoint_22(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 i;
    s32 off;
    u32 mask;
    void *asset;
    void *p;
    void *ret;

    ret = NULL;
    if (arg0[0x77] != 0) {
        func_800BEB58(0);
        for (i = 0, off = 0; i < arg0[0x77]; i++, off += 0x58) {
            if ((s32)(*(u32 *)(((Mapsects *)arg0)->unk68 + off + 0x4C) << 1) < 0) {
                asset = asset_load(*(u16 *)(((Mapsects *)arg0)->unk68 + off + 0x40));
                if (asset != NULL) {
                    mask = arg4 & 0x1F00;
                    func_800D62E4(*(u16 *)(((Mapsects *)arg0)->unk68 + off + 0x40));
                    if (mask == 0x1F00) {
                        ret = NULL;
                    } else {
                        ret = func_800AB868(func_800B2720(asset), (void *)func_800B2840(asset),
                            (f32 *)(((Mapsects *)arg0)->unk68 + off), 0, 1.0f, arg1, arg2, arg3,
                            arg4);
                    }
                    if (ret != NULL) {
                        func_800BEB58(asset);
                        return (s32)ret;
                    }
                    if (*(u16 *)(((Mapsects *)arg0)->unk68 + off + 0x42) != 0) {
                        asset = asset_load(*(u16 *)(((Mapsects *)arg0)->unk68 + off + 0x42));
                        func_800D62E4(*(u16 *)(((Mapsects *)arg0)->unk68 + off + 0x42));
                        p = func_800B2720(asset);
                        if (p != NULL) {
                            ret = func_800AB868(p, (void *)func_800B2840(asset),
                                (f32 *)(((Mapsects *)arg0)->unk68 + off), 0, 1.0f, arg1, arg2, arg3,
                                arg4);
                        }
                    }
                }
            }
        }
    }
    return (s32)ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapsects/gcmapsects_entrypoint_23.s")
#else
// NONMATCHING: entry-block layout (beqz vs bnez+b), temporary registers and epilogue scheduling only
s32 gcmapsects_entrypoint_23(u8 *arg0, s32 arg1, s32 arg2, f32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    s32 i;
    s32 off;
    void *asset;
    void *ret;

    ret = NULL;
    if (arg0[0x77] != 0) {
        func_800BEB58(0);
        for (i = 0, off = 0; i < arg0[0x77]; i++, off += 0x58) {
            if ((s32)(*(u32 *)(((Mapsects *)arg0)->unk68 + off + 0x4C) << 1) < 0) {
                asset = asset_load(*(u16 *)(((Mapsects *)arg0)->unk68 + off + 0x40));
                if (asset != NULL) {
                    func_800D62E4(*(u16 *)(((Mapsects *)arg0)->unk68 + off + 0x40));
                    ret = func_800AC848(func_800B2720(asset), (void *)func_800B2840(asset),
                        (f32 *)(((Mapsects *)arg0)->unk68 + off), 0, 1.0f, arg1, arg2, arg3,
                        arg4, arg5, arg6);
                    if (ret != NULL) {
                        func_800BEB58(asset);
                        break;
                    }
                }
            }
        }
    }
    return (s32)ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapsects/gcmapsects_entrypoint_24.s")
#else
// NONMATCHING: result kept in $v1 instead of $v0
s32 gcmapsects_entrypoint_24(void *arg0) {
    u32 ret;

    ret = (*(u8 *)((u8 *)arg0 + 0x82) != 0);
    if (ret) {
        ret = (u32)(*(s16 *)((u8 *)arg0 + 0x74) + 1) < 1;
    }
    return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapsects/gcmapsects_entrypoint_25.s")
#else
// NONMATCHING: register allocation (off/arg0 swapped $s1/$s2), result spill slot only
s32 gcmapsects_entrypoint_25(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 off;
    void *asset;
    void *ret;

    ret = NULL;
    if (arg0[0x77] == 0) {
        return NULL;
    }
    func_800BEB58(0);
    off = (((arg1 << 2) - arg1) << 2) - arg1;
    off *= 8;
    asset = asset_load(*(u16 *)(((Mapsects *)arg0)->unk68 + off + 0x40));
    if (asset != NULL) {
        func_800D62E4(*(u16 *)(((Mapsects *)arg0)->unk68 + off + 0x40));
        if ((arg5 & 0x1F00) != 0x1F00) {
            ret = func_800AB868(func_800B2720(asset), (void *)func_800B2840(asset),
                (f32 *)(((Mapsects *)arg0)->unk68 + off), 0, 1.0f, arg2, arg3, arg4, arg5);
        }
        if (ret != NULL) {
            func_800BEB58(asset);
            return (s32)ret;
        }
        if (*(u16 *)(((Mapsects *)arg0)->unk68 + off + 0x42) != 0) {
            asset = asset_load(*(u16 *)(((Mapsects *)arg0)->unk68 + off + 0x42));
            func_800D62E4(*(u16 *)(((Mapsects *)arg0)->unk68 + off + 0x42));
            if (func_800B2720(asset) != NULL) {
                ret = func_800AB868(func_800B2720(asset), (void *)func_800B2840(asset),
                    (f32 *)(((Mapsects *)arg0)->unk68 + off), 0, 1.0f, arg2, arg3, arg4, arg5);
            }
        }
    }
    return (s32)ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapsects/gcmapsects_entrypoint_26.s")
#else
// NONMATCHING: register numbers ($t1..$t4 vs $t2..$t5) and epilogue scheduling only
s32 gcmapsects_entrypoint_26(u8 *arg0, s32 arg1, f32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 i;
    s32 off;
    void *asset;
    void *ret;

    ret = NULL;
    if (arg0[0x77] != 0) {
        func_800BEB58(0);
        for (i = 0, off = 0; i < arg0[0x77]; i++, off += 0x58) {
            if ((s32)(*(u32 *)(((Mapsects *)arg0)->unk68 + off + 0x4C) << 1) < 0) {
                asset = asset_load(*(u16 *)(((Mapsects *)arg0)->unk68 + off + 0x40));
                if (asset != NULL) {
                    func_800D62E4(*(u16 *)(((Mapsects *)arg0)->unk68 + off + 0x40));
                    ret = func_800AD1AC(func_800B2720(asset), (void *)func_800B2840(asset),
                        (f32 *)(((Mapsects *)arg0)->unk68 + off), 0, 1.0f, arg1, arg2, arg3, arg4);
                    if (ret != NULL) {
                        func_800BEB58(asset);
                        break;
                    }
                }
            }
        }
    }
    return (s32)ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapsects/gcmapsects_entrypoint_27.s")
#else
// NONMATCHING: stack frame 32 vs 40 (original has one extra 4-byte slot; all spill slots +4)
s32 gcmapsects_entrypoint_27(s32 arg0) {
    u8 *base;

    base = func_800BF704();
    if (base[0x77] == 0) {
        return 0;
    }
    if (((MapsectsSectBits *)((Mapsects *)base)->unk68)[arg0].unk4C_31 != 0) {
        if (func_800D6B0C(((MapsectsSectFull *)((Mapsects *)base)->unk68)[arg0].unk40) != 0) {
            func_800D62E4(((MapsectsSectFull *)((Mapsects *)base)->unk68)[arg0].unk40);
            return 1;
        }
    }
    return 0;
}
#endif
