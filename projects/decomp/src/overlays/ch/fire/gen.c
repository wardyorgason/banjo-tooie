#include "common.h"

/* prototypes */
extern void* _idworld_entrypoint_3(s32);
extern void func_800EDDDC(void*, f32*, f32*, f32);
extern void ml_vec3f_to_vec3i(s32*, f32*);
extern void func_800C8E84(s32, u32*);
extern f32 time_getDelta(void);
extern void _capod_entrypoint_13(Unk80132ED0*, Unk80132ED0*, u32, u32);
extern s32 func_80800824_chfiregen(Actor*);
extern s32 func_80800890_chfiregen(Actor*);
s32 flag_getValue(GameFlag);
void flag_setValue(GameFlag, s32);
extern u8 func_800D731C(u16);
extern s32 func_801015D0(Actor*);
extern void func_800DBE60(u8, s32, s32);
extern void func_80800978_chfiregen(Actor*, ActorData*);
extern void func_800DBEFC(void*, s32, f32*);
extern s32 func_800B53A4(s32);
extern int rand_percentChance(f32);
extern void func_800BA3FC(s32, s32);
extern s32 func_800BABB8(s32, f32*, f32*, f32, s32*);
extern void func_800BA22C(s32, s32);
extern s32 D_80801784_chfiregen[];
extern f32 rand_fBounded(f32, f32);
extern s32 func_800C9128(f32*);
extern void func_800C8800(s32, f32*);
extern void func_800C8900(s32, s32*);
extern void ml_vec3f_copy(f32*, f32*);
extern void ml_vec3i_to_vec3f(f32*, s32*);
extern void ml_vec3i_assign_value(s32*, s32, s32, s32);
extern void func_800FC63C(u32, u32);
extern f32 func_800D9004();
extern void _sudeflect_entrypoint_1(f32[3], f32, f32, f32, s32);
extern f32 ml_map_f(f32, f32, f32, f32, f32);
extern void func_800C31DC(u8, f32);
extern u8 func_800C4350(u8, f32*, s16*);
extern f32 rand_f(void);
extern void func_80101CDC(Actor*, f32);
extern s32 func_80101E14(Actor*, f32);
extern f32 func_80101D0C(Actor*);
extern void _subaddieaudioloop_entrypoint_2(Actor*);
extern void _subaddieaudioquick_entrypoint_2(Actor*, f32[3], s32*);
extern s32 func_801039E4(Unk80132ED0*);
extern s32 func_80103CB8(Actor*, s32);
extern s32 func_800B2768(s32);
extern s32 func_800B2840(s32);
extern void _dbmorph_entrypoint_3(s32, s32, s32, s32, f32*);
extern void func_808008F4_chfiregen(Actor*, s32);
extern void func_80800B4C_chfiregen(Actor*, s32);
extern s16 D_80801580_chfiregen[];
extern s32 D_80801570_chfiregen[];

/* file-local view of the Actor bytes this file needs */
typedef struct {
    u8 pad0[0x58];
    f32 unk58;
    u8 pad5C[0x16];
    u8 unk72_2 : 6;   /* 0x72 bits 7..2; value 2 -> 0x72 & 0x03 | 0x08 */
    u8 pad72_0 : 2;
} ChFireLocal;

typedef struct {
    u8 pad0[0x24];
    u32 unk24w;
} ChFireLocal4;

typedef struct {
    u8 pad0[0x6E];
    u16 unk6E;
} ChFireLocal2;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/gen/func_80800000_chfiregen.s")
#else
// NONMATCHING: delay-slot fill, arg home slot and v0/v1 choice in the tail differ
s32 func_80800000_chfiregen(Actor* arg0, s32 arg1, s32 arg2) {
    u8 b;

    switch (arg1) {
    case 0x1F:
        b = func_800D731C(arg0->unk0->unk14);
        func_801015D0(arg0);
        if (b != 0) {
            func_800DBE60(b, 0, (u32)(*(u8*)((u8*)arg0 + 0x79)) >> 4);
        }
        return 1;
    case 0x40:
        func_80800978_chfiregen(arg0, arg2);
        return 1;
    }
    return 0;
}
#endif

