#include "common.h"

typedef struct {
    u8 pad[0x1C];
    f32 unk1C;
    f32 unk20;
    f32 unk24;
} chbounce_local;

extern chbounce_local D_8012716C;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bounce/chbounce_entrypoint_0.s")
#else
// NONMATCHING: original folds +0x1C into the addiu (base = D_8012716C+0x1C, stores at 0/4/8) and
// materialises 0.0f twice; ours keeps the base at D_8012716C (addiu 0, stores at 0x1C/0x20/0x24) and CSEs 0.0f
void chbounce_entrypoint_0(void) {
    D_8012716C.unk1C = 0.0f;
    D_8012716C.unk20 = 1.0f;
    D_8012716C.unk24 = 0.0f;
}
#endif

void chbounce_entrypoint_1(void) {
}

void chbounce_entrypoint_2(f32 arg0) {
    D_8012716C.unk1C = arg0;
}

void chbounce_entrypoint_3(f32 arg0) {
    D_8012716C.unk24 = arg0;
}

extern void ml_vec3i_to_vec3f(f32 dst[3], s32 src[3]);
extern void chbounce_entrypoint_6(s32, f32*);

void chbounce_entrypoint_4(s32 arg0, s32* arg1) {
    f32 sp1C[3];

    ml_vec3i_to_vec3f(sp1C, arg1);
    chbounce_entrypoint_6(arg0, sp1C);
}

extern f32 rand_f(void);
extern u32 _gclevel_entrypoint_3(u32);
extern s32 cheat_isActive(u32);
extern s32 func_800EA068(s32);
extern s32 func_800DA9E4(s32, s32);

