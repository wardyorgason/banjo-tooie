#include "common.h"

extern ActorData D_80800500_chdiggergroundgen;
ActorData* chdiggergroundgen_entrypoint_0()
{
    return &D_80800500_chdiggergroundgen;
}
extern void* actor_getAdditionalMem(Actor*, u32);
extern void _subaddielink_entrypoint_0(s32*);

void func_8080000C_chdiggergroundgen(Actor* arg0)
{
    _subaddielink_entrypoint_0(actor_getAdditionalMem(arg0, 0));
}

extern s32 _subaddielink_entrypoint_4(s32*);
extern void func_80800118_chdiggergroundgen(Actor*);
extern void func_8080035C_chdiggergroundgen(Actor*);

void func_80800034_chdiggergroundgen(Actor* arg0)
{
    void* temp = actor_getAdditionalMem(arg0, 0);

    switch (arg0->unk70_10) {
    case 1:
        if (!_subaddielink_entrypoint_4(temp)) {
            func_80800118_chdiggergroundgen(arg0);
        }
        break;
    case 2:
        func_8080035C_chdiggergroundgen(arg0);
        break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/digger/groundgen/func_808000AC_chdiggergroundgen.s")
#else
// NONMATCHING: original emits 4 extra unreachable instructions after the 0x95 case
extern void _subaddielink_entrypoint_3(s32*);
extern void func_808002C4_chdiggergroundgen(Actor*);

s32 func_808000AC_chdiggergroundgen(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    default:
        return 0;
    case 0x3D:
        func_808002C4_chdiggergroundgen(arg0);
        break;
    case 0x95:
        _subaddielink_entrypoint_3(actor_getAdditionalMem(arg0, 0));
        break;
    }
    return 1;
}
#endif

extern f32 func_8010CD28(Actor*);
extern f32 rand_f(void);
extern f32 rand_fBounded(f32, f32);
extern f32 func_800F2094(f32, f32);
extern void ml_vec3f_copy(f32*, f32*);
extern void ml_translateAngleDist(f32*, f32, f32);
extern s32 func_800CC338(f32*, s32, s32);
extern s32 func_800BEF00(f32*, f32*, f32*, s32);
extern void func_80108B04(Actor*, u32);
extern void func_80101FDC(Actor*, u32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/digger/groundgen/func_80800118_chdiggergroundgen.s")
#else
// NONMATCHING: s-register and callee-saved FPR assignment differ (arg0 s2 vs s3, constants vs locals in f22-f28)
void func_80800118_chdiggergroundgen(Actor* arg0)
{
    f32 pos[3];
    f32 yaw;
    f32 top[3];
    f32 bottom[3];
    f32 hit[3];
    f32 dist;
    f32 angle;
    void* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    yaw = func_8010CD28(arg0);
    do {
        do {
            angle = rand_f() * 360.0f;
        } while (func_800F2094(angle, yaw) < 30.0f);
        dist = rand_fBounded(300.0f, 500.0f);
        ml_vec3f_copy(pos, arg0->position);
        ml_translateAngleDist(pos, angle, dist);
    } while (func_800CC338(pos, arg0->unk70_25 - 1, 0) == -1);
    ml_vec3f_copy(top, pos);
    ml_vec3f_copy(bottom, pos);
    top[1] += 200.0f;
    bottom[1] -= 200.0f;
    func_800BEF00(top, bottom, hit, arg0->unk14);
    pos[1] = bottom[1];
    ml_vec3f_copy((f32*)((u8*)mem + 8), pos);
    func_80108B04(arg0, 0);
    func_80101FDC(arg0, 2);
    arg0->unk58 = 0.85f;
}
#endif

extern void _subaddielink_entrypoint_1(s32*, s32);
extern void _subaddieaudioquick_entrypoint_2(Actor*, f32*, s32*);
extern f32 rand_fBounded(f32, f32);
extern Actor* func_801084B0(s32, Actor**);
extern void func_80102FDC(Actor*, f32);
extern f32 func_800F1DF4(f32*, f32*);
extern s32 D_80800548_chdiggergroundgen;

typedef struct {
    u8 pad[0x48];
    f32 unk48;
} GroundgenActorLocal;

void func_808002C4_chdiggergroundgen(Actor* arg0)
{
    void* temp;
    Actor* a;

    temp = actor_getAdditionalMem(arg0, 0);
    a = func_801084B0(0x131, &arg0);
    func_80102FDC(a, rand_fBounded(0.8f, 1.2f));
    ((GroundgenActorLocal*)a)->unk48 = func_800F1DF4(arg0->position, (f32*)((u8*)temp + 8));
    _subaddielink_entrypoint_1(temp, *(s32*)a);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80800548_chdiggergroundgen);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/digger/groundgen/func_8080035C_chdiggergroundgen.s")
#else
// NONMATCHING: float constants land in .rodata (R_808004EC/F0/F4/F8 in original late_rodata), shifting the section
extern s32 timer_reachedZero(f32*);
extern f32 ml_map_f(f32, f32, f32, f32, f32);
extern void func_800EFE50(f32*, f32*, f32*, f32);
extern f32 func_8001395C(f32);
extern void func_8008FB10(f32*, f32, f32, f32);
extern void func_800B4470(f32*, s32, s32*, s32, f32, f32, s32, s32, s32);
extern void func_800C4104(s32, f32, s32, f32*, f32, f32);
extern void func_80101FDC(Actor*, u32);
extern s32 D_80800554_chdiggergroundgen;

typedef struct {
    u8 pad0[8];
    f32 unk8;
    u8 padC[0x2C];
    f32 unk38;
    u8 pad3C[0x29];
    u8 unk65;
} GroundgenLink;

void func_8080035C_chdiggergroundgen(Actor* arg0)
{
    void* temp;
    s32 s0;
    s32 timer;
    f32 val;

    temp = actor_getAdditionalMem(arg0, 0);
    s0 = _subaddielink_entrypoint_4(temp);
    timer = timer_reachedZero(&arg0->unk58);
    val = ml_map_f(arg0->unk58, 0.0f, 0.85f, 1.0f, 0.0f);
    func_800EFE50((f32*)(s0 + 4), arg0->position, (f32*)((u8*)temp + 8), val);
    ((GroundgenLink*)s0)->unk8 += func_8001395C(val * 3.1415927f) * 250.0f;
    func_8008FB10((f32*)(s0 + 4), 90.0f, arg0->position[1] - ((GroundgenLink*)s0)->unk8, ((GroundgenLink*)s0)->unk38 * 100.0f);
    if (timer) {
        func_800B4470((f32*)(s0 + 4), 0, &D_80800554_chdiggergroundgen, 1, 0.8f, 0.0f, 100, 150, 0);
        func_800C4104(0x419, 1.0f, 0x6D60, (f32*)(s0 + 4), 1250.0f, 2500.0f);
        ((GroundgenLink*)s0)->unk65 |= 0x10;
        func_80101FDC(arg0, 1);
    }
}
#endif
