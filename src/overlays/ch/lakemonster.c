#include "common.h"
#include "core2/1E691A0.h"
#include "core2/1EB3750.h"
#include "core2/1ECE0B0.h"
#include "core2/1EC8070.h"
#include "core2/1ED68A0.h"
#include "core2/1ED8C80.h"
#include "core2/1EE27C0.h"
#include "core2/1EE5DF0.h"
#include "core2/1EDA900.h"
#include "ch/switch.h"
#include "gc/goto.h"
#include "fx/ripple.h"
#include "su/baddiedialog.h"
#include "su/baddieaudioquick.h"

void func_8008F9C4(s32, f32);

void func_80801494_chlakemonster(Actor* arg0, s32 arg1);
void func_80801790_chlakemonster(Actor* arg0, s32 arg1);
s32 func_80801E60_chlakemonster(Actor* arg0, s32 arg1, s32 arg2);
s32 func_80801EEC_chlakemonster(Actor* arg0, s32 arg1, s32 arg2);
void func_80801EA8_chlakemonster(Actor* arg0);
void func_80800724_chlakemonster(Actor* arg0);
void func_8080064C_chlakemonster(Actor* arg0);
void func_808001C0_chlakemonster(Actor* arg0);
void func_80800A14_chlakemonster(Actor* arg0, s32 arg1, s32 arg2);
void func_80800838_chlakemonster(Actor* arg0);
s32 func_808016B0_chlakemonster();
s32 func_800B2768(s32 arg0);
s32 func_800AE0E8(s16 arg0);
s32 func_800AE080(s16 arg0);
void _dbmorph_entrypoint_4(s32, unkStruct80103CB8*, s32, s32, s32);
unkStruct80103CB8* func_80103CB8(Actor*, s32);

extern s32 D_80802044_chlakemonster;
extern s32 D_80802030_chlakemonster;
extern s32 D_8080229C_chlakemonster;
extern s32 D_80802174_chlakemonster[][2];
extern s32 D_80802178_chlakemonster[][2];

void func_80800000_chlakemonster(Actor* arg0)
{
    ml_vec3f_assign_value(arg0->position, 0.0f, -3050.0f, 0.0f);
    if (_glcutDll_entrypoint_20() != 0)
    {
        func_80801494_chlakemonster(arg0, 7);
    }
    else
    {
        func_80801494_chlakemonster(arg0, 1);
    }
}

void func_80800064_chlakemonster(Actor* arg0)
{
    func_80100074(arg0, 0, 0);
    func_800FDC28(0);
}

extern s32 D_808020E0_chlakemonster;
extern s32 D_8080224C_chlakemonster;
s32 _chlakemonster_entrypoint_1();

void func_80800090_chlakemonster(Actor* arg0, f32* arg1, f32* arg2, s32 arg3)
{
    s32 s;

    s = func_800B53A4(arg3);
    func_800BA7C4((unkStruct800BA198*)s, arg0->scale * 0.02f, arg0->scale * 0.15f);
    func_800BA7FC((unkStruct800BA198*)s, arg0->scale * 0.05f, arg0->scale * 0.1f);
    func_800BA994((unkStruct800BA198*)s, -0x2D, (s16)(arg0->rotation[1] - 25.0f), 0x19, -0x19, (s16)(arg0->rotation[1] + 25.0f), 0x4B);
    func_800BABB8(s, (f32*)((u8*)arg0 + 4), NULL, 1.0f, &D_808020E0_chlakemonster);
    func_800BA1D0(s, arg1, arg2, arg3);
}

extern s32 D_80802108_chlakemonster;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lakemonster/func_808001C0_chlakemonster.s")
#else
// NONMATCHING: one stack slot only (s at 0x44 vs 0x40)
void func_808001C0_chlakemonster(Actor* arg0)
{
    u8* mem;
    s32 s;
    f32 vec[3];

    mem = actor_getAdditionalMem(arg0, 0);
    s = func_800B53A4(2);
    ml_vec3f_copy(vec, (f32*)((u8*)arg0 + 0x28));
    ml_translateAngleDist_3D(vec, *(f32*)(mem + 0x20), *(f32*)(mem + 0x1C) - 30.0f, 150.0f);
    func_800BABB8(s, vec, NULL, 1.0f, &D_80802108_chlakemonster);
    func_800BA994((unkStruct800BA198*)s, (s16)(*(f32*)(mem + 0x20) - 10.0f), (s16)(*(f32*)(mem + 0x1C) - 10.0f),
                  (s16)(arg0->scale * 150.0f), (s16)(*(f32*)(mem + 0x20) + 10.0f), (s16)(*(f32*)(mem + 0x1C) + 10.0f),
                  (s16)(arg0->scale * 300.0f));
    func_800BA22C(s, 2);
}
#endif

