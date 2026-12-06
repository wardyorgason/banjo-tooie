#include "common.h"
#include "core2/1ED8C80.h"
#include "core2/1E691A0.h"
void func_801042D8(s16 *);
#include "core2/1EB3750.h"
#include "ca/pod.h"
#include "su/splinet.h"
#include "su/baddiedialog.h"
#include "gc/goto.h"
#include "gl/cutDll.h"
#include "core2/1EB5980.h"
#include "core2/1EC3810.h"
#include "core2/1EC8070.h"

/* prototypes for the ds5 unit */
void func_8010A800(Actor*, s32);
AnimCtrl* func_80104200(s16);
s32 func_800A5800(s32);
u8 func_800D731C(u16);
void func_800DBE60(u8, s32, s32);
void _cadbfunc_entrypoint_16(s32*);
s32 func_800B53A4(s32);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
void func_800BA3FC(s32, AssetId);
void func_800BA22C(s32, s32);
void func_80108B04(Actor*, u32);
s32 func_80800080_chflysaucer(Actor*, s32*);
s32 func_80800DAC_chflysaucer(Actor*, f32*, f32*, f32);
void func_808009DC_chflysaucer(Actor*, s32);
void func_808012A4_chflysaucer(Actor*, s32);
void func_808021C0_chflysaucer(Actor*, void*, s32);
void func_808039B8_chflysaucer(Unk80132ED0*, f32*, f32*, s32*, s32, f32);
extern s32 D_808046C4_chflysaucer[];
extern s32 D_808046B0_chflysaucer[];
extern s32 D_808046DC_chflysaucer[];

/* prototypes for the op3 unit */
s32 func_80800E48_chflysaucer(Actor *);
void func_800FC6B0(u32);
extern u8 D_808042D4_chflysaucer[];
extern u8 D_80804324_chflysaucer[];
extern u8 D_808043BC_chflysaucer[];
extern u8 D_80804474_chflysaucer[];
extern u8 D_80804514_chflysaucer[];

/* prototypes for the dl1 unit */
void func_80800388_chflysaucer(Actor *, s32, s32);
void func_80800424_chflysaucer(Actor *, s32, s32, Unk80132ED0 *);
s32 func_80800DAC_chflysaucer(Actor *, f32 *, f32 *, f32);
void func_808017D0_chflysaucer(Actor *);
void func_80802044_chflysaucer(Actor *);
void func_80802114_chflysaucer(Actor *, f32);
f32 func_80803224_chflysaucer(Actor *);
s32 func_80803844_chflysaucer(void);
void func_80803B60_chflysaucer(Actor *);
void func_80803C3C_chflysaucer(Actor *);
s32 func_800AE630(s32, void *, s32, void *);
void _suspline_entrypoint_3(void *, s32, f32 *);
f32 _suspline_entrypoint_6(void *);
void _suspline_entrypoint_8(void *, f32);
void _suspline_entrypoint_15(void *, f32);
void _suspline_entrypoint_17(void *);
void _suspline_entrypoint_14(void *);
void _suspline_entrypoint_16(void *);
s32 _suspline_entrypoint_1(void *);
void _suspline_entrypoint_5(void *, f32 *);
extern f32 D_80804274_chflysaucer[];
extern s16 D_80804624_chflysaucer[];
extern s16 D_80804634_chflysaucer[];
s32 _suspline_entrypoint_2(void *, f32);
f32 rand_f(void);
s32 func_800D395C(Actor *);
s16 func_800D211C(s32);
s32 collectable_isSpawned(s32, CollectableId);
void _subaddiefade_entrypoint_6(Actor *, s32);
s32 _subaddiefade_entrypoint_0(Actor *);
void _chscorepoints_entrypoint_2(s32, s32, f32 *, s32);
extern s16 D_80804704_chflysaucer[];
Actor *func_80108474(u32, f32 *, s32);
void func_800EF6A8(f32 *, f32 *, f32, f32, f32);
void func_8080105C_chflysaucer(Actor *, s32, s32);
s32 func_80800FF0_chflysaucer(Actor *);
void func_80800514_chflysaucer(Actor *);
void func_80800F98_chflysaucer(Actor *);
void func_808005FC_chflysaucer(Actor *);
void func_80801130_chflysaucer(Actor *);
u8 func_80800000_chflysaucer(Actor *);
void func_800FE850();

