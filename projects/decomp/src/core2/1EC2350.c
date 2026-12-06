#include "core2/1EC2350.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    s32 unk10[0x10];
} Struct1EC2350;

extern FreeList* D_8012D680;
extern s32 D_80123500[];

f32 time_getDelta(void);
void *asset_load(s32 a0);
f32 func_800F3780(f32, s32[], s32);
Struct1EC2350 *func_800E8CB0(u8 arg0);
void func_800E8CDC(u8 arg0);
void func_800E8DE4(Struct1EC2350 *arg0, f32 arg1);
void func_800E8E3C(Struct1EC2350 *arg0);

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
    u8 pad1C[4];
    s32 unk20;
    s32 unk24;
    u8 pad28[0xB0];
} Struct1EC2350_D8;

typedef struct {
    s16 unk0;
    u8 pad2[0xC];
    s16 unkE;
    u8 pad10[2];
} Struct1EC2350_12;

typedef struct {
    u8 unk0[0x50];
    s32 unk50[79];
    u8 pad18C[4];
    s16 unk190[80];
    s16 unk230[79];
    u8 pad2CE[0xDA];
    Struct1EC2350_D8 unk3A8[79];
    s16 unk4650;
    u8 pad4652[6];
    Struct1EC2350_12 unk4658[120];
    s32 unk4EC8[2];
} Struct_8012D690;

typedef struct {
    u8 unk0[8];
    Struct1EC2350_12 unk8[1];
} Struct1EC2350_Rom;

extern Struct_8012D690 D_8012D690;
extern Struct1EC2350_D8 D_8012D960;
extern s16 D_80131CE0;
extern Struct1EC2350_12 D_80131CF6[];
extern s32 D_80123524;
extern u16 D_80132560[];
extern s32 D_80132558;
extern s32 D_8013255C;
extern s32 D_80123510;
extern u8 D_80132650[];
extern s32 D_80123514[];
extern s32 D_8012351C[];
u32 func_8001211C(void);
void *heap_alloc(s32);
void heap_free(void *);
void func_800E93CC(s32 arg0);
void func_800E94E4(void);
void func_800E95AC(u32 arg0, s32 arg1);
extern u8 unknown2_ROM_START[];
extern u8 unknown3_ROM_START[];

OSMesgQueue *func_80012EE8(void);
OSIoMesg *func_80012EF4(void);
OSMesgQueue *func_80012F60(void);
OSIoMesg *func_80012F6C(void);
void func_800E8E70(void *dst, u32 devAddr, s32 size, s32 arg3);

void func_800E8A60(void) {
}

void func_800E8A68(void) {
    f32 dt;
    s32 i;

    dt = time_getDelta();
    if (D_8012D680 != NULL) {
        for (i = 1; i < freelist_capacity(D_8012D680); i++) {
            if (freelist_is_element_alive(D_8012D680, i)) {
                func_800E8DE4(func_800E8CB0(i), dt);
            }
        }
    }
}

void func_800E8B04(void) {
    if (D_8012D680 != NULL) {
        freelist_free(D_8012D680);
        D_8012D680 = NULL;
    }
}

void func_800E8B3C()
{
    if(D_8012D680)
    {
       D_8012D680 = freelist_defrag(D_8012D680);
    }
}
u8 func_800E8B74(u32 arg0) {
    Struct1EC2350 *e;
    s32 idx;
    s32 pad[1];
    Struct1EC2350_D8 *p;

    if (D_8012D680 == NULL) {
        D_8012D680 = freelist_new(0x50, 2);
    }
    e = freelist_next(&D_8012D680, &idx);
    if (arg0) {
        e->unk0 = *(s16 *)asset_load(arg0);
    } else {
        bzero(e, 0x50);
    }
    func_800E8CDC(idx);
    return idx;
}

void func_800E8C08(u8 arg0) {
    freelist_erase(D_8012D680, arg0);
    if (freelist_used_count(D_8012D680) == 0) {
        freelist_free(D_8012D680);
        D_8012D680 = NULL;
    }
}

s32 func_800E8C58(u8 arg0) {
    Struct1EC2350 *e;
    s32 v;

    e = func_800E8CB0(arg0);
    v = e->unkC * e->unk0;
    if (v >= e->unk0) {
        v = e->unk0 - 1;
    }
    return v;
}

