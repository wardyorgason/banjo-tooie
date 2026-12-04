#include "common.h"

typedef struct {
    f32 pos[3];
} ChChuffyGlowVec3f;

typedef struct AnimCtrl AnimCtrl;

extern Actor* func_80106790(Unk80132ED0*);
extern Actor* func_801084B0(s32, Actor**);
extern void _subaddiefade_entrypoint_1(Actor*, s32);
extern void func_800DF830(s32);
extern s32 _subaddiefade_entrypoint_0(Actor*);
extern void func_800DF410(s32);
extern void func_800DF41C(s32);
extern AnimCtrl* func_80104248(Actor*);
extern void func_8008B304(AnimCtrl*);
extern s32 func_8008B4D4(AnimCtrl*);
extern void func_800DFFA0(s32, s32, f32*);
extern void func_800DFF2C(s32, s32, f32*);
extern void func_800D93A0(f32*, f32*);
extern void* actor_getAdditionalMem(Actor*, u32);
extern void func_80102780(Actor*, f32*);
extern s32 func_8010347C(Unk80132ED0*);
extern void* func_800DE448(f32*, f32*, f32, f32*, s32);
extern s32 _chchuffy_entrypoint_1(s32, f32*, f32*);
extern f32 time_getDelta(void);
extern void actor_mark_delete(Actor*);
extern void ml_vec3f_copy(f32*, f32*);
extern void ml_vec3f_apply_scale(f32*, f32);
extern void ml_vec3f_subtract(f32*, f32*);
extern void func_800E3980(f32*);
extern void func_800EF4E4(f32*, f32, f32, f32, f32, f32);
extern void func_800F18FC(f32*, f32*, f32*);

extern Vec3f D_80800550_chchuffyglow;
extern Vec3f D_8080055C_chchuffyglow;

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ Vec3f vec[5];
    /* 0x48 */ f32 tbl[5][4];
} ChChuffyGlowMem;

void func_80800000_chchuffyglow(Actor* arg0, s32 arg1)
{
    Vec3f sp7C = D_80800550_chchuffyglow;
    Vec3f sp70 = D_8080055C_chchuffyglow;
    f32 sp60[4];
    AnimCtrl* anim;
    void* mem;
    s32 animId;
    s32 i;

    anim = func_80104248(arg0);
    mem = actor_getAdditionalMem(arg0, 0);
    func_80102780(arg0, sp70.f);
    func_8008B304(anim);
    animId = func_8008B4D4(anim);
    func_800DFFA0(animId, 3, (f32*)mem);
    for (i = 0; i < 5; i++) {
        func_800DFFA0(animId, i + 0x2A, (f32*)((u8*)mem + 0xC + i * 0xC));
        func_800D93A0(sp60, (f32*)((u8*)mem + 0x48 + i * 0x10));
        func_800DFF2C(animId, i + 0x2A, sp60);
    }
    func_800DF830(2);
    func_800DF410(_subaddiefade_entrypoint_0(arg0));
    func_800DF41C(animId);
    func_800DE448(sp7C.f, sp70.f, arg0->scale, NULL, func_8010347C(arg0->unk0));
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/uffyglow/func_80800180_chchuffyglow.s")
#else
// NONMATCHING: frame 200 vs 192 (locals 8 bytes lower, same order), temp register numbers, .rodata vs R_80800520 label
typedef struct {
    Vec3f v[5];
} ChChuffyGlowVecs;

extern ChChuffyGlowVecs D_80800568_chchuffyglow;
extern Vec3f D_808005A4_chchuffyglow;

void func_80800180_chchuffyglow(Actor* arg0)
{
    ChChuffyGlowVecs sp84 = D_80800568_chchuffyglow;
    Vec3f sp78 = D_808005A4_chchuffyglow;
    Vec3f sp6C;
    ChChuffyGlowMem* mem;
    f32 zero = 0.0f;
    u32 state;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    _chchuffy_entrypoint_1((s32)arg0->unk3C, (f32*)&arg0->actorData[0], (f32*)&arg0->actorData[4]);
    state = (u32)(*(u16*)((u8*)arg0 + 0x72)) >> 10;
    switch (state) {
    case 1:
        if (arg0->unk58 <= zero) {
            if (_subaddiefade_entrypoint_0(arg0) < 0xFD) {
                _subaddiefade_entrypoint_1(arg0, _subaddiefade_entrypoint_0(arg0) + 3);
            } else {
                *(u8*)((u8*)arg0 + 0x72) = (*(u8*)((u8*)arg0 + 0x72) & 0xFF03) | 8;
            }
        } else {
            arg0->unk58 = arg0->unk58 - time_getDelta();
        }
        break;
    case 2:
        if (!arg0->unk64_20) {
            *(u8*)((u8*)arg0 + 0x72) = (*(u8*)((u8*)arg0 + 0x72) & 0xFF03) | 0xC;
        }
        break;
    case 3:
        if (_subaddiefade_entrypoint_0(arg0) >= 7) {
            _subaddiefade_entrypoint_1(arg0, _subaddiefade_entrypoint_0(arg0) - 7);
        } else {
            actor_mark_delete(arg0);
        }
        break;
    }
    *(u8*)((u8*)arg0 + 0x65) = (*(u8*)((u8*)arg0 + 0x65) & 0xFFEF) |
        ((_chchuffy_entrypoint_1((s32)arg0->unk3C, (f32*)&arg0->actorData[0], (f32*)&arg0->actorData[4]) << 4) & 0x10);
    ml_vec3f_copy((f32*)mem, (f32*)&arg0->actorData[0]);
    ml_vec3f_apply_scale((f32*)mem, 0.0066666668f);
    ml_vec3f_subtract((f32*)mem, sp78.f);
    func_800E3980(sp6C.f);
    for (i = 0; i < 5; i++) {
        func_800EF4E4(mem->vec[i].f, ((f32*)&arg0->actorData[4])[0],
            ((f32*)&arg0->actorData[4])[1], zero, ((f32)i - 1.75f) * 750.0f, zero);
        func_800F18FC((f32*)&arg0->actorData[0], sp6C.f, mem->tbl[i]);
        mem->tbl[i][1] = mem->tbl[i][1] + 180.0f;
        mem->tbl[i][2] = 360.0f - mem->tbl[i][0];
        mem->tbl[i][0] = 0.0f;
        ml_vec3f_apply_scale(mem->vec[i].f, 0.0066666668f);
        ml_vec3f_subtract(mem->vec[i].f, sp84.v[i].f);
    }
}
#endif

void func_80800484_chchuffyglow(s32 arg0) 
{
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/uffyglow/func_8080048C_chchuffyglow.s")
#else
// NONMATCHING: only temp register numbering differs (t6/t7 vs t7/t8)
void func_8080048C_chchuffyglow(Actor* arg0)
{
    _subaddiefade_entrypoint_1(arg0, 0);
    arg0->unk58 = 5.0f;
    *(u8*)((u8*)arg0 + 0x65) |= 0x10;
}
#endif

s32 chchuffyglow_entrypoint_0(Actor* arg0)
{
    Actor* sp24;
    Actor** tmp = &arg0;

    sp24 = func_80106790(arg0);
    func_801084B0(0x30E, &sp24)->unk3C = sp24->unk0;
}

extern ActorData D_808005B0_chchuffyglow;
ActorData* chchuffyglow_entrypoint_1()
{
    return &D_808005B0_chchuffyglow;
}
