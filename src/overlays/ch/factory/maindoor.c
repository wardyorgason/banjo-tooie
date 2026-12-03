#include "ch/factory/maindoor.h"

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/maindoor/func_80800000_chfactorymaindoor.s")

extern u32 D_808004C0_chfactorymaindoor[];
extern s32 D_808004CC_chfactorymaindoor[];
s32 func_8009EC88(s32, s32, s32, s32);
s32 timer_reachedZero_dupe(f32*);
void func_80103110(Actor*, u32);
void _subaddieaudioloop_entrypoint_2(Actor*);
s32 _subaddieaudioloop_entrypoint_4(Actor*, f32*, u32, u32*);
void _subaddieaudioquick_entrypoint_2(Actor*, f32[3], s32*);
f32 ml_map_f(f32, f32, f32, f32, f32);
f32 func_80103EF4(Actor*);
void _capod_entrypoint_13(Unk80132ED0*, Unk80132ED0*, u32, u32);

void func_80800078_chfactorymaindoor(Actor *arg0) {
    f32 pad;
    f32 temp;

    switch (arg0->unk70_10) {
    case 1:
        if (flag_getValue(0xA00) && flag_getValue(0xA01)) {
            func_8009EC88(0x102, 2, 0x100, 9);
            func_80101FDC(arg0, 2);
            _capod_entrypoint_13(arg0->unk0, arg0->unk0, 4, 0x830);
        }
        break;
    case 2:
        if (timer_reachedZero_dupe(&arg0->unk58)) {
            func_80101FDC(arg0, 3);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808004CC_chfactorymaindoor);
            _subaddieaudioloop_entrypoint_2(arg0);
            arg0->position[1] = *(f32 *)&arg0->actorData[7] + func_80103EF4(arg0) * 0.8f;
        } else {
            _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_808004C0_chfactorymaindoor);
            temp = func_80103EF4(arg0);
            arg0->position[1] = *(f32 *)&arg0->actorData[7] + ml_map_f(arg0->unk58, 8.0f, 0.0f, 0.0f, 0.8f) * temp;
        }
        break;
    case 3:
        flag_setValueTrue(0x1AB);
        func_80103110(arg0, 0);
        break;
    }
}

s32 map_getCurrent(void);
void _glcutDll_entrypoint_6(u32, u32);

s32 func_808001F0_chfactorymaindoor(Actor *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
    case 0x49:
        if (arg2 == 0x43) {
            func_80101FDC(arg0, 2);
            arg0->unk58 = ml_map_f(0.4f, 0.0f, 1.0f, 8.0f, 0.0f);
            _capod_entrypoint_13(arg0->unk0, arg0->unk0, 3, 0x2910);
            return 1;
        }
        return 0;
    case 0x95:
        if (map_getCurrent() == 0x101 && arg0->unk70_10 == 2) {
            func_80101FDC(arg0, 2);
            arg0->unk58 = ml_map_f(0.66f, 0.0f, 1.0f, 8.0f, 0.0f);
            _capod_entrypoint_13(arg0->unk0, arg0->unk0, 0x1D, 0x2810);
        }
        return 1;
    case 0xB:
        if (arg2 == 4 && map_getCurrent() == 0x101) {
            _glcutDll_entrypoint_6(0x100, 0x43);
            return 3;
        }
        return 3;
    }
    return 0;
}

extern ActorData D_808004D4_chfactorymaindoor;
ActorData* chfactorymaindoor_entrypoint_0()
{
    return &D_808004D4_chfactorymaindoor;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/maindoor/func_80800344_chfactorymaindoor.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/maindoor/func_808003A8_chfactorymaindoor.s")

extern ActorData D_8080051C_chfactorymaindoor;
ActorData* chfactorymaindoor_entrypoint_1()
{
    return &D_8080051C_chfactorymaindoor;
}
void func_8080041C_chfactorymaindoor(s32 arg0)
{
    _chswitch_entrypoint_3(arg0,FLAG_188_UNK);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/maindoor/func_8080043C_chfactorymaindoor.s")

extern ActorData D_80800564_chfactorymaindoor;
ActorData* chfactorymaindoor_entrypoint_2()
{
    return &D_80800564_chfactorymaindoor;
}