Struct1EC2350 *func_800E8CB0(u8 arg0) {
    return freelist_at(D_8012D680, arg0);
}

void func_800E8CDC(u8 arg0) {
    func_800E8CB0(arg0)->unk4 = 0.0f;
    func_800E8D28(arg0, 1.0f);
    func_800E8D5C(arg0, D_80123500, 2);
}

void func_800E8D28(u8 arg0, f32 arg1) {
    func_800E8CB0(arg0)->unk8 = arg1;
}

void func_800E8D5C(u8 arg0, void *arg1, s16 arg2) {
    Struct1EC2350 *e;

    e = func_800E8CB0(arg0);
    e->unk2 = arg2;
    rare_memcpy(e->unk10, arg1, arg2 * 8);
    func_800E8E3C(e);
}

void func_800E8DB0(u8 arg0, s32 arg1) {
    func_800E8CB0(arg0)->unk0 = arg1;
}

void func_800E8DE4(Struct1EC2350 *arg0, f32 arg1) {
    f32 t;

    t = arg1 / arg0->unk8;
    arg0->unk4 += t;
    arg0->unk4 -= (s32)arg0->unk4;
    func_800E8E3C(arg0);
}

void func_800E8E3C(Struct1EC2350 *arg0) {
    arg0->unkC = func_800F3780(arg0->unk4, arg0->unk10, arg0->unk2);
}

void func_800E8E70(void *dst, u32 devAddr, s32 size, s32 arg3) {
    if (arg3 == 0) {
        osWritebackDCache(dst, size);
        osPiStartDma(func_80012F6C(), OS_MESG_PRI_HIGH, OS_READ, devAddr, dst, size, func_80012F60());
        osRecvMesg(func_80012F60(), NULL, OS_MESG_BLOCK);
        osInvalDCache(dst, size);
    } else {
        osWritebackDCache(dst, size);
        osPiStartDma(func_80012EF4(), OS_MESG_PRI_HIGH, OS_READ, devAddr, dst, size, func_80012EE8());
        osRecvMesg(func_80012EE8(), NULL, OS_MESG_BLOCK);
        osInvalDCache(dst, size);
    }
}

s32 *func_800E8F68(Struct1EC2350_D8 *arg0) {
    if (arg0->unk20 != arg0->unk24) {
        return &arg0->unk20;
    }
    return NULL;
}

void func_800E8F8C(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 idx;
    s32 pad[1];
    Struct1EC2350_D8 *p;

    idx = D_80132560[arg1] + arg2;
    func_800E8E70(&D_8012D960, D_80123524 + idx * sizeof(Struct1EC2350_D8), sizeof(Struct1EC2350_D8), arg3);
    p = &D_8012D690.unk3A8[arg0];
    rare_memcpy(p, &D_8012D960, sizeof(Struct1EC2350_D8));
    p->unk18 += (s32)unknown3_ROM_START;
}

s32 func_800E9048(void) {
    return D_80131CE0;
}

s32 func_800E9054(s32 arg0) {
    return D_80131CF6[arg0].unk0;
}

void func_800E9070(Struct1EC2350_D8 *arg0, s32 arg1) {
    D_8012D690.unk0[arg0 - D_8012D690.unk3A8]++;
}

void func_800E90A4(Struct1EC2350_D8 *arg0, s32 arg1) {
    D_8012D690.unk0[arg0 - D_8012D690.unk3A8]--;
}

Struct1EC2350_D8 *func_800E90D8(s32 arg0, s32 arg1, s32 arg2) {
    s32 i;
    s32 v;
    s32 idx;

    idx = D_80132560[arg0] + arg1;
    v = D_80132650[idx * 2 + arg2];
    if (v != 0xFF) {
        D_8012D690.unk50[v] = func_8001211C();
        return &D_8012D690.unk3A8[v];
    }
    if (D_8012D690.unk4EC8[arg2] >= D_80123514[arg2] - D_8012351C[arg2]) {
        func_800E95AC(0, arg2);
        if (D_8012D690.unk4EC8[arg2] >= D_80123514[arg2] - D_8012351C[arg2]) {
            D_8012D690.unk50[D_8012351C[arg2]] = func_8001211C();
            return &D_8012D690.unk3A8[D_8012351C[arg2]];
        }
    }
    for (i = D_8012351C[arg2]; i < D_80123514[arg2]; i++) {
        if (D_8012D690.unk190[i] == -1) {
            break;
        }
    }
    func_800E8F8C(i, arg0, arg1, arg2);
    D_8012D690.unk190[i] = arg0;
    D_8012D690.unk230[i] = arg1;
    D_8012D690.unk50[i] = func_8001211C();
    D_8012D690.unk4EC8[arg2]++;
    D_80132650[idx * 2 + arg2] = i;
    return &D_8012D690.unk3A8[i];
}

