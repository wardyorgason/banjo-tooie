#include "common.h"

void actor_mark_delete(Actor *);

typedef struct {
    s16 unk0;
    u8 pad2[0xE];
} BitContFlagEntry;

extern BitContFlagEntry D_808009B4_chjigsawbitcont[];

void func_80800000_chjigsawbitcont(Actor *arg0, s32 arg1)
{
    func_80101FDC(arg0, arg1);
    if (arg1 == 2) {
        if (!flag_getValue(D_808009B4_chjigsawbitcont[arg0->unk74_7].unk0)) {
            flag_setValueTrue(D_808009B4_chjigsawbitcont[arg0->unk74_7].unk0);
            func_80108B04(arg0, 0);
        }
    }
}

typedef struct {
    u8 pad0[0x24];
    s16 unk24;
} BitContMem;

typedef struct {
    s16 unk0;
    s16 unk2;
    f32 unk4;
    f32 unk8;
    s16 unkC;
    s16 unkE;
} BitContRangeEntry;

extern BitContRangeEntry D_808009A8_chjigsawbitcont[];
void *actor_getAdditionalMem(Actor *, u32);
void _chjigsawcollect_entrypoint_1(Actor **, s32, s32);
void func_80100120(Actor *);
void func_80800890_chjigsawbitcont(Actor *, s32, s32);

s32 func_80800084_chjigsawbitcont(Actor *arg0, s32 arg1, s32 arg2)
{
    BitContMem *mem;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
        case 0x3D:
            if (arg2 == -1) {
                _chjigsawcollect_entrypoint_1(&arg0, D_808009A8_chjigsawbitcont[arg0->unk74_7].unk0, 0);
            } else {
                for (i = 0; i < D_808009A8_chjigsawbitcont[arg0->unk74_7].unk2; i++) {
                    if (!flag_getValue(D_808009A8_chjigsawbitcont[arg0->unk74_7].unkE + i)) {
                        func_80800890_chjigsawbitcont(arg0, i, arg2);
                    } else {
                        mem->unk24++;
                    }
                }
            }
            break;
        case 0xA:
            if (!arg0->unk74_21) {
                func_80100120(arg0);
            }
            if (arg0->unk74_7 == arg2) {
                if (!flag_getValue(D_808009A8_chjigsawbitcont[arg0->unk74_7].unkC)) {
                    func_80800000_chjigsawbitcont(arg0, 2);
                }
            }
            break;
        default:
            return 0;
    }
    return 1;
}

typedef struct {
    f32 unk0[3];
    f32 unkC;
    f32 unk10;
} BitContLocal214;

