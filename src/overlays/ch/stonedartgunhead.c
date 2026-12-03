#include "common.h"

s32 _gccubesearch_entrypoint_13(f32*, s32);
Prop* _gccubesearch_entrypoint_1(s32, f32[3]);
s32 _gspropctrl_entrypoint_12(Prop*);
s32 _gspropctrl_entrypoint_13(Prop*);
f32 func_800EFB8C(f32*, f32*);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stonedartgunhead/func_80800000_chstonedartgunhead.s")
#else
// NONMATCHING: original spills the position pointer to sp+0x24 and reloads it; ours recomputes addiu s0+4. Stack slots shifted.
void func_80800000_chstonedartgunhead(Actor* arg0)
{
    f32 sp28[3];
    Prop* prop;
    f32* pos;

    pos = arg0->position;
    _gccubesearch_entrypoint_13(sp28, 0x122);
    (f32)arg0->actorData[0] = func_800EFB8C(pos, sp28);
    prop = _gccubesearch_entrypoint_1(0x122, sp28);
    (f32)arg0->actorData[1] = (f32)_gspropctrl_entrypoint_12(prop) + 1.0f;
    (f32)arg0->actorData[4] = (f32)_gspropctrl_entrypoint_13(prop);
    *(u8*)((u8*)arg0 + 0x64) |= 1;
    *(u8*)((u8*)arg0->unk0 + 0x2A) |= 0x20;
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stonedartgunhead/func_808000A8_chstonedartgunhead.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stonedartgunhead/func_808001B4_chstonedartgunhead.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stonedartgunhead/func_80800224_chstonedartgunhead.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stonedartgunhead/func_80800364_chstonedartgunhead.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stonedartgunhead/func_80800908_chstonedartgunhead.s")

typedef struct {
    u8 pad0[0x72];
    u16 unk72;
} ChStoneDartGunLocal;

s32 func_80800224_chstonedartgunhead(Actor*, s32);
s32 func_80800908_chstonedartgunhead(Actor*, Actor*);
void func_808000A8_chstonedartgunhead();

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stonedartgunhead/func_80800AA4_chstonedartgunhead.s")
#else
// NONMATCHING: arg2 not spilled; branch-likely forms and instruction order differ (same operations)
s32 func_80800AA4_chstonedartgunhead(Actor* arg0, s32 arg1, Actor* arg2)
{
    s32 temp;

    switch (arg1) {
        case 0x3D:
            func_808000A8_chstonedartgunhead();
            return 1;
        case 0x3F:
            temp = (u32)((ChStoneDartGunLocal*)arg0)->unk72 >> 10;
            if (!(temp < 6)) {
                if (temp < 10) {
                    return 1;
                }
            }
            if ((((*(u32*)((u8*)arg0->unk0 + 0x18)) << 11) >> 28) == 1) {
                if (temp == 6) {
                    return 1;
                }
                if (temp == 7) {
                    return 1;
                }
                func_80800224_chstonedartgunhead(arg0, 6);
            }
            return 1;
        case 0x40:
            func_80800908_chstonedartgunhead(arg0, arg2);
            return 1;
    }
    return 0;
}
#endif

void func_800DF744(s32, s32);
void func_80101870(Actor*, void*);

void func_80800B6C_chstonedartgunhead(Actor* arg0, s32 arg1)
{
    s32 val;

    func_800DF744(2, 1);
    func_800DF744(3, 0);
    if (arg0->unk0->unk28_13) {
        val = 1;
    } else {
        val = 2;
    }
    func_800DF744(4, val);
    func_80101870(arg0, (void*)arg1);
}

extern ActorData D_80800F10_chstonedartgunhead;
ActorData* chstonedartgunhead_entrypoint_0()
{
    return &D_80800F10_chstonedartgunhead;
}
void ml_vec3f_copy(f32*, f32*);
void func_80800BE8_chstonedartgunhead(Actor* arg0)
{
    ml_vec3f_copy((f32*)((u8*)arg0 + 0x18), arg0->position);
    arg0->unk58 = 4.0f;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stonedartgunhead/func_80800C28_chstonedartgunhead.s")

typedef struct {
    u8 pad0[0x24];
    u32 unk24;
} Unk80800D50;

void func_80102424(Actor*, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stonedartgunhead/func_80800D50_chstonedartgunhead.s")
#else
// NONMATCHING: unused arg0 is spilled instead of arg2; bnez vs bnezl; result computed in v1 then moved
s32 func_80800D50_chstonedartgunhead(Actor* arg0, s32 arg1, Unk80800D50* arg2)
{
    s32 ret;

    if (arg1 == 0x40) {
        if ((arg2->unk24 >> 22) == 0) {
            func_80102424((Actor*)arg2, 9);
        }
        ret = 1;
    } else {
        ret = 0;
    }
    return ret;
}
#endif

extern ActorData D_80800FB0_chstonedartgunhead;
ActorData* chstonedartgunhead_entrypoint_1()
{
    return &D_80800FB0_chstonedartgunhead;
}
