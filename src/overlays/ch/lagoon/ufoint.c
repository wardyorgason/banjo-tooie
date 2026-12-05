#include "common.h"

void ml_vec3f_clear(f32*);
s32 flag_getValue(s32);
void* actor_getAdditionalMem(Actor*, u32);
s32 _glcutDll_entrypoint_20();
void _susubgame_entrypoint_0(Actor*, void*, s32);
void _susubgame_entrypoint_11(s32);
s32 _susubgame_entrypoint_2(Actor*, void*);
void _susubgame_entrypoint_4(Actor*, void*);
s32 _subaddiedialog_entrypoint_7(Actor*, s32, s32*);
Actor* _subaddiefind_entrypoint_2(s32, s32);
void _gcdialogcamera_entrypoint_3(f32*, f32);
void func_80102424(Actor*, s32);
void func_80101EE4(Actor*, f32);
f32 rand_f(void);
u8 func_800C4350(u8, f32*, s16*);
void func_800C4104(s32, f32, s32, f32*, f32, f32);
s32 func_800C8A98(void);
void func_800C8CB8(s32, f32*);
void func_8080000C_chlagoonufoint(Actor*, s32);
s32 func_8080078C_chlagoonufoint(void);
void func_80800E80_chlagoonufoint(Actor*, s32);
void func_808012A4_chlagoonufoint(Actor*);
void func_800FC63C(u32, u32);
Actor* func_80106790(Unk80132ED0*);
void _susubgame_entrypoint_6(Actor*, void*, s32, s32, s32);
void _subaddiedialog_entrypoint_11(Unk80132ED0*, u32, u32, f32*, u32);
void func_808004D8_chlagoonufoint(Unk80132ED0*, s32);
void flag_setValue(s32, s32);
void flag_setValueFalse(s32);
void flag_setValueTrue(s32);
void func_800CE8D8(s32, f32, s32);
void func_800CE88C(s32, s32);
void _susubgame_entrypoint_5(Actor*, void*, s32, s32, s32);
s32 _susubgame_entrypoint_3(Actor*, void*, s32, s32);
f32 time_getDelta(void);
f32 ml_map_f(f32, f32, f32, f32, f32);
void func_800C4B70(s32);
s32 _subaddieaudioloop_entrypoint_4(Actor*, f32*, u32, u32*);
void func_800C3FC0(s32, f32, s32);
s32 func_800CEAD0(s32);
s32 func_800BEA88(s32);
void _glid_entrypoint_0(s32, s32, void*, Unk80132ED0*);
extern s32 D_80801990_chlagoonufoint;
extern void _chlagoonufoint_entrypoint_5();

void func_800F3214(f32*, f32*, f32*, f32);
void func_800C8D4C(s32, f32*);
void func_800C8E84(s32, u32*);
extern f32 D_80801BB0_chlagoonufoint;
extern f32 D_80801BBC_chlagoonufoint;
extern void _chlagoonufoint_entrypoint_6();
extern s32 D_80801AF4_chlagoonufoint;
extern s32 D_80801AD8_chlagoonufoint;
extern s16 D_80801B10_chlagoonufoint;
extern f32 D_80801B58_chlagoonufoint;