extern ActorData D_808015B4_chfiregen;
ActorData* chfiregen_entrypoint_0()
{
    return &D_808015B4_chfiregen;
}
extern ActorData D_808015FC_chfiregen;
ActorData* chfiregen_entrypoint_1()
{
    return &D_808015FC_chfiregen;
}
extern ActorData D_80801644_chfiregen;
ActorData* chfiregen_entrypoint_2()
{
    return &D_80801644_chfiregen;
}
extern ActorData D_8080168C_chfiregen;
ActorData* chfiregen_entrypoint_3()
{
    return &D_8080168C_chfiregen;
}
extern ActorData D_808016D4_chfiregen;
ActorData* chfiregen_entrypoint_4()
{
    return &D_808016D4_chfiregen;
}
extern ActorData D_8080171C_chfiregen;
ActorData* chfiregen_entrypoint_5()
{
    return &D_8080171C_chfiregen;
}
typedef struct {
    u8 pad0[0x18];
    f32 unk18;
    u8 pad1C[8];
    f32 unk24;
    u8 pad28[4];
    f32 unk2C;
    f32 unk30;
    f32 unk34;
} ChFireF;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/gen/func_808000EC_chfiregen.s")
#else
// NONMATCHING: frame 88 vs 72 and stack slots, registers, li a3,0 vs mfc1 a3, .rodata vs R_ labels
void func_808000EC_chfiregen(Actor* arg0) {
    ChFireF* s = (ChFireF*)arg0;
    f32 dt;
    f32 lim;
    f32 sp44;
    f32* pos;
    s32 sp3C;
    s32 sp38;
    s32 sp2C;

    dt = func_800D9004();
    pos = arg0->position;
    _sudeflect_entrypoint_1(pos, 80.0f, 0.0f, 75.0f, 10);
    if (arg0->unk64_19) {
        s->unk18 -= dt;
        if (s->unk18 < 0.0f) {
            s->unk18 = 0.0f;
            arg0->unk64_19 = 0;
        }
        lim = 0.3f;
    } else {
        lim = 0.3f;
        s->unk18 += dt;
        if (lim < s->unk18) {
            s->unk18 = lim;
            arg0->unk64_19 = 1;
        }
    }
    arg0->unk79_4 = (s32)ml_map_f(s->unk18, 0.0f, lim, 0.0f, 4.49f);
    if (dt < arg0->unk58) {
        arg0->unk58 -= dt;
    } else {
        arg0->unk58 = 0.0f;
        s->unk2C = 0.0f;
    }
    arg0->unk6C_0 = arg0->unk6C_0 + 1;
    switch (arg0->unk70_10) {
    case 2:
        if (s->unk30 <= 0.95f) {
            s->unk30 += 0.05f;
        }
        if (s->unk34 <= 0.840000033f) {
            s->unk34 += 0.16f;
        }
        arg0->unk54 += 0.0075f;
        if (1.0f < arg0->unk54) {
            arg0->unk54 = 1.0f;
        }
        if (arg0->unk54 < 0.6f) {
            arg0->unk54 = 0.6f;
        }
        if (arg0->unk5F == 0) {
            arg0->unk5F = func_800C4350(0, pos, D_80801580_chfiregen);
        }
        func_800C31DC(arg0->unk5F, arg0->unk54);
        func_800C4350(arg0->unk5F, NULL, NULL);
        if (arg0->unk58 <= 0.0f) {
            _subaddieaudioloop_entrypoint_2(arg0);
            func_808008F4_chfiregen(arg0, 0);
            ((ChFireLocal*)arg0)->unk72_2 = 1;
        }
        if (rand_f() < 0.005f) {
            ((ChFireLocal*)arg0)->unk72_2 = 3;
            arg0->rotation[0] = 1.0f;
            func_808008F4_chfiregen(arg0, 0);
            func_80101CDC(arg0, 0.7f);
        }
        if (rand_f() < 0.08f) {
            if (func_80101E14(arg0, 0.1f)) {
                func_80800B4C_chfiregen(arg0, 3);
                _subaddieaudioquick_entrypoint_2(arg0, pos, D_80801570_chfiregen);
            }
        }
        if (rand_f() < 0.25f) {
            func_80800B4C_chfiregen(arg0, 1);
        }
        break;
    case 1:
        if (0.02f < s->unk30) {
            s->unk30 -= 0.02f;
        }
        if (0.16f <= s->unk34) {
            s->unk34 -= 0.16f;
        }
        if (arg0->unk58 != 0.0f) {
            func_808008F4_chfiregen(arg0, 1);
            ((ChFireLocal*)arg0)->unk72_2 = 2;
            func_80101CDC(arg0, 0.4f);
            arg0->unk54 = 0.6f;
        }
        sp44 = func_80101D0C(arg0);
        if (sp44 != 10000000.0f) {
            arg0->unk54 -= 0.02f;
            if (arg0->unk54 < 0.6f) {
                arg0->unk54 = 0.6f;
            }
            if (arg0->unk5F == 0) {
                arg0->unk5F = func_800C4350(0, pos, D_80801580_chfiregen);
            }
            func_800C31DC(arg0->unk5F, arg0->unk54);
            func_800C4350(arg0->unk5F, NULL, NULL);
            sp44 += rand_fBounded(0.05f, 0.15f);
            if (4.0f < sp44) {
                func_80800B4C_chfiregen(arg0, 3);
                _subaddieaudioquick_entrypoint_2(arg0, pos, D_80801570_chfiregen);
                sp44 = 10000000.0f;
                _subaddieaudioloop_entrypoint_2(arg0);
            }
            func_80101CDC(arg0, sp44);
        }
        break;
    case 3:
        if (0.02f < s->unk30) {
            s->unk30 -= 0.02f;
        }
        if (0.16f <= s->unk34) {
            s->unk34 -= 0.16f;
        }
        if (rand_f() < 0.03f) {
            if (func_80101E14(arg0, 0.1f)) {
                _subaddieaudioquick_entrypoint_2(arg0, pos, D_80801570_chfiregen);
            }
        }
        if (arg0->unk54 < 0.6f) {
            arg0->unk54 = 0.6f;
        }
        if (arg0->unk5F == 0) {
            arg0->unk5F = func_800C4350(0, pos, D_80801580_chfiregen);
        } else {
            func_800C31DC(arg0->unk5F, arg0->unk54 - 0.2f);
            func_800C4350(arg0->unk5F, NULL, NULL);
        }
        ((ChFireLocal*)arg0)->unk72_2 = 2;
        func_808008F4_chfiregen(arg0, 1);
        break;
    }
    if (arg0->rotation[2] != s->unk30 && (s32)arg0->unk50 != -1) {
        if (s->unk24 < 0.0f) {
            arg0->rotation[2] = s->unk30;
            s->unk24 = 0.25f;
        } else {
            s->unk24 = s->unk24 - dt;
        }
    }
    if (0.02f < s->unk34) {
        sp3C = func_801039E4(arg0->unk0);
        sp38 = func_80103CB8(arg0, sp3C);
        sp2C = func_800B2768(sp3C);
        _dbmorph_entrypoint_3(sp2C, sp38, func_800B2840(sp3C), 1, &s->unk34);
    }
}
#endif