/* prototypes for the ds4 unit */
void func_800E41CC(f32 *);
void func_800E3BAC(f32 *);
void func_800E3C30(f32 *);
void func_800E3CE8(void);
void func_800E44FC(s32);
void func_800E4208(void);
void func_80101970(Actor *);
void func_800DF47C(s32 (*)(Actor *), Actor *);
s32 func_801015D0(Actor *);
s32 func_8008C27C(void *);
void func_808031C8_chflysaucer(Actor *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/flysaucer/func_80800000_chflysaucer.s")
#else
// NONMATCHING: andi/register scheduling around the store differs
u8 func_80800000_chflysaucer(Actor *arg0)
{
    u8 *mem = actor_getAdditionalMem(arg0, 0);

    return mem[0x26] = flag_getMultipleValue(0xA34, 3);
}
#endif

void func_8080003C_chflysaucer(Actor *arg0, s32 arg1)
{
    u8 *mem = actor_getAdditionalMem(arg0, 0);

    flag_setMultipleValue(0xA34, arg1, 3);
    mem[0x26] = arg1;
}

s32 func_80800080_chflysaucer(Actor *arg0, s32 *arg1)
{
    u8 *mem = actor_getAdditionalMem(arg0, 0);
    switch (mem[0x26]) {
    case 1:
        *arg1 = (s32)D_808042D4_chflysaucer;
        return 10;
    case 2:
        *arg1 = (s32)D_80804324_chflysaucer;
        return 0x13;
    case 3:
        *arg1 = (s32)D_808043BC_chflysaucer;
        return 0x17;
    case 4:
        *arg1 = (s32)D_80804474_chflysaucer;
        return 0x14;
    case 5:
        *arg1 = (s32)D_80804514_chflysaucer;
        return 0x12;
    }
    return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/flysaucer/func_8080013C_chflysaucer.s")
#else
// NONMATCHING: the address and shift temps are swapped (t7/t8)
void func_8080013C_chflysaucer(Actor *arg0, s32 arg1)
{
    u8 *mem;
    u8 *p;
    s32 n;
    s16 idx;

    mem = actor_getAdditionalMem(arg0, 0);
    p = NULL;
    n = func_80800080_chflysaucer(arg0, (s32 *)&p);
    if (n != 0) {
        idx = *(s16 *)(mem + 0x2A);
        if (idx < n) {
            if (*(u16 *)(p + (idx << 3)) < arg1) {
                func_80108B04(arg0, arg1);
            }
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/flysaucer/func_808001B4_chflysaucer.s")
#else
// NONMATCHING: frame 0x58 vs 0x50, base pointer slot sp+0x50 vs sp+0x48, s-register assignment
typedef struct {
    u16 unk0;
    s16 unk2;
    f32 unk4;
} ChFlySaucerSpawn;
extern ChFlySaucerSpawn D_80804294_chflysaucer[];
void func_800C4140(u32, f32 *, u32);
void func_80803AF0_chflysaucer(Actor *, s32, s32, f32);

void func_808001B4_chflysaucer(Actor *arg0, s32 arg1)
{
    u8 *mem;
    ChFlySaucerSpawn *base;
    ChFlySaucerSpawn *p;
    ChFlySaucerSpawn *t;
    s32 n;
    s32 idx;
    u8 flags;

    mem = actor_getAdditionalMem(arg0, 0);
    base = NULL;
    n = func_80800080_chflysaucer(arg0, (s32 *)&base);
    idx = *(s16 *)(mem + 0x2A);
    if (idx < n) {
        p = &base[idx];
        if (p->unk0 < arg1) {
            do {
                flags = *(u8 *)((u8 *)&p->unk2 + 1);
                if (flags & 1) {
                    t = &D_80804294_chflysaucer[*(u8 *)((u8 *)&p->unk2)];
                    func_800C4140((((u32)(t->unk4 * 1023.0f)) << 21) +
                                  ((t->unk0 & 0x7FF) + (((t->unk2 >> 5) & 0x3FF) << 11)),
                                  arg0->position, 0x09C404E2);
                } else {
                    func_80803AF0_chflysaucer(arg0, *(u8 *)((u8 *)&p->unk2), flags, p->unk4);
                }
                idx++;
                *(s16 *)(mem + 0x2A) = idx;
                p = &base[idx];
            } while (idx < n && p->unk0 < arg1);
        }
    }
}
#endif

void func_80800388_chflysaucer(Actor *arg0, s32 arg1, s32 arg2)
{
    u8 *mem = actor_getAdditionalMem(arg0, 0);

    switch (mem[0x28]) {
        case 0:
            _capod_entrypoint_2(arg0->unk0, 5, 0);
            /* fallthrough */
        case 2:
            _capod_entrypoint_8(1);
            mem[0x28] = 1;
            _gcdialogcamera_entrypoint_6(arg0->unk0);
            _gcdialogcamera_entrypoint_8();
            /* fallthrough */
        case 1:
            _capod_entrypoint_7(arg1, arg2);
            break;
    }
}

void func_80800424_chflysaucer(Actor *arg0, s32 arg1, s32 arg2, Unk80132ED0 *arg3)
{
    u8 *mem = actor_getAdditionalMem(arg0, 0);

    switch (mem[0x28]) {
        case 0:
            _capod_entrypoint_2(arg0->unk0, 5, arg2);
            /* fallthrough */
        case 1:
            mem[0x28] = 2;
            /* fallthrough */
        case 2:
            _capod_entrypoint_6(arg3, arg1, arg2);
            break;
    }
}

void func_808004B0_chflysaucer(Actor *arg0)
{
    u8 *mem = actor_getAdditionalMem(arg0, 0);

    if (mem[0x28] != 0) {
        _capod_entrypoint_3(0);
        mem[0x28] = 0;
    }
}

typedef struct {
    u8 pad[0x434];
    s16 unk434;
} Unk80127194_chflysaucer;
extern Unk80127194_chflysaucer D_80127194;
void func_80801568_chflysaucer(Actor *, s32);
extern s16 D_808045E8_chflysaucer[];
void func_808004F0_chflysaucer(Actor *arg0)
{
    D_80127194.unk434 = 0;
    func_808017D0_chflysaucer(arg0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/flysaucer/func_80800514_chflysaucer.s")
#else
// NONMATCHING: temp register numbers shifted by one; jump-table label
void func_80800514_chflysaucer(Actor *arg0)
{
    u8 *mem = actor_getAdditionalMem(arg0, 0);

    *(u8 *)((u8 *)arg0 + 0x65) |= 8;
    func_800FE850();
    switch (mem[0x26]) {
    case 1:
        _gcgoto_entrypoint_1(0x124, 8);
        break;
    case 2:
        _gcgoto_entrypoint_1(0x13C, 1);
        break;
    case 3:
        _gcgoto_entrypoint_1(0x124, 8);
        break;
    case 4:
        _gcgoto_entrypoint_1(0x13B, 1);
        break;
    case 5:
        _gcgoto_entrypoint_1(0x124, 1);
        break;
    case 6:
        _gcgoto_entrypoint_1(0xD6, 8);
        *(u8 *)((u8 *)arg0 + 0x65) &= ~8;
        break;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/flysaucer/func_808005FC_chflysaucer.s")
#else
// NONMATCHING: jump-table label (.rodata vs jtbl_) only
void func_808005FC_chflysaucer(Actor *arg0)
{
    extern s32 func_800D395C();
    u8 *mem = actor_getAdditionalMem(arg0, 0);

    switch (mem[0x26]) {
    case 0:
        func_808012A4_chflysaucer(arg0, 1);
        func_808009DC_chflysaucer(arg0, 3);
        func_8080003C_chflysaucer(arg0, 1);
        if (!func_800D395C()) {
            func_80800514_chflysaucer(arg0);
        }
        break;
    case 1:
        func_8080003C_chflysaucer(arg0, 2);
        func_80800514_chflysaucer(arg0);
        break;
    case 2:
        func_8080003C_chflysaucer(arg0, 3);
        func_80800514_chflysaucer(arg0);
        break;
    case 3:
        func_8080003C_chflysaucer(arg0, 4);
        func_80800514_chflysaucer(arg0);
        break;
    case 4:
        func_8080003C_chflysaucer(arg0, 5);
        func_80800514_chflysaucer(arg0);
        break;
    case 5:
        func_8080003C_chflysaucer(arg0, 6);
        func_80800514_chflysaucer(arg0);
        break;
    case 6:
        func_8080003C_chflysaucer(arg0, 0);
        break;
    }
}
#endif

extern s16 D_808045DA_chflysaucer[];
s32 func_80800728_chflysaucer(Actor *arg0)
{
    u8 *mem = actor_getAdditionalMem(arg0, 0);

    return D_808045DA_chflysaucer[mem[0x26]];
}

s32 func_80800758_chflysaucer(s16 arg0)
{
    s32 count = 0;

    while (arg0 != -1) {
        func_800A5800(arg0);
        _cadbfunc_entrypoint_16((s32 *)&arg0);
        count++;
    }
    return count;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/flysaucer/func_808007C4_chflysaucer.s")
#else
// NONMATCHING: frame 0x80 vs 0x70, extra sll/sra pair on loop counters, pointer arrays in registers
void _suspline_entrypoint_20(Actor *, s32, s32, s32, s32, s32);
f32 *_suspline_entrypoint_10(void *, s16);
s32 _suspline_entrypoint_11(void *, s16);
void _suspline_entrypoint_0(void *, s16, s32);
void _cadbfunc_entrypoint_0(s32 *);
void _cadbfunc_entrypoint_10(s32 *);
void _cadbfunc_entrypoint_12(s32 *);
void _cadbfunc_entrypoint_14(s32 *);
void func_800F0EF0(s32, f32 *);

void func_808007C4_chflysaucer(Actor *arg0, s16 arg1)
{
    u8 *mem;
    void *spline;
    f32 *p[2];
    s32 *q[3];
    s32 sp44;
    s32 n;
    s16 i;
    s16 j;
    s16 k;
    s32 flag;

    mem = actor_getAdditionalMem(arg0, 0);
    n = func_80800758_chflysaucer(arg1);
    if (*(u8 *)(mem + 0x26) == 1) {
        flag = 1;
    } else {
        flag = 0;
    }
    _suspline_entrypoint_20(arg0, n, 2, 3, 0, 0);
    spline = actor_getAdditionalMem(arg0, 1);
    i = 0;
    do {
        p[i] = _suspline_entrypoint_10(spline, i);
        i++;
    } while (i < 2);
    j = 0;
    do {
        q[j] = (s32 *)_suspline_entrypoint_11(spline, j);
        j++;
    } while (j < 3);
    k = 0;
    while (arg1 != -1) {
        func_800A5800(arg1);
        if (k == 0 && flag) {
            ml_vec3f_copy(p[0], arg0->position);
            p[0][1] += 175.0f;
        } else {
            _cadbfunc_entrypoint_0((s32 *)p[0]);
        }
        _cadbfunc_entrypoint_2(q[0]);
        _cadbfunc_entrypoint_10(q[0]);
        _cadbfunc_entrypoint_12(q[0]);
        _cadbfunc_entrypoint_14(q[0]);
        _cadbfunc_entrypoint_29(8, &sp44);
        _suspline_entrypoint_0(spline, k, sp44);
        p[0] += 3;
        p[1] += 3;
        q[0] += 1;
        q[1] += 1;
        q[2] += 1;
        k++;
        _cadbfunc_entrypoint_16((s32 *)&arg1);
    }
    func_800F0EF0(n, _suspline_entrypoint_10(spline, 1));
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/flysaucer/func_808009DC_chflysaucer.s")
#else
// NONMATCHING: frame 0x28 vs 0x30, spill slots 8 lower, switch block placement, li v0 vs at
void func_80104268(s16 *);
void func_800904F4(s32, Unk80132ED0 *);
void func_800904C8(s32);
void func_800F4CEC(s32, u32);
void func_800F4CC0(s32);
void func_800BF4A4(s32, s32);
s32 func_8008FFE8(void);
void func_8010FD38(void *, f32);
void func_80801428_chflysaucer(Actor *);
void func_8080149C_chflysaucer(Actor *);
void func_80802CF0_chflysaucer(Actor *);

void func_808009DC_chflysaucer(Actor *arg0, s32 arg1)
{
    u8 *mem;
    AnimCtrl *anim;
    AnimCtrl *anim2;

    mem = actor_getAdditionalMem(arg0, 0);
    if (arg1 == *(u8 *)(mem + 0x24)) {
        return;
    }
    switch (*(u8 *)(mem + 0x24)) {
    case 0:
        if (arg1 == 1 || arg1 == 3) {
            func_800904F4(0x27, arg0->unk0);
            func_80104268((s16 *)mem);
            func_80801428_chflysaucer(arg0);
            func_800F4CEC(character_getActiveIndex(), 0x71);
            func_80802CF0_chflysaucer(arg0);
        }
        break;
    case 1:
    case 3:
        if (arg1 == 0) {
            func_800904C8(0x28);
            func_800F4CC0(character_getActiveIndex());
            func_8080149C_chflysaucer(arg0);
        } else if (arg1 == 2) {
            func_800F4CEC(character_getActiveIndex(), 0x60);
            func_800BF4A4(0, 0);
            func_800BF4A4(1, 0);
            *(u8 *)((u8 *)arg0 + 0x75) &= 0xEF;
            func_800904C8(0x4B);
            func_80802CF0_chflysaucer(arg0);
            func_8010FD38((void *)func_8008FFE8(), 75.0f);
            anim2 = func_80104200(*(s16 *)(mem + 2));
            anim = func_80104200(*(s16 *)mem);
            anctrl_setIndex(anim2, 0x484);
            anctrl_setIndex(anim, 0x489);
            anctrl_setPlaybackType(anim2, 3);
            anctrl_start(anim2);
            anctrl_setPlaybackType(anim, 3);
            anctrl_start(anim);
        }
        break;
    case 2:
        if (arg1 == 1 || arg1 == 3) {
            func_800904C8(0x4B);
            func_800F4CC0(character_getActiveIndex());
            func_800BF4A4(0, 1);
            func_800BF4A4(1, 1);
            *(u8 *)((u8 *)arg0 + 0x75) |= 0x10;
            func_8010FD38((void *)func_8008FFE8(), 0.0f);
            anim = func_80104200(*(s16 *)mem);
            anctrl_setIndex(anim, 0x486);
            anctrl_setDuration(anim, 1.0f);
            anctrl_setPlaybackType(anim, 3);
            anctrl_start(anim);
        }
        break;
    }
    *(u8 *)(mem + 0x24) = arg1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/flysaucer/func_80800C3C_chflysaucer.s")
#else
// NONMATCHING: frame 72 vs 64, stack slots 4-8 high, a few register numbers
s32 func_80800C3C_chflysaucer(Actor *arg0) {
    u8 *mem;
    SplineMemory *spline;
    f32 *p;
    s32 ret;
    f32 sp28[3];

    mem = actor_getAdditionalMem(arg0, 0);
    spline = actor_getAdditionalMem(arg0, 1);
    ret = 0;
    _suspline_entrypoint_14(spline);
    _suspline_entrypoint_17(spline);
    p = (f32 *)&arg0->actorData[4];
    _suspline_entrypoint_3(spline, 0, p);
    _suspline_entrypoint_3(spline, 1, &arg0->rotation[0]);
    arg0->rotation[1] += 180.0f;
    arg0->rotation[0] = -arg0->rotation[0];
    _suspline_entrypoint_5(spline, p);
    if (_suspline_entrypoint_1(spline)) {
        if (mem[0x26] == 5) {
            func_808012A4_chflysaucer(arg0, 3);
            func_808009DC_chflysaucer(arg0, 1);
        } else {
            func_808009DC_chflysaucer(arg0, 1);
            func_808012A4_chflysaucer(arg0, 4);
            func_808005FC_chflysaucer(arg0);
        }
        ret = 1;
    }
    _suspline_entrypoint_16(spline);
    if (*(u32 *)((u8 *)arg0 + 0x74) & 0x20000000) {
        ml_getdiff_vec3f(sp28, p, &arg0->position[0]);
        ml_vec3f_apply_scale(sp28, 0.3f);
        ml_vec3f_add(&arg0->position[0], sp28);
    } else {
        ml_vec3f_copy(&arg0->position[0], p);
        *(u8 *)((u8 *)arg0 + 0x74) |= 0x20;
    }
    return ret;
}
#endif

s32 func_80800DAC_chflysaucer(Actor *arg0, f32 *arg1, f32 *arg2, f32 arg3)
{
    SplineMemory *s = actor_getAdditionalMem(arg0, 1);
    f32 unk20;

    unk20 = _suspline_entrypoint_6(s);
    _suspline_entrypoint_15(s, arg3);
    _suspline_entrypoint_17(s);
    _suspline_entrypoint_3(s, 0, arg1);
    _suspline_entrypoint_3(s, 1, arg2);
    arg2[1] += 180.0f;
    _suspline_entrypoint_8(s, unk20);
    return 1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/flysaucer/func_80800E48_chflysaucer.s")
#else
// NONMATCHING: original stores a0 to its home slot (sw a0,24(sp)) in the first call delay slot; mine has nop
s32 func_80800E48_chflysaucer(Actor *arg0)
{
    if (func_800D395C(arg0)) {
        if (func_800D211C(0x8D) < D_80127194.unk434) {
            return 4;
        }
        return 5;
    }
    if (!collectable_isSpawned(0x18, 1) && !collectable_isSpawned(9, 4)) {
        if (D_80127194.unk434 >= 0x1F4 && D_80127194.unk434 >= 0x190) {
            return 3;
        }
        if (D_80127194.unk434 >= 0x1F4) {
            return 1;
        }
        if (D_80127194.unk434 >= 0x190) {
            return 2;
        }
        return 0;
    }
    if (!collectable_isSpawned(0x18, 1)) {
        if (D_80127194.unk434 >= 0x1F4) {
            return 1;
        }
        return 0;
    }
    if (!collectable_isSpawned(9, 4)) {
        if (D_80127194.unk434 >= 0x190) {
            return 2;
        }
        return 0;
    }
    if (func_800D211C(0x8D) < D_80127194.unk434) {
        return 4;
    }
    return 5;
}
#endif

void func_80800F98_chflysaucer(Actor *arg0)
{
    switch (func_80800E48_chflysaucer(arg0)) {
    case 0:
    case 5:
        func_800FC6B0(0x17);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        func_800FC6B0(0x16);
        break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/flysaucer/func_80800FF0_chflysaucer.s")
#else
// NONMATCHING: bnel vs bne, result in v1 not v0, stack adjust placement
s32 func_80800FF0_chflysaucer(Actor *arg0)
{
    u8 *mem = actor_getAdditionalMem(arg0, 0);
    s32 ret;
    u8 v = mem[0x24];

    if (v == 1 || v == 2 || v == 3) {
        ret = 1;
    } else {
        ret = 0;
    }
    return ret;
}
#endif

void func_80801034_chflysaucer(f32 *arg0)
{
    arg0[1] = -7800.0f;
    arg0[2] = 1700.0f;
    arg0[3] = -2900.0f;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/flysaucer/func_8080105C_chflysaucer.s")
#else
// NONMATCHING: arg0 kept on the stack (sp+0x20) instead of s0; jump-table label
void func_8080105C_chflysaucer(Actor *a0, s32 arg1, s32 arg2)
{
    Actor *arg0 = a0;

    arg2 |= 6;
    if (!func_80800FF0_chflysaucer(arg0)) {
        arg2 |= 8;
    }
    switch (arg1) {
    case 0x10C6:
    case 0x10C7:
    case 0x10C8:
    case 0x10C9:
    case 0x10E2:
    case 0x10E3:
    case 0x10E4:
    case 0x10E5:
    case 0x10E6:
    case 0x10E7:
    case 0x10E8:
        func_80800388_chflysaucer(arg0, 2, 1);
        break;
    case 0x10CA:
    case 0x10CB:
    case 0x10CC:
    case 0x10CD:
    case 0x10CE:
    case 0x10CF:
    case 0x10D0:
    case 0x10D1:
    case 0x10D2:
    case 0x10D3:
    case 0x10D4:
    case 0x10D5:
    case 0x10D6:
    case 0x10D7:
    case 0x10D8:
    case 0x10D9:
    case 0x10DA:
        break;
    case 0x10DB:
    case 0x10DD:
        func_80800388_chflysaucer(arg0, 4, 0);
        break;
    case 0x10DF:
    case 0x10E0:
    case 0x10E1:
        break;
    case 0x10DC:
    case 0x10DE:
        func_80800388_chflysaucer(arg0, 2, 1);
        break;
    }
    _subaddiedialog_entrypoint_11(arg0->unk0, arg1, arg2, arg0->position, 0x41);
    *(u8 *)((u8 *)arg0 + 0x74) |= 0x40;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/flysaucer/func_80801130_chflysaucer.s")
#else
// NONMATCHING: jump-table label (.rodata vs jtbl_) only
void func_80801130_chflysaucer(Actor *arg0)
{
    switch (func_80800E48_chflysaucer(arg0)) {
    case 0:
        if (!func_800DA9E4(0x415, 1)) {
            func_8080105C_chflysaucer(arg0, 0x10C6, 1);
        } else {
            func_8080105C_chflysaucer(arg0, 0x10C7, 1);
        }
        break;
    case 1:
        func_808012A4_chflysaucer(arg0, 7);
        func_800D2054(0, 0x8D, D_80127194.unk434);
        break;
    case 2:
        func_808012A4_chflysaucer(arg0, 8);
        func_800D2054(0, 0x8D, D_80127194.unk434);
        break;
    case 3:
        func_808012A4_chflysaucer(arg0, 9);
        func_800D2054(0, 0x8D, D_80127194.unk434);
        break;
    case 4:
        func_800D2054(0, 0x8D, D_80127194.unk434);
        func_8080105C_chflysaucer(arg0, 0x10E4, 1);
        break;
    case 5:
        if (!func_800DA9E4(0x416, 1)) {
            func_8080105C_chflysaucer(arg0, 0x10E2, 1);
        } else {
            func_8080105C_chflysaucer(arg0, 0x10E3, 1);
        }
        break;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/flysaucer/func_808012A4_chflysaucer.s")
#else
// NONMATCHING: temp register numbers (t6 vs v0); jump-table label
void func_808012A4_chflysaucer(Actor *arg0, s32 arg1)
{
    u8 *mem = actor_getAdditionalMem(arg0, 0);
    u8 v = mem[0x25];

    if (v == 2) {
    } else if (v == 5 || v == 6) {
        func_80090658(0);
    }
    mem[0x25] = arg1;
    switch ((u8)arg1) {
    case 2:
    case 4:
        break;
    case 5:
    case 6:
        func_80090658(1);
        break;
    case 3:
        arg0->unk58 = 2.0f;
        func_800FDC28(0);
        func_80800F98_chflysaucer(arg0);
        break;
    case 7:
        func_8080105C_chflysaucer(arg0, 0x10C8, 1);
        break;
    case 8:
        func_8080105C_chflysaucer(arg0, 0x10C9, 1);
        break;
    case 9:
        func_8080105C_chflysaucer(arg0, 0x10E5, 1);
        break;
    }
}
#endif

void func_808013B4_chflysaucer(Actor *arg0)
{
    AnimCtrl *anim;

    anim = func_80104200(*(s16 *)((u8 *)actor_getAdditionalMem(arg0, 0) + 2));
    anctrl_reset(anim);
    anctrl_setPlaybackType(anim, 3);
    anctrl_setIndex(anim, 0x481);
    anctrl_setDuration(anim, 1.0f);
    func_8008B188(anim, 1);
    anctrl_start(anim);
}

void func_80801428_chflysaucer(Actor *arg0)
{
    AnimCtrl *anim;

    anim = func_80104200(*(s16 *)actor_getAdditionalMem(arg0, 0));
    anctrl_reset(anim);
    anctrl_setPlaybackType(anim, 3);
    anctrl_setIndex(anim, 0x486);
    anctrl_setDuration(anim, 1.0f);
    func_8008B188(anim, 1);
    anctrl_start(anim);
}

void func_8080149C_chflysaucer(Actor *arg0)
{
    u8 *mem = actor_getAdditionalMem(arg0, 0);

    if (*(s16 *)mem != 0) {
        func_801042D8((s16 *)mem);
    }
}

void chflysaucer_entrypoint_0(Unk80132ED0 *arg0, f32 arg1)
{
    Actor *actor;
    void *mem;
    AnimCtrl *anim;

    actor = func_80106790(arg0);
    mem = actor_getAdditionalMem(actor, 0);
    if (*(s16 *)mem != 0) {
        anim = func_80104200(*(s16 *)mem);
        if (anctrl_getIndex(anim) == 0x486) {
            func_8008B10C(anim, arg1);
        }
    }
}

void func_80801534_chflysaucer(Actor *arg0)
{
    u8 *mem = actor_getAdditionalMem(arg0, 0);

    if (*(s16 *)(mem + 2) != 0) {
        func_801042D8(mem + 2);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/flysaucer/func_80801568_chflysaucer.s")
#else
// NONMATCHING: frame 40 vs 48, mem kept in s3 instead of spilled to 44(sp) and reloaded; block order of the case-4/6 tails; .rodata offsets vs R_80803F64/R_80803F68 labels; branch-likely vs plain
void _subaddieDll_entrypoint_0(Actor *);
void _gcfrontend_entrypoint_9(s32);
void func_808004F0_chflysaucer(Actor *);
s32 func_80800728_chflysaucer(Actor *);
void func_808007C4_chflysaucer(Actor *, s16);
void func_808013B4_chflysaucer(Actor *);
void func_808004B0_chflysaucer(Actor *);

void func_80801568_chflysaucer(Actor *arg0, s32 arg1)
{
    u8 *mem;
    s32 state;
    s32 next;

loop:
    mem = actor_getAdditionalMem(arg0, 0);
    state = ((u32)*(u16 *)((u8 *)arg0 + 0x72)) >> 10;
    if (state == 5) {
        func_800F7C0C(character_getActiveIndex(), 0x5F, 0.0f);
        func_80801534_chflysaucer(arg0);
    } else if (state == 4) {
        func_808004B0_chflysaucer(arg0);
    }
    func_80102424(arg0, arg1);
    state = ((u32)*(u16 *)((u8 *)arg0 + 0x72)) >> 10;
    switch (state) {
    case 2:
        func_80800424_chflysaucer(arg0, 0x9C, 0x4020, NULL);
        *(f32 *)(mem + 0x18) = 0.3f;
        func_808012A4_chflysaucer(arg0, 1);
        func_808009DC_chflysaucer(arg0, 3);
        break;
    case 4:
        if (func_800D395C(arg0) != 0
            || (collectable_isSpawned(0x18, TYPE_1_JIGGY) != 0 && collectable_isSpawned(9, TYPE_4_CHEATO) != 0)) {
            if (func_800DA9E4(0x418, 1) == 0) {
                func_8080105C_chflysaucer(arg0, 0x10E1, 1);
                break;
            }
            func_808004F0_chflysaucer(arg0);
            arg1 = 5;
            goto loop;
        }
        if (func_800DA9E4(0x417, 1) == 0) {
            func_8080105C_chflysaucer(arg0, 0x10C5, 1);
            _gcfrontend_entrypoint_9(0x69);
            break;
        }
        func_8080105C_chflysaucer(arg0, 0x1102, 1);
        break;
    case 5:
        *(s16 *)(mem + 0x2A) = 0;
        *(f32 *)(mem + 0x18) = 0.8f;
        _subaddieDll_entrypoint_4(arg0, 1);
        _subaddieDll_entrypoint_0(arg0);
        func_800FDC28(0x11);
        next = func_80800728_chflysaucer(arg0);
        func_808007C4_chflysaucer(arg0, (s16)next);
        func_808012A4_chflysaucer(arg0, 1);
        func_808009DC_chflysaucer(arg0, 1);
        func_80800C3C_chflysaucer(arg0);
        func_800F7C0C(character_getActiveIndex(), 0x5F, -1.0f);
        func_80104268((s16 *)(mem + 2));
        func_808013B4_chflysaucer(arg0);
        break;
    case 6:
        *(u8 *)((u8 *)arg0 + 0x65) |= 0x10;
        break;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/flysaucer/func_808017D0_chflysaucer.s")
#else
// NONMATCHING: table value kept in v0 and moved to a2; a3 load scheduling
void func_808017D0_chflysaucer(Actor *arg0)
{
    u8 *mem = actor_getAdditionalMem(arg0, 0);
    s32 idx = mem[0x26];
    s16 tbl;

    func_80801568_chflysaucer(arg0, 5);
    tbl = D_808045E8_chflysaucer[idx];
    if (tbl != -1) {
        _capod_entrypoint_13(arg0->unk0, NULL, tbl, 0x2C21);
    } else {
        func_808012A4_chflysaucer(arg0, 2);
        func_808009DC_chflysaucer(arg0, 2);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/flysaucer/func_8080185C_chflysaucer.s")
#else
// NONMATCHING: jump-table labels, registers, delay-slot/branch-likely scheduling, dead tail returns
extern f32 D_808045F8_chflysaucer[];
extern f32 D_80804608_chflysaucer[];
extern f32 D_80804618_chflysaucer[];
void _gcdialogcamera_entrypoint_3(f32*, f32);
void func_80108BD4(Actor*, s32);
void _capod_entrypoint_14(void);
void _gcfrontend_entrypoint_10(void);

typedef union {
    s32 w;
    struct {
        s16 a;
        s16 b;
    } h;
} FlySaucerEvent;

s32 func_8080185C_chflysaucer(Actor *arg0, s32 arg1, FlySaucerEvent arg2)
{
    u8 *mem;
    s16 *p;
    extern s32 func_800D395C();

    mem = (u8 *)actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
    case 0x52:
        if (mem[0x24] == 0) {
            _gcdialogcamera_entrypoint_3(D_808045F8_chflysaucer, arg0->scale);
        } else {
            _gcdialogcamera_entrypoint_3(D_80804608_chflysaucer, arg0->scale);
        }
        return 1;
    case 0x2E:
        switch (arg2.h.a) {
        case 0x10E2:
        case 0x10E3:
        case 0x10E4:
            if (func_800D395C()) {
                break;
            }
        default:
            func_808004B0_chflysaucer(arg0);
        case 0xCEB:
        case 0x10C5:
        case 0x10C8:
        case 0x10C9:
        case 0x10E5:
        case 0x10E6:
        case 0x1102:
            break;
        }
        if (mem[0x26] == 6) {
            switch (arg2.h.a) {
            case 0xCEB:
                if (arg2.h.b == 1) {
                    func_8080003C_chflysaucer(arg0, 0);
                    _gcgoto_entrypoint_1(0x124, 8);
                } else {
                    _gcfrontend_entrypoint_10();
                }
                break;
            case 0x10E2:
            case 0x10E3:
            case 0x10E4:
                if (func_800D395C()) {
                    func_8080105C_chflysaucer(arg0, 0xCEB, 0x40);
                    break;
                }
            default:
                func_808005FC_chflysaucer(arg0);
                func_808012A4_chflysaucer(arg0, 0);
                break;
            case 0x10C8:
            case 0x10C9:
            case 0x10E5:
            case 0x10E6:
                break;
            }
        } else if (arg0->unk70_10 == 4) {
            switch (arg2.h.a) {
            case 0x10C5:
            case 0x1102:
                if (!collectable_isSpawned(9, 4)) {
                    func_8080105C_chflysaucer(arg0, 0x1103, 1);
                } else {
                    func_8080105C_chflysaucer(arg0, 0x1104, 1);
                }
                break;
            case 0x1103:
            case 0x1104:
                func_808004F0_chflysaucer(arg0);
                break;
            case 0x10E1:
                func_808004F0_chflysaucer(arg0);
                break;
            }
        }
        arg0->unk74_30 = 0;
        return 1;
    case 0x30:
        p = (s16 *)&arg2;
        switch (p[0]) {
        case 0x10C5:
        case 0x1103:
            switch (p[1]) {
            case 0:
                return 0x1F4;
            case 1:
                return 0x190;
            }
            return 1;
        case 0x1104:
            return 0x1F4;
        case 0x10E4:
            return func_800D211C(0x8D);
        case 0x10E2:
        case 0x10E3:
            return func_800D211C(0x8D);
        }
        return 1;
    case 0x2F:
        switch (arg2.h.a) {
        case 0x10C8:
        case 0x10E6:
            collectable_spawnItem(0x18, 1, NULL, 1, arg0->unk0);
            return 1;
        case 0x10C9:
        case 0x10E5:
            collectable_spawnItem(9, 1, D_80804618_chflysaucer, 1, arg0->unk0);
            return 1;
        }
        return 1;
    case 0x56:
        switch (arg2.w) {
        case 0x1B:
        case 0x1D:
        case 0x66:
        case 0x68:
        case 0x6A:
        case 0x6C:
            func_808009DC_chflysaucer(arg0, 1);
            func_808012A4_chflysaucer(arg0, 1);
            break;
        }
        return 1;
    case 0xB:
        switch (arg2.w) {
        case 0x19:
        case 0x1B:
        case 0x64:
        case 0x6A:
        case 0x6E:
            func_80108BD4(arg0, arg2.w);
            return 3;
        case 0x70:
            switch (mem[0x25]) {
            case 9:
                func_8080105C_chflysaucer(arg0, 0x10E6, 1);
                return 4;
            case 8:
                if (collectable_isSpawned(0x18, 1)) {
                    func_8080105C_chflysaucer(arg0, 0x10E8, 1);
                } else {
                    func_8080105C_chflysaucer(arg0, 0x10E7, 1);
                }
                return 4;
            }
            return 3;
        case 0x72:
            switch (mem[0x25]) {
            case 7:
                if (collectable_isSpawned(9, 4)) {
                    func_8080105C_chflysaucer(arg0, 0x10E8, 1);
                } else {
                    func_8080105C_chflysaucer(arg0, 0x10E7, 1);
                }
                return 4;
            case 9:
                func_8080105C_chflysaucer(arg0, 0x10E8, 1);
                return 4;
            }
            return 3;
        }
        return 3;
    case 0x59:
        switch (arg2.w) {
        case 0x19:
        case 0x1B:
        case 0x64:
        case 0x6A:
        case 0x6E:
            _capod_entrypoint_14();
            func_808012A4_chflysaucer(arg0, 2);
            func_808009DC_chflysaucer(arg0, 2);
            return 4;
        }
        return 3;
    case 0x3D:
        func_808001B4_chflysaucer(arg0, arg2.w);
        return 1;
    case 0xD:
        switch ((u16)(arg2.w >> 16)) {
        case 0x18:
            func_80800424_chflysaucer(arg0, 0x72, 0x418, (Unk80132ED0 *)func_80101080());
            return 1;
        case 9:
            func_80800424_chflysaucer(arg0, 0x70, 0x418, (Unk80132ED0 *)func_80101080());
            return 1;
        }
        return 1;
    }
    return 0;
}
#endif

void func_80801E98_chflysaucer(Actor *arg0)
{
    f32 sp1C[3];

    if (arg0->unk74_30) {
        return;
    }
    if (!func_8010CAC0(arg0->position, 0xFA)) {
        return;
    }
    if (func_800DB9B0() != 0) {
        return;
    }
    if (arg0->unk64_20) {
        if (flag_getValue(0x414) == 0) {
            if (func_8008FA2C(1, 0) == 0) {
                return;
            }
            flag_setValueTrue(0x414);
            func_8080105C_chflysaucer(arg0, 0x10DB, 1);
            return;
        }
        if (!activePlayer_includedInTransformMask(1)) {
            return;
        }
        ml_vec3f_copy(sp1C, arg0->position);
        sp1C[1] += 150.0f;
        if (func_8010CAC0(sp1C, 0x78)) {
            func_808012A4_chflysaucer(arg0, 5);
            return;
        }
        if (!func_8008FA60(1, 0)) {
            return;
        }
        if (func_80016B30(0, 1) != 1) {
            return;
        }
        func_8080105C_chflysaucer(arg0, 0x10DC, 1);
    } else {
        if (func_800DA9E4(0x413, 1) == 0) {
            func_8080105C_chflysaucer(arg0, 0x10DD, 1);
            return;
        }
        if (func_80016B30(0, 1) != 1) {
            return;
        }
        func_8080105C_chflysaucer(arg0, 0x10DE, 1);
    }
}

void func_80802014_chflysaucer(f32 *arg0)
{
    func_8008FB10(arg0 + 1, 65.0f, 0.0f, 90.0f);
}

void func_80802044_chflysaucer(Actor *arg0)
{
    u8 *mem = actor_getAdditionalMem(arg0, 0);
    SplineMemory *spline = actor_getAdditionalMem(arg0, 1);
    u8 idx = mem[0x26];

    if (D_80804274_chflysaucer[idx] != -1.0f) {
        if (D_80804624_chflysaucer[idx] != -1) {
            if (_suspline_entrypoint_2(spline, D_80804274_chflysaucer[idx])) {
                _capod_entrypoint_13(arg0->unk0, NULL, D_80804624_chflysaucer[idx], 0x4C21);
                func_808012A4_chflysaucer(arg0, 1);
                func_808009DC_chflysaucer(arg0, 1);
            }
        }
    }
}

void func_80802114_chflysaucer(Actor *arg0, f32 arg1)
{
    if (*(u8 *)((u8 *)arg0 + 0x5F) == 0) {
        *(u8 *)((u8 *)arg0 + 0x5F) = func_800C4350(0, (f32 *)((u8 *)arg0 + 4), D_80804634_chflysaucer);
    } else {
        if (arg1 < 0.5f) {
            arg1 = 0.5f;
        }
        if (1.5f < arg1) {
            arg1 = 1.5f;
        }
        func_800C31DC(*(u8 *)((u8 *)arg0 + 0x5F), arg1);
        func_800C4350(*(u8 *)((u8 *)arg0 + 0x5F), (f32 *)((u8 *)arg0 + 4), NULL);
    }
}

extern s32 D_80804648_chflysaucer[];
extern f32 D_8080465C_chflysaucer[];

void func_808021C0_chflysaucer(Actor *arg0, void *arg1, s32 arg2)
{
    u8 *p = (u8 *)arg1;

    if (arg2 == p[0x2D]) {
        if (arg2 != 3) {
            func_800C4350(p[0x2C], arg0->position, NULL);
        }
        return;
    }
    switch (arg2) {
    case 3:
        func_800C2FDC(p[0x2C]);
        p[0x2C] = 0;
        break;
    case 0:
    case 1:
    case 2:
        func_800C4B64(D_8080465C_chflysaucer[arg2]);
        p[0x2C] = func_800C4350(p[0x2C], arg0->position, (s16 *)D_80804648_chflysaucer);
        break;
    }
    p[0x2D] = arg2;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/flysaucer/func_80802290_chflysaucer.s")
#else
// NONMATCHING: stack slot of dir (sp+0x28 vs sp+0x18); jump-table label
void func_80802290_chflysaucer(Actor *arg0)
{
    u8 *mem;
    AnimCtrl *a;
    AnimCtrl *b;
    f32 sp2C[2];
    s32 dir;
    f32 dx;
    f32 dz;
    f32 adx;
    f32 adz;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem[0x24] == 2) {
        a = func_80104200(*(s16 *)(mem + 2));
        b = func_80104200(*(s16 *)mem);
        dir = 0;
        func_80016068(0, sp2C);
        dx = sp2C[0] - ((f32 *)mem)[1];
        dz = sp2C[1] - ((f32 *)mem)[2];
        adx = (dx > 0.0f) ? dx : -dx;
        adz = (dz > 0.0f) ? dz : -dz;
        if (adz < adx) {
            if (dx > 0.25f) {
                dir = 4;
            } else if (dx < -0.25f) {
                dir = 3;
            }
        } else {
            if (dz > 0.25f) {
                dir = 2;
            } else if (dz < -0.25f) {
                dir = 1;
            }
        }
        if (dir != mem[0x27]) {
            switch (dir) {
            case 3:
                anctrl_setIndex(a, 0x484);
                anctrl_setIndex(b, 0x489);
                break;
            case 4:
                anctrl_setIndex(a, 0x485);
                anctrl_setIndex(b, 0x48A);
                break;
            case 1:
                anctrl_setIndex(a, 0x482);
                anctrl_setIndex(b, 0x487);
                break;
            case 2:
                anctrl_setIndex(a, 0x483);
                anctrl_setIndex(b, 0x488);
                break;
            case 0:
                break;
            }
            if (dir != 0) {
                anctrl_setPlaybackType(a, 1);
                anctrl_start(a);
                anctrl_setPlaybackType(b, 1);
                anctrl_start(b);
            }
            mem[0x27] = dir;
        }
        func_8008ADE4(a);
        func_8008ADE4(b);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/flysaucer/func_808024E0_chflysaucer.s")
#else
// NONMATCHING: frame 112 vs 120 (8 bytes of stack padding), jump table / float .rodata labels, li a0 scheduling
void func_800904F4(s32, Unk80132ED0 *);
void func_800904C8(s32);
void func_800906B0(f32 *);
void func_80802CF0_chflysaucer(Actor *);
void func_80802290_chflysaucer(Actor *);
void func_8080013C_chflysaucer(Actor *, s32);
s32 func_80800C3C_chflysaucer(Actor *);
void _suspline_entrypoint_13(void *);
void _suspline_entrypoint_9(void *, f32);
void _subaddieaudioquick_entrypoint_2(Actor *, f32[3], s32 *);
void func_800D2770(s32, s32);
s32 func_800D24E8(s32, s32, s32);
f32 func_800F1DCC(f32, f32);
void func_8010D254(f32 *);
f32 func_80101F24(Actor *);
s32 func_80101DDC(Actor *);
s32 func_80101E14(Actor *, f32);
extern s32 D_80804260_chflysaucer[];

void func_808024E0_chflysaucer(Actor *arg0)
{
    u8 *mem;
    f32 sp68[3];
    f32 sp5C[3];
    f32 ang;
    f32 sp4C[3];
    f32 sp40[3];
    f32 spd;
    void *spline;

    mem = actor_getAdditionalMem(arg0, 0);
    if (!arg0->unk64_20) {
        if (flag_getValue(0xEB)) {
            *(u8 *)((u8 *)arg0 + 0x65) |= 0x10;
        }
    }
    switch (arg0->unk70_10) {
    case 1:
        switch (mem[0x26]) {
        case 0:
            switch (mem[0x25]) {
            case 0:
                func_80801E98_chflysaucer(arg0);
                func_80802014_chflysaucer((f32 *)arg0);
                break;
            case 5:
                func_808012A4_chflysaucer(arg0, 6);
                func_800904F4(0x27, arg0->unk0);
                break;
            case 6:
                func_8008FF40(sp5C);
                ang = func_800F1DCC(arg0->rotation[1], sp5C[1]);
                sp5C[1] += ang * 0.45f;
                func_800906DC(sp5C);
                func_8010D254(sp68);
                ml_vec3f_copy(sp40, arg0->position);
                sp40[1] += 90.0f;
                ml_getdiff_vec3f(sp4C, sp40, sp68);
                ml_vec3f_apply_scale(sp4C, 0.45f);
                ml_vec3f_add(sp68, sp4C);
                func_800906B0(sp68);
                if (ml_vec3f_distance_sq(sp68, sp40) < 2500.0f) {
                    if (-5.0f < ang && ang < 5.0f) {
                        func_800904C8(0x28);
                        func_808005FC_chflysaucer(arg0);
                    }
                }
                break;
            }
            break;
        case 6:
            func_80802014_chflysaucer((f32 *)arg0);
            break;
        }
        break;
    case 2:
        spd = func_80101F24(arg0);
        if (func_80101DDC(arg0)) {
            func_80801568_chflysaucer(arg0, 3);
        }
        if (0.05f < spd && spd < 0.14f && *(f32 *)(mem + 0x18) < 0.4f) {
            *(f32 *)(mem + 0x18) += 0.02f;
        }
        if (0.14f < spd && spd < 0.31f && 0.2f < *(f32 *)(mem + 0x18)) {
            *(f32 *)(mem + 0x18) -= 0.03f;
        }
        if (0.31f < spd && spd < 0.46f && *(f32 *)(mem + 0x18) < 0.55f) {
            *(f32 *)(mem + 0x18) += 0.02f;
        }
        if (0.46f < spd && spd < 0.55f && 0.45f < *(f32 *)(mem + 0x18)) {
            *(f32 *)(mem + 0x18) -= 0.03f;
        }
        if (0.55f < spd && spd < 0.58f && *(f32 *)(mem + 0x18) < 0.7f) {
            *(f32 *)(mem + 0x18) += 0.02f;
        }
        if (0.58f < spd && spd < 0.65f && 0.6f < *(f32 *)(mem + 0x18)) {
            *(f32 *)(mem + 0x18) -= 0.03f;
        }
        if (0.65f < spd && spd < 0.71f && *(f32 *)(mem + 0x18) < 0.85f) {
            *(f32 *)(mem + 0x18) += 0.02f;
        }
        if (0.71f < spd && spd < 0.85f && 0.8f < *(f32 *)(mem + 0x18)) {
            *(f32 *)(mem + 0x18) -= 0.03f;
        }
        func_80802CF0_chflysaucer(arg0);
        func_80802114_chflysaucer(arg0, *(f32 *)(mem + 0x18));
        if (func_80101E14(arg0, 0.62f)) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80804260_chflysaucer);
            func_808021C0_chflysaucer(arg0, mem, 3);
        } else if (spd < 0.21f) {
            func_808021C0_chflysaucer(arg0, mem, 0);
        } else if (0.3f < spd && spd < 0.44f) {
            func_808021C0_chflysaucer(arg0, mem, 1);
        } else if (0.5f < spd && spd < 0.62f) {
            func_808021C0_chflysaucer(arg0, mem, 2);
        }
        break;
    case 3:
        if (*(f32 *)(mem + 0x18) <= 0.99f) {
            *(f32 *)(mem + 0x18) += 0.01f;
        } else {
            func_80801568_chflysaucer(arg0, 4);
        }
        func_80802CF0_chflysaucer(arg0);
        func_80802114_chflysaucer(arg0, *(f32 *)(mem + 0x18));
        break;
    case 4:
        func_80802CF0_chflysaucer(arg0);
        func_80802114_chflysaucer(arg0, *(f32 *)(mem + 0x18));
        break;
    case 5:
        switch (mem[0x25]) {
        case 3:
            arg0->unk58 = arg0->unk58 - time_getDelta();
            if (arg0->unk58 <= 0.0f) {
                func_808005FC_chflysaucer(arg0);
            }
            break;
        default:
            spline = actor_getAdditionalMem(arg0, 1);
            _suspline_entrypoint_13(spline);
            _suspline_entrypoint_9(spline, _suspline_entrypoint_6(spline));
            if (func_80800C3C_chflysaucer(arg0) == 0) {
                func_8080013C_chflysaucer(arg0, (s32)(65535.0f * _suspline_entrypoint_6(spline)));
            }
            break;
        case 4:
            break;
        }
        func_80802CF0_chflysaucer(arg0);
        func_80802114_chflysaucer(arg0, *(f32 *)(mem + 0x18));
        if (mem[0x2E] == 0 && func_80800000_chflysaucer(arg0) == 1) {
            func_800D2770(0xC0, 0);
            mem[0x2E] = 1;
        } else {
            func_800D24E8(0xC0, D_80127194.unk434, 0);
        }
        func_80802044_chflysaucer(arg0);
        break;
    }
    func_80802290_chflysaucer(arg0);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/flysaucer/func_80802CF0_chflysaucer.s")
#else
// NONMATCHING: switch bodies ordered 0,1,2,3 vs 2,1,0,3; a0 temp and zero float register differ
void func_800906B0(f32 *);
void func_800F81D4(s32, f32 *);

void func_80802CF0_chflysaucer(Actor *arg0)
{
    u8 *mem;
    f32 sp30[3];
    f32 sp3C[3];
    f32 sp48[3];

    mem = actor_getAdditionalMem(arg0, 0);
    sp3C[0] = arg0->rotation[0];
    sp3C[1] = arg0->rotation[1];
    sp3C[2] = arg0->rotation[2] - *(f32 *)(mem + 0x1C);

    switch (*(u8 *)(mem + 0x24)) {
    case 0:
        func_800EF4E4(sp48, arg0->rotation[0], arg0->rotation[1], 0.0f, 90.0f, 0.0f);
        ml_vec3f_add(sp48, arg0->position);
        sp3C[2] = -sp3C[2];
        break;
    case 1:
        ml_vec3f_copy(sp30, arg0->rotation);
        sp30[2] = -sp30[2];
        func_800EF6A8(sp48, sp30, 0.0f, -70.0f, 0.0f);
        ml_vec3f_add(sp48, arg0->position);
        sp3C[2] = -sp3C[2];
        break;
    case 2:
        sp48[0] = arg0->position[0];
        sp48[1] = arg0->position[1] - 100.0f;
        sp48[2] = arg0->position[2];
        sp3C[1] += 180.0f;
        sp3C[0] = -sp3C[0];
        sp3C[2] = arg0->rotation[2];
        func_800F81D4(character_getActiveIndex(), sp3C);
        sp3C[1] -= 180.0f;
        sp3C[0] = -sp3C[0];
        break;
    case 3:
        func_800EF4E4(sp48, arg0->rotation[0], arg0->rotation[1],
                      0.0f, *(f32 *)(mem + 0x10) + 40.0f, 0.0f);
        ml_vec3f_add(sp48, arg0->position);
        sp3C[2] = -sp3C[2];
        break;
    }
    func_800906B0(sp48);
    func_800906DC(sp3C);
}
#endif

void func_80802ED8_chflysaucer(Actor *arg0)
{
    extern s32 func_800D395C();
    u8 *mem = actor_getAdditionalMem(arg0, 0);
    s32 map = map_getCurrent();

    mem[0x2D] = 3;
    if (func_800D211C(0x8D) < 0x226) {
        func_800D2054(0, 0x8D, 0x226);
    }
    ml_vec3f_assign_value((f32 *)(mem + 0xC), 0.0f, 110.0f, 0.0f);
    switch (func_80800000_chflysaucer(arg0)) {
    case 0:
        if (_glcutDll_entrypoint_20()) {
            func_80801568_chflysaucer(arg0, 6);
        } else if (func_800D395C() && map == 0x124) {
            func_80801034_chflysaucer((f32 *)arg0);
            func_808005FC_chflysaucer(arg0);
            func_80801568_chflysaucer(arg0, 2);
        } else if (map == 0xD6 && flag_getValue(0x94)) {
            func_80801034_chflysaucer((f32 *)arg0);
        } else {
            actor_mark_delete(arg0);
        }
        break;
    case 6:
        if (map == 0xD6) {
            func_80801034_chflysaucer((f32 *)arg0);
            func_80801130_chflysaucer(arg0);
        } else {
            actor_mark_delete(arg0);
        }
        break;
    case 2:
        if (map == 0x13C) {
            func_808017D0_chflysaucer(arg0);
        } else {
            actor_mark_delete(arg0);
        }
        break;
    case 3:
        if (map == 0x124) {
            func_808017D0_chflysaucer(arg0);
        } else {
            actor_mark_delete(arg0);
        }
        break;
    case 4:
        if (map == 0x13B) {
            func_808017D0_chflysaucer(arg0);
        } else {
            actor_mark_delete(arg0);
        }
        break;
    case 5:
        if (map == 0x124) {
            func_808017D0_chflysaucer(arg0);
        } else {
            actor_mark_delete(arg0);
        }
        break;
    case 1:
        if (map == 0x124) {
            flag_setValue(0x6E9, rand_percentChance(0.001f) ? 1 : 0);
            func_80801568_chflysaucer(arg0, 2);
        }
        break;
    }
}

void func_80803150_chflysaucer(Actor *arg0)
{
    void *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    func_8080149C_chflysaucer(arg0);
    func_80801534_chflysaucer(arg0);
    if (!(arg0->unk64_19)) {
        func_808009DC_chflysaucer(arg0, 0);
    }
    func_808012A4_chflysaucer(arg0, 0);
    func_808021C0_chflysaucer(arg0, mem, 3);
}

void func_808031C8_chflysaucer(Actor *arg0)
{
    u8 b;

    b = func_800D731C(arg0->unk0->unk14);
    if (b != 0) {
        func_800DBE60(b, 0, 0);
        func_800DBE60(b, 1, 4);
        func_800DBE60(b, 2, 8);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/flysaucer/func_80803224_chflysaucer.s")
#else
// NONMATCHING: s32 local spills to sp+0x20 instead of sp+0x1C
f32 func_80803224_chflysaucer(Actor *arg0)
{
    void *a;
    f32 sp30[3];
    f32 sp24[3];
    s32 b;

    a = func_800B27E0((void *)func_801039E4(arg0->unk0));
    b = func_800AE080(arg0->unk0->unk10);
    func_800AE630(b, a, 0x2A, sp30);
    func_800AE630(b, a, 0x2B, sp24);
    return func_800F1828(sp30, sp24);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/flysaucer/func_8080329C_chflysaucer.s")
#else
// NONMATCHING: frame 16 bytes, temp spill slots, .rodata vs R_ labels
void func_8080329C_chflysaucer(Actor *arg0, f32 *arg1, f32 *arg2, s32 arg3)
{
    u8 *mem;
    void *a829;
    void *a82A;
    f32 sp60[3];
    f32 sp50[3];
    f32 sp30[3];
    f32 temp;
    AnimCtrl *anim;

    mem = actor_getAdditionalMem(arg0, 0);
    a829 = asset_load(0x829);
    a82A = asset_load(0x82A);
    func_800D70F8(0x829, 1);
    func_800D70F8(0x82A, 1);
    temp = func_80803224_chflysaucer(arg0);
    *(f32 *)(mem + 0x1C) = temp;
    ml_vec3f_copy(sp60, arg2);
    sp60[1] += temp;
    switch (mem[0x24]) {
    case 2:
        if (a82A != NULL) {
            anim = func_80104200(*(s16 *)mem);
            func_800EF6A8(sp50, arg2, 0.0f, 105.0f, 8.0f);
            ml_vec3f_add(sp50, arg1);
            func_8008B304(anim);
            func_800DF41C(func_8008C27C(func_8008AEDC(anim)));
            func_800DF440(0);
            func_800DF830((u32)arg0->unk7A_14);
            func_800DE448(sp50, sp60, arg0->scale * 0.95f, NULL, a82A);
        }
        break;
    case 1:
    case 3:
        if (a82A != NULL) {
            anim = func_80104200(*(s16 *)mem);
            func_800EF6A8(sp50, arg2, 0.0f, *(f32 *)(mem + 0x10) + 35.0f, 15.0f);
            ml_vec3f_add(sp50, arg1);
            func_8008B304(anim);
            func_800DF41C(func_8008C27C(func_8008AEDC(anim)));
            func_800DF440(0);
            func_800DF830((u32)arg0->unk7A_14);
            func_800DE448(sp50, sp60, arg0->scale * 0.95f, NULL, a82A);
        }
        break;
    }
    if (mem[0x24] == 2 && a829 != NULL) {
        anim = func_80104200(*(s16 *)(mem + 2));
        func_800EF6A8(sp30, arg2, 0.0f, 105.0f, 11.0f);
        ml_vec3f_add(sp30, arg1);
        func_8008B304(anim);
        func_800DF41C(func_8008C27C(func_8008AEDC(anim)));
        func_800DF440(0);
        func_800DF830((u32)arg0->unk7A_14);
        func_800DE448(sp30, sp60, arg0->scale * 0.95f, NULL, a829);
    }
    func_800D70F8(0x829, 0);
    func_800D70F8(0x82A, 0);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/flysaucer/func_808035C4_chflysaucer.s")
#else
// NONMATCHING: frame 8 bytes, spill slots, zero-float build, float reg numbering, delay slot
void func_808035C4_chflysaucer(Actor *arg0, s32 arg1)
{
    u8 *mem;
    f32 sp6C[3];
    f32 sp60[3];
    f32 sp54[3];
    f32 sp48[3];
    f32 sp38[3];
    f32 *rot;
    void *unk34;
    f32 *unk2C;

    mem = actor_getAdditionalMem(arg0, 0);
    func_800DF744(1, 0);
    switch (mem[0x24]) {
    case 2:
        func_800E41CC(sp60);
        ml_vec3f_assign_value(sp54, 0.0f, 0.0f, 300.0f);
        ml_vec3f_clear(sp48);
        func_800E3BAC(sp54);
        func_800E3C30(sp48);
        func_800E3CE8();
        func_800E44FC(arg1);
        ml_vec3f_assign_value(sp60, -10.0f, -180.0f, 0.0f);
        ml_vec3f_assign_value(sp6C, 0.0f, -180.0f, 163.0f);
        break;
    case 1:
        rot = arg0->rotation;
        ml_vec3f_copy(sp60, rot);
        ml_vec3f_copy(sp38, rot);
        sp38[2] = -sp38[2];
        func_800EF6A8(sp6C, sp38, 0.0f, -180.0f, 0.0f);
        ml_vec3f_add(sp6C, arg0->position);
        sp6C[2] = -sp6C[2];
        break;
    case 0:
        func_800DF744(1, 1);
        /* fallthrough */
    case 3:
        ml_vec3f_copy(sp6C, arg0->position);
        ml_vec3f_copy(sp60, arg0->rotation);
        sp6C[2] = -sp6C[2];
        break;
    }
    if (!(arg0->unk64_20)) {
        func_808031C8_chflysaucer(arg0);
    }
    func_80101970(arg0);
    func_800DF47C(func_801015D0, arg0);
    unk2C = func_801018D8(arg0);
    func_800DE448(sp6C, sp60, arg0->scale, unk2C, func_8010347C(arg0->unk0));
    sp60[0] -= 5.0f;
    if (arg0->unk7C_12) {
        unk34 = func_800B27E0((void *)func_801039E4(arg0->unk0));
        func_8080329C_chflysaucer(arg0, sp6C, sp60, arg1);
        func_800AE630(func_800AE080(arg0->unk0->unk10), unk34, 3, mem + 0xC);
    }
    if (mem[0x24] == 2) {
        func_800E4208();
        func_800E44FC(arg1);
    }
}
#endif

extern ActorData D_80804668_chflysaucer;
ActorData* chflysaucer_entrypoint_1()
{
    return &D_80804668_chflysaucer;
}
s32 func_80803844_chflysaucer(void)
{
    f32 r = rand_f();

    if (flag_getValue(0x6E9)) {
        return 2;
    }
    if (r < 0.5f) {
        return 0;
    }
    if (r < 0.8333333f) {
        return 1;
    }
    return 2;
}

void func_808038C4_chflysaucer(Actor *arg0, f32 *arg1, f32 *arg2, s32 arg3, s32 arg4, f32 arg5)
{
    f32 sp24[3];
    Actor *actor;

    actor = func_80108474(0x2A4, arg1, (s32)(arg2[1] + 180.0f));
    sp24[0] = arg2[0];
    sp24[1] = arg2[1];
    sp24[2] = arg3 - arg2[2];
    actor->unk3C = arg0;
    actor->rotation[0] = -sp24[0];
    actor->unk79_4 = arg4;
    func_800EF6A8(actor->position, sp24, 0.0f, 150.0f, 1000.0f);
    ml_vec3f_add(actor->position, arg1);
    ml_vec3f_copy((f32 *)&actor->actorData[4], arg1);
    actor->unk58 = arg5;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/flysaucer/func_808039B8_chflysaucer.s")
#else
// NONMATCHING: register allocation (*arg3 cached in a register, table indexed by i instead of byte offset), stack slot of local
void func_808039B8_chflysaucer(Unk80132ED0 *arg0, f32 *arg1, f32 *arg2, s32 *arg3, s32 arg4, f32 arg5)
{
    s32 local;
    s32 i = 0;

    if (*arg3 != -1) {
        do {
            switch (arg4) {
            case 1:
                local = func_80803844_chflysaucer();
                break;
            case 2:
                local = 0;
                break;
            case 3:
                local = 1;
                break;
            case 4:
                local = 2;
                break;
            case 5:
                local = D_808046B0_chflysaucer[i];
                break;
            }
            func_808038C4_chflysaucer((Actor *)arg0, arg1, arg2, *arg3, local, arg5);
            i++;
            arg3++;
        } while (*arg3 != -1);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/flysaucer/func_80803AF0_chflysaucer.s")
#else
// NONMATCHING: arg0->unk0 spills to sp+0x24 instead of sp+0x20
void func_80803AF0_chflysaucer(Actor *arg0, s32 arg1, s32 arg2, f32 arg3)
{
    Unk80132ED0 *unk0;
    f32 sp34[3];
    f32 sp28[3];

    unk0 = arg0->unk0;
    func_80800DAC_chflysaucer(arg0, sp34, sp28, 1000.0f);
    sp28[0] = -sp28[0];
    func_808039B8_chflysaucer(unk0, sp34, sp28, D_808046C4_chflysaucer, arg1, arg3);
}
#endif

void func_80803B60_chflysaucer(Actor *arg0)
{
    switch ((u32)*(u8 *)((u8 *)arg0 + 0x79) >> 4) {
    case 1:
        func_80103140(arg0, 0x826, arg0->unk0->unk16);
        break;
    case 2:
        func_80103140(arg0, 0x827, arg0->unk0->unk16);
        break;
    }
    arg0->scale = 0.3f;
    *(f32 *)((u8 *)arg0 + 0x24) = 100000000.0f;
}

void func_80803BE8_chflysaucer(s32 arg0) 
{
}
void func_80803BF0_chflysaucer(Actor *arg0, s32 arg1)
{
    func_80102424(arg0, arg1);
    if (arg0->unk70_10 == 2) {
        _subaddiefade_entrypoint_3(arg0);
        func_8010A800(arg0, 2);
    }
}

void func_80803C3C_chflysaucer(Actor *arg0)
{
    switch (arg0->unk70_10) {
    case 1:
        if (0.0f < arg0->unk58) {
            arg0->unk58 = arg0->unk58 - time_getDelta();
        } else {
            func_80803BF0_chflysaucer(arg0, 2);
        }
        break;
    case 2:
        _subaddiefade_entrypoint_6(arg0, -0x3C);
        break;
    }
}

void func_80803CC4_chflysaucer(f32 *arg0, AssetId arg1)
{
    s32 id;

    id = func_800B53A4(6);
    func_800BABB8(id, arg0 + 1, arg0 + 1, 1.4f, D_808046DC_chflysaucer);
    func_800BA3FC(id, arg1);
    func_800BA22C(id, 6);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/flysaucer/func_80803D30_chflysaucer.s")
#else
// NONMATCHING: arg2 local at sp+0x20 vs sp+0x24, hoisted position temp, bnez vs bnezl
s32 func_80803D30_chflysaucer(Actor *arg0, s32 arg1, Unk80132ED0 *arg2)
{
    Unk80132ED0 *p;

    p = arg2;
    if (arg1 == 0x40) {
        if (_subaddiefade_entrypoint_0(arg0) >= 0x61) {
            func_80803CC4_chflysaucer(arg0->position,
                                      D_80804704_chflysaucer[(u32)*(u8 *)((u8 *)arg0 + 0x79) >> 4]);
            _chscorepoints_entrypoint_2((((u32)*(u8 *)((u8 *)arg0 + 0x79) >> 4)) + 1, 0,
                                        arg0->position, 1);
            D_80127194.unk434 += ((u32)*(u8 *)((u8 *)arg0 + 0x79) >> 4) + 1;
            func_80803BF0_chflysaucer(arg0, 2);
            actor_disableCollision(arg0);
        }
        if ((*(u16 *)((u8 *)p + 0x18) & 1) != 0) {
            func_8010114C(p, 0x98, 0);
        }
    } else {
        return 0;
    }
    return 1;
}
#endif

extern ActorData D_8080470C_chflysaucer;
ActorData* chflysaucer_entrypoint_2()
{
    return &D_8080470C_chflysaucer;
}
