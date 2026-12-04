#include "common.h"

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
} ChJigsawCollectMem;

typedef struct {
    /* 0x00 */ u8 pad0[0x72];
    /* 0x72 */ u16 unk72;
} ChJigsawCollectActor;

extern void* actor_getAdditionalMem(Actor*, u32);
extern s32 collectable_getSpecialColorIdx_DUPE(s32, s32);
extern s32 func_800C8A98(void);
extern void func_800CF9E4(s32, s32, s32);
extern void func_800C8CB8(s32, f32[3]);
extern void func_800FC660(s32);
extern void func_800C8B84(s32);
extern void func_800FCAE0(u32, u32, u32);
extern void func_800FCA90(u32);
extern Actor* func_80108528(s32, f32[3], s32, Actor**);
extern s32 func_800BBCB8(f32*, f32*, f32, s32, s32*);

extern ActorData D_80800670_chjigsawcollect;
extern s32 D_808006D0_chjigsawcollect;
extern s32 D_808006B8_chjigsawcollect[];
extern s32 D_808006C4_chjigsawcollect[];

f32 time_getDelta(void);
u32 character_getActiveIndex(void);
void character_getCoords(s32, f32[3]);
f32 ml_absNormalizeAngle_f(f32);
f32 ml_normalizeAngle_f(f32);
f32 ml_map_f(f32, f32, f32, f32, f32);
void ml_translateAngleDist_3D(f32[3], f32, f32, f32);
void ml_vec3f_copy(f32[3], f32[3]);
f32 rand_f(void);
f32 rand_fBounded(f32, f32);
f32 func_800F15F8(f32, f32, f32);
f32 func_800F1DF4(f32[3], f32[3]);
void func_80101FDC(Actor*, u32);
void func_80103DFC(Actor*, f32*);
void func_800C4B64(f32);
s32 func_8001210C(s32);
void _subaddieaudioquick_entrypoint_2(Actor*, f32[3], s32*);
void _fxtwinkle_entrypoint_0(f32*);
void _fxsparkle_entrypoint_1(f32*, u32);
s32 _chlightfader_entrypoint_1(s32, f32, s32);
void actor_mark_delete(Actor*);
void func_808005B8_chjigsawcollect(Actor*, f32*);