s32 func_80800078_chbounce(void) {
    f32 f;
    u32 a;
    u32 b;

    f = rand_f();
    a = _gclevel_entrypoint_3(0x10);
    b = _gclevel_entrypoint_3(0x12);
    if (cheat_isActive(9)) {
        return 0x229;
    }
    if (func_800EA068(0x8000)) {
        return 0x229;
    }
    if (a == 0 && b == 0) {
        return 0x229;
    }
    if (a != 0) {
        if (func_800DA9E4(0x31, 1) == 0) {
            return 0x197;
        }
        if (f < 0.04998779297f) {
            return 0x197;
        }
    }
    if (b != 0) {
        if (func_800DA9E4(0x30, 1) == 0) {
            return 0x196;
        }
        if (f < 0.04998779297f) {
            return 0x196;
        }
    }
    return 0x229;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bounce/func_80800190_chbounce.s")

extern Actor* func_80800190_chbounce(s32, f32*, s32);
extern f32 D_80801000_chbounce[][9];

void chbounce_entrypoint_5(s32 arg0, s32 arg1) {
    D_80801000_chbounce[arg0][0] = *(f32*)(arg1 + 0x48);
    func_80800190_chbounce(arg0, (f32*)(arg1 + 4), arg1);
}

void chbounce_entrypoint_6(s32 arg0, f32* arg1) {
    func_80800190_chbounce(arg0, arg1, 0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bounce/chbounce_entrypoint_7.s")
#else
// NONMATCHING: only instruction scheduling of the li/sh pairs and .rodata vs the R_80800FB8/FBC/FC0 labels
typedef struct {
    u8 pad[0x28];
    s16 unk28;
    s16 unk2A;
    f32 unk2C;
} chbounce_prop;

extern s16 D_80800FE2_chbounce[][18];
extern void* actor_getAdditionalMem(Actor*, u32);

Actor* chbounce_entrypoint_7(s32 arg0, f32* arg1, s32 arg2) {
    Actor* actor;
    chbounce_prop* p;

    D_80800FE2_chbounce[arg0][0] = arg2;
    actor = func_80800190_chbounce(arg0, arg1, 0);
    p = (chbounce_prop*)actor_getAdditionalMem(actor, 2);
    switch (arg2) {
        case 0x1C9:
        case 0x1CA:
        case 0x1CB:
        case 0x1CC:
        case 0x1F4:
            p->unk28 = 0x404;
            p->unk2A = 0x4E20;
            p->unk2C = 1.8f;
            break;
        case 0x136:
        case 0x3C6:
            p->unk28 = 0x404;
            p->unk2A = 0x4E20;
            p->unk2C = 1.8f;
            break;
        case 0x513:
            p->unk28 = 0x3E9;
            p->unk2A = 0x3E80;
            p->unk2C = 1.0f;
            break;
        case 0x517:
            p->unk28 = 0x53D;
            p->unk2A = 0x3E80;
            p->unk2C = 1.6f;
            break;
        case 0x21F:
            break;
    }
    return actor;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bounce/func_808007B8_chbounce.s")
#else
// NONMATCHING: frame is 64 not 72 (all spill slots 8 lower), registers differ, and the
// 0.6666666865f constant comes from .rodata instead of the R_80800FC4_chbounce label
extern s32 func_800CC338(f32*, s32, s32);
extern f32 func_800EC708(Unk80132ED0*);
extern s32 func_800BF0E0(f32*, f32*, f32, f32*, s32, s32);
extern s32 func_800BEF00(f32*, f32*, f32*, s32);
extern s32 func_800C6B78(f32*, f32*, f32, f32*, s32, s32);
extern s32 func_800C6A7C(f32*, f32*, f32*, s32);
extern u32 func_8010A698(Actor*);
extern u32 func_8010A654(Actor*, s32);
extern void ml_getdiff_vec3f(f32*, f32*, f32*);
extern void ml_vec3f_normalizeMagnitude(f32*);
extern void ml_vec3f_copy(f32*, f32*);
extern void ml_vec3f_add(f32*, f32*);

s32 func_808007B8_chbounce(Actor* arg0, f32* arg1, f32* arg2, f32* arg3, s32 arg4) {
    f32 dist;
    s32 ret;
    s32 idx;
    s32 tmp;

    if (((ActorData*)actor_getAdditionalMem(arg0, 2))->unk32 & 0x80) {
        if (arg0->unk70_25 != 0) {
            idx = func_800CC338(arg2, arg0->unk70_25 - 1, arg0->unk70_4 - 1);
            if (idx == -1) {
                ml_getdiff_vec3f(arg3, arg2, arg1);
                ml_vec3f_normalizeMagnitude(arg3);
                ml_vec3f_copy(arg2, arg1);
                return 1;
            }
            *(u16*)((u8*)arg0 + 0x72) = (u16)((((idx + 1) << 4) & 0x3F0)
                | (*(u16*)((u8*)arg0 + 0x72) & 0xFC0F));
        }
    }
    dist = func_800EC708(arg0->unk0) * 0.6666666865f;
    arg1[1] += dist;
    arg2[1] += dist;
    if (arg4 != 0) {
        ret = func_800BF0E0(arg1, arg2, dist, arg3, 3, arg0->unk14);
        if (ret == 0) {
            ret = func_800BEF00(arg1, arg2, arg3, arg0->unk14);
            if (ret != 0) {
                ml_vec3f_add(arg2, arg3);
            }
        }
    } else {
        tmp = func_8010A698(arg0);
        func_8010A654(arg0, 0);
        ret = func_800C6B78(arg1, arg2, dist, arg3, 3, arg0->unk14);
        func_8010A654(arg0, tmp);
        if (ret == 0) {
            ret = func_800C6A7C(arg1, arg2, arg3, arg0->unk14);
            if (ret != 0) {
                ml_vec3f_add(arg2, arg3);
            }
        }
    }
    arg1[1] -= dist;
    arg2[1] -= dist;
    return ret;
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bounce/chbounce_entrypoint_8.s")

void* chbounce_entrypoint_9(Actor* arg0) {
    return (u8*)actor_getAdditionalMem(arg0, 2) + 0xC;
}

typedef struct {
    u8 pad[0x24];
    u32 unk24;
} chbounce_mem;

s32 chbounce_entrypoint_10(Actor* arg0) {
    return ((chbounce_mem*)actor_getAdditionalMem(arg0, 2))->unk24 >> 31 == 0;
}

extern void func_80100074(Actor*, s32, s32);

void func_80800F74_chbounce(Actor* arg0) {
    *(u8*)((u8*)arg0 + 0x7B) &= 0xFFF7;
    func_80100074(arg0, 2, 0);
}