void func_800E9300(s32 arg0,s32 arg1)
{
    func_800E90D8(arg0,arg1,0x1);
}

Struct1EC2350_D8 *func_800E9320(s32 arg0, s32 arg1) {
    return func_800E90D8(arg0, arg1, 0);
}

void func_800E9340(void *arg0, s32 arg1, s32 arg2) {
    s32 off;

    off = arg1 * sizeof(Struct1EC2350_12);
    func_800E8E70(arg0, (u32)unknown2_ROM_START + (off + 8), sizeof(Struct1EC2350_12), arg2);
    rare_memcpy((u8 *)&D_8012D690 + (off + 0x4658), arg0, sizeof(Struct1EC2350_12));
}

Struct1EC2350_12 *func_800E93AC(s32 arg0) {
    return &D_8012D690.unk4658[arg0];
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC2350/func_800E93CC.s")
#else
// NONMATCHING: register allocation, spill slot and frame size (24 vs 32); same call/stores/constants
void func_800E93CC(s32 arg0) {
    s32 *p;
    u8 *base;
    s32 size;

    base = unknown2_ROM_START;
    func_800E8E70(&D_80131CE0, base, 8, arg0);
    size = (D_80131CE0 * 18 + 11) & ~3;
    p = &D_80123524;
    *p = size;
    *p = (s32)base + size;
}
#endif

void func_800E9438(s32 arg0) {
    s32 i;
    s32 sum;
    Struct1EC2350_12 *buf;

    sum = 0;
    buf = heap_alloc(sizeof(Struct1EC2350_12));
    for (i = 0; i < D_8012D690.unk4650; i++) {
        func_800E9340(buf, i, arg0);
        D_80132560[i] = sum;
        sum += buf->unkE;
    }
    heap_free(buf);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC2350/func_800E94E4.s")
#else
// NONMATCHING: end pointer spelled D_8012D690+0x9E instead of symbol D_8012D72E; fill loop unrolled 4x (4 sb) vs 8x; store scheduling
void func_800E94E4(void) {
    s32 i;

    for (i = 0; i < 79; i++) {
        D_8012D690.unk0[i] = 0;
        D_8012D690.unk50[i] = 0;
        D_8012D690.unk190[i] = -1;
        D_8012D690.unk230[i] = -1;
    }
    D_80132558 = 0;
    D_8013255C = 0;
    for (i = 0; i < 0x758; i++) {
        D_80132650[i] = 0xFF;
    }
}
#endif

void func_800E9574(void) {
    func_800E94E4();
    func_800E93CC(0);
    func_800E9438(0);
    D_80123510 = 1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC2350/func_800E95AC.s")
#else
// NONMATCHING: register allocation / instruction scheduling only; same loads, stores, constants and branches
void func_800E95AC(u32 arg0, s32 arg1) {
    u32 time;
    s32 i;
    s32 limit;

    time = func_8001211C();
    limit = D_80123514[arg1];
    for (i = D_8012351C[arg1]; i < limit; i++) {
        if (D_8012D690.unk190[i] == -1) {
            continue;
        }
        if (D_8012D690.unk0[i] != 0) {
            continue;
        }
        if (arg0 >= time - D_8012D690.unk50[i]) {
            continue;
        }
        D_80132650[(D_8012D690.unk230[i] + D_80132560[D_8012D690.unk190[i]]) * 2 + arg1] = 0xFF;
        D_8012D690.unk190[i] = -1;
        D_8012D690.unk4EC8[arg1]--;
    }
}
#endif

void func_800E96B0(s32 arg0) {
    func_800E95AC(200, arg0);
}
