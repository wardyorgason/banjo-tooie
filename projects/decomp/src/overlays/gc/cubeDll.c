#include "common.h"

typedef struct {
    u8* unk0;
    u8 unk4[0x20];
    s32 unk24;
    u8 unk28[0x1C];
    u8* unk44;
} GcCubeDll;

s32 _gsmaker_entrypoint_16(void*, s32);
s32 _gsmaker_entrypoint_22(void*, s32, s32*, s32);
void _gsmaker_entrypoint_12(void*, s32*, s32);
s32 _gsmaker_entrypoint_17(void*, s32, u8*);
s32 _gsmaker_entrypoint_21(void*, s32, s32*);
void _gsmaker_entrypoint_18(void*, s32, void*, s32);
void _gsmaker_entrypoint_8(void*, void*, s32);
void _gspropsDll_entrypoint_3(void*);
void _gspropsDll_entrypoint_4(void*);
void* heap_alloc(s32);
void heap_free(void*);
s16 _gcmapDll_entrypoint_5(void);
void func_800BEC4C(s32*, s32*, s32);
void ml_getdiff_vec3i(s32*, s32*, s32*);
void func_800E9E4C(s16*, s32);
s32 map_getCurrent(void);
void func_800CD230(f32);
void func_800C6A08(s32, s32, s32);
void func_800CE2DC(void);
void func_800E9708(void);
void func_808000B8_gccubeDll(void*, s32);
void func_80800868_gccubeDll(s32, s32);
void func_808003A0_gccubeDll(void*, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/cubeDll/gccubeDll_entrypoint_0.s")
#else
// NONMATCHING: frame 0x810 vs 0x808 (count at 0x34 vs 0x2C), addu operand order
void _gspropsDll_entrypoint_0(s16*, s32*, s32*);
void _gspropsDll_entrypoint_1(s32*, s32);

void gccubeDll_entrypoint_0(GcCubeDll* arg0)
{
    s32 list[500];
    s32 count;
    s32 i;
    u8* p;

    for (i = 0; i < 500; i++) {
        list[i] = 0;
    }
    count = 0;
    p = arg0->unk0;
    while (p < arg0->unk0 + arg0->unk24 * 8) {
        _gspropsDll_entrypoint_0((s16*)p, list, &count);
        p += 8;
    }
    _gspropsDll_entrypoint_1(list, count);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/cubeDll/func_808000B8_gccubeDll.s")
#else
// NONMATCHING: frame 0x38 vs 0x40; u8 count and pointer spill slots 4-8 bytes low
void func_808000B8_gccubeDll(void* arg0, s32 arg1)
{
    u8 n;
    u8* p;
    s32 i;

    if (_gsmaker_entrypoint_17(arg0, 0xA, &n)) {
        p = heap_alloc(n * 0x14);
        _gsmaker_entrypoint_18(arg0, 0xB, p, n * 0x14);
        for (i = 0; i < n && arg1 == 0; i++) {
            _gspropsDll_entrypoint_3(p + i * 0x14);
        }
        heap_free(p);
    }
    if (_gsmaker_entrypoint_17(arg0, 8, &n)) {
        p = heap_alloc(n * 0xC);
        _gsmaker_entrypoint_18(arg0, 9, p, n * 0xC);
        for (i = 0; i < n && arg1 == 0; i++) {
            _gspropsDll_entrypoint_4(p + i * 0xC);
        }
        heap_free(p);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/cubeDll/func_80800230_gccubeDll.s")
#else
// NONMATCHING: frame 0x38 vs 0x40; pointer spills at sp+0x38/0x34 vs sp+0x34/0x30
void func_80800230_gccubeDll(s32* arg0, s32 arg1)
{
    s32 n;
    u8* p;
    u8* q;
    s32 i;

    if (_gsmaker_entrypoint_21(arg0, 0xA, &n)) {
        p = heap_alloc(n * 0x14);
        _gsmaker_entrypoint_8(arg0, p, n * 0x14);
        for (i = 0; i < n && arg1 == 0; i++) {
            _gspropsDll_entrypoint_3(p + i * 0x14);
        }
        heap_free(p);
    }
    if (_gsmaker_entrypoint_21(arg0, 8, &n)) {
        q = heap_alloc(n * 0xC);
        _gsmaker_entrypoint_8(arg0, q, n * 0xC);
        for (i = 0; i < n && arg1 == 0; i++) {
            _gspropsDll_entrypoint_4(q + i * 0xC);
        }
        heap_free(q);
    }
}
#endif

void func_808003A0_gccubeDll(void* arg0, s32 arg1)
{
    s32 v[3];

    while (_gsmaker_entrypoint_16(arg0, 1) == 0) {
        if (_gsmaker_entrypoint_22(arg0, 0, v, 3)) {
            _gsmaker_entrypoint_12(arg0, v, 3);
        } else if (_gsmaker_entrypoint_22(arg0, 2, v, 3) == 0) {
            if (_gsmaker_entrypoint_16(arg0, 3)) {
                func_808000B8_gccubeDll(arg0, arg1);
            }
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/cubeDll/gccubeDll_entrypoint_1.s")
#else
// NONMATCHING: frame 0x60 vs 0x58, s4 extra, stack slots 4-8 bytes off, index arithmetic reordered
void func_800CD23C(void);
void func_800CD3A8(void);
void func_800CD544(void);

typedef struct {
    u8* unk0;      /* 0x00 */
    s32 unk4[3];   /* 0x04 */
    s32 unk10[3];  /* 0x10 */
    u32 unk1C;     /* 0x1C */
    u32 unk20;     /* 0x20 */
    u32 unk24;     /* 0x24 */
    u32 unk28;     /* 0x28 */
    u32 unk2C;     /* 0x2C */
    u32 unk30;     /* 0x30 */
    u8 pad34[8];   /* 0x34 */
    s16 unk3C;     /* 0x3C */
    f32 unk40;     /* 0x40 */
    u8* unk44;     /* 0x44 */
} LocalGcCubeDll1;

void gccubeDll_entrypoint_1(LocalGcCubeDll1* arg0)
{
    s32 idx[3];
    s32 d[3];
    f32 f;
    s32 i;

    arg0->unk3C = _gcmapDll_entrypoint_5();
    arg0->unk40 = 1.0f / (f32)arg0->unk3C;
    func_800BEC4C((s32*)arg0->unk4, (s32*)arg0->unk10, arg0->unk3C);
    for (i = 0; i < 3; i++) {
        (&arg0->unk28)[i] = arg0->unk10[i] - arg0->unk4[i] + 1;
    }
    arg0->unk1C = arg0->unk28;
    arg0->unk20 = arg0->unk2C * arg0->unk28;
    arg0->unk24 = arg0->unk30 * arg0->unk20;
    arg0->unk0 = heap_alloc(arg0->unk24 * 8);
    arg0->unk44 = heap_alloc(arg0->unk24);
    for (idx[0] = arg0->unk4[0]; idx[0] <= arg0->unk10[0]; idx[0]++) {
        for (idx[1] = arg0->unk4[1]; idx[1] <= arg0->unk10[1]; idx[1]++) {
            for (idx[2] = arg0->unk4[2]; idx[2] <= arg0->unk10[2]; idx[2]++) {
                ml_getdiff_vec3i(d, idx, arg0->unk4);
                func_800E9E4C((s16*)(arg0->unk0 +
                                    (d[2] * arg0->unk20 + d[0] + d[1] * arg0->unk1C) * 8),
                              (s32)idx);
            }
        }
    }
    func_800E9E4C((s16*)((u8*)arg0 + 0x34), 0);
    if (map_getCurrent() == 0xD7) {
        f = 1000.0f;
    } else {
        f = 200.0f;
    }
    func_800CD230(f);
    func_800C6A08((s32)func_800CD23C, (s32)func_800CD3A8, (s32)func_800CD544);
    func_800CE2DC();
    func_800E9708();
}
#endif


#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/cubeDll/gccubeDll_entrypoint_2.s")
#else
// NONMATCHING: register allocation only (t-regs vs v0, t1 vs t8)
void func_800E9C44();
void heap_free();

void gccubeDll_entrypoint_2(GcCubeDll* arg0)
{
    u8* p = arg0->unk0;
    u8* end = arg0->unk0 + arg0->unk24 * 8;

    while (p < end) {
        func_800E9C44(p);
        end = arg0->unk0 + arg0->unk24 * 8;
        p += 8;
    }
    func_800E9C44((u8*)arg0 + 0x34);
    heap_free(arg0->unk0);
    arg0->unk0 = NULL;
    heap_free(arg0->unk44);
    arg0->unk44 = NULL;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/cubeDll/gccubeDll_entrypoint_3.s")
#else
// NONMATCHING: local stack slot offsets only (bounds at sp+0x30..0x38, v0 at sp+0x3C..0x44)
void gccubeDll_entrypoint_3(s32 arg0, void* arg1)
{
    s32 v1[3];
    s32 v0[3];
    s32 idx[3];

    _gsmaker_entrypoint_22(arg1, 1, v0, 3);
    _gsmaker_entrypoint_12(arg1, v1, 3);
    for (idx[0] = v0[0]; idx[0] <= v1[0]; idx[0]++) {
        for (idx[1] = v0[1]; idx[1] <= v1[1]; idx[1]++) {
            for (idx[2] = v0[2]; idx[2] <= v1[2]; idx[2]++) {
                func_808003A0_gccubeDll(arg1, 0);
            }
        }
    }
    _gsmaker_entrypoint_16(arg1, 0);
    func_80800868_gccubeDll(arg0, (s32)arg1);
}
#endif

void func_80800230_gccubeDll(s32*, s32);
void func_80800868_gccubeDll(s32, s32);

void gccubeDll_entrypoint_4(s32 arg0, s32 arg1)
{
    func_80800230_gccubeDll((s32*)arg1, 0);
    _gsmaker_entrypoint_16((void*)arg1, 1);
    func_80800868_gccubeDll(arg0, arg1);
}

void func_800CE308();

void func_80800868_gccubeDll(s32 arg0, s32 arg1)
{
    func_800CE308();
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/cubeDll/gccubeDll_entrypoint_5.s")
#else
// NONMATCHING: frame 0x28 vs 0x20, register allocation, blez vs blezl
void _gccollectDll_entrypoint_8(s16*);

void gccubeDll_entrypoint_5(GcCubeDll* arg0)
{
    s32 i;
    u8* base;

    base = arg0->unk0;
    for (i = 0; i < arg0->unk24; i++) {
        _gccollectDll_entrypoint_8((s16*)(base + i * 8));
        base = arg0->unk0;
    }
}
#endif

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} GcCubeEntry;

void func_800CBA20();
void func_800CB9FC();
void func_800CBA44();
void _gspropsDll_entrypoint_2(GcCubeEntry*, s32);

void gccubeDll_entrypoint_6(GcCubeDll* arg0)
{
    s32 i;

    for (i = 0; i < arg0->unk24; i++) {
        _gspropsDll_entrypoint_2(&((GcCubeEntry*)arg0->unk0)[i], 0);
    }
    func_800CBA20();
    for (i = 0; i < arg0->unk24; i++) {
        _gspropsDll_entrypoint_2(&((GcCubeEntry*)arg0->unk0)[i], 1);
    }
    func_800CB9FC();
    func_800CBA44();
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/cubeDll/gccubeDll_entrypoint_7.s")
#else
// NONMATCHING: start/end spill at sp+0x34/0x30 vs sp+0x30/0x2C
typedef struct {
    u8 pad0[0x10];
    u32 unk10_21 : 11;
    u32 pad21 : 21;
} LocalGcCubeProp;

void func_800BE52C(s16**, s16**);
Prop* func_800E9D68(s16*);
u32 func_800E9D90(s16*);

s32 gccubeDll_entrypoint_7(void)
{
    s16* start;
    s16* end;
    Prop* p;
    u32 pend;
    s32 max;

    max = 0;
    func_800BE52C(&start, &end);
    for (; start < end; start += 4) {
        p = func_800E9D68(start);
        pend = func_800E9D90(start);
        for (; (u32)p < pend; p++) {
            if (max < ((LocalGcCubeProp*)p)->unk10_21) {
                max = ((LocalGcCubeProp*)p)->unk10_21;
            }
        }
    }
    return max;
}
#endif
