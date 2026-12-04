#include "common.h"

/* prototypes */
void chfirefx_entrypoint_2(Actor*, f32, f32, s32, s32);
void func_8080116C_chfirefx(Actor*, Actor*);
void func_80800AA8_chfirefx(Actor*);
s32 _subaddielink_entrypoint_4(s32*);
void _subaddielink_entrypoint_1(s32*, s32);
void _subaddielink_entrypoint_0(s32*);
void _subaddielink_entrypoint_3(void*);
void func_80800C18_chfirefx(Actor*);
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

/* chfirefx memory block layout (guess: see notes) */
typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8[6];
} ChFireFxMem;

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/fx/chfirefx_entrypoint_2.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/fx/chfirefx_entrypoint_3.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/fx/chfirefx_entrypoint_4.s")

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/fx/func_80800884_chfirefx.s")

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/fx/func_80800C18_chfirefx.s")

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/fx/func_80800F7C_chfirefx.s")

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
