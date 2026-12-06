#include "common.h"

/* prototypes */
void func_8080116C_chfirefx(Actor*, Actor*);
void func_80800AA8_chfirefx(Actor*);
s32 _subaddielink_entrypoint_4(s32*);
void _subaddielink_entrypoint_1(s32*, s32);
void _subaddielink_entrypoint_0(s32*);
void _subaddielink_entrypoint_3(void*);
void func_80800C18_chfirefx(Actor*);
void func_80800E9C_chfirefx(Actor*);
s32 chfirefx_entrypoint_5(Actor*, s32, s32);
void func_80103110(Actor*, u32);
void func_8010D254(f32*);
f32 ml_vec3f_distance_sq(f32*, f32*);
void* actor_getAdditionalMem(Actor*, u32);
s32 flag_getValue(s32);
void func_8010D640(f32*);
u8 func_800C4350(u8, f32*, s16*);
void func_800C3584(u8, f32, f32);
void func_800C3BDC(u8);
void _subaddieaudioloop_entrypoint_2(Actor*);
extern s16 D_80801290_chfirefx[];
void chfirefx_entrypoint_2(Actor*, f32, f32, s32, s32);
void *func_80100074(Actor*, u32, u32);
Actor *_subaddiefind_entrypoint_2(s32, s32);
s32 map_getCurrent(void);
void chfirefx_entrypoint_4(Actor*, void*);
s32 _chlightfader_entrypoint_1(s32, f32, s32);
s32 func_800C8A98(void);
void func_800C8CB8(s32, f32*);
void func_800C8E54(s32, f32, f32);
void func_800C8E84(s32, f32*);
void func_800C8F64(s32, s32);
s32 func_8010CAC0(f32*, s32);
s32 _subaddiezone_entrypoint_1(Actor*, s32);
f32 rand_fBounded(f32, f32);
void func_800F2F60(f32*, void*, f32);
void ml_vec3f_copy(f32*, f32*);
extern s32 D_808012A8_chfirefx[];
void chfirefx_entrypoint_3(Actor*);
u32 character_getActiveIndex(void);
s32 timer_reachedZero(f32*);
s32 func_800F6438(u32);
s32 func_800F6AA4(u32);
s32 func_800F6478(s32);
s32 func_8010CEF8(Actor*, s32);
s32 func_800F7B9C(s32, u32);
void _chhotwaterpoolbits_entrypoint_5(Actor*, f32);
s32 func_80800884_chfirefx(Actor*);
f32 time_getDelta(void);
void rare_memcpy(void*, void*, s32);
f32 func_800EFC7C(f32*, f32*);
void ml_getdiff_vec3f(f32*, f32*, f32*);
void ml_vec3f_set_length(f32*, f32);
f32 ml_max_f(f32, f32);
s32 func_800E3E8C(f32*, f32);
void *asset_load(s32);
void func_800E2588(u32);
void func_800E2594(void*, void*);
void func_800E24D8(s32);
void func_800E2A14(void*);
void func_800E2720(void*, s32, s32, f32*, f32*, s32);
void ml_vec3s_to_vec3f(f32*, s16*);
void ml_vec3f_add(f32*, f32*);
void ml_vec3f_assign_value(f32*, f32, f32, f32);

/* chfirefx memory block layout (guess: see notes) */
typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8[6];
} ChFireFxMem;

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8[3];
    /* 0x0E */ s16 unkE;
    /* 0x10 */ f32 unk10;
} ChFireFxEntry;

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ u16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s32 unk18[2];
    /* 0x20 */ ChFireFxEntry entries[1];
} ChFireFxMem4;