extern ActorData D_80801948_chlagoonufoint;
ActorData* chlagoonufoint_entrypoint_0()
{
    return &D_80801948_chlagoonufoint;
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lagoon/ufoint/func_8080000C_chlagoonufoint.s")
#else
// NONMATCHING: register choice in the tail (t2/t5 vs t1/t3) and the -0.3333f constant comes from .rodata instead of the R_808018E0 slot
void func_8080000C_chlagoonufoint(Actor* arg0, s32 arg1)
{
    switch (arg1) {
    case 1:
        flag_setValueFalse(0);
        break;
    case 2:
        func_800CE8D8(0, 20.0f, 0x14);
        func_800CE88C(0, 1);
        break;
    case 4:
        func_800CE88C(0, 0);
        func_800FC63C(0x10, 0x6D60);
        _susubgame_entrypoint_6(arg0, actor_getAdditionalMem(arg0, 0), 8, 0x30, 0);
        _subaddiedialog_entrypoint_11(arg0->unk0, 0xFF5, 8, arg0->position, 0x62);
        flag_setValueTrue(0x9F0);
        break;
    case 3:
        arg0->unk79_4 = 0;
        func_800FC63C(0x17, 0x6D60);
        flag_setValueTrue(0);
        *(f32*)((u8*)arg0 + 0x28) = 0.0f;
        *(f32*)((u8*)arg0 + 0x2C) = -0.3333333433f;
        if (flag_getValue(0x9EF) == 0) {
            _susubgame_entrypoint_6(arg0, actor_getAdditionalMem(arg0, 0), 4, 0x30, 0);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0xFF4, 8, arg0->position, 0x62);
        }
        *(f32*)((u8*)arg0 + 0x58) = 3.0f;
        break;
    }
    *(u8*)((u8*)arg0 + 0x72) = (arg1 << 2) | (*(u8*)((u8*)arg0 + 0x72) & 0xFF03);
}
#endif

void func_808001A0_chlagoonufoint(Actor* arg0)
{
    ((f32*)&arg0->actorData[4])[-1] = 0.0f;
    ml_vec3f_clear((f32*)&arg0->actorData[4]);
    if ((flag_getValue(0x9F0) != 0) || (_glcutDll_entrypoint_20() != 0)) {
        arg0->unk79_4 = 4;
        ((f32*)&arg0->actorData[4])[-1] = 1.0f;
    } else {
        func_8080000C_chlagoonufoint(arg0, 1);
    }
    _susubgame_entrypoint_0(arg0, actor_getAdditionalMem(arg0, 0), 0);
    _susubgame_entrypoint_11(0);
}