extern BitContFlagEntry D_808009AA_chjigsawbitcont[];
void *actor_getAdditionalMem(Actor *, u32);
f32 time_getDelta(void);
void func_800FCA90(u32);
void func_800FCAE0(u32, u32, u32);
s32 func_800FCCD4(s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jigsaw/bitcont/func_80800214_chjigsawbitcont.s")
#else
// NONMATCHING: mem lives in v1 (original a1) and temp registers numbered one lower
void func_80800214_chjigsawbitcont(Actor *arg0)
{
    BitContMem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (arg0->unk64_20) {
        ((BitContLocal214 *)&arg0->actorData)->unk10 -= time_getDelta();
        if (((BitContLocal214 *)&arg0->actorData)->unk10 < 0.0f) {
            ((BitContLocal214 *)&arg0->actorData)->unk10 = 0.0f;
            arg0->unk64_20 = 0;
            if (mem->unk24 < D_808009AA_chjigsawbitcont[arg0->unk74_7].unk0) {
                if (func_800FCCD4(5)) {
                    func_800FCAE0(5, 0, 8000);
                    func_800FCA90(5);
                }
            }
        }
    }
}
#endif

s32 collectable_isCollected(s32, s32);
s32 _gccubesearch_entrypoint_9(s32, Prop **, s32);
void ml_vec3s_to_vec3f(f32 dst[3], s16 src[3]);

void func_808002E4_chjigsawbitcont(Actor *arg0)
{
    Prop *props[3];
    f32 (*mem)[3];
    s32 n;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    arg0->unk74_7 = arg0->unk74_7 - 0x32;
    if (arg0->unk74_7 != 0) {
        actor_mark_delete(arg0);
        return;
    }
    if (collectable_isCollected(D_808009A8_chjigsawbitcont[arg0->unk74_7].unk0, 1)) {
        actor_mark_delete(arg0);
        return;
    }
    ((BitContMem *)mem)->unk24 = 0;
    n = _gccubesearch_entrypoint_9(0x312, props, 3);
    for (i = 0; i < n; i++) {
        ml_vec3s_to_vec3f(mem[i], props[i]->position);
    }
    if (flag_getValue(D_808009B4_chjigsawbitcont[arg0->unk74_7].unk0)) {
        func_80108B04(arg0, 1);
    }
}

extern BitContFlagEntry D_808009B6_chjigsawbitcont[];
Actor *func_80106790(Unk80132ED0 *);
void collectable_collectItem(s32, s32);
void func_800FC660(s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jigsaw/bitcont/func_8080040C_chjigsawbitcont.s")
#else
// NONMATCHING: table entry pointer and count in a2/v1, original v1/v0
void func_8080040C_chjigsawbitcont(Actor *arg0)
{
    Actor *ctrl;
    BitContMem *mem;
    f32 ratio;

    ctrl = func_80106790(arg0->unk3C);
    mem = actor_getAdditionalMem(ctrl, 0);
    mem->unk24++;
    flag_setValueTrue(D_808009B6_chjigsawbitcont[ctrl->unk74_7].unk0 + arg0->unk6C_0);
    if (D_808009A8_chjigsawbitcont[ctrl->unk74_7].unk2 == mem->unk24) {
        collectable_collectItem(D_808009A8_chjigsawbitcont[ctrl->unk74_7].unk0, 1);
        func_800FC660(5);
        func_80108B04(ctrl, -1);
    } else {
        if (!ctrl->unk64_20) {
            ratio = (f32)mem->unk24 / (f32)D_808009A8_chjigsawbitcont[ctrl->unk74_7].unk2;
            ((BitContLocal214 *)&ctrl->actorData)->unk10 = 1.75f * ratio;
            func_800FC660(5);
        } else {
            ratio = 1.0f / (f32)D_808009A8_chjigsawbitcont[ctrl->unk74_7].unk2;
            ((BitContLocal214 *)&ctrl->actorData)->unk10 += 1.75f * ratio;
            func_800FCAE0(5, 0x7FFF, 8000);
        }
        ctrl->unk64_20 = 1;
    }
}
#endif

extern ActorData D_808009B8_chjigsawbitcont;
ActorData* chjigsawbitcont_entrypoint_0()
{
    return &D_808009B8_chjigsawbitcont;
}

typedef struct {
    f32 unk0[3];
    f32 unkC;
} BitContLocal;

#define BITCONT_LOCAL(a) ((BitContLocal *)&(a)->actorData)

f32 rand_fBounded(f32, f32);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
void _subaddiebounce_entrypoint_0(Actor *);
void _subaddieDll_entrypoint_4(Actor *, u32);

void func_80800570_chjigsawbitcont(Actor *arg0, s32 arg1)
{
    func_80101FDC(arg0, arg1);
    switch (arg0->unk70_10) {
        case 2:
            arg0->unk79_4 = 3;
            BITCONT_LOCAL(arg0)->unkC = rand_fBounded(0.0f, 250.0f);
            _subaddiebounce_entrypoint_0(arg0);
            arg0->unk64_16 = 1;
            break;
        case 3:
            ml_vec3f_copy(arg0->position, BITCONT_LOCAL(arg0)->unk0);
            _subaddieDll_entrypoint_4(arg0, 0);
            break;
        case 4:
            ml_vec3f_copy(arg0->position, BITCONT_LOCAL(arg0)->unk0);
            arg0->unk64_16 = 1;
            break;
    }
}

extern s32 D_80800A00_chjigsawbitcont[];
void func_8080040C_chjigsawbitcont(Actor *);
s32 func_800E3E8C(s32, f32);
s32 func_8001211C(void);
f32 rand_f(void);
s32 func_800BBCB8(f32[3], f32[3], f32, s32, s32*);
s32 func_8010C9B0(f32[3], u32);
void actor_mark_delete(Actor*);

void func_80800634_chjigsawbitcont(Actor *arg0)
{
    if (func_800E3E8C((s32)arg0->position, 50.0f) && !(func_8001211C() & 3)) {
        if (rand_f() < 0.1f) {
            func_800BBCB8(arg0->position, NULL, 1.0f, 2, D_80800A00_chjigsawbitcont);
        }
    }
    if (func_8010C9B0(arg0->position, 50)) {
        func_8080040C_chjigsawbitcont(arg0);
        actor_mark_delete(arg0);
    }
}

extern s32 D_808009A0_chjigsawbitcont[];
s32 _subaddiebounce_entrypoint_1(Actor *);
s32 _subaddiebounce_entrypoint_2(Actor *);
void _subaddieaudioquick_entrypoint_2(Actor *, f32[3], s32 *);

void func_808006D8_chjigsawbitcont(Actor *arg0)
{
    f32 delta;
    f32 temp;

    switch (arg0->unk70_10) {
        case 1:
            arg0->unk64_16 = 0;
            if (0.0f < arg0->unk58) {
                arg0->unk58 -= time_getDelta();
            } else {
                func_80800570_chjigsawbitcont(arg0, 2);
            }
            break;
        case 2:
            delta = time_getDelta();
            func_80800634_chjigsawbitcont(arg0);
            if (arg0->unk79_4 >= 3) {
                if (_subaddiebounce_entrypoint_1(arg0)) {
                    arg0->unk79_4 = 2;
                    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808009A0_chjigsawbitcont);
                }
                temp = 360.0f * delta;
                arg0->rotation[1] += temp;
                arg0->rotation[0] += temp;
            } else if (_subaddiebounce_entrypoint_2(arg0)) {
                arg0->unk79_4--;
                if (arg0->unk79_4 <= 0) {
                    func_80800570_chjigsawbitcont(arg0, 3);
                }
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808009A0_chjigsawbitcont);
            }
            break;
        case 3:
        case 4:
            func_80800634_chjigsawbitcont(arg0);
            break;
    }
}

