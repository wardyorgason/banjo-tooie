#include "common.h"

void func_80800424_chfootwear(Actor*, s32);
s32 func_8080050C_chfootwear(s32, s32, s32);
s32 flag_getValue(GameFlag);

s32 func_80800364_chfootwear(Actor*, s32, Actor*);
s32 func_80800664_chfootwear(s32, s32);
s32 func_800F6D24(s32);
s32 func_800F65D0(s32);
s32 ability_getValue(AbilityId);
s32 character_includedInTransformMask(s32, s32);
s32 func_800F7C0C(s32, s32, f32);
void _sudialog_entrypoint_0(s32, s32);
extern s16 D_808006E0_chfootwear[];
extern s16 D_808006E2_chfootwear[];
extern s16 D_808006E6_chfootwear[];
extern s16 D_808006E8_chfootwear[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/footwear/func_80800000_chfootwear.s")
#else
// NONMATCHING: only the f4/f6 register names in the tail differ (same loads/stores/calls/order)
void func_80800000_chfootwear(Actor* arg0)
{
    s32 val;

    val = (arg0->unk6C_9);
    switch (val) {
        case 0x21A:
            *(s32*)((u8*)arg0 + 0x2C) = 0;
            break;
        case 0x22E:
            *(s32*)((u8*)arg0 + 0x2C) = 1;
            break;
        case 0x3DB:
            *(s32*)((u8*)arg0 + 0x2C) = 2;
            break;
        case 0x16A:
            *(s32*)((u8*)arg0 + 0x2C) = 3;
            break;
        case 0x471:
            *(s32*)((u8*)arg0 + 0x2C) = 4;
            break;
    }
    ml_vec3f_copy((f32*)((u8*)arg0 + 0x18), arg0->position);
    *(f32*)((u8*)arg0 + 0x34) = 0.0f;
    arg0->unk50 = arg0->rotation[1];
    func_80800424_chfootwear(arg0, 1);
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/footwear/func_808000B8_chfootwear.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/footwear/func_80800364_chfootwear.s")
#else
// NONMATCHING: only frame size, arg spill slots, register names and sb/call order differ
typedef struct {
    u8 pad0[0x16];
    u16 unk16;
    u8 pad18[0xC];
    u32 unk24;
} ChFootwearActorLocal;

s32 func_80800364_chfootwear(Actor* arg0, s32 arg1, Actor* arg2)
{
    if (arg1 == 0x3E) {
        if (!(((ChFootwearActorLocal*)arg2)->unk24 >> 22)) {
            if (flag_getValue(0x64F) != 0) {
                if (func_80800664_chfootwear((s32)arg0, (u32)((ChFootwearActorLocal*)arg2)->unk16 >> 5) != 0) {
                    *(u8*)((u8*)arg0 + 0x79) = ((u32)((ChFootwearActorLocal*)arg2)->unk16 >> 5) << 4 | (*(u8*)((u8*)arg0 + 0x79) & 0xF0F);
                    func_80800424_chfootwear(arg0, 2);
                    return 1;
                }
            }
        }
        return 0;
    }
    return 0;
}
#endif

void _subaddieDll_entrypoint_4(Actor*, u32);
void _fxsparkle_entrypoint_1(f32*, u32);
s32 actor_disableCollision(Actor*);
s32 actor_enableCollision(Actor*);

typedef struct {
    u8 pad0[0x24];
    f32 unk24;
    u8 pad28[0x4];
    u32 unk2C;
    s32 unk30;
} ChFootwearLocal;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/footwear/func_80800424_chfootwear.s")
#else
// NONMATCHING: only temporary register names differ (t6/t7 vs t7/t8, etc.)
void func_80800424_chfootwear(Actor* arg0, s32 arg1)
{
    ChFootwearLocal* self = (ChFootwearLocal*)arg0;

    switch (arg1) {
        case 1:
            _subaddieDll_entrypoint_4(arg0, 0);
            *(u8*)((u8*)arg0 + 0x65) |= 1;
            actor_enableCollision(arg0);
            break;
        case 2:
            actor_disableCollision(arg0);
            _fxsparkle_entrypoint_1(arg0->position, *(s16*)((u8*)D_808006E6_chfootwear + (self->unk2C * 10)));
            _subaddieDll_entrypoint_4(arg0, 1);
            *(u8*)((u8*)arg0 + 0x65) &= 0xFE;
            self->unk24 = 1.0f;
            break;
        case 3:
            break;
        case 4:
            arg0->alpha = 0;
            self->unk24 = 1.0f;
            break;
    }
    self->unk30 = arg1;
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/footwear/func_8080050C_chfootwear.s")

void func_80800644_chfootwear(s32 arg0, s32 arg1)
{
    func_8080050C_chfootwear(arg0, arg1, 0);
}

s32 func_80800664_chfootwear(s32 arg0,s32 arg1)
{
    return func_8080050C_chfootwear(arg0,arg1,0x1);
}

extern ActorData D_80800788_chfootwear;
ActorData* chfootwear_entrypoint_0()
{
    return &D_80800788_chfootwear;
}
extern ActorData D_808007D0_chfootwear;
ActorData* chfootwear_entrypoint_1()
{
    return &D_808007D0_chfootwear;
}
extern ActorData D_80800818_chfootwear;
ActorData* chfootwear_entrypoint_2()
{
    return &D_80800818_chfootwear;
}
extern ActorData D_80800860_chfootwear;
ActorData* chfootwear_entrypoint_3()
{
    return &D_80800860_chfootwear;
}
extern ActorData D_808008A8_chfootwear;
ActorData* chfootwear_entrypoint_4()
{
    return &D_808008A8_chfootwear;
}