ActorData* chjigsawcollect_entrypoint_0()
{
    return &D_80800670_chjigsawcollect;
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jigsaw/collect/func_8080000C_chjigsawcollect.s")
#else
// NONMATCHING: branch-likely vs bne+nop+b, delay slot store, float reg numbering
void func_8080000C_chjigsawcollect(Actor* arg0)
{
    ChJigsawCollectMem* mem;
    s32 temp;

    mem = actor_getAdditionalMem(arg0, 0);
    temp = collectable_getSpecialColorIdx_DUPE(mem->unkC, 1);
    if (temp == -1) {
        mem->unk10 = 0;
    } else {
        temp = func_800C8A98();
        mem->unk10 = temp;
        func_800CF9E4(mem->unkC, 1, temp);
        func_800C8CB8(mem->unk10, arg0->position);
    }
    mem->unk0 = -70.0f;
    mem->unk4 = 0.0f;
    mem->unk8 = 500.0f;
    func_800FC660(0x1C);
    func_800FC660(5);
    *(u8*)((u8*)arg0 + 0x65) |= 0x10;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jigsaw/collect/func_808000CC_chjigsawcollect.s")
#else
// NONMATCHING: frame size, float reg numbering, .rodata vs R_ label, delay slot, commutative order
void func_808000CC_chjigsawcollect(Actor* arg0)
{
    ChJigsawCollectMem* mem;
    f32 sp80[3];
    f32 sp74[3];
    f32 delta;
    f32 temp;
    f32 temp2;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    delta = time_getDelta();
    character_getCoords(character_getActiveIndex(), sp80);
    sp80[1] += 120.0f;
    switch ((u32)((ChJigsawCollectActor*)arg0)->unk72 >> 10) {
    case 1:
        temp = mem->unk4;
        mem->unk4 = temp + 600.0f * delta;
        mem->unk0 = mem->unk0 + 60.0f * delta;
        if (mem->unk0 >= 90.0f) {
            mem->unk0 = 90.0f;
            func_80101FDC(arg0, 2);
            if (arg0->unk64_20) {
                func_800FCAE0(0x1C, 0, 0x1F4);
                func_800FCA90(0x1C);
                *(u8*)((u8*)arg0 + 0x65) &= ~0x10;
            }
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808006B8_chjigsawcollect);
        } else if ((ml_absNormalizeAngle_f(temp) <= 0.0f) &&
                   (ml_absNormalizeAngle_f(mem->unk4) > 0.0f) &&
                   (ml_absNormalizeAngle_f(mem->unk0) < 70.0f)) {
            func_800C4B64(ml_map_f(ml_absNormalizeAngle_f(mem->unk0), -70.0f, 70.0f, 1.0f, 1.2f));
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808006C4_chjigsawcollect);
        }
        mem->unk0 = ml_absNormalizeAngle_f(mem->unk0);
        mem->unk4 = ml_absNormalizeAngle_f(mem->unk4);
        arg0->rotation[1] = ml_normalizeAngle_f(func_800F1DF4(arg0->position, sp80));
        func_80103DFC(arg0, sp74);
        temp = rand_fBounded(0.0f, 360.0f);
        temp2 = rand_fBounded(0.0f, 360.0f);
        ml_translateAngleDist_3D(sp74, temp, temp2, 20.0f);
        func_808005B8_chjigsawcollect(arg0, sp74);
        break;
    case 2:
        temp = func_800F15F8(mem->unk8, 1600.0f, delta * 1000.0f);
        mem->unk8 = temp;
        arg0->rotation[1] += delta * temp;
        for (i = 0; i < 4; i++) {
            if (rand_f() < 0.08f) {
                func_80103DFC(arg0, sp74);
                temp = rand_fBounded(0.0f, 360.0f);
                temp2 = rand_fBounded(0.0f, 360.0f);
                ml_translateAngleDist_3D(sp74, temp, temp2, 20.0f);
                _fxtwinkle_entrypoint_0(sp74);
            }
        }
        if (func_8001210C(3) == 0) {
            func_80103DFC(arg0, sp74);
            func_808005B8_chjigsawcollect(arg0, sp74);
        }
        if (mem->unk8 == 1600.0f) {
            _fxsparkle_entrypoint_1(arg0->position, 0xA);
            if (mem->unk10 != 0) {
                mem->unk10 = _chlightfader_entrypoint_1(mem->unk10, 2.2f, 2);
            }
            actor_mark_delete(arg0);
        }
        break;
    }
    ml_vec3f_copy(arg0->position, sp80);
    ml_translateAngleDist_3D(arg0->position, mem->unk0, mem->unk4,
        120.0f + ml_map_f(mem->unk0, -70.0f, 90.0f, 10.0f, 40.0f));
    if (mem->unk10 != 0) {
        ml_vec3f_copy(sp74, arg0->position);
        sp74[1] += 100.0f;
        func_800C8CB8(mem->unk10, sp74);
    }
}
#endif

void func_80800524_chjigsawcollect(Actor* arg0)
{
    ChJigsawCollectMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->unk10 != 0) {
        func_800C8B84(mem->unk10);
        mem->unk10 = 0;
    }
    if (arg0->unk64_20) {
        func_800FCAE0(0x1C, 0, 0x1F4);
        func_800FCA90(0x1C);
        *(u8*)((u8*)arg0 + 0x65) &= 0xFFEF;
    }
}

s32 func_808005A4_chjigsawcollect(s32 arg0, s32 arg1, s32 arg2) 
{
    return 0;
}

void func_808005B8_chjigsawcollect(Actor* arg0, f32* arg1)
{
    func_800BBCB8(arg1, NULL, 1.0f, 1, &D_808006D0_chjigsawcollect);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jigsaw/collect/chjigsawcollect_entrypoint_1.s")
#else
// NONMATCHING: only temp register numbering and two-load order differ
void chjigsawcollect_entrypoint_1(Actor* arg0, s32 arg1, s32 arg2)
{
    Actor* ret;
    s32 flag;

    flag = arg2;
    ret = func_80108528(0x4EF, (f32*)((u8*)arg0->unk0 + 4), 0, (Actor**)arg0);
    *(u8*)((u8*)ret + 0x73) = (flag & 1) | (*(u8*)((u8*)ret + 0x73) & 0xFFFE);
    *(s32*)((u8*)actor_getAdditionalMem(ret, 0) + 0xC) = arg1;
}
#endif