s32 func_80800824_chfiregen(Actor* arg0) {
    switch (arg0->unk6C_9) {
    case 0x1AA:
        return 0;
    case 0x1AB:
        break;
    case 0x1AC:
        return 1;
    case 0x1AD:
        break;
    case 0x1AE:
        return 2;
    case 0x1AF:
        break;
    case 0x1B0:
        return 3;
    case 0x1B1:
        break;
    case 0x1B2:
        return 4;
    case 0x1B3:
        break;
    case 0x1B4:
        return 5;
    }
    return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/gen/func_80800890_chfiregen.s")
#else
// NONMATCHING: jump table label/rodata position only
s32 func_80800890_chfiregen(Actor* arg0) {
    switch (arg0->unk6C_9) {
    case 0x1AA:
        return 0;
    case 0x1AB:
        break;
    case 0x1AC:
        return 5;
    case 0x1AD:
        break;
    case 0x1AE:
        return 8;
    case 0x1AF:
        break;
    case 0x1B0:
        return 11;
    case 0x1B1:
        break;
    case 0x1B2:
        return 15;
    }
    return -1;
}
#endif

void func_808008F4_chfiregen(Actor* arg0, s32 arg1) {
    s32 sp1C;

    flag_setValue(func_80800824_chfiregen(arg0), arg1);
    if (arg1 != 0) {
        if (flag_getValue(0x678) != 0) {
            return;
        }
        sp1C = func_80800890_chfiregen(arg0);
        if (sp1C == -1) {
            return;
        }
        flag_setValue(0x678, 1);
        _capod_entrypoint_13(arg0->unk0, NULL, sp1C, 0x10);
    }
}

typedef struct {
    u8 pad0[0x2C];
    f32 unk2C;
} ChFireLocal2C;

void func_80800978_chfiregen(Actor* arg0, ActorData* arg1) {
    if (((ChFireLocal4*)arg1)->unk24w >> 22 == 0x26D) {
        if ((s32)((ChFireLocal2C*)arg0)->unk2C == 0) {
            arg0->unk6C_0 = 0;
        }
        if ((s32)((ChFireLocal2C*)arg0)->unk2C < 2) {
            ((ChFireLocal2C*)arg0)->unk2C = ((ChFireLocal2C*)arg0)->unk2C + 1.0f;
            arg0->unk58 = (s32)(arg0->unk74_7 - 0x32);
        } else if ((s32)((ChFireLocal2C*)arg0)->unk2C == 2) {
            ((ChFireLocal2C*)arg0)->unk2C = ((ChFireLocal2C*)arg0)->unk2C + 1.0f;
            if (arg0->unk6C_0 < 0x28) {
                func_800FC63C(0xE, 0x7FBC);
                arg0->unk58 = (s32)(arg0->unk74_7 - 0x32) * 1.5f;
            }
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/gen/func_80800A78_chfiregen.s")
#else
// NONMATCHING: only register numbers and the order of two independent instructions differ
void func_80800A78_chfiregen(Actor* arg0) {
    s32 t;

    arg0->unk64_20 = 0;
    arg0->scale = 3.0f;
    arg0->unk50 = -1.0f;
    *(f32*)((u8*)arg0 + 0x24) = rand_fBounded(0.0f, 0.25f);
    *(f32*)((u8*)arg0 + 0x18) = rand_fBounded(0.0f, 1.0f);
    arg0->unk64_19 = rand_percentChance(0.5f);
    if (flag_getValue(func_80800824_chfiregen(arg0)) != 0) {
        t = arg0->unk74_7;
        ((ChFireLocal*)arg0)->unk72_2 = 2;
        arg0->unk58 = (f32)(t - 0x32);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/gen/func_80800B4C_chfiregen.s")
#else
// NONMATCHING: 0.7f lands in .rodata instead of the late_rodata label (shifts the section)
void func_80800B4C_chfiregen(Actor* arg0, s32 arg1) {
    f32 sp28[3];
    s32 sp34;
    s32 id;

    if (arg0->unk7C_12 == 0) {
        return;
    }
    func_800DBEFC(arg0->unk0->unk4, 4, sp28);
    sp28[1] -= 100.0f;
    sp34 = func_800B53A4(arg1);
    id = 0x9CA;
    if (rand_percentChance(0.7f)) {
        id = 0x9DC;
    }
    func_800BA3FC(sp34, id);
    func_800BABB8(sp34, sp28, NULL, 1.0f, D_80801784_chfiregen);
    func_800BA22C(sp34, arg1);
}
#endif

extern ActorData D_808017BC_chfiregen;
ActorData* chfiregen_entrypoint_6()
{
    return &D_808017BC_chfiregen;
}
extern ActorData D_80801804_chfiregen;
ActorData* chfiregen_entrypoint_7()
{
    return &D_80801804_chfiregen;
}
extern ActorData D_8080184C_chfiregen;
ActorData* chfiregen_entrypoint_8()
{
    return &D_8080184C_chfiregen;
}
extern ActorData D_80801894_chfiregen;
ActorData* chfiregen_entrypoint_9()
{
    return &D_80801894_chfiregen;
}
extern ActorData D_808018DC_chfiregen;
ActorData* chfiregen_entrypoint_10()
{
    return &D_808018DC_chfiregen;
}
extern ActorData D_80801924_chfiregen;
ActorData* chfiregen_entrypoint_11()
{
    return &D_80801924_chfiregen;
}
typedef struct {
    u8 pad0[0x18];
    f32 vec[3];
    f32 unk24;
    u8 pad28[8];
    f32 unk30;
    u8 pad34[0x18];
    f32 unk4C;
    f32 unk50;
    u8 pad54[0x1E];
    u8 unk72_2 : 6;
    u8 pad72_0 : 2;
} ChFireC44;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/gen/func_80800C44_chfiregen.s")
#else
// NONMATCHING: ivec stack slot (0x2C vs 0x24), order of float loads in the copy loop, .rodata vs R_ labels
void func_80800C44_chfiregen(Actor* arg0) {
    s32 ivec[3];
    s32 i;
    f32 dt;

    dt = time_getDelta();
    if (0.0f < ((ChFireC44*)arg0)->unk24) {
        ((ChFireC44*)arg0)->unk24 -= dt;
        return;
    }
    if (flag_getValue(arg0->unk6C_0) != 0) {
        if (((ChFireC44*)arg0)->unk72_2 != 3) {
            ((ChFireC44*)arg0)->unk72_2 = 2;
        }
    } else {
        if (((ChFireC44*)arg0)->unk72_2 != 1) {
            ((ChFireC44*)arg0)->unk72_2 = 4;
        }
    }
    switch (((ChFireC44*)arg0)->unk72_2) {
    case 2:
        if (((ChFireC44*)arg0)->unk30 <= 0.85f) {
            ((ChFireC44*)arg0)->unk30 += 0.15f;
        } else {
            ((ChFireC44*)arg0)->unk72_2 = 3;
        }
        break;
    case 4:
        if (0.08f <= ((ChFireC44*)arg0)->unk30) {
            ((ChFireC44*)arg0)->unk30 -= 0.08f;
        } else {
            ((ChFireC44*)arg0)->unk72_2 = 1;
        }
        break;
    }
    if (((ChFireC44*)arg0)->unk30 != ((ChFireC44*)arg0)->unk4C) {
        for (i = 0; i < 3; i++) {
            ivec[i] = (s32)(((ChFireC44*)arg0)->vec[i] * ((ChFireC44*)arg0)->unk30);
        }
        func_800C8E84((s32)((ChFireC44*)arg0)->unk50, (u32*)ivec);
        ((ChFireC44*)arg0)->unk4C = ((ChFireC44*)arg0)->unk30;
        ((ChFireC44*)arg0)->unk24 = 0.15f;
    }
}
#endif

void func_80800E54_chfiregen(Actor* arg0) {
    s32 ivec[3];

    if ((s32)arg0->unk50 == -1) {
        return;
    }
    ml_vec3f_to_vec3i(ivec, (f32*)((u8*)arg0 + 0x18));
    func_800C8E84((s32)arg0->unk50, ivec);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/gen/func_80800EB8_chfiregen.s")
#else
// NONMATCHING: frame size 72 vs 64 and local slots, .rodata vs R_ label, jump table label
void func_80800EB8_chfiregen(Actor* arg0) {
    s32 id;
    f32 sp30[3];
    s32 sp24[3];
    f32* p;

    ((ChFireC44*)arg0)->unk24 = rand_fBounded(0.0f, 0.15f);
    ((ChFireC44*)arg0)->unk50 = -1.0f;
    switch (arg0->unk6C_9) {
    case 0x1AB:
        arg0->unk6C_0 = 0;
        break;
    case 0x1AC:
        break;
    case 0x1AD:
        arg0->unk6C_0 = 1;
        break;
    case 0x1AE:
        break;
    case 0x1AF:
        arg0->unk6C_0 = 2;
        break;
    case 0x1B0:
        break;
    case 0x1B1:
        arg0->unk6C_0 = 3;
        break;
    case 0x1B2:
        break;
    case 0x1B3:
        arg0->unk6C_0 = 4;
        break;
    case 0x1B4:
        break;
    case 0x1B5:
        arg0->unk6C_0 = 5;
        break;
    }
    id = func_800C9128(arg0->position);
    ((ChFireC44*)arg0)->unk50 = (f32)id;
    func_800C8800(id, sp30);
    p = (f32*)((u8*)arg0 + 0x18);
    ml_vec3f_copy(p, sp30);
    func_800C8900(id, sp24);
    ml_vec3i_to_vec3f(p, sp24);
    ml_vec3i_assign_value(sp24, 0, 0, 0);
    func_800C8E84((s32)((ChFireC44*)arg0)->unk50, (u32*)sp24);
}
#endif

extern ActorData D_8080196C_chfiregen;
ActorData* chfiregen_entrypoint_12()
{
    return &D_8080196C_chfiregen;
}
extern ActorData D_808019B4_chfiregen;
ActorData* chfiregen_entrypoint_13()
{
    return &D_808019B4_chfiregen;
}
extern ActorData D_808019FC_chfiregen;
ActorData* chfiregen_entrypoint_14()
{
    return &D_808019FC_chfiregen;
}
extern ActorData D_80801A44_chfiregen;
ActorData* chfiregen_entrypoint_15()
{
    return &D_80801A44_chfiregen;
}
extern ActorData D_80801A8C_chfiregen;
ActorData* chfiregen_entrypoint_16()
{
    return &D_80801A8C_chfiregen;
}
extern ActorData D_80801AD4_chfiregen;
ActorData* chfiregen_entrypoint_17()
{
    return &D_80801AD4_chfiregen;
}
void* func_8080105C_chfiregen(Actor* arg0) {
    s32 temp;

    switch (arg0->unk6C_9) {
    case 0x2AA:
        temp = 0x1AD;
        break;
    case 0x2AB:
        temp = 0x1AE;
        break;
    }
    return _idworld_entrypoint_3(temp);
}

void* func_808010B4_chfiregen(Actor* arg0) {
    s32 temp;

    switch (arg0->unk6C_9) {
    case 0x2AA:
        temp = 0x1B0;
        break;
    case 0x2AB:
        temp = 0x1B1;
        break;
    }
    return _idworld_entrypoint_3(temp);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/gen/func_8080110C_chfiregen.s")
#else
// NONMATCHING: local vec4 stack slot (0x30 vs 0x28), .rodata vs R_ labels
void func_8080110C_chfiregen(Actor* arg0) {
    f32 v[4];
    f32 dt;
    void* id;

    dt = time_getDelta();
    if (0.0f < ((ChFireC44*)arg0)->unk24) {
        ((ChFireC44*)arg0)->unk24 -= dt;
        return;
    }
    if (flag_getValue(arg0->unk6C_0) != 0) {
        if (((ChFireC44*)arg0)->unk72_2 != 3) {
            ((ChFireC44*)arg0)->unk72_2 = 2;
        }
    } else {
        if (((ChFireC44*)arg0)->unk72_2 != 1) {
            ((ChFireC44*)arg0)->unk72_2 = 4;
        }
    }
    switch (((ChFireC44*)arg0)->unk72_2) {
    case 2:
        if (((ChFireC44*)arg0)->unk30 <= 0.85f) {
            ((ChFireC44*)arg0)->unk30 += 0.15f;
        } else {
            ((ChFireC44*)arg0)->unk72_2 = 3;
        }
        break;
    case 4:
        if (0.08f <= ((ChFireC44*)arg0)->unk30) {
            ((ChFireC44*)arg0)->unk30 -= 0.08f;
        } else {
            ((ChFireC44*)arg0)->unk72_2 = 1;
        }
        break;
    }
    if (((ChFireC44*)arg0)->unk30 != ((ChFireC44*)arg0)->unk4C) {
        v[0] = ((ChFireC44*)arg0)->unk30;
        v[1] = ((ChFireC44*)arg0)->unk30;
        v[2] = ((ChFireC44*)arg0)->unk30;
        v[3] = ((ChFireC44*)arg0)->unk30;
        id = func_8080105C_chfiregen(arg0);
        if (id != NULL) {
            func_800EDDDC(id, v, v, 5.0f);
        }
        id = func_808010B4_chfiregen(arg0);
        if (id != NULL) {
            func_800EDDDC(id, v, v, 5.0f);
        }
        ((ChFireC44*)arg0)->unk4C = ((ChFireC44*)arg0)->unk30;
        ((ChFireC44*)arg0)->unk24 = 0.15f;
    }
}
#endif

void func_808012F8_chfiregen(s32 arg0) 
{
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/gen/func_80801300_chfiregen.s")
#else
// NONMATCHING: local vec4 stack slot (0x24 vs 0x28), .rodata vs R_ label, jump table label
void func_80801300_chfiregen(Actor* arg0) {
    f32 v[4];
    void* id;

    v[0] = ((ChFireC44*)arg0)->unk30;
    v[1] = ((ChFireC44*)arg0)->unk30;
    v[2] = ((ChFireC44*)arg0)->unk30;
    v[3] = ((ChFireC44*)arg0)->unk30;
    ((ChFireC44*)arg0)->unk24 = rand_fBounded(0.0f, 0.15f);
    switch (arg0->unk6C_9) {
    case 0x2A7:
        arg0->unk6C_0 = 0;
        break;
    case 0x2A8:
        arg0->unk6C_0 = 1;
        break;
    case 0x2A9:
        arg0->unk6C_0 = 2;
        break;
    case 0x2AA:
        arg0->unk6C_0 = 3;
        break;
    case 0x2AB:
        arg0->unk6C_0 = 4;
        break;
    case 0x2AC:
        arg0->unk6C_0 = 5;
        break;
    }
    id = func_8080105C_chfiregen(arg0);
    if (id != NULL) {
        func_800EDDDC(id, v, v, 5.0f);
    }
    id = func_808010B4_chfiregen(arg0);
    if (id != NULL) {
        func_800EDDDC(id, v, v, 5.0f);
    }
}
#endif
