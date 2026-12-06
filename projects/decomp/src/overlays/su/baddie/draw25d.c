#include "common.h"

extern void func_800E24C0(s32);
extern void func_800E249C(s32);
extern s32 func_800D2F20(void);
extern ActorData* actor_getActorData(Actor*);

void subaddiedraw25d_entrypoint_1(Actor*, s32);
void subaddiedraw25d_entrypoint_2(Actor*, s32);
void subaddiedraw25d_entrypoint_3(Actor*);
void _subaddiedraw25d_entrypoint_0();
void *func_80103AE4(Unk80132ED0*);
s32 func_800AF5A8(void*);
void func_800E257C(s32);
void func_800E2588(u32);
void func_800E24F8(s32, s32, s32);
void func_800E24E4(s32, s32);
void func_800E2C54(s32, void*, s32, s32, f32*, f32*, f32*);
void func_800E2AA4(s32, void*, s32, s32, f32*, f32*);
void ml_vec3f_assign_value(f32*, f32, f32, f32);

typedef struct {
    u8 pad0[0x78];
    u16 unk78;
} Subaddiedraw25dU16;

typedef struct {
    u8 pad0[0x78];
    u32 pad78 : 30;
    u32 unk78_1 : 1;
    u32 unk78_0 : 1;
} Subaddiedraw25dBits;

typedef struct {
    u32 unk0;
    u32 unk4;
    union {
        u32 unk8;
        struct {
            u16 unk8_lo;
            u16 unkA;
        };
    };
} Subaddiedraw25dNode;

void subaddiedraw25d_entrypoint_0(Actor* arg0)
{
    arg0->unk7C_12 = 1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/draw25d/subaddiedraw25d_entrypoint_1.s")
#else
// NONMATCHING: `move a2,t3` is scheduled one instruction later than the original
void subaddiedraw25d_entrypoint_1(Actor *arg0, s32 arg1)
{
    f32 sp54[3];
    f32 sp48[3];
    Unk80132ED0 *node;
    void *unk;
    Subaddiedraw25dNode *n2;
    f32 scale;
    s32 unkA;
    s32 unk8;

    node = arg0->unk0;
    unk = func_80103AE4(node);
    scale = arg0->scale;
    sp54[2] = scale;
    sp54[1] = scale;
    sp54[0] = scale;
    ml_vec3f_assign_value(sp48, arg0->rotation[0], arg0->rotation[1], 0);
    if (((Subaddiedraw25dU16 *)arg0)->unk78 & 3) {
        func_800E257C(arg0->alpha);
        func_800E2588(1);
    } else if (func_800AF5A8(unk) & 0xB00) {
        func_800E2588(1);
    } else {
        func_800E2588(3);
    }
    if (((Subaddiedraw25dBits *)arg0)->unk78_1) {
        func_800E24F8(arg0->unk98, arg0->unk99, arg0->unk9A);
    }
    subaddiedraw25d_entrypoint_3(arg0);
    func_800E24E4((s32)_subaddiedraw25d_entrypoint_0, (s32)arg0);
    n2 = (Subaddiedraw25dNode *)node->unk0;
    unkA = (u32)n2->unkA >> 11;
    unk8 = (n2->unk8 << 26) >> 31;
    func_800E2C54(arg1, unk, unkA, unk8, arg0->position, sp48, sp54);
}
#endif

void subaddiedraw25d_entrypoint_2(Actor *arg0, s32 arg1)
{
    f32 sp3C[3];
    Unk80132ED0 *node;
    void *unk;
    Subaddiedraw25dNode *n2;
    f32 scale;

    node = arg0->unk0;
    unk = func_80103AE4(node);
    scale = arg0->scale;
    sp3C[2] = scale;
    sp3C[1] = scale;
    sp3C[0] = scale;
    if (((Subaddiedraw25dU16 *)arg0)->unk78 & 3) {
        func_800E257C(arg0->alpha);
        func_800E2588(1);
    } else if (func_800AF5A8(unk) & 0xB00) {
        func_800E2588(1);
    } else {
        func_800E2588(3);
    }
    if (((Subaddiedraw25dBits *)arg0)->unk78_1) {
        func_800E24F8(arg0->unk98, arg0->unk99, arg0->unk9A);
    }
    subaddiedraw25d_entrypoint_3(arg0);
    func_800E24E4((s32)_subaddiedraw25d_entrypoint_0, (s32)arg0);
    n2 = (Subaddiedraw25dNode *)node->unk0;
    func_800E2AA4(arg1, unk, (u32)n2->unkA >> 11, (n2->unk8 << 26) >> 31, arg0->position, sp3C);
}

void subaddiedraw25d_entrypoint_3(Actor* arg0)
{
    u16 temp_v0;

    func_800E24C0((*(u32*)((u8*)arg0 + 0x70) << 11) >> 31);
    temp_v0 = actor_getActorData(arg0)->unk1A;
    if (temp_v0 != 0) {
        func_800E249C(temp_v0);
    } else if (!(*(u32*)((u8*)arg0->unk0 + 0x10) & 1)) {
        func_800E249C(func_800D2F20());
    }
}