void func_80800240_chlagoonufoint(Actor* arg0)
{
    if (_susubgame_entrypoint_2(arg0, actor_getAdditionalMem(arg0, 0)) != 0) {
        _susubgame_entrypoint_4(arg0, actor_getAdditionalMem(arg0, 0));
    }
    _susubgame_entrypoint_11(0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lagoon/ufoint/func_80800294_chlagoonufoint.s")
#else
// NONMATCHING: register choice/scheduling throughout, and the 20000.0f/0.4f/0.95f constants load from .rodata instead of the R_808018E4 slot
void func_80800294_chlagoonufoint(Actor* arg0)
{
    f32 delta;
    f32 f2;

    delta = time_getDelta();
    f2 = ((f32*)arg0->actorData)[5];
    if ((f2 != 0.0f) && ((((f32*)arg0->actorData)[3] += f2 * delta, (f2 > 0.0f) && (((f32*)arg0->actorData)[4] < ((f32*)arg0->actorData)[3])) || ((f2 < 0.0f) && (((f32*)arg0->actorData)[3] < ((f32*)arg0->actorData)[4])))) {
        ((f32*)arg0->actorData)[3] = ((f32*)arg0->actorData)[4];
        ((f32*)arg0->actorData)[5] = 0.0f;
    }
    if (((f32*)arg0->actorData)[3] != 0.0f) {
        func_800C4B70((s32)ml_map_f(((f32*)arg0->actorData)[4], 0.0f, 1.0f, 12000.0f, 20000.0f));
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, (u32*)&D_80801990_chlagoonufoint);
        if (((f32*)arg0->actorData)[6] <= 0.0f) {
            func_800C3FC0(0x67A, ml_map_f(((f32*)arg0->actorData)[4], 0.0f, 1.0f, 0.4f, 1.0f), 0x4650);
            ((f32*)arg0->actorData)[6] = ml_map_f(((f32*)arg0->actorData)[4], 0.0f, 1.0f, 0.95f, 0.25f);
        } else {
            ((f32*)arg0->actorData)[6] -= delta;
        }
    }
    switch (((u32)(*(u16*)((u8*)arg0 + 0x72))) >> 10) {
    case 2:
        if (((u32)(*(u8*)((u8*)arg0 + 0x79)) >> 4) == 4) {
            func_8080000C_chlagoonufoint(arg0, 4);
        } else if (func_800CEAD0(0) != 0) {
            func_8080000C_chlagoonufoint(arg0, 3);
        }
        break;
    case 3:
        arg0->unk58 -= time_getDelta();
        if (arg0->unk58 < 0.0f) {
            func_8080000C_chlagoonufoint(arg0, 1);
        }
        break;
    }
    _glid_entrypoint_0(func_800BEA88(0), 0x11, _chlagoonufoint_entrypoint_5, arg0->unk0);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lagoon/ufoint/func_808004D8_chlagoonufoint.s")
#else
// NONMATCHING: /4.0f folded to *0.25f (mul.s vs div.s), and the 0.3333f constant comes from .rodata+8 instead of the R_808018E8 slot (earlier float functions in this file are still pragmas)
void func_808004D8_chlagoonufoint(Unk80132ED0* arg0, s32 arg1)
{
    Actor* a;
    u32 idx;
    f32 two;

    a = func_80106790(arg0);
    a->unk79_4++;
    idx = a->unk79_4;
    two = 4.0f;
    *(f32*)((u8*)a + 0x28) = idx / two;
    *(f32*)((u8*)a + 0x2C) = 0.3333333433f;
    if (idx == 1) {
        if (flag_getValue(0x9EE) == 0) {
            _susubgame_entrypoint_6(a, actor_getAdditionalMem(a, 0), 0, 0x38, arg1);
            _subaddiedialog_entrypoint_11(a->unk0, 0xFF3, 0, a->position, 0x62);
        } else {
            func_8080000C_chlagoonufoint(a, 2);
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lagoon/ufoint/func_808005D0_chlagoonufoint.s")
#else
// NONMATCHING: all args spilled to home slots and reloaded in the original; ours keeps them in registers (frame 0x28 vs 0x20), plus bnel vs bne
s32 func_808005D0_chlagoonufoint(arg0, arg1, arg2)
Actor* arg0;
s32 arg1;
s16 arg2;
{
    switch (arg1) {
    case 0xB:
        if (arg2 != 0) {
            if (arg2 == 4) {
                flag_setValue(0x9EF, 1);
            }
            _susubgame_entrypoint_5(arg0, actor_getAdditionalMem(arg0, 0), 5, 1, 0);
            return 4;
        }
        return 3;
    case 0x2E:
        switch (arg2) {
        case 0xFF3:
            flag_setValue(0x9EE, 1);
            func_8080000C_chlagoonufoint(arg0, 2);
            _susubgame_entrypoint_4(arg0, actor_getAdditionalMem(arg0, 0));
            break;
        case 0xFF4:
        case 0xFF5:
            _susubgame_entrypoint_4(arg0, actor_getAdditionalMem(arg0, 0));
            break;
        }
        return 1;
    case 0x57:
        return _susubgame_entrypoint_3(arg0, actor_getAdditionalMem(arg0, 0), arg2 & 0xFFFF, (u32)(arg2 & 0xFFFF0000) >> 0x10);
    }
    return 0;
}
#endif

extern ActorData D_808019C0_chlagoonufoint;
ActorData* chlagoonufoint_entrypoint_1()
{
    return &D_808019C0_chlagoonufoint;
}
extern ActorData D_80801A28_chlagoonufoint;
ActorData* chlagoonufoint_entrypoint_2()
{
    return &D_80801A28_chlagoonufoint;
}
extern ActorData D_80801A90_chlagoonufoint;
ActorData* chlagoonufoint_entrypoint_3()
{
    return &D_80801A90_chlagoonufoint;
}
void func_80800744_chlagoonufoint(Actor* arg0)
{
    s32* p;

    if (flag_getValue(0x9F0) != 0) {
        p = &D_80801AF4_chlagoonufoint;
    } else {
        p = &D_80801AD8_chlagoonufoint;
    }
    _subaddiedialog_entrypoint_7(arg0, (s32)((u8*)arg0 + 4), p);
}

s32 func_8080078C_chlagoonufoint(void)
{
    return *(s32*)_subaddiefind_entrypoint_2(0x1C5, 0);
}

void func_808007B4_chlagoonufoint(Actor* arg0)
{
    *(s32*)((u8*)arg0 + 0x3C) = func_8080078C_chlagoonufoint();
    if (_glcutDll_entrypoint_20() != 0) {
        func_80102424(arg0, 3);
    }
    if (arg0->unk6C_9 == 0x1C7) {
        func_80101EE4(arg0, rand_f());
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lagoon/ufoint/func_80800820_chlagoonufoint.s")
#else
// NONMATCHING: pointer reload after first call uses $t7 instead of $v1
s32 func_80800820_chlagoonufoint(Actor* arg0, f32* arg1)
{
    u8 t;

    t = arg0->unk5F;
    if (t == 0) {
        t = func_800C4350(0, arg1, &D_80801B10_chlagoonufoint);
        arg0->unk5F = t;
    }
    return func_800C4350(t, arg1, 0);
}
#endif

void func_80800878_chlagoonufoint(Actor* arg0, s32 arg1)
{
    func_800C4104(arg1, 1.0f, 0x55F0, (f32*)((u8*)arg0 + 4), 500.0f, 1000.0f);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lagoon/ufoint/func_808008C8_chlagoonufoint.s")
#else
// NONMATCHING: frame 96 vs 88 (locals 12 bytes higher), register numbers (v0/a1), bnezl vs bnez in the r computation, .rodata vs R_ labels
void func_8008FB10(f32*, f32, f32, f32);
s32 func_80101E4C(Actor*, f32*);
f32 func_80101F24(Actor*);
void func_800C8F64(s32, s32);
void _subaddieskeleton_entrypoint_3(Unk80132ED0*, s32, f32*);
void func_800EFE50(f32*, f32*, f32*, f32);
void ml_vec3f_copy(f32*, f32*);
void func_800C8FE0(s32, s32);
extern f32 D_80801B1C_chlagoonufoint;
extern f32 D_80801B2C_chlagoonufoint;
extern f32 D_80801B38_chlagoonufoint;
extern f32 D_80801B44_chlagoonufoint;
extern f32 D_80801B50_chlagoonufoint;
void func_80800744_chlagoonufoint(Actor*);
s32 func_80800820_chlagoonufoint(Actor*, f32*);
void func_808008C8_chlagoonufoint(Actor* arg0)
{
    s32* mem;
    f32 b[3];
    f32 a[3];
    f32 c[3];
    f32 f;
    s32 v;
    s32 r;

    func_8008FB10(arg0->position, 240.0f, 0.0f, 100.0f);
    switch (((u32)(*(u16*)((u8*)arg0 + 0x72))) >> 10) {
    case 1:
        func_80800744_chlagoonufoint(arg0);
        /* fall through */
    case 2:
        switch (arg0->unk6C_9) {
        case 0x1C6:
            if (func_80101E4C(arg0, &D_80801B1C_chlagoonufoint) != 0) {
                func_80800878_chlagoonufoint(arg0, 0x5C1);
            }
            break;
        case 0x1C7:
            if (func_80101E4C(arg0, &D_80801B2C_chlagoonufoint) != 0) {
                func_80800878_chlagoonufoint(arg0, 0x5BF);
            }
            break;
        default:
            if (func_80101E4C(arg0, &D_80801B38_chlagoonufoint) != 0) {
                func_80800878_chlagoonufoint(arg0, 0x5C0);
            }
            break;
        }
        if (flag_getValue(0x9F0) != 0) {
            func_80102424(arg0, 3);
            if (arg0->unk6C_9 == 0x1C7) {
                func_80101EE4(arg0, rand_f());
            }
        }
        break;
    case 3:
        if (arg0->unk6C_9 == 0x1C7) {
            f = func_80101F24(arg0);
            arg0->unk79_4 = 0;
            arg0->unk6C_0 = 0;
            if (0.05f < f && f < 0.120000005f) {
                arg0->unk79_4 = 1;
            } else if (0.23f < f && f < 0.30f) {
                arg0->unk6C_0 = 1;
            } else if ((0.39f < f && f < 0.450000018f) || (0.48f < f && f < 0.539999962f) || (0.580000043f < f && f < 0.64f)) {
                arg0->unk6C_0 = 1;
                arg0->unk79_4 = arg0->unk6C_0;
            }
            mem = actor_getAdditionalMem(arg0, 0);
            if (*mem == 0) {
                *mem = func_800C8A98();
                func_800C8E84(*mem, (u32*)&D_80801B44_chlagoonufoint);
                func_800C8D4C(*mem, &D_80801B50_chlagoonufoint);
                func_800C8F64(*mem, 1);
            }
            _subaddieskeleton_entrypoint_3(arg0->unk0, 4, a);
            _subaddieskeleton_entrypoint_3(arg0->unk0, 5, b);
            v = arg0->unk79_4;
            if (v != 0 && arg0->unk6C_0 != 0) {
                func_800EFE50(c, b, a, 0.5f);
            } else if (v != 0) {
                ml_vec3f_copy(c, b);
            } else {
                ml_vec3f_copy(c, a);
            }
            func_800C8CB8(*mem, c);
            r = 0;
            if ((arg0->unk79_4 != 0) || (arg0->unk6C_0 != 0)) {
                r = 1;
            }
            func_800C8FE0(*mem, r);
            if ((arg0->unk79_4 != 0) || (arg0->unk6C_0 != 0)) {
                func_80800820_chlagoonufoint(arg0, c);
            }
        }
        func_80800744_chlagoonufoint(arg0);
        break;
    }
}
#endif

void func_800DF3E0(void);
void func_800DF744(s32, s32);
void func_800DF5D8(u32, u32, u32, s32);
void func_80101870(Actor*, void*);
void func_80800CD4_chlagoonufoint(Actor* arg0, void* arg1)
{
    s32 c;

    func_800DF3E0();
    switch (arg0->unk6C_9) {
    case 0x1C6:
        func_800DF744(3, 1);
        func_800DF744(4, 1);
        break;
    case 0x1C7:
        func_800DF744(6, 1);
        func_800DF744(7, 1);
        func_800DF744(8, arg0->unk79_4);
        func_800DF744(9, arg0->unk6C_0);
        break;
    default:
        func_800DF744(5, 1);
        break;
    }
    if (arg0->unk3C != 0) {
        c = (s32)((*(f32*)((u8*)func_80106790(arg0->unk3C) + 0x24) * 0.8f + 0.2f) * 255.0f);
        func_800DF5D8(c, c, c, 0xFF);
    }
    func_80101870(arg0, arg1);
}

s32 func_80800E00_chlagoonufoint(Actor* arg0, s32 arg1, f32 arg2)
{
    switch (arg1) {
    case 0x2E:
        func_80102424(arg0, 1);
        break;
    case 0x52:
        _gcdialogcamera_entrypoint_3(&D_80801B58_chlagoonufoint, arg0->scale);
        break;
    default:
        return 0;
    }
    return 1;
}
extern ActorData D_80801B68_chlagoonufoint;
ActorData* chlagoonufoint_entrypoint_4()
{
    return &D_80801B68_chlagoonufoint;
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lagoon/ufoint/func_80800E80_chlagoonufoint.s")
#else
// NONMATCHING: register choice only (t1 vs t4), and the two float constants come from .rodata at 0x3C/0x40 instead of the R_8080191C/R_80801920 slots (earlier float functions in this file are still pragmas)
void func_80800E80_chlagoonufoint(Actor* arg0, s32 arg1)
{
    switch (arg1) {
    case 2:
        *(u16*)((u8*)arg0 + 0x6E) = (*(u16*)((u8*)arg0 + 0x6E) & 0xFE00) | 3;
        break;
    case 3:
        func_808004D8_chlagoonufoint(arg0->unk3C, arg0->unk0);
        *(f32*)((u8*)arg0 + 0x2C) = 0.3333333433f;
        break;
    case 4:
        *(f32*)((u8*)arg0 + 0x24) = 1.0f;
        break;
    case 5:
        arg0->unk79_4 = 0;
        *(f32*)((u8*)arg0 + 0x2C) = -0.3333333433f;
        break;
    }
    *(u8*)((u8*)arg0 + 0x72) = (arg1 << 2) | (*(u8*)((u8*)arg0 + 0x72) & 0xFF03);
}
#endif

void func_80800F48_chlagoonufoint(Actor* arg0)
{
    void* p;
    s32 v;

    p = actor_getAdditionalMem(arg0, 0);
    *(s32*)((u8*)arg0 + 0x3C) = func_8080078C_chlagoonufoint();
    *(f32*)((u8*)arg0 + 0x24) = 0.0f;
    ml_vec3f_clear((f32*)arg0->actorData);
    v = func_800C8A98();
    *(s32*)p = v;
    func_800C8CB8(v, (f32*)((u8*)arg0 + 4));
    if ((flag_getValue(0x9F0) != 0) || (_glcutDll_entrypoint_20() != 0)) {
        func_80800E80_chlagoonufoint(arg0, 4);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lagoon/ufoint/func_80800FD4_chlagoonufoint.s")
#else
// NONMATCHING: frame 0x58 vs 0x60 (stack slots shifted 8), clamp loop is bnel with a computed end ptr instead of a counter compare, register choices
void func_80800FD4_chlagoonufoint(Actor* arg0)
{
    f32 delta;
    f32 t;
    f32 v[5];
    void* mem;
    u8* p;
    s32 base;
    s32 m;

    delta = time_getDelta();
    t = *(f32*)((u8*)arg0 + 0x24) * delta;
    *(f32*)((u8*)arg0 + 0x18) += 640.0f * t;
    *(f32*)((u8*)arg0 + 0x1C) += 3200.0f * t;
    *(f32*)((u8*)arg0 + 0x20) += 2560.0f * t;
    p = (u8*)arg0;
    do {
        f32 f = *(f32*)(p + 0x18);
        if (16384.0f < f) {
            *(f32*)(p + 0x18) = f - 16384.0f;
        }
        p += 4;
    } while (p != (u8*)arg0 + 0xC);
    mem = actor_getAdditionalMem(arg0, 0);
    v[3] = *(f32*)((u8*)arg0 + 0x24) * 350.0f + 150.0f;
    v[4] = *(f32*)((u8*)arg0 + 0x24) * 350.0f + 250.0f;
    func_800F3214(v, &D_80801BB0_chlagoonufoint, &D_80801BBC_chlagoonufoint, *(f32*)((u8*)arg0 + 0x24));
    func_800C8D4C(*(s32*)mem, v + 3);
    func_800C8E84(*(s32*)mem, (u32*)v);
    switch (((u32)(*(u16*)((u8*)arg0 + 0x72))) >> 10) {
    case 2:
        base = arg0->unk6C_0 - 1;
        arg0->unk6C_0 = base;
        if (base == 0) {
            func_80800E80_chlagoonufoint(arg0, 1);
        }
        break;
    case 3:
        *(f32*)((u8*)arg0 + 0x24) += delta * *(f32*)((u8*)arg0 + 0x2C);
        if (1.0f < *(f32*)((u8*)arg0 + 0x24)) {
            func_80800E80_chlagoonufoint(arg0, 4);
        }
        break;
    case 4:
        if (flag_getValue(0) != 0) {
            func_80800E80_chlagoonufoint(arg0, 5);
        }
        break;
    case 5:
        *(f32*)((u8*)arg0 + 0x24) += delta * *(f32*)((u8*)arg0 + 0x2C);
        if (*(f32*)((u8*)arg0 + 0x24) < 0.0f) {
            func_80800E80_chlagoonufoint(arg0, 1);
        }
        break;
    }
    m = func_800BEA88(0);
    base = ((((u32)(*(u16*)((u8*)arg0 + 0x76))) >> 7) << 2) - 4;
    _glid_entrypoint_0(m, base + 1, _chlagoonufoint_entrypoint_5, arg0->unk0);
    _glid_entrypoint_0(m, base + 2, _chlagoonufoint_entrypoint_6, arg0->unk0);
    _glid_entrypoint_0(m, base + 3, _chlagoonufoint_entrypoint_6, arg0->unk0);
    _glid_entrypoint_0(m, base + 4, _chlagoonufoint_entrypoint_6, arg0->unk0);
}
#endif

extern s16 D_80801940_chlagoonufoint[];
void func_808012A4_chlagoonufoint(Actor* arg0)
{
    if (((u32)(*(u16*)((u8*)arg0 + 0x72)) >> 10) != 1) {
        return;
    }
    if (flag_getValue(0) != 0) {
        return;
    }
    arg0->unk79_4++;
    func_800FC63C(0xE, 0x6D60);
    if ((u32)arg0->unk79_4 == (u32)D_80801940_chlagoonufoint[((u32)(*(u16*)((u8*)arg0 + 0x76)) >> 7) - 1]) {
        func_80800E80_chlagoonufoint(arg0, 3);
    } else {
        func_80800E80_chlagoonufoint(arg0, 2);
    }
}

s32 func_8080135C_chlagoonufoint(Actor* arg0, s32 arg1, f32 arg2)
{
    switch (arg1) {
    case 0x40:
        func_808012A4_chlagoonufoint(arg0);
        break;
    default:
        return 0;
    }
    return 1;
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lagoon/ufoint/chlagoonufoint_entrypoint_5.s")
#else
// NONMATCHING: 0.8f/0.2f load from .rodata+68/+72 instead of the R_80801924/R_80801928 slots, plus tail scheduling
void chlagoonufoint_entrypoint_5(s32 arg0, u8* arg1, u8* arg2, s32 arg3, Unk80132ED0* arg4)
{
    Actor* a;
    f32 scale;
    u8* end;

    a = func_80106790(arg4);
    scale = *(f32*)((u8*)a + 0x24) * 0.8f + 0.2f;
    end = arg1 + (arg3 << 4);
    while (arg1 < end) {
        *(u8*)(arg2 + 0xC) = (u8)((f32)*(u8*)(arg1 + 0xC) * scale);
        *(u8*)(arg2 + 0xD) = (u8)((f32)*(u8*)(arg1 + 0xD) * scale);
        *(u8*)(arg2 + 0xE) = (u8)((f32)*(u8*)(arg1 + 0xE) * scale);
        arg1 += 16;
        arg2 += 16;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lagoon/ufoint/chlagoonufoint_entrypoint_6.s")
#else
// NONMATCHING: register allocation (end ptr in v1 vs a0), tail scheduling, and 0.8f/0.2f load from .rodata instead of R_8080192C/R_80801930
void chlagoonufoint_entrypoint_6(s32 arg0, u8* arg1, u8* arg2, s32 arg3, Unk80132ED0* arg4)
{
    Actor* a;
    f32 scale;
    s16 offset;
    u8* end;

    a = func_80106790(arg4);
    scale = *(f32*)((u8*)a + 0x24) * 0.8f + 0.2f;
    end = arg1 + (arg3 << 4);
    offset = (s16)(s32)*(f32*)((u8*)a + 0x14 + ((arg0 - 1) % 4) * 4);
    while (arg1 < end) {
        *(u8*)(arg2 + 0xC) = (u8)((f32)*(u8*)(arg1 + 0xC) * scale);
        *(u8*)(arg2 + 0xD) = (u8)((f32)*(u8*)(arg1 + 0xD) * scale);
        *(u8*)(arg2 + 0xE) = (u8)((f32)*(u8*)(arg1 + 0xE) * scale);
        *(s16*)(arg2 + 0xA) = *(s16*)(arg1 + 0xA) + offset;
        arg1 += 16;
        arg2 += 16;
    }
}
#endif
