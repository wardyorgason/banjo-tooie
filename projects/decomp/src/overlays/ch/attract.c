#include "ch/attract.h"

typedef struct {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 unk3;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ u8 unk18;
} ChAttractEntry;

extern u8 D_8080046A_chattract[];
extern f32 D_8080046C_chattract[];
extern f32 D_80800470_chattract[];
extern ChAttractEntry D_80800468_chattract[];
extern ActorData D_808004F4_chattract;
extern s32 B_80800540_chattract;
void chattract_entrypoint_2(s32);
void _subaddiefade_entrypoint_5(Actor*);
void func_80800204_chattract(Actor*, GraphicsBuffers*);
s32 func_808002AC_chattract(Actor*, s32, s32);
void func_800DF4CC(f32*);
ActorData* chattract_entrypoint_0()
{
    return &D_808004F4_chattract;
}
void func_8080000C_chattract(s32 arg0) 
{
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/attract/func_80800014_chattract.s")
#else
// NONMATCHING: temp register numbers only (t-reg allocation shifted by one in the unk79_4 arm)
void func_80800014_chattract(Actor* arg0)
{
    ChAttractEntry* e;

    if (arg0->unk54 != 0.0f) {
        arg0->rotation[1] = arg0->unk54 * time_getDelta() + arg0->rotation[1];
    }
    if (arg0->unk79_4) {
        if ((*(u16*)((u8*)arg0 + 0x78) & 3) == 0 && timer_reachedZero(&arg0->unk58)) {
            if (D_8080046A_chattract[((u32)(*(u16*)((u8*)arg0 + 0x76)) >> 7) * 0x1C] != 0) {
                _subaddiefade_entrypoint_2(arg0);
            } else {
                _subaddiefade_entrypoint_1(arg0, 0xFF);
            }
            arg0->unk58 = D_8080046C_chattract[((u32)(*(u16*)((u8*)arg0 + 0x76)) >> 7) * 7];
            arg0->unk79_4 = 0;
            func_80102424(arg0, ((u32)*(u16*)((u8*)arg0 + 0x72)) >> 10);
        }
    } else {
        if ((*(u16*)((u8*)arg0 + 0x78) & 3) == 0 && timer_reachedZero(&arg0->unk58)) {
            e = &D_80800468_chattract[((u32)(*(u16*)((u8*)arg0 + 0x76)) >> 7)];
            if (e->unk8 != 0.0f) {
                if (e->unk3 != 0) {
                    _subaddiefade_entrypoint_5(arg0);
                } else {
                    _subaddiefade_entrypoint_1(arg0, 0);
                }
                arg0->unk58 = D_80800470_chattract[((u32)(*(u16*)((u8*)arg0 + 0x76)) >> 7) * 7];
                arg0->unk79_4 = 1;
            } else {
                if (e->unk3 != 0) {
                    _subaddiefade_entrypoint_3(arg0);
                } else {
                    actor_mark_delete(arg0);
                }
            }
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/attract/func_80800204_chattract.s")
#else
// NONMATCHING: register allocation/scheduling only (mtc1 zero,$f2 hoisted, c.eq.s operand order, arg setup order)
void func_80800204_chattract(Actor* arg0, GraphicsBuffers* arg1)
{
    f32 sp3C[3];
    f32 tmp;

    tmp = arg0->rotation[1];
    if (tmp != 0.0f) {
        ml_vec3f_assign_value(sp3C, 0.0f, tmp, 0.0f);
        func_800DF4CC(sp3C);
    }
    func_800DF410(arg0->alpha);
    func_800DF47C(func_801015D0, arg0);
    func_800DF944(arg1, arg0->position, 0.0f, arg0->scale, 0, 1, func_8010347C(arg0->unk0));
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/attract/func_808002AC_chattract.s")
#else
// NONMATCHING: register numbers and instruction order only (sb unk79_4 scheduled later)
s32 func_808002AC_chattract(Actor* arg0, s32 arg1, s32 arg2)
{
    ChAttractEntry* e;

    if (arg1 == 0x95) {
        e = &D_80800468_chattract[((u32)(*(u16*)((u8*)arg0 + 0x76)) >> 7)];
        func_80103140(arg0, e->unk0, 0);
        func_80102424(arg0, ((u32)(*(u16*)((u8*)arg0 + 0x76)) >> 7));
        arg0->unk58 = e->unk4;
        arg0->scale = e->unkC;
        *(u8*)((u8*)arg0 + 0x7A) = (e->unk18 << 6) | (*(u8*)((u8*)arg0 + 0x7A) & 0xFF3F);
        if (e->unk2 != 0) {
            _subaddiefade_entrypoint_2(arg0);
        }
        arg0->position[0] = (f32)e->unk10;
        arg0->position[1] = (f32)e->unk12;
        arg0->unk79_4 = 0;
        arg0->unk54 = e->unk14;
        return 1;
    }
    return 0;
}
#endif

void chattract_entrypoint_1(s32 arg0) {
    _chbaddiesetup_entrypoint_1(&_chattract_entrypoint_2, arg0);
}

void chattract_entrypoint_2(s32 arg0)
{
    Actor* temp_v0;

    temp_v0 = func_80108454(0x4B5, &B_80800540_chattract, 0);
    if (temp_v0 != 0)
    {
        temp_v0->unk74_7 = arg0 + 1;
        temp_v0->unk0->unk12_1 = 1;
        func_800EC828();
    }
}