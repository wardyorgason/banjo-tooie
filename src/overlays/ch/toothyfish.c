#include "common.h"

extern void func_808000E8_chtoothyfish(Actor*, s32);

/* prototypes and data for this unit's functions */
extern s32 rand_iBounded(s32, s32);
extern s32 func_800B53A4(s32);
extern s32 func_800BABB8(s32, f32*, f32*, f32, s32*);
extern void func_800BA568(s32, s16);
extern void func_800BA7C4(s32, f32, f32);
extern void func_800BA7FC(s32, f32, f32);
extern void func_800BA994(s32, s16, s16, s16, s16, s16, s16);
extern void func_800BA22C(s32, s32);
extern s32 D_80801814_chtoothyfish[];
extern s32 D_808018B8_chtoothyfish[];
extern void* actor_getAdditionalMem(Actor*, u32);
extern Unk80132ED0* _sueggmove_entrypoint_1(Actor*);
extern s32 _sueggmove_entrypoint_2(Actor*);
extern void func_80108B04(Actor*, u32);
extern void func_80800188_chtoothyfish(f32*, f32, f32, f32);
extern void func_8080096C_chtoothyfish(Actor*, Unk80132ED0*);
extern s32 func_80800908_chtoothyfish(s32);
extern void func_80800350_chtoothyfish(Actor*, u8*, s32);
extern void func_80800F6C_chtoothyfish(f32*, f32, f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/toothyfish/func_80800000_chtoothyfish.s")
#else
// NONMATCHING: s0/s1 swapped (byte pointer vs loop counter) and two addiu in the loop tail ordered differently
extern s32 flag_getValue(GameFlag);
extern s32 _subaddiesect_entrypoint_1(Actor*);

void func_80800000_chtoothyfish(Actor* arg0)
{
    u8* p;
    s32 i;
    s32 count;
    s32 v;

    p = actor_getAdditionalMem(arg0, 0);
    count = 0;
    for (i = 0; i < 5; i++) {
        v = flag_getValue(i + 0x4F6);
        p[i + 0x34] = v;
        if ((u8)v == 0) {
            count++;
        }
        p[i + 0x39] = 0;
        *(f32*)(p + i * 4 + 0x18) = 0.0f;
    }
    if (count == 0) {
        func_808000E8_chtoothyfish(arg0, 4);
    }
    *(s32*)(p + 0x2C) = 0;
    *(f32*)(p + 0x30) = 1.0f;
    arg0->unk6C_0 = _subaddiesect_entrypoint_1(arg0);
}
#endif

extern void func_80102424(Actor*, s32);
extern void func_800FC660(s32);
extern void _subaddieaudioquick_entrypoint_2(Actor*, f32*, s32*);
extern s32 D_80801760_chtoothyfish[];
extern s32 D_80801778_chtoothyfish[];

void func_808000E8_chtoothyfish(Actor* arg0, s32 arg1)
{
    if (arg1 != arg0->unk70_10) {
        func_80102424(arg0, arg1);
        switch (arg1) {
        case 1:
            break;
        case 2:
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801760_chtoothyfish);
            func_800FC660(0xE);
            break;
        case 3:
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801778_chtoothyfish);
            func_800FC660(0x10);
            break;
        case 4:
            break;
        }
    }
}

void func_80800188_chtoothyfish(f32* arg0, f32 arg1, f32 arg2, f32 arg3)
{
    s32 idx;
    s32 h;

    idx = rand_iBounded(0, 5);
    h = func_800B53A4(idx);
    func_800BABB8(h, arg0, NULL, 1.0f, D_80801814_chtoothyfish);
    func_800BA568(h, (s16)(s32)(arg0[1] + arg1));
    func_800BA7C4(h, 0.16f * arg2, 0.3f * arg2);
    func_800BA7FC(h, 0.45f * arg2, 0.6f * arg2);
    func_800BA994(h, -0x4B, (s16)(s32)(arg3 - 75.0f), 0x4B0, -0xF, (s16)(s32)(arg3 + 75.0f), 0x5DC);
    func_800BA22C(h, idx);
}

extern void _subaddieskeleton_entrypoint_2(Unk80132ED0*, s32, f32*);
extern void _subaddieaudioquick_entrypoint_4(Actor*, f32*, u32*, u32*);
extern u32 D_8080178C_chtoothyfish[];
extern u32 D_8080179C_chtoothyfish[];
extern u32 D_80801858_chtoothyfish[];
extern u32 D_80801864_chtoothyfish[];

