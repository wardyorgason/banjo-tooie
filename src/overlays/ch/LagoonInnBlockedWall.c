#include "common.h"

s32 timer_reachedZero(f32*);
void ml_vec3f_copy(f32*, f32*);
void ml_translateAngleDist(f32*, f32, f32);
u32 character_getActiveIndex(void);
void func_800F82D4(s32, s32);
void _glcutDll_entrypoint_6(u32, u32);
void actor_mark_delete(Actor*);
void _chexploder_entrypoint_3(void*, void*, u32);
void flag_setValueTrue(GameFlag);
void _subaddieaudioquick_entrypoint_2(Actor*, f32[3], s32*);
void func_80109704(f32*, s32, s32, s32, f32, s32, s32, s32);
s32 func_800BBCB8(f32*, f32*, f32, s32, s32*);
s32 event_sendToActorsOfType(s32 propId, ActorEventId eventId, s32);
s32 map_getCurrent(void);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
void func_800C4AF0(f32*, void*);
s32 _glcutDll_entrypoint_19(u32);
void func_80103110(Actor*, u32);
void func_80101FDC(Actor*, u32);
void _capod_entrypoint_13(Unk80132ED0*, Unk80132ED0*, u32, u32);
s32 actor_disableCollision(Actor*);
void func_800F8300(s32, s32, f32*);
extern s32 D_80800400_chLagoonInnBlockedWall[];
extern s32 D_8080046C_chLagoonInnBlockedWall;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/LagoonInnBlockedWall/func_80800000_chLagoonInnBlockedWall.s")
#else
// NONMATCHING: frame 8 bytes too big (0x38 vs 0x30) and position buffer spilled to sp+0x28 vs sp+0x24
void func_80800000_chLagoonInnBlockedWall(Actor* arg0)
{
    s32 state;
    f32 sp24[3];

    state = (u32)(*(u16*)((u8*)arg0 + 0x72)) >> 10;
    if (state != 2) {
        if (state == 3) {
            if (timer_reachedZero(&arg0->unk58)) {
                ml_vec3f_copy(sp24, arg0->position);
                ml_translateAngleDist(sp24, *(f32*)((u8*)arg0 + 0x48), -100.0f);
                _chexploder_entrypoint_3(arg0, sp24, 3);
                flag_setValueTrue(0x3A9);
            }
        }
        return;
    }
    if (timer_reachedZero(&arg0->unk58)) {
        func_800F82D4(character_getActiveIndex(), 0);
        _glcutDll_entrypoint_6(0x1A7, 0x32);
        actor_mark_delete(arg0);
    }
}
#endif

void func_808000C0_chLagoonInnBlockedWall()
{
    func_8010A63C();
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/LagoonInnBlockedWall/func_808000E0_chLagoonInnBlockedWall.s")
#else
// NONMATCHING: default `return 0` block placed before case 0x49 and an extra
// `b/move v0,zero` after it; float literals land in .rodata instead of R_ labels
s32 func_808000E0_chLagoonInnBlockedWall(Actor* arg0, s32 arg1, s32 arg2)
{
    f32 sp34[3];

    switch (arg1) {
    case 0x49:
        if (_glcutDll_entrypoint_19(0x32)) {
            arg0->unk58 = 0.4f;
            func_80103110(arg0, 1);
            func_80101FDC(arg0, 3);
            _capod_entrypoint_13(arg0->unk0, NULL, 0x1C, 0x910);
            return 1;
        }
        return 0;
    case 5:
        actor_disableCollision(arg0);
        ml_vec3f_copy(sp34, arg0->position);
        ml_translateAngleDist(sp34, *(f32*)((u8*)arg0 + 0x48), 100.0f);
        _chexploder_entrypoint_3(arg0, sp34, 3);
        func_800F8300(character_getActiveIndex(), 2, arg0->position);
        return 1;
    case 0x90:
        if (map_getCurrent() == 0xED) {
            func_80101FDC(arg0, 2);
            func_80103110(arg0, 1);
            arg0->unk58 = 0.8f;
        } else {
            actor_mark_delete(arg0);
        }
        func_800BABB8(0, arg0->position, arg0->position, arg0->scale, D_80800400_chLagoonInnBlockedWall);
        func_800C4AF0(arg0->position, &D_8080046C_chLagoonInnBlockedWall);
        return 1;
    }
    return 0;
}
#endif

extern ActorData D_80800480_chLagoonInnBlockedWall;
ActorData* chLagoonInnBlockedWall_entrypoint_0()
{
    return &D_80800480_chLagoonInnBlockedWall;
}

extern s32 D_808004C8_chLagoonInnBlockedWall[];
extern s32 D_80800514_chLagoonInnBlockedWall[];
extern s32 D_80800528_chLagoonInnBlockedWall[];
extern s32 D_8080054C_chLagoonInnBlockedWall[];

void func_8080025C_chLagoonInnBlockedWall(Actor* arg0, s32 arg1)
{
    f32 sp34[3];

    ml_vec3f_copy(sp34, arg0->position);
    sp34[1] += 80.0f;
    func_800BBCB8(sp34, NULL, arg0->scale * 1.2f, 8, D_80800528_chLagoonInnBlockedWall);
    func_800BBCB8(sp34, NULL, arg0->scale * 1.2f, 0x10, D_808004C8_chLagoonInnBlockedWall);
    func_800BBCB8(sp34, sp34, arg0->scale, 0xF, D_8080054C_chLagoonInnBlockedWall);
    func_80109704((f32*)arg0, 8, -0x28, 0xC8, 1.85f, 0xB4, 0x3C, 0x50);
    _subaddieaudioquick_entrypoint_2(arg0, sp34, &D_80800514_chLagoonInnBlockedWall);
    actor_mark_delete(arg0);
    event_sendToActorsOfType(0x488, 5, 0);
}


s32 func_80800398_chLagoonInnBlockedWall(Actor* arg0, s32 arg1, s32 arg2) {
    if (arg1 == 0x40) {
        func_8080025C_chLagoonInnBlockedWall(arg0, *(s32*)&arg2);
        return 1;
    }
    return 0;
}

extern ActorData D_80800570_chLagoonInnBlockedWall;
ActorData* chLagoonInnBlockedWall_entrypoint_1()
{
    return &D_80800570_chLagoonInnBlockedWall;
}
