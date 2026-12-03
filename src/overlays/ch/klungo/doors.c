#include "common.h"

extern ActorData D_808004C0_chklungodoors;
ActorData* chklungodoors_entrypoint_0()
{
    return &D_808004C0_chklungodoors;
}
extern ActorData D_80800508_chklungodoors;
ActorData* chklungodoors_entrypoint_1()
{
    return &D_80800508_chklungodoors;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/doors/func_80800018_chklungodoors.s")

/* prototypes for this unit */
typedef struct {
    u8 pad0[0x28];
    s32 unk28;
} ChKlungoDoorsLocal;

void _chdoor_entrypoint_0(Actor*);
s32 _chdoor_entrypoint_1(Actor*, s32, s32);
s32 _subaddiefade_entrypoint_0(Actor*);
s32 _subaddieaudioloop_entrypoint_4(Actor*, f32*, u32, u32*);
void _subaddieaudioloop_entrypoint_0(Actor*, f32);
f32 ml_map_f(f32, f32, f32, f32, f32);
s32 timer_reachedZero(f32*);
s32 actor_enableCollision(Actor*);
s32 actor_disableCollision(Actor*);
void actor_setCollision(Actor*, s32);
void func_80103110(Actor*, u32);
void func_80103140(Actor*, u32, u16);
s32 _chdoormake_entrypoint_3(Actor*, f32, f32, f32, s32, s32);
s32 _chdoormake_entrypoint_4(Actor*, s32, s32);
void _chdoormake_entrypoint_5(Actor*, f32);
void _chdoormake_entrypoint_6(Actor*, f32);
void _chdoormake_entrypoint_8(Actor*, u32);
f32 func_800EC75C(s32, f32*);
void _chelectricfence_entrypoint_1(Actor*, f32*);
void func_80102FDC(Actor*, f32);
void func_8010A800(Actor*, s32);
s32 map_getCurrent(void);

extern u8 D_8080049E_chklungodoors[];
extern u32 D_80800550_chklungodoors[];

void func_80800234_chklungodoors(Actor* arg0)
{
    s32 fade;

    _chdoor_entrypoint_0(arg0);
    if (D_8080049E_chklungodoors[((ChKlungoDoorsLocal*)arg0)->unk28 * 16] != 0) {
        fade = _subaddiefade_entrypoint_0(arg0);
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, fade > 0, &D_80800550_chklungodoors);
        _subaddieaudioloop_entrypoint_0(arg0, ml_map_f((f32)fade, 0.0f, 255.0f, 0.7f, 1.4f));
        if ((((u32)*(u16*)((u8*)arg0 + 0x72)) >> 10) == 1 && timer_reachedZero((f32*)((u8*)arg0 + 0x2C)) != 0) {
            actor_enableCollision(arg0);
        }
    }
}


#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/doors/func_80800300_chklungodoors.s")
