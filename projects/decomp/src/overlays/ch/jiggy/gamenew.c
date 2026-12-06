#include "common.h"

extern Actor *func_80106790(Unk80132ED0 *);
extern void func_80102424(Actor *, s32);
extern void *actor_getAdditionalMem(Actor *, u32);
extern void ml_vec3f_copy(f32 dst[3], f32 src[3]);
extern void rom_read_word(u32, void *);
extern u16 *func_800E81D0();
extern void func_80101870(Actor *, void *);
extern void func_800E41CC(void);
extern void func_800E3C8C(f32, f32);
extern void func_800E3BAC(f32 *);
extern void func_800E3C30(f32 *);
extern void func_800E3CE8(void);

typedef struct {
    s8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u16 unk4;
    u16 pad6;
    f32 unk8;
    u8 padC[0xC];
} ChJiggyGameNewEntry;

extern ActorData D_80803D44_chjiggygamenew;
ActorData* chjiggygamenew_entrypoint_0()
{
    return &D_80803D44_chjiggygamenew;
}
s32 func_8080000C_chjiggygamenew(Unk80132ED0 *arg0)
{
    return func_80106790(arg0)->actorData[2];
}

void func_808007E4_chjiggygamenew(ChJiggyGameNewEntry *, s32, s32);
void func_808035C4_chjiggygamenew(Unk80132ED0 *, f32 *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/func_80800030_chjiggygamenew.s")
#else
// NONMATCHING: extra addu of the item pointer, spill at sp+0x18 not sp+0x1C, 0x208 folded into 0x1F4 in the second half
s32 func_80800030_chjiggygamenew(Unk80132ED0 *arg0, s32 arg1)
{
    Actor *actor;
    u8 *mem;
    s8 *p;

    actor = func_80106790(arg0);
    mem = actor_getAdditionalMem(actor, 0);
    if (arg1 < 0x14) {
        p = (s8 *)mem + arg1;
        if (*(u16 *)(mem + p[0x1F4] * 24 + 4) == 0x6B54 || *(u16 *)(mem + p[0x1F4] * 24 + 4) == 0xC) {
            *(f32 *)(mem + p[0x1F4] * 24 + 8) = 0.0f;
            func_808007E4_chjiggygamenew((ChJiggyGameNewEntry *)mem, 0x78, p[0x1F4]);
            actor->actorData[3] = p[0x1F4];
            p[0x1F4] = -1;
            return 1;
        }
        return 0;
    }
    p = (s8 *)mem + (arg1 - 0x14);
    if (p[0x208] == -1) {
        return 0;
    }
    *(f32 *)(mem + p[0x208] * 24 + 8) = 0.0f;
    func_808007E4_chjiggygamenew((ChJiggyGameNewEntry *)mem, 0xF54, p[0x208]);
    actor->actorData[3] = p[0x208];
    p[0x208] = -1;
    return 2;
}
#endif

typedef struct {
    u8 pad0;
    s8 unk1;
    u16 pad2;
    u32 unk4;
    f32 unk8;
    f32 unkC[3];
} ChJiggyGameNewEntry18;

void func_80800158_chjiggygamenew(Unk80132ED0 *arg0)
{
    Actor *self;
    ChJiggyGameNewEntry18 *mem;

    self = func_80106790(arg0);
    mem = (ChJiggyGameNewEntry18 *)actor_getAdditionalMem(self, 0);
    mem[self->actorData[3]].unk8 = 0.0f;
    func_808007E4_chjiggygamenew((ChJiggyGameNewEntry *)mem, 0xEB0, self->actorData[3]);
    func_808035C4_chjiggygamenew(self->unk3C, mem[self->actorData[3]].unkC);
    *((u8 *)mem + mem[self->actorData[3]].unk1 + 0x1F4) = self->actorData[3];
    self->actorData[3] = -1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/func_8080020C_chjiggygamenew.s")
#else
// NONMATCHING: frame 56 not 40 (actor spilled), arg1 in s1 not s3, beq+b vs bnel, 0x18 multiply expanded
s32 func_8080020C_chjiggygamenew(Unk80132ED0 *arg0, s32 arg1)
{
    ChJiggyGameNewEntry *mem;
    Actor *actor;
    s32 idx;

    actor = func_80106790(arg0);
    mem = actor_getAdditionalMem(actor, 0);
    if (((s8 *)mem)[arg1 + 0x208] != -1) {
        return -1;
    }
    idx = actor->actorData[3];
    if (arg1 == idx && mem[idx].unk0 == 0) {
        mem[idx].unk8 = 0.0f;
        func_808007E4_chjiggygamenew(mem, 0x2E4, idx);
        func_808035C4_chjiggygamenew(actor->unk3C, (f32 *)((u8 *)mem + idx * 0x18 + 0xC));
        return 1;
    }
    if (mem[arg1].unk4 == 0x18 || ((s8 *)mem)[arg1 + 0x208] != -1) {
        return -1;
    }
    mem[idx].unk8 = 0.0f;
    func_808007E4_chjiggygamenew(mem, 0x194, idx);
    func_808035C4_chjiggygamenew(actor->unk3C, (f32 *)((u8 *)mem + idx * 0x18 + 0xC));
    mem[idx].unk3 = arg1;
    ((s8 *)mem)[arg1 + 0x208] = idx;
    return 0;
}
#endif

typedef struct {
    s8 unk0;
    s8 unk1;
    u16 pad2;
    u16 unk4;
    u16 pad6;
    f32 unk8;
    f32 unkC[3];
} ChJiggyEntry;

void func_80800368_chjiggygamenew(Unk80132ED0 *arg0)
{
    Actor *self;
    ChJiggyEntry *mem;
    s32 idx;

    self = func_80106790(arg0);
    mem = (ChJiggyEntry *)actor_getAdditionalMem(self, 0);
    idx = self->actorData[3];
    if (mem[idx].unk4 != 0x800) {
        if (mem[idx].unk4 == 0x1FFF) {
            mem[idx].unk0--;
        }
    } else {
        mem[idx].unk0++;
    }
    if (mem[idx].unk0 < 0) {
        mem[idx].unk0 += 4;
    }
    if (mem[idx].unk0 >= 4) {
        mem[idx].unk0 -= 4;
    }
    mem[idx].unk8 = 0.0f;
    func_808007E4_chjiggygamenew((ChJiggyGameNewEntry *)mem, 0x55C, idx);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/func_80800424_chjiggygamenew.s")
#else
// NONMATCHING: actor spill at sp+0x18 not sp+0x1C, constants hoisted before move a3,v0, 0x800 block as bnel instead of beq
void func_80800424_chjiggygamenew(Unk80132ED0 *arg0)
{
    ChJiggyGameNewEntry *mem;
    Actor *actor;
    s32 idx;
    s32 v;
    s8 *p;

    actor = func_80106790(arg0);
    mem = actor_getAdditionalMem(actor, 0);
    idx = actor->actorData[3];
    p = (s8 *)mem + idx * 0x18;
    if (*(u16 *)(p + 4) == 0x800) {
        p[0] = p[0] + 1;
    } else if (*(u16 *)(p + 4) == 0x1FFF) {
        p[0] = p[0] - 1;
    }
    v = p[0];
    if (v < 0) {
        p[0] = v + 4;
        v = p[0];
    }
    if (v >= 4) {
        p[0] = v - 4;
    }
    *(f32 *)(p + 8) = 0.0f;
    func_808007E4_chjiggygamenew(mem, 0x7F4, idx);
}
#endif

extern void func_800C9C34(f32, s32, s32, s32);
extern void func_800C082C(s32);
extern s32 _sujiggy_entrypoint_24(void);
extern void func_800C9DE4(f32, u32 *, s32);
extern void func_800CE88C(s32, s32);
extern s32 func_800CEAA8(s32);
extern void func_800FC6B0(u32);
void func_80803598_chjiggygamenew(Unk80132ED0 *arg0);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/func_808004E0_chjiggygamenew.s")
#else
// NONMATCHING: frame 56 not 48 (spill slot 44 not 40), temp register numbers shifted, .rodata vs R_ labels
void func_808004E0_chjiggygamenew(Unk80132ED0 *arg0)
{
    Actor *actor;
    s32 v;
    s32 msg;

    actor = func_80106790(arg0);
    if (!actor->unk64_20) {
        if (func_800CEAA8(4) != 0) {
            func_800CE88C(4, 0);
        }
    }
    func_80803598_chjiggygamenew(actor->unk3C);
    if (_sujiggy_entrypoint_21() != 0) {
        v = _sujiggy_entrypoint_24();
        *(u16 *)((u8 *)actor + 0x6E) = ((s32)(*(f32 *)((u8 *)actor + 0x30) - *(f32 *)((u8 *)actor + 0x18)) & 0x1FF) | (*(u16 *)((u8 *)actor + 0x6E) & 0xFE00);
        if (v == 0) {
            func_800C9C34(0.25f, 0x83, 0, 0x7D0);
            func_800C9DE4(0.3f, (u32 *)func_800FC6B0, 0x10);
            msg = 0x1564;
        } else if ((u32)v < actor->unk6C_0) {
            func_800C9C34(0.25f, 0x83, 0, 0x7D0);
            func_800C9DE4(0.3f, (u32 *)func_800FC6B0, 0x17);
            msg = 0x1563;
        } else if (v == actor->unk6C_0) {
            func_800C9C34(0.25f, 0x83, 0, 0x7D0);
            func_800C9DE4(0.3f, (u32 *)func_800FC6B0, 0x17);
            msg = 0x1562;
        } else {
            func_800C9C34(0.25f, 0x83, 0, 0x7D0);
            func_800C9DE4(0.3f, (u32 *)func_800FC6B0, 0x10);
            msg = 0x1561;
        }
    } else {
        func_800C9C34(0.25f, 0x83, 0, 0x7D0);
        func_800C9DE4(0.3f, (u32 *)func_800FC6B0, 0x10);
        msg = 0x14FA;
    }
    func_800C082C(0);
    _subaddiedialog_entrypoint_11(actor->unk0, msg, 0x4C6, 0, 0x97);
    func_800C082C(1);
    actor->actorData[4] = 6;
}
#endif

void func_8080356C_chjiggygamenew(Unk80132ED0 *arg0);
void func_80800B88_chjiggygamenew(Actor *arg0);

void func_808006E0_chjiggygamenew(Unk80132ED0 *arg0, s32 arg1, s32 arg2)
{
    Actor *actor;

    actor = func_80106790(arg0);
    if (!actor->unk64_20) {
        if (func_800CEAA8(4) != 0) {
            func_800CE88C(4, 0);
        }
    }
    func_8080356C_chjiggygamenew(actor->unk3C);
    func_800C9C34(0.25f, 0x83, 0, 0x7D0);
    func_800C9DE4(0.3f, (u32 *)func_800FC6B0, 0x17);
    actor->actorData[4] = 6;
    if (_sujiggy_entrypoint_21() != 0) {
        arg2 = 0x155E;
    }
    func_800C082C(0);
    _subaddiedialog_entrypoint_11(actor->unk0, arg2, 0x4C6, 0, 0x97);
    func_800C082C(1);
    func_80800B88_chjiggygamenew(actor);
}

s32 func_808007BC_chjiggygamenew(Unk80132ED0 *arg0)
{
    return func_80106790(arg0)->actorData[4] == 5;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/func_808007E4_chjiggygamenew.s")
#else
// NONMATCHING: temp registers numbered one lower (t6.. vs t7..), otherwise identical
void func_808007E4_chjiggygamenew(ChJiggyGameNewEntry *arg0, s32 arg1, s32 arg2)
{
    u32 word;

    rom_read_word(arg1 + 0xB0000000, &word);
    arg0[arg2].unk4 = word;
}
#endif

extern s32 _sujiggy_entrypoint_6(s32);
extern s32 _sujiggy_entrypoint_7(s32);
extern s32 rand2_iBounded(s32, s32);
extern f32 rand2_f(void);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/func_80800834_chjiggygamenew.s")
#else
// NONMATCHING: frame 0x110 vs 0x108 (mem spilled to sp+0x50), used[]/list[] 12 bytes high,
// li 255 vs li -1 register, temp register numbers; same calls/constants/offsets/loop shape
void func_80800834_chjiggygamenew(Actor *arg0)
{
    ChJiggyGameNewEntry *mem;
    s32 used[0x14];
    s32 list[0x14];
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s8 v;
    s32 *lp;
    u8 *base;

    mem = actor_getAdditionalMem(arg0, 0);
    base = (u8 *)mem;
    for (i = 0; i < 0x14; i++) {
        mem[i].unk1 = -1;
        mem[i].unk0 = 0;
        mem[i].unk2 = 0;
        func_808007E4_chjiggygamenew(mem, 0x934, i);
        used[i] = 0;
        base[0x1F4 + i] = -1;
        base[0x208 + i] = -1;
    }
    i = 0;
    n = 0x14 - _sujiggy_entrypoint_6(*(s32 *)((u8 *)arg0 + 0x2C));
    if (n > 0) {
        lp = list;
        do {
            do {
                j = rand2_iBounded(0, 0x14);
            } while (used[j] != 0);
            *lp = j;
            used[j] = -1;
            i++;
            lp++;
            n = 0x14 - _sujiggy_entrypoint_6(*(s32 *)((u8 *)arg0 + 0x2C));
        } while (i < n);
    }
    i = 0;
    n = 0x14 - _sujiggy_entrypoint_6(*(s32 *)((u8 *)arg0 + 0x2C));
    if (n > 0) {
        lp = list;
        do {
            do {
                j = rand2_iBounded(0, 0x14);
            } while ((s8)mem[j].unk1 != -1);
            mem[j].unk1 = *lp;
            func_808007E4_chjiggygamenew(mem, 0xA4, j);
            mem[j].unk8 = 2.0f;
            base[0x1F4 + *lp] = j;
            i++;
            lp++;
            n = 0x14 - _sujiggy_entrypoint_6(*(s32 *)((u8 *)arg0 + 0x2C));
        } while (i < n);
    }
    i = 0;
    n = _sujiggy_entrypoint_7(*(s32 *)((u8 *)arg0 + 0x2C));
    if (n > 0) {
        do {
            j = rand2_iBounded(1, 3);
            v = (s8)j;
            if (!(rand2_f() < 0.5f)) {
                v = -v;
            }
            do {
                k = rand2_iBounded(0, 0x14);
            } while (mem[k].unk0 != 0);
            mem[k].unk0 = v;
            i++;
            n = _sujiggy_entrypoint_7(*(s32 *)((u8 *)arg0 + 0x2C));
        } while (i < n);
    }
    i = 1;
    do {
        do {
            j = rand2_iBounded(0, 0x14);
        } while (mem[j].unk2 != 0);
        mem[j].unk2 = i;
        i++;
    } while (i != 0x15);
    *(s32 *)((u8 *)arg0 + 0x24) = -1;
}
#endif

void func_80800AF8_chjiggygamenew(Actor *arg0)
{
    ChJiggyGameNewEntry *mem;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    for (i = 0; i < 0x14; i++) {
        if (mem[i].unk4 == 0x3000) {
            func_808007E4_chjiggygamenew(mem, 0x844, i);
            mem[i].unk8 = 0.0f;
        }
    }
}

extern f32 D_80803AE0_chjiggygamenew[][3];
extern f32 D_80803BD0_chjiggygamenew[][3];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/func_80800B88_chjiggygamenew.s")
#else
// NONMATCHING: frame 48 not 40, spills 4-8 bytes high, cursor in a0 not v1, 0x1FFF as bnel not beq
void func_80800B88_chjiggygamenew(Actor *arg0)
{
    ChJiggyGameNewEntry *mem;
    ChJiggyGameNewEntry *p;
    s32 i;
    s32 off;

    mem = actor_getAdditionalMem(arg0, 0);
    for (i = 0, off = 0; i < 0x14; i++, off += 0x18) {
        p = (ChJiggyGameNewEntry *)((u8 *)mem + off);
        if (p->unk4 == 0x18 || p->unk4 == 0x2A1) {
            continue;
        }
        if (p->unk4 == 0 || p->unk4 == 0x800 || p->unk4 == 0x1FFF) {
            func_808035C4_chjiggygamenew(arg0->unk3C, (f32 *)((u8 *)p + 0xC));
        } else if (p->unk4 == 0xA000) {
            ml_vec3f_copy((f32 *)((u8 *)p + 0xC), D_80803AE0_chjiggygamenew[p->unk3]);
        } else {
            ml_vec3f_copy((f32 *)((u8 *)p + 0xC), D_80803BD0_chjiggygamenew[p->unk1]);
        }
        func_808007E4_chjiggygamenew(mem, 0x9EC, i);
        p->unk8 = 1.5f;
        return;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/func_80800CC0_chjiggygamenew.s")
#else
// NONMATCHING: 0.2f built as lui/ori immediate instead of one hoisted f30 load, other loop-invariants spilled, register numbers and frame size (0xE0 vs 0x108) differ; same calls, constants and offsets
typedef struct {
    s8 unk0;
    s8 unk1;
    u8 unk2;
    u8 unk3;
    u16 unk4;
    u16 pad6;
    f32 unk8;
    f32 vec[3];
} ChJiggyLoc;

typedef struct {
    u8 pad0[3];
    u8 id;
} ChJiggyIdEnt;

extern ChJiggyIdEnt D_80803CC0_chjiggygamenew[];
extern s32 func_8010262C(Unk80132ED0 *, u32);
extern void func_800E0ACC(void *);
extern void func_800E0AF0(void *, f32);
extern void func_800E0AFC(void *, u8, f32, f32, f32, f32);
extern void func_800E0B8C(void *, u8, f32, f32, f32, f32);
extern void func_800E0C20(void *, u8, f32, f32, f32, f32);
extern s32 timer_reachedZero_dupe(f32 *);
extern s32 timer_reachedValueInc(f32 *, f32);
extern f32 func_800F12D4(f32, f32, f32, f32, f32);
extern f32 func_80013970(f32);
extern f32 ml_map_f(f32, f32, f32, f32, f32);
extern f32 ml_mapNormal_f(f32, f32, f32);
extern void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
extern void ml_vec3f_assign_value(f32 *, f32, f32, f32);
extern void ml_vec3f_apply_scale(f32 *, f32);
extern void func_800EFE50(f32 *, f32 *, f32 *, f32);
extern s32 func_8080363C_chjiggygamenew(Unk80132ED0 *);

void func_80800CC0_chjiggygamenew(Actor *arg0)
{
    ChJiggyGameNewEntry *mem;
    ChJiggyLoc *e;
    f32 *dst;
    f32 *src;
    s32 h;
    s32 i;
    f32 v[3];
    f32 tmp[3];
    f32 s28;
    f32 s26;
    f32 s22;
    f32 t20;
    f32 fa;
    f32 fb;
    f32 k;

    mem = actor_getAdditionalMem(arg0, 0);
    h = func_8010262C(arg0->unk0, 0x3C);
    if (h == 0) {
        return;
    }
    func_800E0ACC((void *)h);
    func_800E0AF0((void *)h, 1.0f);
    k = 0.2f;
    i = 0;
    do {
        e = (ChJiggyLoc *)(mem + i);
        switch (e->unk4) {
        case 0x18:
            s26 = 1.0f;
            s22 = 0.0f;
            s28 = 0.0f;
            ml_vec3f_assign_value(v, 0.0f, 0.0f, 0.0f);
            break;
        case 0x3000:
            s26 = 0.75f;
            dst = D_80803AE0_chjiggygamenew[i];
            if (timer_reachedZero_dupe(&e->unk8) != 0) {
                func_808007E4_chjiggygamenew(mem, 0x844, i);
            }
            s28 = func_800F12D4(e->unk8, 2.0f, 0.0f, 0.0f, 1.0f);
            ml_getdiff_vec3f(v, D_80803BD0_chjiggygamenew[e->unk1], dst);
            fa = func_80013970(s28 * 180.0f);
            v[0] = v[0] - fa * (100.0f + 10.0f * (f32)(u32)e->unk2);
            s22 = (f32)e->unk0 * 90.0f;
            break;
        case 0x6B54:
            s26 = 0.75f;
            s28 = 1.0f;
            dst = D_80803AE0_chjiggygamenew[i];
            if (arg0->actorData[2] == e->unk1 + 1) {
                if (func_8080363C_chjiggygamenew(arg0->unk3C) != 0) {
                    e->unk8 = 0.0f;
                    func_808007E4_chjiggygamenew(mem, 0x12C, i);
                }
            }
            ml_getdiff_vec3f(v, D_80803BD0_chjiggygamenew[e->unk1], dst);
            s22 = (f32)e->unk0 * 90.0f;
            break;
        case 0x2A1:
            s26 = 0.75f;
            dst = D_80803AE0_chjiggygamenew[i];
            t20 = e->unk8;
            src = e->vec;
            if (timer_reachedZero_dupe(&e->unk8) != 0) {
                func_808007E4_chjiggygamenew(mem, 0x934, i);
                func_80800B88_chjiggygamenew(arg0);
            } else if (1.5f < t20 && e->unk8 <= 1.5f) {
                func_80800B88_chjiggygamenew(arg0);
            }
            s28 = func_800F12D4(e->unk8, 1.5f, 0.0f, 1.0f, 0.0f);
            ml_getdiff_vec3f(v, src, dst);
            t20 = s28 * 180.0f;
            fa = func_80013970(t20);
            fb = func_80013970(t20);
            v[0] = v[0] - (fb * 100.0f + fa * 10.0f * (f32)(u32)e->unk2);
            s22 = (f32)e->unk0 * 90.0f;
            break;
        case 0xC:
            s28 = 1.0f;
            dst = D_80803AE0_chjiggygamenew[i];
            if (timer_reachedValueInc(&e->unk8, k) != 0) {
                e->unk8 = 0.0f;
                if (arg0->actorData[2] != e->unk1 + 1) {
                    func_808007E4_chjiggygamenew(mem, 0x844, i);
                }
            }
            ml_getdiff_vec3f(v, D_80803BD0_chjiggygamenew[e->unk1], dst);
            s22 = (f32)e->unk0 * 90.0f;
            s26 = func_80013970(ml_map_f(e->unk8, 0.0f, k, 0.0f, 1.0f) * 360.0f) * 0.1f + 0.75f;
            break;
        case 0xF018:
            s28 = 1.0f;
            dst = D_80803AE0_chjiggygamenew[i];
            if (timer_reachedValueInc(&e->unk8, k) != 0) {
                func_808007E4_chjiggygamenew(mem, 0x470, i);
            }
            t20 = ml_map_f(e->unk8, 0.0f, k, 0.0f, 1.0f);
            ml_getdiff_vec3f(v, D_80803BD0_chjiggygamenew[e->unk1], dst);
            func_808035C4_chjiggygamenew(arg0->unk3C, tmp);
            ml_getdiff_vec3f(tmp, tmp, dst);
            func_800EFE50(v, v, tmp, t20);
            s22 = (f32)e->unk0 * 90.0f;
            s26 = ml_mapNormal_f(t20, 0.75f, 1.1f);
            break;
        case 0:
            s28 = 1.0f;
            s26 = 1.1f;
            dst = D_80803AE0_chjiggygamenew[i];
            func_808035C4_chjiggygamenew(arg0->unk3C, v);
            ml_getdiff_vec3f(v, v, dst);
            s22 = (f32)e->unk0 * 90.0f;
            break;
        case 0x1FFF:
            s28 = 1.0f;
            s26 = 1.1f;
            dst = D_80803AE0_chjiggygamenew[i];
            if (timer_reachedValueInc(&e->unk8, k) != 0) {
                e->unk8 = 0.0f;
                t20 = 0.0f;
                func_808007E4_chjiggygamenew(mem, 0x470, i);
                e->unk0 = e->unk0 - 1;
                if (e->unk0 >= 4) {
                    e->unk0 = e->unk0 - 4;
                }
            } else {
                t20 = ml_map_f(e->unk8, 0.0f, k, 0.0f, 1.0f);
            }
            func_808035C4_chjiggygamenew(arg0->unk3C, v);
            ml_getdiff_vec3f(v, v, dst);
            s22 = (f32)e->unk0 * 90.0f - 90.0f * t20;
            break;
        case 0x800:
            s28 = 1.0f;
            s26 = 1.1f;
            dst = D_80803AE0_chjiggygamenew[i];
            if (timer_reachedValueInc(&e->unk8, k) != 0) {
                t20 = 0.0f;
                func_808007E4_chjiggygamenew(mem, 0x470, i);
                e->unk0 = e->unk0 + 1;
                if (e->unk0 >= 4) {
                    e->unk0 = e->unk0 - 4;
                }
            } else {
                t20 = ml_map_f(e->unk8, 0.0f, k, 0.0f, 1.0f);
            }
            func_808035C4_chjiggygamenew(arg0->unk3C, v);
            ml_getdiff_vec3f(v, v, dst);
            s22 = (f32)e->unk0 * 90.0f + 90.0f * t20;
            break;
        case 0x32D4:
            s28 = 1.0f;
            dst = D_80803AE0_chjiggygamenew[i];
            src = e->vec;
            if (timer_reachedValueInc(&e->unk8, k) != 0) {
                func_808007E4_chjiggygamenew(mem, 0x844, i);
            }
            t20 = ml_map_f(e->unk8, 0.0f, k, 1.0f, 0.0f);
            ml_getdiff_vec3f(v, D_80803BD0_chjiggygamenew[e->unk1], dst);
            ml_getdiff_vec3f(tmp, src, dst);
            func_800EFE50(v, v, tmp, t20);
            s22 = (f32)e->unk0 * 90.0f;
            s26 = ml_mapNormal_f(t20, 0.75f, 1.1f);
            break;
        case 0xB825:
            s28 = 1.0f;
            dst = D_80803AE0_chjiggygamenew[i];
            src = e->vec;
            if (timer_reachedValueInc(&e->unk8, k) != 0) {
                func_808007E4_chjiggygamenew(mem, 0x19C, i);
            }
            t20 = ml_map_f(e->unk8, 0.0f, k, 1.0f, 0.0f);
            ml_getdiff_vec3f(tmp, D_80803AE0_chjiggygamenew[e->unk3], dst);
            tmp[0] = tmp[0] - t20 * 20.0f;
            ml_getdiff_vec3f(v, src, dst);
            func_800EFE50(v, v, tmp, t20);
            s22 = (f32)e->unk0 * 90.0f;
            s26 = ml_mapNormal_f(t20, 1.1f, 1.0f);
            break;
        case 0xA000:
            s28 = 1.0f;
            s26 = 1.0f;
            ml_getdiff_vec3f(v, D_80803AE0_chjiggygamenew[e->unk3], D_80803AE0_chjiggygamenew[i]);
            v[0] = v[0] - 20.0f;
            s22 = (f32)e->unk0 * 90.0f;
            break;
        case 0xB41D:
            s28 = 1.0f;
            dst = D_80803AE0_chjiggygamenew[i];
            if (timer_reachedValueInc(&e->unk8, k) != 0) {
                func_808007E4_chjiggygamenew(mem, 0x470, i);
            }
            t20 = ml_map_f(e->unk8, 0.0f, k, 1.0f, 0.0f);
            ml_getdiff_vec3f(tmp, D_80803AE0_chjiggygamenew[e->unk3], dst);
            tmp[0] = tmp[0] - t20 * 20.0f;
            func_808035C4_chjiggygamenew(arg0->unk3C, v);
            ml_getdiff_vec3f(v, v, dst);
            func_800EFE50(v, v, tmp, t20);
            s22 = (f32)e->unk0 * 90.0f;
            s26 = ml_mapNormal_f(t20, 1.1f, 1.0f);
            break;
        case 0xE825:
            s26 = 1.0f;
            dst = D_80803AE0_chjiggygamenew[i];
            s22 = 0.0f;
            src = e->vec;
            if (timer_reachedValueInc(&e->unk8, k) != 0) {
                func_808007E4_chjiggygamenew(mem, 0x934, i);
            }
            s28 = ml_map_f(e->unk8, 0.0f, k, 1.0f, 0.0f);
            ml_getdiff_vec3f(v, src, dst);
            break;
        }
        ml_vec3f_apply_scale(v, 0.01f);
        func_800E0C20((void *)h, D_80803CC0_chjiggygamenew[i].id, s28, v[0], v[1], v[2]);
        func_800E0AFC((void *)h, D_80803CC0_chjiggygamenew[i].id, s28, s22, 0.0f, 0.0f);
        func_800E0B8C((void *)h, D_80803CC0_chjiggygamenew[i].id, s28, s26, s26, s26);
        i++;
    } while (i != 0x14);
}
#endif

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
} ChJiggyRect;

extern ChJiggyRect D_80803D8C_chjiggygamenew[];
s32 _glglobalsettings_entrypoint_3(void);
extern int func_800E4140(s32, s32);
void func_808035FC_chjiggygamenew(Unk80132ED0 *, f32 *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/func_808019E0_chjiggygamenew.s")
#else
// NONMATCHING: branch-likely vs plain branch + delay-slot filling on the rect test, spill slots 8 apart
// (pos/p swapped in the frame), instruction scheduling of the f22/f20 setup; same loads/stores/ops
s32 func_808019E0_chjiggygamenew(Unk80132ED0 *arg0)
{
    f32 p[3];
    f32 pos[2];
    f32 best;
    s32 bestIdx;
    s32 i;
    s32 sel;
    ChJiggyRect *rect;
    f32 *tbl;

    bestIdx = 0;
    func_808035FC_chjiggygamenew(*(Unk80132ED0 **)((u8 *)arg0 + 0x3C), pos);
    sel = _glglobalsettings_entrypoint_3() ? 1 : 0;
    rect = &D_80803D8C_chjiggygamenew[sel];
    best = -1.0f;
    if (rect->unk0 <= pos[0] && pos[0] <= rect->unk4 && rect->unk8 <= pos[1] && pos[1] <= rect->unkC) {
        tbl = D_80803AE0_chjiggygamenew[0];
        for (i = 0; i < 0x14; i++) {
            func_800E4140((s32)tbl, (s32)p);
            if (best == -1.0f || (pos[1] - p[1]) * (pos[1] - p[1]) + (pos[0] - p[0]) * (pos[0] - p[0]) < best) {
                best = (pos[1] - p[1]) * (pos[1] - p[1]) + (pos[0] - p[0]) * (pos[0] - p[0]);
                bestIdx = i;
            }
            tbl += 3;
        }
        return bestIdx + 0x15;
    }
    tbl = D_80803BD0_chjiggygamenew[0];
    for (i = 0; i < 0x14; i++) {
        func_800E4140((s32)tbl, (s32)p);
        if (best == -1.0f || (pos[1] - p[1]) * (pos[1] - p[1]) + (pos[0] - p[0]) * (pos[0] - p[0]) < best) {
            best = (pos[1] - p[1]) * (pos[1] - p[1]) + (pos[0] - p[0]) * (pos[0] - p[0]);
            bestIdx = i;
        }
        tbl += 3;
    }
    if (best < 625.0f) {
        return bestIdx + 1;
    }
    return 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/func_80801C20_chjiggygamenew.s")
#else
// NONMATCHING: outer loop counter steps by 1 against 5 instead of by 0x60 against 0x1E0 (same behaviour)
typedef struct {
    u8 pad0[4];
    u16 unk4;
    u8 pad6[0x12];
} ChJiggyGameNewEntry18b;

typedef struct {
    ChJiggyGameNewEntry18b e[4];
} ChJiggyGameNewEntry60;

s32 func_80801C20_chjiggygamenew(Unk80132ED0 *arg0)
{
    ChJiggyGameNewEntry60 *mem;
    s32 i;
    s32 j;

    mem = (ChJiggyGameNewEntry60 *)actor_getAdditionalMem((Actor *)arg0, 0);
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 4; j++) {
            if (mem[i].e[j].unk4 != 0x18) {
                return 0;
            }
        }
    }
    return 1;
}
#endif

int func_80801CB0_chjiggygamenew(s32 arg0, s32 arg1, ChJiggyGameNewEntry *arg2)
{
    return arg2[arg1].unk4 == 0x6B54 || arg2[arg1].unk4 == 0xC;
}

extern void func_800EDE54(void *, void *, void *, f32);
extern void *func_8010649C(Actor *, s32);
extern s32 func_8080363C_chjiggygamenew(Unk80132ED0 *);
extern f32 D_80803DAC_chjiggygamenew[];
extern f32 D_80803DBC_chjiggygamenew[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/func_80801CE8_chjiggygamenew.s")
#else
// NONMATCHING: frame 104 not 88, flag byte re-loaded instead of kept in a register, store order / beql vs beqz chain
void func_80801CE8_chjiggygamenew(Actor *arg0)
{
    u8 *mem;
    u8 *p;
    u8 *q;
    s32 prev;
    s32 cur;
    s32 i;
    s32 old;
    s32 newv;

    mem = actor_getAdditionalMem(arg0, 0);
    prev = arg0->actorData[2] - 1;
    cur = func_8080363C_chjiggygamenew(arg0->unk3C);
    p = mem;
    q = mem;
    for (i = 0; i < 0x14; i++) {
        old = p[0x1E0];
        if (prev == (s8)q[1] && cur != 0
            && func_80801CB0_chjiggygamenew((s32)arg0, i, (ChJiggyGameNewEntry *)mem)) {
            p[0x1E0] = 1;
        } else {
            p[0x1E0] = 0;
        }
        newv = p[0x1E0];
        if (old != newv) {
            if (newv == 0) {
                func_800EDE54(func_8010649C(arg0, i + 0x190), D_80803DBC_chjiggygamenew, D_80803DAC_chjiggygamenew, 0.3f);
            } else if (newv == 1) {
                func_800EDE54(func_8010649C(arg0, i + 0x190), D_80803DAC_chjiggygamenew, D_80803DBC_chjiggygamenew, 0.1f);
            }
        }
        p++;
        q += 0x18;
    }
}
#endif

extern void func_800CE8D8(s32, f32, s32);
extern void func_800CE88C(s32, s32);
extern void flag_setValueTrue(GameFlag);
extern u32 osGetCount(void);
extern f32 _sujiggy_entrypoint_3(s32);

void func_80801E4C_chjiggygamenew(Actor *arg0, s32 arg1)
{
    f32 v;

    flag_setValueTrue(0xD49);
    if (arg1 == 0) {
        v = _sujiggy_entrypoint_3(arg0->actorData[5]);
        *(f32 *)&arg0->actorData[0] = v;
        *(f32 *)&arg0->actorData[6] = v;
        func_800CE8D8(4, v, (s32)v);
        func_800CE88C(4, 1);
        arg0->actorData[1] = osGetCount();
    }
    arg0->actorData[4] = 5;
    arg0->unk64_20 = arg1;
}

extern s32 _sujiggy_entrypoint_12(void);
extern u32 *_gldbstring_entrypoint_0(u32 *, u32);
extern char *_gldbstring_entrypoint_1(u32 *, s16);
extern void _gldbstring_entrypoint_2(s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/func_80801EE8_chjiggygamenew.s")
#else
// NONMATCHING: register numbers, branch-likely vs plain branch and delay-slot filling; the folded i*0x1E start offset is a move instead of sll/subu/sll
typedef struct {
    u8 pad0[0x21C];
    u8 rows[3][0x1E];
} ChJiggyGameNewText;

void func_80801EE8_chjiggygamenew(Actor *arg0)
{
    u8 *str;
    u8 *dst;
    u8 *p;
    s32 i;
    s32 j;

    arg0->actorData[5] = (u32)_sujiggy_entrypoint_12();
    arg0->actorData[4] = 1;
    str = (u8 *)_gldbstring_entrypoint_1(_gldbstring_entrypoint_0(NULL, 0x186D), *(s16 *)((u8 *)arg0 + 0x2E));
    i = 0;
    if (str[-1] != 0) {
        do {
            dst = ((ChJiggyGameNewText *)actor_getAdditionalMem(arg0, 0))->rows[i];
            j = 0;
            p = dst + j;
            while (*str != 0 && *str != 10) {
                *p = *str;
                str++;
                j++;
                p++;
            }
            dst[j + 1] = 0;
            i++;
            if (*str == 0) {
                break;
            }
            str++;
        } while (i != 3);
    }
    for (; i < 3; i++) {
        ((ChJiggyGameNewText *)actor_getAdditionalMem(arg0, 0))->rows[i][0] = 0;
    }
    _gldbstring_entrypoint_2(0x186D);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/func_80802030_chjiggygamenew.s")
#else
// NONMATCHING: the dead `if (now < prev)` compare with identical arms is folded away, a0 move scheduling, .rodata vs R_ float labels
extern f32 time_getDelta(void);
extern s32 timer_reachedZero_dupe(f32 *);
extern void func_80801CE8_chjiggygamenew(Actor *);
extern void func_80800834_chjiggygamenew(Actor *);
extern void func_80800AF8_chjiggygamenew(Actor *);
extern void func_808004E0_chjiggygamenew(Unk80132ED0 *);
extern s32 func_80801C20_chjiggygamenew(Unk80132ED0 *);
extern void func_80800CC0_chjiggygamenew(Actor *);
extern s32 _sujiggy_entrypoint_18(void);
extern void _sujiggy_entrypoint_10(void);
extern void _sujiggy_entrypoint_11(s32);
extern void func_800FCD14(s32, s32);
extern void func_800CE980(s32, f32, s32);

void func_80802030_chjiggygamenew(Actor *arg0)
{
    f32 dt;
    s32 d;
    u32 now;
    s32 prev;

    dt = time_getDelta();
    if (*(s16 *)((u8 *)arg0 + 0x90) != 0) {
        func_80801CE8_chjiggygamenew(arg0);
    }
    *(f32 *)((u8 *)arg0 + 0x58) = *(f32 *)((u8 *)arg0 + 0x58) + dt;
    switch (*(s32 *)((u8 *)arg0 + 0x28)) {
    case 1:
        if (0.1f < *(f32 *)((u8 *)arg0 + 0x58)) {
            func_800FC6B0(0x31);
            if (func_800FCCD4(0x2E) != 0) {
                func_800FCAE0(0x2E, 0, 0x1D3);
                func_800FCA90(0x2E);
            }
            *(s32 *)((u8 *)arg0 + 0x28) = 2;
            *(f32 *)((u8 *)arg0 + 0x18) = 2.0f;
            func_80800834_chjiggygamenew(arg0);
        }
        break;
    case 2:
        if (timer_reachedZero_dupe((f32 *)((u8 *)arg0 + 0x18)) != 0) {
            func_80800AF8_chjiggygamenew(arg0);
            func_800FC74C(0x31);
            func_800FC6B0(0x83);
            func_800FCA90(0x83);
            if (_sujiggy_entrypoint_21() != 0) {
                if (flag_getValue(0xD49) == 0) {
                    func_800C082C(0);
                    _subaddiedialog_entrypoint_11(*(Unk80132ED0 **)arg0, 0x155F, 0x4C7, 0, 0x97);
                    func_800C082C(1);
                    *(s32 *)((u8 *)arg0 + 0x28) = 3;
                } else if (_sujiggy_entrypoint_24() != 0) {
                    func_800C082C(0);
                    _subaddiedialog_entrypoint_11(*(Unk80132ED0 **)arg0, 0x1560, 0x4C7, 0, 0x97);
                    func_800C082C(1);
                    *(s32 *)((u8 *)arg0 + 0x28) = 3;
                } else {
                    func_80801E4C_chjiggygamenew(arg0, 0);
                }
            } else {
                if (flag_getValue(0xD49) == 0) {
                    func_800C082C(0);
                    _subaddiedialog_entrypoint_11(*(Unk80132ED0 **)arg0, 0x14F9, 0x4C7, 0, 0x97);
                    func_800C082C(1);
                    *(s32 *)((u8 *)arg0 + 0x28) = 3;
                } else if (_sujiggy_entrypoint_18() != 0) {
                    func_800C082C(0);
                    _subaddiedialog_entrypoint_11(*(Unk80132ED0 **)arg0, 0x1554, 0x4C7, 0, 0x97);
                    func_800C082C(1);
                    *(s32 *)((u8 *)arg0 + 0x28) = 3;
                } else {
                    func_80801E4C_chjiggygamenew(arg0, 0);
                }
            }
        }
        break;
    case 4:
        func_800C082C(0);
        _subaddiedialog_entrypoint_11(*(Unk80132ED0 **)arg0, 0x1555, 0x4C6, 0, 0x97);
        func_800C082C(1);
        *(s32 *)((u8 *)arg0 + 0x28) = 3;
        break;
    case 5:
        if (func_80801C20_chjiggygamenew((Unk80132ED0 *)arg0) != 0) {
            func_808004E0_chjiggygamenew(*(Unk80132ED0 **)arg0);
            func_80102424(func_80106790(*(Unk80132ED0 **)((u8 *)arg0 + 0x3C)), 7);
        } else if ((*(u32 *)((u8 *)arg0 + 0x64) & 0x100000) == 0) {
            now = osGetCount();
            prev = *(s32 *)((u8 *)arg0 + 0x1C);
            if ((s32)now < prev) {
                d = now - prev;
            } else {
                d = now - prev;
            }
            *(f32 *)((u8 *)arg0 + 0x18) = *(f32 *)((u8 *)arg0 + 0x18) - (f32)d * 0.0213333331f / 1000000.0f;
            *(u32 *)((u8 *)arg0 + 0x1C) = osGetCount();
            if (2.0f < *(f32 *)((u8 *)arg0 + 0x58)) {
                func_800FCD14(0x83, (s32)(131538.0f * *(f32 *)((u8 *)arg0 + 0x18) / *(f32 *)((u8 *)arg0 + 0x30) + 330000.0f));
            }
            if (*(f32 *)((u8 *)arg0 + 0x18) < -0.1f) {
                func_808006E0_chjiggygamenew(*(Unk80132ED0 **)arg0, 0xD4B, 0x14FB);
            } else {
                func_800CE980(4, *(f32 *)((u8 *)arg0 + 0x18), 0);
            }
        }
        break;
    case 7:
    case 8:
        if (func_80801C20_chjiggygamenew((Unk80132ED0 *)arg0) != 0) {
            if (func_800C0638() == 0) {
                if (*(s32 *)((u8 *)arg0 + 0x28) == 7) {
                    _sujiggy_entrypoint_11(*(s32 *)((u8 *)arg0 + 0x2C));
                } else {
                    _sujiggy_entrypoint_10();
                }
                *(s32 *)((u8 *)arg0 + 0x28) = 6;
            }
        }
        break;
    case 3:
    case 6:
    default:
        break;
    }
    func_80800CC0_chjiggygamenew(arg0);
}
#endif

void func_8080245C_chjiggygamenew(s32 arg0) 
{
}
extern f32 D_80803D10_chjiggygamenew[3];
extern f32 D_80803D1C_chjiggygamenew[3];
extern f32 D_80803D28_chjiggygamenew;

f32 func_80802464_chjiggygamenew(s32 arg0)
{
    func_800E41CC();
    func_800E3C8C(50.0f, 2000.0f);
    func_800E3BAC(D_80803D10_chjiggygamenew);
    func_800E3C30(D_80803D1C_chjiggygamenew);
    func_800E3CE8();
    func_800E44FC(arg0);
    return D_80803D28_chjiggygamenew;
}

void func_808024C8_chjiggygamenew(s32 arg0)
{
    func_800E4208();
    func_800E44FC(arg0);
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/func_808024F0_chjiggygamenew.s")
#else
// NONMATCHING: register allocation, stack slots and store scheduling differ
extern u8 func_800A9CD0(void);
extern void func_800DF830(s32);
extern void *asset_load(s32);
extern void *func_800DE498(Gfx **, f32 *, f32 *, f32, f32 *, void *);
extern void ml_vec3f_assign_value(f32 *, f32, f32, f32);
extern void func_800E7C28(Gfx **);
extern void func_800E7CF4(Gfx **);
extern void func_80102FDC(Actor *, f32);
extern void _fxkern_entrypoint_1(Gfx **, u32, char *);
extern void _fxkern_entrypoint_2(void);
extern void _fxkern_entrypoint_3(f32);
extern f32 ml_map_f(f32, f32, f32, f32, f32);
extern void graphics_setTextAlpha(s32);
extern void graphics_setTextPattern(s32);
extern char *func_800E71B8(char *);
extern void func_80803928_chjiggygamenew(Unk80132ED0 *, Gfx **);
extern void func_80803668_chjiggygamenew(Unk80132ED0 *, void *);

typedef struct {
    u8 pad0[0x21C];
    char rows[3][0x1E];
} ChJiggyGameNewRows;

void func_808024F0_chjiggygamenew(Actor *arg0, Gfx **arg1)
{
    u16 *addr;
    f32 sp7C;
    f32 sp70[3];
    f32 sp64[3];
    Gfx *gfx;
    s32 alpha;
    s32 i;
    s32 count;
    s32 j;
    s32 base;

    addr = func_800E81D0();
    if (addr == NULL) {
        return;
    }
    if (func_800A9CD0() != 1) {
        return;
    }
    sp7C = func_80802464_chjiggygamenew((s32)arg1);
    ml_vec3f_assign_value(sp70, 0.0f, 0.0f, 0.0f);
    ml_vec3f_assign_value(sp64, 0.0f, 0.0f, 0.0f);
    func_800DF830(1);
    func_800DE498(arg1, sp70, NULL, 1.0f, sp64, asset_load(0x866));
    func_800DE498(arg1, sp70, NULL, 1.0f, sp64, asset_load(0x865));
    gfx = (*arg1)++;
    gfx->words.w1 = 0;
    gfx->words.w0 = 0xE3001201;
    gfx = (*arg1)++;
    gfx->words.w1 = 0xC0;
    gfx->words.w0 = 0xE3001801;
    if (arg0->actorData[7] != 0) {
        func_80803928_chjiggygamenew((Unk80132ED0 *)arg0->actorData[7], arg1);
    }
    func_800E7C28(arg1);
    func_800E7CF4(arg1);
    gfx = (*arg1)++;
    gfx->words.w0 = 0xDB060010;
    gfx->words.w1 = osVirtualToPhysical(addr);
    func_80102FDC(arg0, sp7C);
    func_80101870(arg0, arg1);
    gfx = (*arg1)++;
    gfx->words.w1 = 0x2000;
    gfx->words.w0 = 0xE3001201;
    gfx = (*arg1)++;
    gfx->words.w1 = 0;
    gfx->words.w0 = 0xE3001801;
    func_80803668_chjiggygamenew(arg0->unk3C, arg1);
    arg0->actorData[2] = func_808019E0_chjiggygamenew((Unk80132ED0 *)arg0);
    func_808024C8_chjiggygamenew((s32)arg1);
    if (arg0->actorData[4] == 1 || arg0->actorData[4] == 2) {
        _fxkern_entrypoint_2();
        if (arg0->actorData[4] == 1) {
            alpha = 0xFF;
        } else {
            alpha = (s32)ml_map_f(*(f32 *)&arg0->actorData[0], 2.0f, 0.0f, 255.0f, 0.0f);
        }
        graphics_setTextAlpha(alpha);
        graphics_setTextPattern(0xC26);
        _fxkern_entrypoint_3(1.1f);
        count = 0;
        for (i = 0; i < 0x5A; i += 0x1E) {
            if (((ChJiggyGameNewRows *)actor_getAdditionalMem(arg0, 0))->pad0[i + 0x21C]) {
                count++;
            }
        }
        j = 0;
        if (((ChJiggyGameNewRows *)actor_getAdditionalMem(arg0, 0))->rows[0][0] != 0) {
            base = 0x78 - (count / 2) * 25;
            do {
                _fxkern_entrypoint_1(arg1, base + j * 25, func_800E71B8(((ChJiggyGameNewRows *)actor_getAdditionalMem(arg0, 0))->rows[j]));
                j++;
            } while (((ChJiggyGameNewRows *)actor_getAdditionalMem(arg0, 0))->rows[j][0] != 0 && j != 3);
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/func_80802858_chjiggygamenew.s")
#else
// NONMATCHING: delay-slot scheduling (a3 spill, addiu hoist), a dead `b; move v0,zero` at the end is missing, jump table labels
extern void _sujiggy_entrypoint_9(void);
extern s32 _sujiggy_entrypoint_19(void);
extern void _sujiggy_entrypoint_25(s32);

s32 func_80802858_chjiggygamenew(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    default:
        return 0;
    case 0x2E:
        switch (((s16 *)&arg2)[0]) {
        case 0x14F9:
        case 0x155F:
        case 0x1560:
            func_80801E4C_chjiggygamenew(arg0, 0);
            return 1;
        case 0x1554:
            if (((s16 *)&arg2)[1] == 1) {
                if (flag_getValue(0xD74) == 0) {
                    _subaddiedialog_entrypoint_11(*(Unk80132ED0 **)arg0, 0x1555, 0x4C7, 0, 0x97);
                    flag_setValueTrue(0xD74);
                    return 1;
                }
                func_80801E4C_chjiggygamenew(arg0, 1);
                return 1;
            }
            func_80801E4C_chjiggygamenew(arg0, 0);
            return 1;
        case 0x1555:
            func_80801E4C_chjiggygamenew(arg0, 1);
            return 1;
        case 0x14FA:
            _sujiggy_entrypoint_9();
            func_80800B88_chjiggygamenew(arg0);
        case 0x14FB:
        case 0x150B:
            if (((s16 *)&arg2)[1] == 1) {
                *(s32 *)((u8 *)arg0 + 0x28) = 7;
            } else {
                *(s32 *)((u8 *)arg0 + 0x28) = 8;
            }
            break;
        case 0x155E:
        case 0x1561:
        case 0x1562:
        case 0x1563:
        case 0x1564:
            func_80800B88_chjiggygamenew(arg0);
            _sujiggy_entrypoint_25(*(u32 *)((u8 *)arg0 + 0x6C) & 0x1FF);
            if (((s16 *)&arg2)[1] == 1) {
                *(s32 *)((u8 *)arg0 + 0x28) = 7;
            } else {
                *(s32 *)((u8 *)arg0 + 0x28) = 8;
            }
            break;
        case 0x1556:
        case 0x1557:
        case 0x1558:
        case 0x1559:
        case 0x155A:
        case 0x155B:
        case 0x155C:
        case 0x155D:
            break;
        }
        break;
    case 0x30:
        switch (((s16 *)&arg2)[0]) {
        case 0x14FA:
        case 0x14FB:
        case 0x14FC:
            return *(s32 *)((u8 *)arg0 + 0x2C) + 1;
        case 0x1554:
            return _sujiggy_entrypoint_19();
        case 0x14F9:
            return _sujiggy_entrypoint_24();
        case 0x1561:
        case 0x1564:
            if (((s16 *)&arg2)[1] != 0) {
                return _sujiggy_entrypoint_24();
            }
            return *(u32 *)((u8 *)arg0 + 0x6C) & 0x1FF;
        case 0x1563:
            return _sujiggy_entrypoint_24();
        case 0x1560:
        case 0x1562:
            return _sujiggy_entrypoint_24();
        case 0x1555:
        case 0x1556:
        case 0x1557:
        case 0x1558:
        case 0x1559:
        case 0x155A:
        case 0x155B:
        case 0x155C:
        case 0x155D:
        case 0x155E:
        case 0x155F:
            break;
        }
        break;
    }
    return 1;
}
#endif

extern Actor* func_80108474(u32, f32*, s32);
extern Actor* func_80108528(s32, f32[3], s32, Actor**);
extern void func_800EC828(void);
extern f32 D_80803DCC_chjiggygamenew[];
extern f32 D_80803DD8_chjiggygamenew[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/chjiggygamenew_entrypoint_1.s")
#else
// NONMATCHING: second actor spilled at sp+0x20 instead of sp+0x1C
void chjiggygamenew_entrypoint_1(void)
{
    Actor *first;
    Actor *second;
    Actor *third;

    D_80803DCC_chjiggygamenew[2] = 0.0f;
    D_80803DCC_chjiggygamenew[1] = D_80803DCC_chjiggygamenew[2];
    D_80803DCC_chjiggygamenew[0] = D_80803DCC_chjiggygamenew[2];
    first = func_80108474(0x1DF, D_80803DCC_chjiggygamenew, 0);
    second = func_80108528(0x1E2, D_80803DD8_chjiggygamenew, 0, &first);
    first->unk3C = second->unk0;
    second->unk3C = first->unk0;
    third = func_80108528(0x1DE, first->position, 0, &first);
    first->actorData[7] = (u32)third->unk0;
    third->unk3C = first->unk0;
    first->unk0->unk12_1 = 1;
    second->unk0->unk12_1 = 1;
    third->unk0->unk12_1 = 1;
    func_800EC828();
    func_800EC828();
    func_800EC828();
}
#endif

extern u8 D_80803DE4_chjiggygamenew[];
extern u8 D_80803DF8_chjiggygamenew[];
extern s32 func_80014F00(void);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/chjiggygamenew_entrypoint_2.s")
#else
// NONMATCHING: table bytes read as D_80803DF8+1/+3/+5 here vs separate D_80803DF9/DFB/DFD labels,
// register choice and instruction scheduling; same multu/addiu/sll/addu/lhu/sh sequence
void chjiggygamenew_entrypoint_2(void)
{
    u16 *t;
    u8 *tab;
    s32 i;
    s32 idx;

    t = (u16 *)func_80014F00();
    if (_glglobalsettings_entrypoint_3()) {
        tab = D_80803DF8_chjiggygamenew;
        idx = tab[1] * 0x130 + tab[0];
        t[idx] = t[idx - 1];
        idx = tab[3] * 0x130 + tab[2];
        t[idx] = t[idx - 1];
        idx = tab[5] * 0x130 + tab[4];
        t[idx] = t[idx - 1];
        tab += 6;
        idx = tab[1] * 0x130 + tab[0];
        t[idx] = t[idx - 1];
        idx = tab[3] * 0x130 + tab[2];
        t[idx] = t[idx - 1];
        idx = tab[5] * 0x130 + tab[4];
        t[idx] = t[idx - 1];
        idx = tab[7] * 0x130 + tab[6];
        t[idx] = t[idx - 1];
    } else {
        tab = D_80803DE4_chjiggygamenew;
        idx = tab[1] * 0x130 + tab[0];
        t[idx] = t[idx - 1];
        idx = tab[3] * 0x130 + tab[2];
        t[idx] = t[idx - 1];
        tab += 4;
        for (i = 0; i < 2; i++) {
            idx = tab[1] * 0x130 + tab[0];
            t[idx] = t[idx - 1];
            idx = tab[3] * 0x130 + tab[2];
            t[idx] = t[idx - 1];
            idx = tab[5] * 0x130 + tab[4];
            t[idx] = t[idx - 1];
            idx = tab[7] * 0x130 + tab[6];
            t[idx] = t[idx - 1];
            tab += 8;
        }
    }
}
#endif

extern ActorData D_80803E50_chjiggygamenew;
ActorData* chjiggygamenew_entrypoint_3()
{
    return &D_80803E50_chjiggygamenew;
}
extern u16 *func_800169A8();
extern void _subaddiefade_entrypoint_1(Actor *, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/func_80802E80_chjiggygamenew.s")
#else
// NONMATCHING: 0.18f loads from .rodata not the function's late_rodata label (earlier float functions still pragma'd); scheduling of the tail group
void func_80802E80_chjiggygamenew(Actor *arg0)
{
    u16 *pad;
    f32 *p;

    pad = func_800169A8();
    p = actor_getAdditionalMem(arg0, 0);
    ml_vec3f_copy(p, arg0->position);
    arg0->scale = 0.18f;
    arg0->rotation[0] = 59.0f;
    arg0->rotation[2] = 63.0f;
    arg0->rotation[1] = -6.0f;
    p[0xC] = 1.0f;
    p[0xD] = 1.0f;
    *(s32 *)(p + 0xA) = -1;
    *(s32 *)(p + 0xB) = -1;
    p[0xF] = 0.0f;
    p[0x10] = 0.0f;
    *(u32 *)(p + 0xE) = *pad;
    _subaddiefade_entrypoint_1(arg0, 0xB9);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/func_80802F3C_chjiggygamenew.s")
#else
// NONMATCHING: mem lives in saved register s1 instead of a stack slot (frame/registers differ), delay-slot scheduling of the -1 store, .rodata vs R_ float labels
extern u16 *func_800169A8(void);
extern f32 func_800D9004(void);
extern f32 func_80015D60(s32, s32, s32);
extern f32 mlAbsF(f32);
extern void ml_vec3f_sum(f32 *, f32 *, f32 *);
extern void func_800C3F14(s32, f32);
extern void func_800C3E88(s32);
extern void func_800FC660(s32);
extern void func_800C9E20(f32, u32 *, u32, u32);
extern void func_800FC63C(void);
extern s32 func_80101DDC(Actor *);
extern s32 _subaddieaudioquick_entrypoint_3(Actor *, f32 *, void *, f32);
extern s32 D_80803E98_chjiggygamenew;
extern s32 func_808007BC_chjiggygamenew(Unk80132ED0 *);
extern s32 func_80800030_chjiggygamenew(Unk80132ED0 *, s32);
extern s32 func_8080020C_chjiggygamenew(Unk80132ED0 *, s32);
extern void func_80800158_chjiggygamenew(Unk80132ED0 *);
extern void func_80800368_chjiggygamenew(Unk80132ED0 *);
extern void func_80800424_chjiggygamenew(Unk80132ED0 *);

void func_80802F3C_chjiggygamenew(Actor *arg0)
{
    u16 *p;
    f32 dt;
    u8 *mem;
    f32 fx;
    f32 fy;
    f32 v;
    s32 r;
    s32 x;
    s32 v3;
    s32 st;

    p = func_800169A8();
    dt = func_800D9004();
    mem = actor_getAdditionalMem(arg0, 0);
    st = (u32)*(u16 *)((u8 *)arg0 + 0x72) >> 10;
    if (st == 7 || st == 8) {
        return;
    }
    if (func_808007BC_chjiggygamenew(*(Unk80132ED0 **)((u8 *)arg0 + 0x3C)) == 0) {
        return;
    }
    st = (u32)*(u16 *)((u8 *)arg0 + 0x72) >> 10;
    if (st != 6) {
        fx = func_80015D60(((s8 *)p)[2], 7, 0x3B);
        fy = func_80015D60(((s8 *)p)[3], 7, 0x3D);
        if (fx == 0.0f || *(f32 *)(mem + 0x3C) * fx < 0.0f) {
            *(f32 *)(mem + 0x30) = 1.0f;
        } else {
            *(f32 *)(mem + 0x30) = *(f32 *)(mem + 0x30) * (1.0f + mlAbsF(fx * 0.1f));
        }
        if (fy == 0.0f || *(f32 *)(mem + 0x40) * fy < 0.0f) {
            *(f32 *)(mem + 0x34) = 1.0f;
        } else {
            *(f32 *)(mem + 0x34) = *(f32 *)(mem + 0x34) * (1.0f + mlAbsF(fy * 0.1f));
        }
        *(f32 *)(mem + 0x3C) = fx;
        *(f32 *)(mem + 0x40) = fy;
        *(f32 *)((u8 *)arg0 + 0x1C) = *(f32 *)((u8 *)arg0 + 0x1C) + fy * dt * 150.0f * *(f32 *)(mem + 0x34);
        *(f32 *)((u8 *)arg0 + 0x20) = *(f32 *)((u8 *)arg0 + 0x20) + fx * dt * 150.0f * *(f32 *)(mem + 0x30);
        v = *(f32 *)((u8 *)arg0 + 0x1C);
        if (((v < 110.0f) ? v : 110.0f) < -100.0f) {
            *(f32 *)((u8 *)arg0 + 0x1C) = -100.0f;
        } else {
            *(f32 *)((u8 *)arg0 + 0x1C) = (v < 110.0f) ? v : 110.0f;
        }
        v = *(f32 *)((u8 *)arg0 + 0x20);
        if (((v < 154.0f) ? v : 154.0f) < -135.0f) {
            *(f32 *)((u8 *)arg0 + 0x20) = -135.0f;
        } else {
            *(f32 *)((u8 *)arg0 + 0x20) = (v < 154.0f) ? v : 154.0f;
        }
        ml_vec3f_sum(arg0->position, (f32 *)mem, (f32 *)((u8 *)arg0 + 0x18));
        st = (u32)*(u16 *)((u8 *)arg0 + 0x72) >> 10;
    }
    if (st >= 2 && st < 5 && _sujiggy_entrypoint_21() != 0) {
        if ((*p & 2) && (*(u32 *)(mem + 0x38) & 2) == 0) {
            func_800C3F14(0x487, 0.9f);
            func_80102424(arg0, 3);
            func_80800368_chjiggygamenew(*(Unk80132ED0 **)((u8 *)arg0 + 0x3C));
        }
        if ((*p & 1) && (*(u32 *)(mem + 0x38) & 1) == 0) {
            func_800C3F14(0x487, 1.0f);
            func_80102424(arg0, 4);
            func_80800424_chjiggygamenew(*(Unk80132ED0 **)((u8 *)arg0 + 0x3C));
        }
    }
    *(s32 *)(mem + 0x2C) = func_8080000C_chjiggygamenew(*(Unk80132ED0 **)((u8 *)arg0 + 0x3C));
    switch ((u32)*(u16 *)((u8 *)arg0 + 0x72) >> 10) {
    case 1:
        v3 = *(s32 *)(mem + 0x2C);
        if (v3 > 0 && v3 < 0x29) {
            if ((*p & 0x8000) && (*(u32 *)(mem + 0x38) & 0x8000) == 0) {
                r = func_80800030_chjiggygamenew(*(Unk80132ED0 **)((u8 *)arg0 + 0x3C), v3 - 1);
                if (r != 0) {
                    *(s32 *)(mem + 0x28) = *(s32 *)(mem + 0x2C) - 1;
                    if (r == 1) {
                        func_800FC660(0x2F);
                    } else {
                        func_800C3E88(0x47F);
                    }
                    func_80102424(arg0, 2);
                    func_80800030_chjiggygamenew(*(Unk80132ED0 **)((u8 *)arg0 + 0x3C), *(s32 *)(mem + 0x2C) - 1);
                }
            }
        }
        break;
    case 2:
        if ((*p & 0x4000) && (*(u32 *)(mem + 0x38) & 0x4000) == 0) {
            func_80102424(arg0, 5);
            func_80800158_chjiggygamenew(*(Unk80132ED0 **)((u8 *)arg0 + 0x3C));
            func_800FC660(0x30);
            *(s32 *)(mem + 0x28) = -1;
            break;
        }
        v3 = *(s32 *)(mem + 0x2C);
        if (v3 >= 0x15 && v3 < 0x29) {
            if ((*p & 0x8000) && (*(u32 *)(mem + 0x38) & 0x8000) == 0) {
                r = func_8080020C_chjiggygamenew(*(Unk80132ED0 **)((u8 *)arg0 + 0x3C), v3 - 0x15);
                if (r == 1) {
                    x = 0xE;
                    *(s32 *)(mem + 0x28) = -1;
                    func_80102424(arg0, 6);
                } else if (r == 0) {
                    x = 0xF;
                    *(s32 *)(mem + 0x28) = -1;
                    func_80102424(arg0, 1);
                } else {
                    x = 0xF;
                }
                func_800C9E20(0.25f, (u32 *)func_800FC63C, x, 0x6590);
            }
        }
        break;
    case 3:
    case 4:
        if (func_80101DDC(arg0) != 0) {
            func_80102424(arg0, 2);
        }
        break;
    case 5:
        func_80102424(arg0, 1);
        break;
    case 6:
        _subaddieaudioquick_entrypoint_3(arg0, 0, &D_80803E98_chjiggygamenew, 0.5f);
        if (func_80101DDC(arg0) != 0) {
            func_80102424(arg0, 1);
        }
        break;
    case 7:
    case 8:
    default:
        break;
    }
    *(u32 *)(mem + 0x38) = *p;
}
#endif

void func_80803564_chjiggygamenew(s32 arg0) 
{
}
void func_8080356C_chjiggygamenew(Unk80132ED0 *arg0)
{
    func_80102424(func_80106790(arg0), 8);
}

void func_80803598_chjiggygamenew(Unk80132ED0 *arg0)
{
    func_80102424(func_80106790(arg0), 7);
}

void func_808035C4_chjiggygamenew(Unk80132ED0 *arg0, f32 *arg1)
{
    ml_vec3f_copy(arg1, (f32 *)((u8 *)actor_getAdditionalMem(func_80106790(arg0), 0) + 0xC));
}

void func_808035FC_chjiggygamenew(Unk80132ED0 *arg0, f32 *arg1)
{
    f32 *mem = actor_getAdditionalMem(func_80106790(arg0), 0);
    arg1[0] = mem[6];
    arg1[1] = mem[7];
}

s32 func_8080363C_chjiggygamenew(Unk80132ED0 *arg0)
{
    return func_80106790(arg0)->unk70_10 == 1;
}

extern int func_800E4140(s32, s32);
extern void func_800E7DE4(void *, s32, s32, s32, s32);
extern void ml_vec3f_add(f32[3], f32[3]);
extern f32 D_80803EA4_chjiggygamenew[];
extern f32 D_80803EB0_chjiggygamenew[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/func_80803668_chjiggygamenew.s")
#else
// NONMATCHING: frame 64 not 56 (spill slots 8 higher), .rodata vs R_ label for 650.0f
void func_80803668_chjiggygamenew(Unk80132ED0 *arg0, void *arg1)
{
    Actor *actor;
    u8 *mem;
    f32 size;
    f32 half;

    actor = func_80106790(arg0);
    mem = actor_getAdditionalMem(actor, 0);
    func_800E4140((s32)actor->position, (s32)(mem + 0x20));
    size = actor->scale * 650.0f;
    half = size / 2;
    func_800E7DE4(arg1, (s32)(*(f32 *)(mem + 0x20) - half), (s32)(*(f32 *)(mem + 0x24) - half), (s32)size, (s32)size);
    func_80101870(actor, arg1);
    if (actor->unk70_10 == 1) {
        ml_vec3f_copy((f32 *)(mem + 0xC), D_80803EA4_chjiggygamenew);
    } else {
        ml_vec3f_copy((f32 *)(mem + 0xC), D_80803EB0_chjiggygamenew);
    }
    ml_vec3f_add((f32 *)(mem + 0xC), actor->position);
    func_800E4140((s32)(mem + 0xC), (s32)(mem + 0x18));
}
#endif

extern ActorData D_80803EBC_chjiggygamenew;
ActorData* chjiggygamenew_entrypoint_4()
{
    return &D_80803EBC_chjiggygamenew;
}
extern void func_800EDE54(void *, void *, void *, f32);
extern void *func_8010649C(Actor *, s32);
extern f32 D_80803F04_chjiggygamenew[];
extern f32 D_80803F14_chjiggygamenew[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jiggy/gamenew/func_8080377C_chjiggygamenew.s")
#else
// NONMATCHING: 0.2f/0.05f load from .rodata not R_80803AD4/AD8 (earlier float functions still pragma'd); flag byte re-loaded instead of kept, beql chain order
void func_8080377C_chjiggygamenew(Actor *arg0)
{
    u8 *mem;
    u8 *flagtbl;
    s32 i;
    s32 cur;
    s32 old;

    mem = actor_getAdditionalMem(arg0, 0);
    if (!arg0->unk7C_12) {
        return;
    }
    if (arg0->unk90 == 0) {
        return;
    }
    if (!arg0->unk64_20) {
        for (i = 0; i < 0x14; i++) {
            func_800EDE54(func_8010649C(arg0, i + 0x190), D_80803F14_chjiggygamenew, D_80803F04_chjiggygamenew, 0.0f);
        }
        arg0->unk64_20 = 1;
    }
    cur = func_8080000C_chjiggygamenew(arg0->unk3C) - 0x15;
    flagtbl = mem;
    for (i = 0; i < 0x14; i++) {
        old = flagtbl[i];
        if (i == cur) {
            flagtbl[i] = 1;
        } else {
            flagtbl[i] = 0;
        }
        if (old != flagtbl[i]) {
            if (flagtbl[i] == 0) {
                func_800EDE54(func_8010649C(arg0, i + 0x190), D_80803F14_chjiggygamenew, D_80803F04_chjiggygamenew, 0.2f);
            } else if (flagtbl[i] == 1) {
                func_800EDE54(func_8010649C(arg0, i + 0x190), D_80803F04_chjiggygamenew, D_80803F14_chjiggygamenew, 0.05f);
            }
        }
    }
}
#endif

void func_80803928_chjiggygamenew(Unk80132ED0 *arg0, Gfx **gfx)
{
    u16 *addr;

    addr = func_800E81D0();
    if (addr != NULL) {
        gSPSegment((*gfx)++, 0x04, osVirtualToPhysical(addr));
        func_80101870(func_80106790(arg0), gfx);
    }
}