extern s32 D_8080212C_chlakemonster;

void func_808002FC_chlakemonster(Actor* arg0)
{
    s32 s;
    f32* mem;

    s = func_800B53A4(6);
    mem = actor_getAdditionalMem(arg0, 0);
    func_800BABB8(s, (f32*)((u8*)arg0 + 0x28), NULL, 1.0f, &D_8080212C_chlakemonster);
    func_800BA994((unkStruct800BA198*)s, (s16)(mem[8] - 10.0f), (s16)(mem[7] - 10.0f), (s16)(arg0->scale * 100.0f),
                  (s16)(mem[8] + 10.0f), (s16)(mem[7] + 10.0f), (s16)(arg0->scale * 200.0f));
    func_800BA22C(s, 6);
}

extern s32 D_80802150_chlakemonster;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lakemonster/func_80800404_chlakemonster.s")
#else
// NONMATCHING: only the vec stack slot differs (0x4C vs 0x54)
void func_80800404_chlakemonster(Actor* arg0)
{
    s32 s;
    u8* mem;
    f32 vec[3];

    s = func_800B53A4(3);
    mem = actor_getAdditionalMem(arg0, 0);
    func_800DBEFC(arg0->unk0->unk4, 0xC, vec);
    func_800BABB8(s, vec, NULL, 1.0f, &D_80802150_chlakemonster);
    func_800BA994((unkStruct800BA198*)s, (s16)(*(f32*)(mem + 0x20) - 5.0f - 15.0f),
                  (s16)(*(f32*)(mem + 0x1C) - 5.0f - 25.0f), (s16)(arg0->scale * 50.0f),
                  (s16)(*(f32*)(mem + 0x20) + 5.0f - 15.0f), (s16)(*(f32*)(mem + 0x1C) + 5.0f - 25.0f),
                  (s16)(arg0->scale * 100.0f));
    func_800BA22C(s, 3);
    s = func_800B53A4(3);
    func_800DBEFC(arg0->unk0->unk4, 0xD, vec);
    func_800BABB8(s, vec, NULL, 1.0f, &D_80802150_chlakemonster);
    func_800BA994((unkStruct800BA198*)s, (s16)(*(f32*)(mem + 0x20) - 5.0f - 15.0f),
                  (s16)(*(f32*)(mem + 0x1C) - 5.0f + 25.0f), (s16)(arg0->scale * 50.0f),
                  (s16)(*(f32*)(mem + 0x20) + 5.0f - 15.0f), (s16)(*(f32*)(mem + 0x1C) + 5.0f + 25.0f),
                  (s16)(arg0->scale * 100.0f));
    func_800BA22C(s, 3);
}
#endif