void func_808002DC_chtoothyfish(Actor* arg0)
{
    f32 sp1C[3];

    if (arg0->unk7C_12) {
        _subaddieskeleton_entrypoint_2(arg0->unk0, 0xA, sp1C);
        _subaddieaudioquick_entrypoint_4(arg0, sp1C, D_8080178C_chtoothyfish, D_80801858_chtoothyfish);
        _subaddieaudioquick_entrypoint_4(arg0, sp1C, D_8080179C_chtoothyfish, D_80801864_chtoothyfish);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/toothyfish/func_80800350_chtoothyfish.s")
#else
// NONMATCHING: register allocation (t9/t0 vs t0/t1) and the lui a2 hoisted above the branch
extern u32 D_808017AC_chtoothyfish[];

void func_80800350_chtoothyfish(Actor* arg0, u8* arg1, s32 arg2)
{
    if (arg1[arg2 + 0x39] >= 0x1E) {
        func_80108B04(arg0, arg2);
        *(u8*)((u8*)arg0 + 0x74) |= 0x20;
    } else {
        ((void (*)(Actor*, f32*, u32*, s32))_subaddieaudioquick_entrypoint_2)(arg0, (f32*)((u8*)arg0 + 4), D_808017AC_chtoothyfish, arg2);
        *(f32*)(arg1 + arg2 * 4 + 0x18) = 1.0f;
    }
}
#endif

extern void func_808000E8_chtoothyfish(Actor*, s32);

void func_808003D4_chtoothyfish(Actor* arg0, u8* arg1)
{
    s32 i;
    s32 count;

    count = 0;
    for (i = 0; i < 5; i++) {
        if (arg1[i + 0x34] == 0) {
            count++;
        }
    }
    if (count != arg1[0x3E]) {
        if (count != 0) {
            func_808000E8_chtoothyfish(arg0, 2);
        } else {
            func_808000E8_chtoothyfish(arg0, 3);
        }
        arg1[0x3E] = count;
    }
}

void func_80800470_chtoothyfish(Actor* arg0)
{
    if (arg0->unk70_10 == 6) {
        func_808000E8_chtoothyfish(arg0, 5);
    }
}


#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/toothyfish/func_808004A4_chtoothyfish.s")
#else
// NONMATCHING: stack frame 8 bytes larger, float constants via .rodata vs R_ labels, register numbers, mul operand order
extern void func_8010A624(Actor*);
extern void func_8010A63C(Actor*);
extern f32 time_getDelta(void);
extern void func_80105A9C(Actor*, f32);
extern void func_80105834(Actor*);
extern f32 func_800F1DCC(f32, f32);
extern s32 func_8010262C(Unk80132ED0*, s32);
extern void func_800E0AFC(void*, u8, f32, f32, f32, f32);
extern void func_808003D4_chtoothyfish(Actor*, u8*);
extern s32 func_80101E14(Actor*, f32);
extern void func_800EEC30(f32*, f32, f32, f32);
extern void ml_vec3f_add(f32*, f32*);
extern void _sudeflect_entrypoint_0(f32*, f32, f32, s32);
extern s32 func_8010CAC0(f32*, s32);
extern s32 bs_getSplitStatus(void);
extern void func_800E39A8(void*, void*);
extern void _gcgoto_entrypoint_5(s32, s32, f32);
extern void func_80090358(f32*, f32, f32, f32);
extern void func_808002DC_chtoothyfish(Actor*);
extern s32 rand_percentChance(f32);
extern void _subaddieskeleton_entrypoint_2(Unk80132ED0*, s32, f32*);

void func_808004A4_chtoothyfish(Actor* arg0)
{
    u8* mem;
    f32 f;
    f32* q;
    s32 r;
    s32 i;
    f32* p;
    f32 sp50[3];
    f32 sp44[3];
    f32 sp38[3];

    mem = actor_getAdditionalMem(arg0, 0);
    if (arg0->unk64_19) {
        func_8010A624(arg0);
        f = *(f32*)(mem + 0x30);
    } else {
        func_8010A63C(arg0);
        f = *(f32*)(mem + 0x30);
        if (f < 1.0f) {
            f = *(f32*)(mem + 0x30) + 0.3f * time_getDelta();
            *(f32*)(mem + 0x30) = f;
        }
    }
    *(f32*)&arg0->actorData[3] = f * 200.0f;
    func_80105A9C(arg0, *(f32*)&arg0->actorData[3]);
    func_80105834(arg0);
    arg0->rotation[0] = 0.0f;
    arg0->rotation[1] += func_800F1DCC(arg0->unk54, arg0->rotation[1]) * 0.1f;
    r = func_8010262C(arg0->unk0, 5);
    if (r != 0) {
        q = (f32*)mem;
        for (i = 0; i < 5; i++) {
            f = q[6];
            if (f > 0.005f || f < -0.005f) {
                q[6] = f * -0.9f;
                f = q[6];
            }
            func_800E0AFC((void*)r, (u8)(0x5A - i), 1.0f, f * 15.0f, f * 15.0f, f * 0.0f);
            q++;
        }
    }
    if (arg0->unk74_29) {
        func_808003D4_chtoothyfish(arg0, mem);
    }
    switch (arg0->unk70_10) {
    case 1:
        break;
    case 2:
        if (func_80101E14(arg0, 0.999f) != 0) {
            func_808000E8_chtoothyfish(arg0, 1);
        }
        break;
    case 3:
        if (func_80101E14(arg0, 0.25f) != 0) {
            func_808000E8_chtoothyfish(arg0, 4);
        }
        break;
    case 4:
        func_800EEC30(sp50, -arg0->rotation[0] - 30.0f, arg0->rotation[1], arg0->scale * 80.0f);
        p = arg0->position;
        ml_vec3f_add(sp50, p);
        _sudeflect_entrypoint_0(sp50, arg0->scale * 70.0f, arg0->scale * 80.0f, 4);
        if (func_8010CAC0(sp50, (s32)(arg0->scale * 70.0f)) != 0) {
            if (bs_getSplitStatus() != 3) {
                func_800E39A8(mem, mem + 0xC);
                _gcgoto_entrypoint_5(0xF8, 1, arg0->rotation[1] + 180.0f);
                arg0->unk64_20 = 1;
                func_80090358(p, 4.0f, 0.0f, 0.0f);
                func_808000E8_chtoothyfish(arg0, 5);
            }
        }
        break;
    case 6:
        *(f32*)(mem + 0x30) = 0.0f;
        break;
    case 5:
        func_800EEC30(sp44, -arg0->rotation[0] - 20.0f, arg0->rotation[1], arg0->scale * 80.0f);
        ml_vec3f_add(sp44, arg0->position);
        if (func_8010CAC0(sp44, (s32)(arg0->scale * 150.0f)) == 0) {
            func_808000E8_chtoothyfish(arg0, 4);
        }
        break;
    }
    func_808002DC_chtoothyfish(arg0);
    if (arg0->unk7C_12) {
        if (rand_percentChance(0.03f) != 0 || (arg0->unk70_10 == 2 && rand_percentChance(0.1f) != 0)) {
            _subaddieskeleton_entrypoint_2(arg0->unk0, 6, sp38);
            func_80800188_chtoothyfish(sp38, 1000.0f, arg0->scale, arg0->rotation[1]);
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/toothyfish/func_80800908_chtoothyfish.s")
#else
// NONMATCHING: switch value in v0 (original t6), so the last test is bnel instead of bne
s32 func_80800908_chtoothyfish(s32 arg0) {
    s32 t = arg0 & 0x78000000;

    switch (t) {
        case 0x28000000:
            return 0;
        case 0x08000000:
            return 1;
        case 0x10000000:
            return 2;
        case 0x18000000:
            return 3;
        case 0x20000000:
            return 4;
    }
    return -1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/toothyfish/func_8080096C_chtoothyfish.s")
#else
// NONMATCHING: stack spill slots (t/idx at sp+0x18/0x20 vs 0x1C/0x18) and commutative addu operand order only
void func_8080096C_chtoothyfish(Actor* arg0, Unk80132ED0* arg1)
{
    u8* p;
    s32 idx;
    s32 a;
    s32 t;
    s32 b;

    p = actor_getAdditionalMem(arg0, 0);
    a = 1;
    t = 0;
    if (!arg0->unk7C_12) {
        return;
    }
    if (!arg1) {
        return;
    }
    switch (arg1->unk24_22) {
    case 0x26C:
        t = 0xA;
        break;
    case 0x26D:
        t = 0x14;
        break;
    case 0x26F:
        t = 0x1E;
        break;
    case 0x26E:
        t = 0x14;
        break;
    default:
        a = 0;
        break;
    }
    if (!t) {
        return;
    }
    if (!a) {
        return;
    }
    if (_sueggmove_entrypoint_1((Actor*)arg1) != arg0->unk0) {
        return;
    }
    idx = func_80800908_chtoothyfish(_sueggmove_entrypoint_2((Actor*)arg1));
    if (idx < 0) {
        return;
    }
    p[idx + 0x39] += t;
    if (t == 0x1E) {
        if (idx > 0) {
            b = idx - 1;
            if (!p[b + 0x34]) {
                p[b + 0x39] += 0xA;
                *(f32*)(p + b * 4 + 0x18) = 0.5f;
                if (p[b + 0x39] >= 0x1E) {
                    func_80108B04(arg0, b);
                }
            }
        }
        if (idx < 4) {
            b = idx + 1;
            if (!p[b + 0x34]) {
                p[b + 0x39] += 0xA;
                *(f32*)(p + b * 4 + 0x18) = 0.5f;
                if (p[b + 0x39] >= 0x1E) {
                    func_80108B04(arg0, b);
                }
            }
        }
    }
    if (!p[idx + 0x34]) {
        func_80800350_chtoothyfish(arg0, p, idx);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/toothyfish/func_80800B68_chtoothyfish.s")
#else
// NONMATCHING: register allocation (arg1 in s2, &sp38 hoisted into s2), frame 16 bytes larger, jump table label
extern s32 character_getActiveIndex(void);
extern void func_8010573C(Actor*, f32);
extern void func_80103014(Actor*);
extern void func_800EEC30(f32*, f32, f32, f32);
extern void ml_vec3f_add(f32*, f32*);
extern void ml_vec3f_assign_value(f32*, f32, f32, f32);
extern void func_800F8294(s32, f32*);
extern void func_800F832C(s32, f32*);
extern void func_800F608C(s32, s32);
extern void func_800F497C(s32);
extern void func_800F4A2C(s32, f32*);
extern void func_800F49A8(s32, s32);
extern void func_800F4A00(s32, s32);
extern void func_8010D5DC(void);
extern void func_800F49D4(s32, void (*)(void), Unk80132ED0*);
extern void func_800F4A8C(s32, f32*, f32);
extern void _capod_entrypoint_13(Unk80132ED0*, s32, s32, s32);
extern void func_801015D0(Actor*);
extern void func_800DF744(s32, s32);
extern void func_80801588_chtoothyfish(Actor*, s32);

s32 func_80800B68_chtoothyfish(Actor* arg0, s32 arg1, s32 arg2)
{
    u8* mem;
    f32 sp38[3];
    f32 sp2C[3];
    f32* p;
    s32 ch;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
    case 0x49:
        if (arg0->unk64_20) {
        ch = character_getActiveIndex();
        func_8010573C(arg0, 0.73f);
        func_80103014(arg0);
        func_800EEC30(sp38, -arg0->rotation[0], arg0->rotation[1], arg0->scale * 150.0f);
        p = arg0->position;
        ml_vec3f_add(sp38, p);
        ml_vec3f_assign_value(sp2C, 0.0f, arg0->rotation[1], 0.0f);
        func_800F8294(ch, sp38);
        func_800F832C(ch, sp2C);
        func_800F608C(ch, 5);
        func_800F497C(ch);
        func_800F4A2C(ch, sp38);
        func_800F49A8(ch, 1);
        func_800F4A00(ch, 1);
        func_800F49D4(ch, func_8010D5DC, arg0->unk0);
        func_800EEC30(sp38, -arg0->rotation[0], arg0->rotation[1], arg0->scale * 350.0f);
        ml_vec3f_add(sp38, p);
        func_800F4A8C(ch, sp38, 2.0f);
        *(f32*)(mem + 0x30) = 0.0f;
        arg0->unk64_20 = 0;
        *((u8*)arg0 + 0x79) |= 0xF0;
        arg0->unk64_19 = 1;
        arg0->unk58 = 5.0f;
        _capod_entrypoint_13(arg0->unk0, 0, 0x2E, 0xA4C);
        }
        return 1;
    case 0x32:
        arg0->unk64_19 = 0;
        return 1;
    case 0x3E:
        func_8080096C_chtoothyfish(arg0, (Unk80132ED0*)arg2);
        return 1;
    case 0x3D:
        func_80801588_chtoothyfish(arg0, arg2);
        return 1;
    case 0x1F:
        func_801015D0(arg0);
        for (i = 0; i < 5; i++) {
            if (mem[i + 0x34] != 0) {
                func_800DF744(i + 3, 0);
            } else {
                func_800DF744(i + 3, 1);
            }
        }
        return 1;
    default:
        return 0;
    }
}
#endif

extern ActorData D_80801870_chtoothyfish;
ActorData* chtoothyfish_entrypoint_0()
{
    return &D_80801870_chtoothyfish;
}
extern Actor* func_80106790(Unk80132ED0*);
extern f32 func_800F1DF4(f32*, f32*);
extern void func_800EFCD8(f32*, f32, f32);
extern void func_80103140(Actor*, u32, u16);
extern u32 D_808017C4_chtoothyfish[];

void func_80800E04_chtoothyfish(Actor* arg0)
{
    Actor* a;

    a = func_80106790(arg0->unk3C);
    _subaddieskeleton_entrypoint_2(arg0->unk3C, arg0->unk6C_0 + 4, arg0->position);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808017C4_chtoothyfish);
    arg0->scale = a->scale;
    arg0->rotation[2] = a->rotation[2];
    arg0->rotation[0] = a->rotation[0];
    func_800EFCD8((f32*)(arg0->actorData + 4), func_800F1DF4(a->position, arg0->position), 3000.0f);
    ((f32*)arg0->actorData)[5] = 200.0f;
    ((f32*)arg0->actorData)[7] = -1000.0f;
    func_80103140(arg0, (u16)(arg0->unk6C_0 + 0x73A), arg0->unk0->unk16);
}

void func_80800EDC_chtoothyfish(s32 arg0) 
{
}
extern f32 rand_fBounded(f32, f32);
extern void func_80101FDC(Actor*, u32);

void func_80800EE4_chtoothyfish(Actor* arg0, s32 arg1)
{
    func_80101FDC(arg0, arg1);
    switch (arg1) {
    case 2:
        arg0->unk50 = rand_fBounded(165.0f, 195.0f);
        break;
    case 4:
        arg0->unk50 = rand_fBounded(45.0f, 135.0f);
        break;
    }
}

void func_80800F6C_chtoothyfish(f32* arg0, f32 arg1, f32 arg2)
{
    s32 idx;
    s32 h;

    idx = rand_iBounded(0, 5);
    h = func_800B53A4(idx);
    func_800BABB8(h, arg0, NULL, 1.0f, D_808018B8_chtoothyfish);
    func_800BA568(h, (s16)(s32)(arg0[1] + arg1));
    func_800BA7C4(h, 0.08f * arg2, 0.15f * arg2);
    func_800BA7FC(h, 0.09f * arg2, 0.18f * arg2);
    func_800BA22C(h, idx);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/toothyfish/func_8080106C_chtoothyfish.s")
#else
// NONMATCHING: frame 16 bytes larger, register numbers / add operand order, float constants via .rodata vs R_ labels, jump table label
extern void ml_getScaledVec3f(f32*, f32*, f32);
extern void ml_vec3f_add(f32*, f32*);
extern s32 rand_percentChance(f32);
extern s32 _subaddie3d_entrypoint_0(f32*, s32, f32, f32*);
extern s32 func_80102D4C(Actor*, f32);
extern void func_80102B6C(Actor*, f32);
extern s32 func_80102CF4(Actor*, f32);
extern void func_80102B2C(Actor*, f32);
extern f32 time_getDelta(void);

#define TF(n) (*(f32*)&arg0->actorData[n])

void func_8080106C_chtoothyfish(Actor* arg0)
{
    f32 sp34[3];
    f32 dt;
    f32* pos;

    dt = time_getDelta();
    ml_getScaledVec3f(sp34, (f32*)&arg0->actorData[4], dt);
    switch (arg0->unk70_10) {
    case 1:
        pos = arg0->position;
        ml_vec3f_add(pos, sp34);
        TF(4) = TF(4) * 0.7f;
        TF(6) = TF(6) * 0.7f;
        TF(5) = TF(5) + TF(7) * dt;
        if (TF(5) < -50.0f) {
            func_80800EE4_chtoothyfish(arg0, 2);
        }
        arg0->rotation[0] = arg0->rotation[0] + 400.0f * dt;
        arg0->rotation[1] = arg0->rotation[1] + 200.0f * dt;
        if (rand_percentChance(0.2f) != 0) {
            func_80800F6C_chtoothyfish(pos, 200.0f, arg0->scale);
        }
        break;
    case 2:
        pos = arg0->position;
        ml_vec3f_add(pos, sp34);
        TF(4) = TF(4) * 0.7f;
        TF(6) = TF(6) * 0.7f;
        TF(5) = TF(5) + TF(7) * dt;
        if (_subaddie3d_entrypoint_0(pos, 0, arg0->scale * -200.0f, (f32*)&arg0->actorData[1]) != 0) {
            f32 y = arg0->position[1] + sp34[1];
            if (TF(1) + 20.0f * arg0->scale < y) {
                arg0->position[1] = y;
            } else {
                func_80800EE4_chtoothyfish(arg0, 4);
            }
        } else {
            if (func_80102D4C(arg0, 4.0f) != 0) {
                func_80800EE4_chtoothyfish(arg0, 3);
            } else {
                func_80102B6C(arg0, 4.0f);
            }
        }
        if (rand_percentChance(0.2f) != 0) {
            func_80800F6C_chtoothyfish(pos, 200.0f, arg0->scale);
        }
        break;
    case 3:
        TF(4) = TF(4) * 0.7f;
        TF(6) = TF(6) * 0.7f;
        TF(5) = TF(5) + TF(7) * dt;
        arg0->position[0] = arg0->position[0] + TF(4);
        arg0->position[2] = arg0->position[2] + TF(6);
        pos = arg0->position;
        if (_subaddie3d_entrypoint_0(pos, 0, arg0->scale * -200.0f, (f32*)&arg0->actorData[1]) != 0) {
            f32 y = arg0->position[1] + sp34[1];
            if (TF(1) + 50.0f * arg0->scale < y) {
                arg0->position[1] = y;
            } else {
                func_80800EE4_chtoothyfish(arg0, 4);
            }
        } else {
            arg0->position[1] = arg0->position[1] + sp34[1];
        }
        if (func_80102D4C(arg0, 3.0f) == 0) {
            func_80102B6C(arg0, 3.0f);
        }
        if (func_80102CF4(arg0, 3.0f) == 0) {
            func_80102B2C(arg0, 3.0f);
        }
        if (rand_percentChance(0.1f) != 0) {
            arg0->unk50 = rand_fBounded(140.0f, 220.0f);
        }
        if (rand_percentChance(0.1f) != 0) {
            arg0->unk54 = rand_fBounded(-90.0f, 90.0f) + arg0->rotation[1];
        }
        if (rand_percentChance(0.2f) != 0) {
            func_80800F6C_chtoothyfish(pos, 200.0f, arg0->scale);
        }
        break;
    case 4:
        if (TF(1) + 10.0f * arg0->scale < arg0->position[1]) {
            arg0->position[1] = arg0->position[1] + TF(5) * dt;
        } else if (arg0->position[1] < TF(1)) {
            arg0->position[1] = arg0->position[1] + 4.0f;
        }
        if (func_80102D4C(arg0, 8.0f) == 0) {
            func_80102B6C(arg0, 8.0f);
        } else {
            func_80800EE4_chtoothyfish(arg0, 5);
        }
        break;
    case 5:
        if (TF(1) + 10.0f * arg0->scale < arg0->position[1]) {
            arg0->position[1] = arg0->position[1] + TF(5) * dt;
        } else if (arg0->position[1] < TF(1) + 5.0f * arg0->scale) {
            arg0->position[1] = arg0->position[1] + 4.0f;
        } else {
            arg0->unk7C_14 = 0;
        }
        break;
    }
}
#endif

extern Actor* func_801084B0(s32, Actor**);
extern void flag_setValueTrue(GameFlag);

void func_80801588_chtoothyfish(Actor* arg0, s32 arg1)
{
    Actor* newActor;
    void* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    newActor = func_801084B0(0x310, &arg0);
    flag_setValueTrue(arg1 + 0x4F6);
    ((u8*)mem)[arg1 + 0x34] = 1;
    newActor->unk3C = arg0->unk0;
    newActor->unk6C_0 = arg1;
}

extern ActorData D_80801914_chtoothyfish;
ActorData* chtoothyfish_entrypoint_1()
{
    return &D_80801914_chtoothyfish;
}