extern ActorData D_80801200_chfirefx;
ActorData* chfirefx_entrypoint_0()
{
    return &D_80801200_chfirefx;
}
extern ActorData D_80801248_chfirefx;
ActorData* chfirefx_entrypoint_1()
{
    return &D_80801248_chfirefx;
}
void func_80800018_chfirefx(Actor *arg0)
{
    s32 v;

    v = 0xD;
    if (arg0->unk74_6) {
        v = 0x2D;
    }
    arg0->unk74_6 = 0;
    chfirefx_entrypoint_2(arg0, arg0->scale, (f32)((u32)(*(u16 *)((u8 *)arg0 + 0x76)) >> 7), (s32)arg0->rotation[1], v);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/fx/chfirefx_entrypoint_2.s")
#else
// NONMATCHING: instruction scheduling of the init stores, .rodata vs R_ label
void chfirefx_entrypoint_2(Actor *arg0, f32 arg1, f32 arg2, s32 arg3, s32 arg4)
{
    ChFireFxMem4 *mem;
    Actor *found;
    s32 link;

    mem = func_80100074(arg0, 0, arg3 * 20 + 0x20);
    mem->unk8 = 0;
    mem->unkA = mem->unk8;
    mem->unkE = 0;
    mem->unk4 = arg1;
    mem->unk10 = arg4;
    mem->unkC = arg3;
    mem->unk12 = (s32)arg2;
    mem->unk14 = (u32)(arg1 * 150.0f);
    mem->unk16 = (u32)(arg1 * 850.0f);
    if ((arg4 & 8) && arg2 <= 70.0f) {
        mem->unkE = 1;
    }
    if (arg4 & 0x10) {
        mem->unkE = 1;
    }
    found = _subaddiefind_entrypoint_2(0x289, 0);
    if (found) {
        link = (s32)found->unk0;
    } else {
        link = 0;
    }
    _subaddielink_entrypoint_1(mem->unk18, link);
    arg0->unk64_20 = (map_getCurrent() == 0xED);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/fx/chfirefx_entrypoint_3.s")
#else
// NONMATCHING: frame size/stack slots, lim computed before func_800EFC7C call (f20 saved), branch-likely scheduling, .rodata vs R_ label
void chfirefx_entrypoint_3(Actor *arg0)
{
    ChFireFxMem4 *mem;
    ChFireFxEntry *e;
    ChFireFxEntry *base;
    u32 ch;
    s32 i;
    s32 n;
    f32 dt;
    f32 sp6C;
    f32 sp68;
    f32 sp38;
    f32 sp54[3];
    f32 sp48[3];
    f32 lim;

    mem = actor_getAdditionalMem(arg0, 0);
    ch = character_getActiveIndex();
    timer_reachedZero(&arg0->unk58);
    switch (arg0->unk70_10) {
    case 2:
        mem->unkA += 2;
        if (mem->unkA >= mem->unkC) {
            mem->unkA = mem->unkC;
        }
        if ((mem->unk10 & 4) && func_800F6438(ch) && !func_800F6AA4(ch) && func_800F6478(ch)
            && func_8010CEF8(arg0, mem->unk12) && func_800F7B9C(ch, 0x51) == 2) {
            _chhotwaterpoolbits_entrypoint_5(arg0, 0.75f);
        }
        break;
    case 1:
        mem->unkA -= 2;
        if (mem->unkA < 0) {
            mem->unkA = 0;
        }
        break;
    }
    if (func_80800884_chfirefx(arg0)) {
        dt = time_getDelta();
        base = mem->entries;
        e = base;
        sp6C = mem->unk4 * dt * 50.0f;
        sp68 = mem->unk4 * dt * 400.0f;
        for (i = 0; i < mem->unk8;) {
            sp38 = dt * 15.0f;
            e->unk0 += sp38;
            if ((s32)e->unk0 >= 9) {
                mem->unk8--;
                if (mem->unk8 > 0) {
                    rare_memcpy(e, &base[mem->unk8], 0x14);
                }
            } else {
                e->unk4 = (f32)e->unk4 + sp68;
                e->unk8[1] = (f32)e->unk8[1] + dt * (f32)e->unk4;
                ml_vec3s_to_vec3f(sp54, e->unk8);
                ml_vec3f_add(sp54, arg0->position);
                lim = 0.4f * (f32)mem->unk12;
                if (lim * lim < func_800EFC7C(sp54, arg0->position)) {
                    ml_getdiff_vec3f(sp48, arg0->position, sp54);
                    sp48[1] = 0.0f;
                    ml_vec3f_set_length(sp48, sp6C);
                    e->unk8[0] = (f32)e->unk8[0] + sp48[0];
                    e->unk8[2] = (f32)e->unk8[2] + sp48[2];
                }
                e++;
                i++;
            }
        }
    }
    if (mem->unk10 & 1) {
        func_80800C18_chfirefx(arg0);
    }
    func_80800E9C_chfirefx(arg0);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/fx/chfirefx_entrypoint_4.s")
#else
// NONMATCHING: register numbers (s0/s1), pos/sc stack slots swapped, e init scheduling, .rodata vs R_ label
void chfirefx_entrypoint_4(Actor *arg0, void *arg1)
{
    ChFireFxMem4 *mem;
    ChFireFxEntry *e;
    void *model;
    s32 i;
    f32 scale;
    f32 sc[3];
    f32 pos[3];

    mem = actor_getAdditionalMem(arg0, 0);
    if (func_800E3E8C(arg0->position, ml_max_f(75.0f, (f32)mem->unk12) * 2.5f * 0.6f)) {
        arg0->unk7C_12 = 1;
        e = mem->entries;
        if (mem->unk8 != 0) {
            model = asset_load(0x9CE);
            func_800E2588(1);
            func_800E2594(arg1, model);
            func_800E24D8(1);
            for (i = 0; i < mem->unk8; i++, e++) {
                scale = e->unk10 * mem->unk4 * 0.5f;
                ml_vec3s_to_vec3f(pos, e->unk8);
                ml_vec3f_add(pos, arg0->position);
                ml_vec3f_assign_value(sc, scale, scale, scale);
                func_800E2720(arg1, (s32)e->unk0, e->unk6, pos, sc, 0xC0);
            }
            func_800E2A14(arg1);
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/fx/chfirefx_entrypoint_5.s")
#else
// NONMATCHING: $v0/$v1 for the return temp, beqzl vs beqz, delay slot
s32 chfirefx_entrypoint_5(Actor *arg0, s32 arg1, s32 arg2)
{
    ChFireFxMem *mem;
    s32 ret;

    if (arg1 == 0x95) {
        mem = actor_getAdditionalMem(arg0, 0);
        _subaddielink_entrypoint_3((u8 *)mem + 0x18);
        mem->unk0 = 0;
        ret = 1;
        if (((u16 *)mem)[8] & 1) {
            func_80800C18_chfirefx(arg0);
        }
        ret = 1;
    } else {
        ret = 0;
    }
    return ret;
}
#endif

void chfirefx_entrypoint_6(Actor *arg0, s32 arg1, s32 arg2)
{
    ChFireFxMem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    *(s16 *)((u8 *)mem + 0x14) = *((s16 *)&arg1 + 1);
    *(s16 *)((u8 *)mem + 0x16) = *((s16 *)&arg2 + 1);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/fx/func_80800884_chfirefx.s")
#else
// NONMATCHING: s5/s6 register numbers swapped, .rodata vs R_ labels for the float constants
void func_800E3980(f32*);
f32 func_800F1DF4(f32*, f32*);
void ml_vec3f_getVecFromYaw(f32*, f32, f32);
void ml_vec3f_to_vec3s(s16*, f32*);
s32 rand_iBounded(s32, s32);
s32 rand_percentChance(f32);
s32 func_80800884_chfirefx(Actor *arg0)
{
    ChFireFxMem4 *mem;
    ChFireFxEntry *e;
    f32 dir[3];
    f32 vec[3];
    f32 yaw;
    f32 pitch;
    s32 cnt;

    mem = actor_getAdditionalMem(arg0, 0);
    cnt = 0;
    if (mem->unk8 >= mem->unkA) {
        return 1;
    }
    if (mem->unkE == 1) {
        if (arg0->unk58 != 0.0f) {
            return 1;
        }
        arg0->unk58 = 0.06f;
    }
    func_800E3980(dir);
    if (mem->unk8 < mem->unkA) {
        do {
            e = &mem->entries[mem->unk8];
            e->unk0 = 0.0f;
            e->unk4 = rand_iBounded(0x1E, 0x28) * mem->unk4;
            e->unk10 = rand_fBounded(0.8f, 1.2f);
            e->unk6 = rand_percentChance(0.5f);
            yaw = func_800F1DF4(arg0->position, dir);
            pitch = rand_fBounded(-90.0f, 90.0f);
            ml_vec3f_getVecFromYaw(vec, pitch + yaw, rand_fBounded((f32)mem->unk12 * 0.25f, (f32)mem->unk12));
            ml_vec3f_to_vec3s(e->unk8, vec);
            mem->unk8++;
            cnt++;
        } while (mem->unk8 < mem->unkA && cnt < 2);
    }
    return 1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/fx/func_80800AA8_chfirefx.s")
#else
// NONMATCHING: frame size 0x38 vs 0x40, and operand order, andi/sb order
void func_80800AA8_chfirefx(Actor *arg0)
{
    u16 *mem;
    s32 v;
    f32 sp30[3];
    u8 id;

    mem = actor_getAdditionalMem(arg0, 0);
    v = (arg0->unk70_10 == 2);
    if (arg0->unk64_20) {
        v = v & (flag_getValue(0) == 0);
    }
    func_8010D640(sp30);
    if (v) {
        if ((f32)(mem[0xB] * mem[0xB]) < ml_vec3f_distance_sq(sp30, arg0->position)) {
            v = 0;
        }
    }
    if (v) {
        id = arg0->unk5F;
        if (id == 0) {
            id = func_800C4350(id, arg0->position, D_80801290_chfirefx);
            arg0->unk5F = id;
        }
        if (id) {
            func_800C4350(id, arg0->position, 0);
            func_800C3584(arg0->unk5F, (f32)(u32)mem[0xA], (f32)(u32)mem[0xB]);
            func_800C3BDC(arg0->unk5F);
        }
    } else {
        _subaddieaudioloop_entrypoint_2(arg0);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/fx/func_80800C18_chfirefx.s")
#else
// NONMATCHING: register numbers (on in a1 vs v1), .rodata vs R_ labels
void func_80800C18_chfirefx(Actor *arg0)
{
    ChFireFxMem4 *mem;
    f32 sp48[3];
    s32 flag;
    s32 on;
    s32 id;
    f32 sp30[3];

    mem = actor_getAdditionalMem(arg0, 0);
    flag = 0;
    if (mem->unk8 == 0) {
        if (mem->unk0 != 0) {
            mem->unk0 = _chlightfader_entrypoint_1(mem->unk0, 1.6f, 1);
        }
        return;
    }
    if (mem->unk0 == 0) {
        id = 9;
        mem->unk0 = func_800C8A98();
        if (!(mem->unk10 & 0x20)) {
            id = 0xB;
        }
        func_800C8F64(mem->unk0, id);
        func_800C8E54(mem->unk0, ml_max_f(75.0f, (f32)mem->unk12) * 2.5f, ml_max_f(75.0f, (f32)mem->unk12) * 2.5f * 3.0f);
        ml_vec3f_copy(sp48, arg0->position);
        sp48[1] += (f32)mem->unk12 * 0.4f;
        func_800C8CB8(mem->unk0, sp48);
        flag = 1;
    }
    on = (arg0->unk7C_12 != 0);
    if (!on) {
        on = (func_8010CAC0(arg0->position, (s32)(ml_max_f(75.0f, (f32)mem->unk12) * 2.5f * 3.0f)) != 0);
    }
    if (arg0->unk78 != 0) {
        if (_subaddiezone_entrypoint_1(arg0, on) == 0) {
            on = 0;
        }
    }
    if (flag || on) {
        if (!arg0->unk74_5) {
            ml_vec3f_copy(sp48, arg0->position);
            sp48[1] += (f32)mem->unk12 * 0.4f;
            func_800C8CB8(mem->unk0, sp48);
        }
        func_800F2F60(sp30, D_808012A8_chfirefx, rand_fBounded(0.8f, 1.0f));
        func_800C8E84(mem->unk0, sp30);
    }
}
#endif

void func_80800E9C_chfirefx(Actor *arg0)
{
    Actor *mem;
    s32 temp;

    mem = actor_getAdditionalMem(arg0, 0);
    temp = _subaddielink_entrypoint_4((s32 *)((u8 *)mem + 0x18));
    if (temp == 0 || arg0->unk70_10 != 2) {
        func_80800AA8_chfirefx(arg0);
    } else {
        func_8080116C_chfirefx((Actor *)temp, arg0);
    }
}

void func_80800F00_chfirefx(Actor *arg0)
{
    ChFireFxMem *mem;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    for (i = 0; i < 0x80; i += 8) {
        _subaddielink_entrypoint_0((u8 *)mem + 8 + i);
    }
    mem->unk4 = 0;
    mem->unk0 = (s32)arg0->rotation[1];
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/fx/func_80800F7C_chfirefx.s")
#else
// NONMATCHING: frame 232 vs 224, stack slot offsets, register numbers (loop index/pointer), scheduling
void func_80800F7C_chfirefx(Actor *arg0)
{
    ChFireFxMem *mem;
    Actor *ptrs[16];
    f32 dist[16];
    f32 pos[3];
    f32 f;
    Actor *p;
    s32 n;
    s32 i;
    s32 j;

    mem = actor_getAdditionalMem(arg0, 0);
    n = 0;
    for (i = 0; i < mem->unk4; i++) {
        if ((ptrs[n] = (Actor *)_subaddielink_entrypoint_4((s32 *)((u8 *)mem + 8 + i * 8))) != NULL) {
            n++;
        }
    }
    func_80103110(arg0, 0);
    mem->unk4 = 0;
    if (n == 0) {
        return;
    }
    if (mem->unk0 >= n) {
        for (i = 0; i < n; i++) {
            func_80800AA8_chfirefx(ptrs[i]);
        }
    } else {
        func_8010D254(pos);
        for (i = 0; i < n; i++) {
            dist[i] = ml_vec3f_distance_sq(pos, ptrs[i]->position);
        }
        for (i = 1; i < n; i++) {
            for (j = i; j > 0 && dist[j] < dist[j - 1]; j--) {
                f = dist[j];
                dist[j] = dist[j - 1];
                dist[j - 1] = f;
                p = ptrs[j];
                ptrs[j] = ptrs[j - 1];
                ptrs[j - 1] = p;
            }
        }
        for (i = 0; i < mem->unk0; i++) {
            func_80800AA8_chfirefx(ptrs[i]);
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/fx/func_8080116C_chfirefx.s")
#else
// NONMATCHING: register numbers only ($t6/$t7/$t8 in the index arithmetic)
void func_8080116C_chfirefx(Actor *arg0, Actor *arg1)
{
    ChFireFxMem *mem;
    s32 idx;
    s32 val;

    mem = actor_getAdditionalMem(arg0, 0);
    idx = mem->unk4;
    val = arg1->unk0;
    mem->unk4 = idx + 1;
    _subaddielink_entrypoint_1((s32 *)((u8 *)mem + 8 + idx * 8), val);
    func_80103110(arg0, 1);
}
#endif