typedef struct {
    u8 pad0[0x24];
    f32 unk24;
    u8 pad28[0xC];
    f32 unk34;
    f32 unk38;
} BitContUnk868;

void func_80800868_chjigsawbitcont(BitContUnk868 *arg0)
{
    arg0->unk38 = 0.2f;
    arg0->unk34 = -1500.0f;
    arg0->unk24 = 840.0f;
}

Actor *func_801084B0(s32, Actor **);

void func_80800890_chjigsawbitcont(Actor *arg0, s32 arg1, s32 arg2)
{
    Actor *actor;
    f32 (*mem)[3];

    actor = func_801084B0(0x17F, &arg0);
    mem = actor_getAdditionalMem(arg0, 0);
    actor->unk6C_0 = arg1;
    ml_vec3f_copy(BITCONT_LOCAL(actor)->unk0, mem[actor->unk6C_0]);
    actor->unk3C = arg0->unk0;
    actor->unk58 = rand_fBounded(D_808009A8_chjigsawbitcont[arg0->unk74_7].unk4, D_808009A8_chjigsawbitcont[arg0->unk74_7].unk8);
    switch (arg2) {
        case 0:
            _subaddieDll_entrypoint_4(actor, 1);
            break;
        case 1:
            func_80800570_chjigsawbitcont(actor, 4);
            break;
    }
}

extern ActorData D_80800A28_chjigsawbitcont;
ActorData* chjigsawbitcont_entrypoint_1()
{
    return &D_80800A28_chjigsawbitcont;
}