void func_80800090_chlakemonster(Actor*, f32*, f32*, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lakemonster/func_8080064C_chlakemonster.s")
#else
// NONMATCHING: stack slots differ (idx at 56 vs 32; vectors at 32/44 vs 48/36) and addu operand order
void func_8080064C_chlakemonster(Actor* arg0)
{
    u8* mem;
    s32 idx;
    f32 sp24[3];
    f32 sp30[3];

    mem = actor_getAdditionalMem(arg0, 0);
    idx = rand_iBounded(4, 7);
    func_800DBEFC(arg0->unk0->unk4, D_80802174_chlakemonster[idx][0], sp30);
    func_800DBEFC(arg0->unk0->unk4, D_80802178_chlakemonster[idx][0], sp24);
    if (mem[0x3F] != 0)
    {
        ml_vec3f_add(sp30, (f32*)(mem + 0xC));
        ml_vec3f_add(sp24, (f32*)(mem + 0xC));
    }
    func_80800090_chlakemonster(arg0, sp30, sp24, rand_iBounded(1, 3) + mem[0x3E]);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lakemonster/func_80800724_chlakemonster.s")
#else
// NONMATCHING: frame 0x40 vs 0x48 and stack slots only (b/d slots swapped)
void func_800E02F8(void*, f32, s32, s32, s32, f32*);
void _dbmorph_entrypoint_3(s32, unkStruct80103CB8*, s32, s32, f32*);

void func_80800724_chlakemonster(Actor* arg0)
{
    s32 a;
    s16 c;
    u8* mem;
    s32 b;
    unkStruct80103CB8* d;

    a = func_801039E4(arg0->unk0);
    c = 0;
    mem = actor_getAdditionalMem(arg0, 0);
    switch ((u32)*(u16*)((u8*)arg0 + 0x72) >> 10)
    {
    case 2:
        c = 0x1F2;
        break;
    case 3:
        c = 0x1F3;
        break;
    case 4:
        c = 0x1F4;
        break;
    }
    if (c != 0)
    {
        func_800E02F8(asset_load(c), func_80101F24(arg0), 0, 0x2A, 0x2D, (f32*)(mem + 0x2C));
    }
    b = func_800B2768(a);
    d = func_80103CB8(arg0, a);
    _dbmorph_entrypoint_3(b, d, func_800B2840(a), 1, (f32*)(mem + 0x2C));
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lakemonster/func_80800838_chlakemonster.s")
#else
// NONMATCHING: only temporary register names differ (v1/t6/t7/t8 here, v0/t7/t8/t9 original)
void func_80800838_chlakemonster(Actor* arg0)
{
    s32 a;
    s32 b;
    unkStruct80103CB8* c;
    s32 d;

    a = func_801039E4(arg0->unk0);
    b = func_800B2768(a);
    c = func_80103CB8(arg0, a);
    d = func_800B2840(a);
    func_80800724_chlakemonster(arg0);
    func_801015D0(arg0);
    *(u8*)((u8*)c + 0x17) |= 1;
    if (func_800AE0E8(arg0->unk0->unk10) != 0)
    {
        _dbmorph_entrypoint_4(b, c, d, 1, func_800AE080(arg0->unk0->unk10));
    }
}
#endif

void func_808008E8_chlakemonster(Actor* arg0)
{
    f32* temp_v0;

    temp_v0 = actor_getAdditionalMem(arg0, 0);
    if (temp_v0[9] <= 0.0f)
    {
        _subaddieaudioquick_entrypoint_2(arg0, (f32*)((u8*)arg0 + 0x28), &D_80802030_chlakemonster);
        temp_v0[9] = 2.5f;
    }
    else
    {
        temp_v0[9] -= time_getDelta();
    }
}

void func_80800968_chlakemonster(Actor* arg0)
{
    f32* temp_v0;

    temp_v0 = actor_getAdditionalMem(arg0, 0);
    if (temp_v0[10] <= 0.0f)
    {
        _subaddieaudioquick_entrypoint_2(arg0, (f32*)((u8*)arg0 + 0x28), &D_80802044_chlakemonster);
        temp_v0[10] = 1.5f;
    }
}

void func_808009CC_chlakemonster(void)
{
    func_800F7C9C(character_getActiveIndex(), 0x95, 0x116, 0xA);
    _gcgoto_entrypoint_1(0x123, 1);
    flag_setValueTrue(0x6E8);
}

typedef struct {
    f32 v[5];
} LakeArr5;
typedef struct {
    f32 v[2];
} LakeArr2;

extern LakeArr5 D_808021B4_chlakemonster;
extern LakeArr2 D_808021C8_chlakemonster;
extern LakeArr5 D_808021D0_chlakemonster;
extern LakeArr2 D_808021E4_chlakemonster;
extern s32 D_80802058_chlakemonster;
extern s32 D_8080207C_chlakemonster;
void func_8009086C(s32);

void func_80800A14_chlakemonster(Actor* arg0, s32 arg1, s32 arg2)
{
    u8* mem;
    LakeArr5 a;
    LakeArr2 b;
    LakeArr5 c;
    LakeArr2 d;
    f32 t;

    mem = actor_getAdditionalMem(arg0, 0);
    if (arg2 != 0)
    {
        func_8080064C_chlakemonster(arg0);
    }
    if (!arg0->unk7C_12)
    {
        return;
    }
    a = D_808021B4_chlakemonster;
    b = D_808021C8_chlakemonster;
    c = D_808021D0_chlakemonster;
    d = D_808021E4_chlakemonster;
    t = func_80101F24(arg0);
    if (func_80101E4C(arg0, c.v))
    {
        _subaddieaudioquick_entrypoint_2(arg0, (f32*)((u8*)arg0 + 0x28), &D_80802058_chlakemonster);
        *(f32*)(mem + 0x18) = 0.85f;
    }
    else if (func_80101E4C(arg0, b.v))
    {
        func_808008E8_chlakemonster(arg0);
        func_808001C0_chlakemonster(arg0);
    }
    else if (func_80101E4C(arg0, a.v))
    {
        func_80800968_chlakemonster(arg0);
    }
    else if (func_80101E4C(arg0, d.v))
    {
    }
    else if (func_80101E14(arg0, 0.965f))
    {
        _subaddieaudioquick_entrypoint_2(arg0, (f32*)((u8*)arg0 + 0x28), &D_8080207C_chlakemonster);
        func_80018820(0, 2.0f, 0.25f);
        if (arg1 != 0)
        {
            event_sendToActorsOfType(0x501, 0xBC, 0);
        }
        else
        {
            *(u8*)(mem + 0x3D) = 1;
            func_8009086C(0);
        }
    }
    else if (func_80101DDC(arg0) != 0 && arg1 == 0)
    {
        func_808009CC_chlakemonster();
    }
    if (0.24f < t && t < 0.31f)
    {
        if (func_8001210C(0xF) != 0)
        {
            func_808001C0_chlakemonster(arg0);
        }
    }
}

typedef struct {
    f32 v[3];
} LakeArr3;
extern LakeArr3 D_808021EC_chlakemonster;
extern f32 D_808021F8_chlakemonster[];
extern s32 D_8080208C_chlakemonster;
extern s32 D_808020A4_chlakemonster;
extern f32 D_808020D4_chlakemonster[];
s32 func_80090298(void);
void func_80800404_chlakemonster(Actor*);
void func_80090840(f32*);
void func_800906B0(f32*);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lakemonster/func_80800C88_chlakemonster.s")
#else
// NONMATCHING: register allocation / frame 0x98 vs 0xA0, branch sense of some tests, rodata labels
void func_80800C88_chlakemonster(Actor* arg0)
{
    u8* mem;
    s32 flag;
    s32 st;
    s32 tf;
    s32 ab;
    s32 v3;
    f32 sp84[3];
    f32 sp78[3];
    f32 sp6C[3];
    f32 sp60[3];
    LakeArr3 sp48;
    f32 sp3C[3];
    f32 dt;
    f32 t;
    f32* p28;
    f32* p0C;

    mem = (u8*)actor_getAdditionalMem(arg0, 0);
    flag = 0;
    if (mem != NULL)
    {
        if (arg0->unk7C_12)
        {
            func_800DBEFC(arg0->unk0->unk4, 8, sp84);
            func_800DBEFC(arg0->unk0->unk4, 0xB, sp78);
            if (12000.0f < ml_vec3f_distance_sq(sp84, sp78))
            {
                if (mem[0x3E] == 0)
                {
                    mem[0x3E] = 10;
                }
                flag = 1;
            }
            p28 = (f32*)((u8*)arg0 + 0x28);
            func_800DBEFC(arg0->unk0->unk4, 5, p28);
            func_800DBEFC(arg0->unk0->unk4, 4, sp6C);
            ml_vec3f_add(p28, sp6C);
            ml_vec3f_apply_scale(p28, 0.5f);
            if (mem[0x3F] != 0)
            {
                p0C = (f32*)(mem + 0xC);
                ml_getdiff_vec3f(p0C, p28, (f32*)mem);
                ml_vec3f_copy((f32*)mem, p28);
                ml_vec3f_apply_scale(p0C, 2.0f);
                ml_vec3f_add(p28, p0C);
            }
            else
            {
                ml_vec3f_copy((f32*)mem, p28);
                mem[0x3F] = 1;
            }
            func_800DBEFC(arg0->unk0->unk4, 0xB, sp6C);
            func_800DBEFC(arg0->unk0->unk4, 8, sp60);
            ml_vec3f_add(sp6C, sp60);
            ml_vec3f_apply_scale(sp6C, 0.5f);
            *(f32*)(mem + 0x1C) = func_800F1DF4(p28, sp6C);
            *(f32*)(mem + 0x20) = -func_800F1828(p28, sp6C);
        }
        if (mem[0x3E] > 0)
        {
            mem[0x3E]--;
        }
    }
    switch (arg0->unk70_10)
    {
    case 1:
        if (func_8010CAC0(D_808020D4_chlakemonster, 0xBE))
        {
            if (func_80090248())
            {
                st = 6;
                tf = (activePlayer_getTransformationBit() == 1);
                ab = ability_getValue(0x15);
                if (tf && ab)
                {
                    st = 4;
                    if (flag_getValue(0x1B9) == 0)
                    {
                        _chintrotext_entrypoint_1(0x18B9, 2, 1, 0);
                        flag_setValueTrue(0x1B9);
                        st = 2;
                    }
                }
                func_80801494_chlakemonster(arg0, st);
            }
        }
        break;
    case 2:
        if (func_80090298())
        {
            func_80090840((f32*)((u8*)arg0 + 0x28));
        }
        func_80800A14_chlakemonster(arg0, 0, flag);
        if (arg0->unk7C_12)
        {
            if (mem[0x3D] != 0)
            {
                func_800907C0((f32*)((u8*)arg0 + 0x28));
            }
        }
        break;
    case 3:
        sp48 = D_808021EC_chlakemonster;
        if (flag != 0)
        {
            func_8080064C_chlakemonster(arg0);
        }
        if (func_80101E14(arg0, 0.4f))
        {
            func_808008E8_chlakemonster(arg0);
            func_808001C0_chlakemonster(arg0);
        }
        else if (func_80101E4C(arg0, sp48.v))
        {
            func_80800968_chlakemonster(arg0);
            func_808001C0_chlakemonster(arg0);
        }
        if (func_80101DDC(arg0))
        {
            func_80801494_chlakemonster(arg0, 5);
        }
        if (arg0->unk7C_12)
        {
            if (mem[0x3D] != 0)
            {
                ml_vec3f_copy(sp3C, (f32*)((u8*)arg0 + 0x28));
                sp3C[1] -= 275.0f;
                func_800906B0(sp3C);
                if (func_80101E14(arg0, 0.4f))
                {
                    func_80090708(0);
                    func_80090590(0x2F, D_808021F8_chlakemonster);
                    func_8009086C(1);
                    mem[0x3D] = 0;
                }
            }
        }
        break;
    case 4:
        if (func_80090298())
        {
            func_80090840((f32*)((u8*)arg0 + 0x28));
        }
        if (flag != 0)
        {
            func_8080064C_chlakemonster(arg0);
        }
        if (func_80101E14(arg0, 0.07f))
        {
            func_80800968_chlakemonster(arg0);
        }
        else if (func_80101E14(arg0, 0.8f))
        {
            _subaddieaudioquick_entrypoint_2(arg0, (f32*)((u8*)arg0 + 0x28), &D_8080207C_chlakemonster);
            mem[0x3D] = 1;
            func_8009086C(0);
        }
        else if (func_80101E14(arg0, 0.7f))
        {
            func_808008E8_chlakemonster(arg0);
        }
        else if (func_80101DDC(arg0))
        {
            func_808009CC_chlakemonster();
        }
        if (arg0->unk7C_12)
        {
            if (mem[0x3D] != 0)
            {
                func_800907C0((f32*)((u8*)arg0 + 0x28));
            }
        }
        break;
    case 5:
        if (func_8010CB84(D_808020D4_chlakemonster, 0xC8) == 0)
        {
            func_80801494_chlakemonster(arg0, 1);
        }
        break;
    case 7:
        func_80800A14_chlakemonster(arg0, 1, flag);
        break;
    case 6:
        break;
    }
    if (mem != NULL)
    {
        if (*(f32*)(mem + 0x24) > 0.0f)
        {
            *(f32*)(mem + 0x24) -= time_getDelta();
        }
        if (*(f32*)(mem + 0x28) > 0.0f)
        {
            *(f32*)(mem + 0x28) -= time_getDelta();
        }
        if (arg0->unk7C_12)
        {
            dt = time_getDelta();
            t = func_80101F24(arg0);
            if (*(f32*)(mem + 0x24) <= 0.0f && *(f32*)(mem + 0x28) <= 0.0f)
            {
                v3 = 0;
                ab = func_801022E4(arg0);
                if (ab == 0x169)
                {
                    if (t < 0.61f || 0.77f < t)
                    {
                        v3 = 1;
                    }
                }
                else if (ab == 0x1FD)
                {
                    v3 = 1;
                }
                else if (ab == 0x1FE)
                {
                    v3 = 1;
                }
                if (v3 != 0)
                {
                    if (*(f32*)(mem + 0x18) > 0.0f)
                    {
                        *(f32*)(mem + 0x18) -= dt;
                    }
                    else
                    {
                        *(f32*)(mem + 0x18) = 2.5f;
                        if (arg0->unk64_19)
                        {
                            _subaddieaudioquick_entrypoint_2(arg0, (f32*)((u8*)arg0 + 0x28), &D_8080208C_chlakemonster);
                            if (flag != 0)
                            {
                                func_808002FC_chlakemonster(arg0);
                            }
                            else
                            {
                                func_80800404_chlakemonster(arg0);
                            }
                            *(u8*)((u8*)arg0 + 0x65) &= ~8;
                        }
                        else
                        {
                            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_808020A4_chlakemonster);
                            *(u8*)((u8*)arg0 + 0x65) |= 8;
                        }
                    }
                }
            }
        }
    }
}
#endif

extern f32 D_808020D4_chlakemonster[];

void func_808013E8_chlakemonster(Actor* arg0)
{
    func_8008F8B0();
    func_8008F964(D_808020D4_chlakemonster);
    func_8008F8D8(0);
    func_8008F938(1);
    func_8008F904(func_8010D5DC, arg0->unk0);
    func_8008F9C4((s32)&D_808020D4_chlakemonster, 0.75f);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lakemonster/func_80801448_chlakemonster.s")
#else
// NONMATCHING: only temporary register names differ (t9/t0 here, t0/t1 original)
void func_80801448_chlakemonster(Actor* arg0, u32 arg1, u32 arg2)
{
    arg2 |= 7;
    _subaddiedialog_entrypoint_11(arg0->unk0, arg1, arg2, arg0->position, 0xB3);
    *(u8*)((u8*)arg0 + 0x74) |= 0x40;
}
#endif

void func_80801448_chlakemonster(Actor*, u32, u32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lakemonster/func_80801494_chlakemonster.s")
#else
// NONMATCHING: temporary register numbers differ (t7/t8 vs t8/t9 etc.), jump table label
void func_80801494_chlakemonster(Actor* arg0, s32 arg1)
{
    u8* mem;

    mem = (u8*)actor_getAdditionalMem(arg0, 0);
    switch (arg0->unk70_10)
    {
    case 1:
        func_80100074(arg0, 0, 0x40);
        mem = (u8*)actor_getAdditionalMem(arg0, 0);
        mem[0x3C] = 0;
        mem[0x3D] = 0;
        mem[0x3E] = 0;
        *(f32*)(mem + 0x18) = 0.0f;
        func_80090658(1);
        *(u8*)((u8*)arg0 + 0x65) |= 1;
        break;
    case 2:
        func_800FDC28(0);
        break;
    }
    func_80102424(arg0, arg1);
    switch (arg1)
    {
    case 7:
        func_80101EE4(arg0, 0.35f);
        break;
    case 1:
        *(u8*)((u8*)arg0 + 0x65) &= ~1;
        func_80090658(0);
        func_80100074(arg0, 0, 0);
        break;
    case 2:
        func_808013E8_chlakemonster(arg0);
        func_800FDC28(1);
        _capod_entrypoint_13(arg0->unk0, NULL, 6, 0x20);
        break;
    case 3:
        _capod_entrypoint_13(arg0->unk0, NULL, 8, 0x10);
        func_800F7B9C(character_getActiveIndex(), 0x96);
        mem[0x3D] = 1;
        func_8009086C(0);
        func_80090658(0);
        func_80090708(2);
        break;
    case 4:
        func_808013E8_chlakemonster(arg0);
        _capod_entrypoint_13(arg0->unk0, NULL, 0xA, 0x20);
        break;
    case 5:
        *(u8*)((u8*)arg0 + 0x65) &= ~1;
        break;
    case 6:
        func_80090658(0);
        *(u8*)((u8*)arg0 + 0x65) &= ~1;
        if (ability_getValue(0x15) == 0)
        {
            func_80801448_chlakemonster(arg0, 0x1819, 0);
        }
        else
        {
            func_80801448_chlakemonster(arg0, 0x180E, 0);
        }
        break;
    case 0:
        break;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lakemonster/func_808016B0_chlakemonster.s")
#else
// NONMATCHING: branch-likely not used for the arg2 compare; original has duplicated/dead tail blocks
s32 func_808016B0_chlakemonster(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
    case 0x32:
        func_80090708(2);
        return 1;
    case 0x2E:
        *(u8*)((u8*)arg0 + 0x74) &= ~0x40;
        if (*(s16*)&arg2 == 0x180E)
        {
            func_80801494_chlakemonster(arg0, 5);
        }
        return 1;
    case 0x49:
        if (func_800DA9E4(0x6E8, 0) != 0)
        {
            func_80801494_chlakemonster(arg0, 3);
        }
        return 1;
    case 0x1F:
        func_80800838_chlakemonster(arg0);
        return 1;
    }
    return 0;
}
#endif

extern ActorData D_80802204_chlakemonster;
ActorData* chlakemonster_entrypoint_0()
{
    return &D_80802204_chlakemonster;
}

void func_80801790_chlakemonster(Actor* arg0, s32 arg1)
{
    func_80101FDC(arg0, arg1);
    switch ((u32)*(u16*)((u8*)arg0 + 0x72) >> 10)
    {
    case 1:
        arg0->position[1] = -1000.0f;
        break;
    case 3:
        *(u8*)((u8*)arg0 + 0x7E) &= ~0x40;
        arg0->position[1] = 0.0f;
        break;
    case 2:
        _capod_entrypoint_13(arg0->unk0, NULL, 0, 0x10);
        *(f32*)((u8*)arg0 + 0x34) = 0.0f;
        arg0->unk50 = 50.0f;
        break;
    }
}

void func_80801834_chlakemonster(Actor* arg0)
{
    ml_vec3f_copy((f32*)((u8*)arg0 + 0x18), arg0->position);
    ml_vec3f_assign_value(arg0->position, 0.0f, 0.0f, 0.0f);
    if (flag_getValue(0x187) != 0)
    {
        func_80801790_chlakemonster(arg0, 3);
    }
    else
    {
        func_80801790_chlakemonster(arg0, 1);
    }
}

void func_808018AC_chlakemonster(s32 arg0) 
{
}
void chlakemonster_entrypoint_1(s32 arg0, s32 arg1)
{
    _fxripple_entrypoint_0(0, arg1);
}

void chlakemonster_entrypoint_2(f32* arg0, f32* arg1, s32 arg2, f32 arg3)
{
    s32 s;

    s = func_800B53A4(6);
    func_800BA568((unkStruct800BA198*)s, (s16)arg3);
    func_800BA544((unkStruct800BA198*)s, (s32)_chlakemonster_entrypoint_1);
    if (rand_percentChance(0.5f))
    {
        arg1[0] -= 100.0f;
        arg0[0] -= 100.0f;
    }
    else
    {
        arg1[0] += 100.0f;
        arg0[0] += 100.0f;
    }
    func_800BABB8(s, arg1, NULL, 1.0f, &D_8080224C_chlakemonster);
    func_800BA1D0(s, arg0, arg1, 6);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lakemonster/chlakemonster_entrypoint_3.s")
#else
// NONMATCHING: arg0/arg1 swap between a1 and v1; a1 reload ordered before a0
void chlakemonster_entrypoint_3(f32* arg0, f32* arg1, s32 arg2, s32 arg3)
{
    s32 s;

    s = func_800B53A4(3);
    arg0[1] += 200.0f;
    arg1[1] += 200.0f;
    func_800BABB8(s, arg0, NULL, 1.0f, &D_8080229C_chlakemonster);
    func_800BA1D0(s, arg0, arg1, 3);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lakemonster/func_80801A60_chlakemonster.s")
#else
// NONMATCHING: frame size, float constant a3 arg built via rodata+mfc1, scheduling
void chlakemonster_entrypoint_3(f32*, f32*, s32, s32);
extern s32 D_808020BC_chlakemonster;
extern s16 D_808022C8_chlakemonster;

void func_80801A60_chlakemonster(Actor* arg0)
{
    f32 vec1[3];
    f32 vec2[3];
    f32 d;
    f32 s;
    s32 r;

    switch (arg0->unk70_10)
    {
    case 1:
        break;
    case 2:
        if (arg0->position[1] >= 0.0f)
        {
            func_80801790_chlakemonster(arg0, 3);
            return;
        }
        d = time_getDelta();
        s = arg0->unk50;
        arg0->unk50 = s + 5.0f;
        arg0->position[1] += d * s;
        if (func_8001210C(1) != 0)
        {
            vec1[1] = arg0->position[1] + -3050.0f;
            r = rand_iBounded(0, 3);
            vec2[1] = vec1[1];
            switch (r)
            {
            case 0:
                vec1[0] = 30.0f;
                vec1[2] = 735.0f;
                vec2[0] = 504.0f;
                vec2[2] = 1423.0f;
                chlakemonster_entrypoint_2(vec1, vec2, 0x42480000, -3050.0f);
                chlakemonster_entrypoint_3(vec1, vec2, 0x42480000, (s32)0xC53EA000);
                break;
            case 1:
                vec2[0] = 504.0f;
                vec2[2] = 1423.0f;
                vec1[0] = -194.0f;
                vec1[2] = 2263.0f;
                chlakemonster_entrypoint_2(vec1, vec2, 0x42480000, -3050.0f);
                chlakemonster_entrypoint_3(vec1, vec2, 0x42480000, (s32)0xC53EA000);
                break;
            case 2:
                vec1[0] = -194.0f;
                vec1[2] = 2263.0f;
                vec2[0] = 4.0f;
                vec2[2] = 3081.0f;
                chlakemonster_entrypoint_2(vec1, vec2, 0x42480000, -3050.0f);
                chlakemonster_entrypoint_3(vec1, vec2, 0x42480000, (s32)0xC53EA000);
                break;
            }
            if (arg0->unk58 <= 0.0f)
            {
                _subaddieaudioquick_entrypoint_2(arg0, vec2, &D_808020BC_chlakemonster);
                arg0->unk58 = rand_fBounded(1.0f, 2.0f) * 0.15f;
            }
            else
            {
                arg0->unk58 -= time_getDelta();
            }
        }
        if (arg0->unk5F == 0)
        {
            arg0->unk5F = func_800C4350(0, arg0->position, &D_808022C8_chlakemonster);
            return;
        }
        if (arg0->position[1] < -750.0f)
        {
            *(f32*)&arg0->actorData[7] = ml_map_f(arg0->position[1], -1000.0f, -850.0f, 0.0f, 32000.0f);
        }
        arg0->unk54 = ml_map_f(arg0->position[1], -1000.0f, 0.0f, 0.05f, 1.0f);
        func_800C3058(arg0->unk5F, (s32)*(f32*)&arg0->actorData[7]);
        func_800C31DC(arg0->unk5F, arg0->unk54);
        func_800C4350(arg0->unk5F, (f32*)((u8*)arg0 + 0x18), NULL);
        return;
    case 3:
        if (arg0->unk5F == 0)
        {
            return;
        }
        if (500.0f < *(f32*)&arg0->actorData[7])
        {
            *(f32*)&arg0->actorData[7] *= 0.7f;
            if (0.05f < arg0->unk54)
            {
                arg0->unk54 *= 0.7f;
            }
            func_800C3058(arg0->unk5F, (s32)*(f32*)&arg0->actorData[7]);
            func_800C31DC(arg0->unk5F, arg0->unk54);
            func_800C4350(arg0->unk5F, (f32*)((u8*)arg0 + 0x18), NULL);
            return;
        }
        func_800C2FDC(arg0->unk5F);
        arg0->unk5F = 0;
        return;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lakemonster/func_80801E60_chlakemonster.s")
#else
// NONMATCHING: compiler gives li v1,1 / move v0,v1; original uses b/li v0,1 tail
void func_80801790_chlakemonster(Actor*, s32);

s32 func_80801E60_chlakemonster(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 ret = 0;
    if (arg1 == 7)
    {
        func_80801790_chlakemonster(arg0, 2);
        ret = 1;
    }
    return ret;
}
#endif

extern ActorData D_808022E0_chlakemonster;
ActorData* chlakemonster_entrypoint_4()
{
    return &D_808022E0_chlakemonster;
}
void func_80801EA8_chlakemonster(Actor* arg0)
{
    _chswitch_entrypoint_14(arg0, 0x187);
    if (flag_getValue(0x187) != 0)
    {
        actor_disableCollision(arg0);
    }
}

void func_80801EE4_chlakemonster(s32 arg0) 
{
}
s32 func_80801EEC_chlakemonster(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 7)
    {
        event_sendToActorsOfType(0x301, 7, 0);
        actor_disableCollision(arg0);
    }
    else
    {
        return 0;
    }
    return 1;
}

extern ActorData D_80802328_chlakemonster;
ActorData* chlakemonster_entrypoint_5()
{
    return &D_80802328_chlakemonster;
}
