#include "common.h"

extern ActorData D_80800420_ch1pfreeze;
ActorData* ch1pfreeze_entrypoint_0()
{
    return &D_80800420_ch1pfreeze;
}
void func_8080000C_ch1pfreeze(s32 arg0) 
{
}
extern void* actor_getAdditionalMem(Actor*, u32);
extern s32 func_800F7B9C(s32, u32);

void func_80800014_ch1pfreeze(Actor* arg0)
{
    if ((s32)arg0->unk70_10 < 4) {
        func_800F7B9C(*(s32*)actor_getAdditionalMem(arg0, 0), 0xF);
    }
}

typedef struct {
    s32 unk0;
    s32 vec[3];
    s32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
} ch1pfreeze_local;

extern void func_808002D0_ch1pfreeze(Actor*, s32);
extern f32 time_getDelta(void);
extern int ml_timer_update(f32*, f32);
extern void actor_mark_delete(Actor*);
extern f32 ml_mapNormal_f(f32, f32, f32);

void func_80800054_ch1pfreeze(Actor* arg0)
{
    ch1pfreeze_local* s0 = actor_getAdditionalMem(arg0, 0);
    s32 tmp = arg0->unk70_10;
    f32 zero = 0.0f;

    switch (tmp) {
    case 2:
        if (ml_timer_update(&s0->unk14, time_getDelta()) != 0) {
            func_808002D0_ch1pfreeze(arg0, 3);
        }
        s0->unk1C = 1.0f - s0->unk14 / s0->unk18;
        break;
    case 4:
        if (ml_timer_update(&s0->unk14, time_getDelta()) != 0) {
            actor_mark_delete(arg0);
            return;
        }
        s0->unk1C = s0->unk14 / s0->unk18;
        break;
    }
    s0->unk10 = ml_mapNormal_f(s0->unk1C, zero, 128.0f);
}

extern s32 func_800A89F8();
extern s32 func_800F5ECC(s32);
extern f32 func_800F5794(s32, f32*, s32);
extern void func_80101870(Actor*, void*);
extern void func_800B99CC(s32, s32, s32*);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/1pfreeze/func_8080014C_ch1pfreeze.s")
#else
// NONMATCHING: prologue constant loads / loop-counter init are scheduled in a different order
void func_8080014C_ch1pfreeze(Actor* arg0, s32 arg1)
{
    ch1pfreeze_local* s2 = actor_getAdditionalMem(arg0, 0);
    s32 s0;
    f32 f20;
    f32 f2;

    s0 = func_800A89F8();
    if (func_800F5ECC(s2->unk0) != s0) {
        f20 = 0.0f;
        if (arg0->unk70_10 != 4) {
            for (s0 = 0; s0 != 3; s0++) {
                f2 = func_800F5794(s2->unk0, arg0->position, s0);
                if (s0 != 2) {
                    arg0->rotation[0] = 0.0f;
                    f20 += f2;
                } else {
                    f2 = f20 * 0.25f;
                    arg0->rotation[0] = 90.0f;
                }
                arg0->scale = s2->unk1C * (f2 / 75.0f);
                func_80101870(arg0, (void*)arg1);
            }
        }
    } else {
        func_800B99CC(arg1, s2->unk10, s2->vec);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/1pfreeze/func_80800294_ch1pfreeze.s")
#else
// NONMATCHING: result in $v1 not $v0, and the original keeps a redundant b before `li v0,1`
s32 func_80800294_ch1pfreeze(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 ret = 0;

    if (arg1 == 4) {
        func_808002D0_ch1pfreeze(arg0, 4);
        ret = 1;
    }
    return ret;
}
#endif

extern void ml_vec3i_assign_value(s32*, s32, s32, s32);
extern void func_80103110(Actor*, u32);
extern void _sufreezy_entrypoint_4(s32, s32);
extern void func_80101FDC(Actor*, u32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/1pfreeze/func_808002D0_ch1pfreeze.s")
#else
// NONMATCHING: case-4 test is beql with lw a0 in the delay slot; original sets a1 = 8 in the beq delay slot
void func_808002D0_ch1pfreeze(Actor* arg0, s32 arg1)
{
    ch1pfreeze_local* v1 = actor_getAdditionalMem(arg0, 0);

    switch (arg1) {
    case 2:
        ml_vec3i_assign_value(v1->vec, 0x80, 0xC0, 0xFF);
        v1->unk10 = 0;
        v1->unk14 = 0.25f;
        v1->unk18 = 0.25f;
        v1->unk1C = 0.0f;
        break;
    case 3:
        func_80103110(arg0, 0);
        break;
    case 4:
        _sufreezy_entrypoint_4(arg0->unk0, 8);
        v1->unk14 = 0.25f;
        v1->unk18 = 0.25f;
        func_80103110(arg0, 1);
        break;
    }
    func_80101FDC(arg0, arg1);
}
#endif

extern void character_getCoords(s32, f32[3]);
extern Actor* func_80108474(u32, f32*, s32);
extern f32 func_800F5F24(u32);

u32 ch1pfreeze_entrypoint_1(s32 arg0)
{
    Actor* actor;
    f32 sp20[3];

    character_getCoords(arg0, sp20);
    actor = func_80108474(0x2C5, sp20, 0);
    *(s32*)actor_getAdditionalMem(actor, 0) = arg0;
    actor->rotation[1] = func_800F5F24(arg0);
    func_808002D0_ch1pfreeze(actor, 2);
    return actor->unk0;
}
