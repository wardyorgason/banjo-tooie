#include "common.h"

extern s32 _chswitch_entrypoint_7(Actor*, s32);
extern void _chswitch_entrypoint_8(Actor*, s32);
extern s32 _chswitch_entrypoint_10(Actor*, s32, s32);

void func_80800000_chpotogoldbits(Actor* arg0)
{
    _chswitch_entrypoint_7(arg0, 0xA2D);
    _chswitch_entrypoint_8(arg0, 0x601);
}

s32 func_80800030_chpotogoldbits(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 7) {
        event_sendToActorsOfType(0x408, 7, 0);
        return 1;
    }
    return _chswitch_entrypoint_10(arg0, arg1, arg2);
}

extern ActorData D_80800920_chpotogoldbits;
ActorData* chpotogoldbits_entrypoint_0()
{
    return &D_80800920_chpotogoldbits;
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/potogoldbits/func_8080007C_chpotogoldbits.s")
#else
// NONMATCHING: local block 4 bytes too low (sp+0x20/0x2C vs sp+0x24/0x30)
extern void func_800FFA88(Unk80132ED0*);

void func_8080007C_chpotogoldbits(Actor* arg0)
{
    f32* pos;
    f32 sp2C[3];

    pos = arg0->position;
    ml_vec3f_copy((f32*)&arg0->actorData[4], pos);
    ml_vec3f_copy((f32*)&arg0->actorData[0], pos);
    if (map_getCurrent() == 0x136) {
        *(f32*)&arg0->actorData[1] = *(f32*)&arg0->actorData[1] - 500.0f;
        *(f32*)&arg0->actorData[3] = 0.0f;
        arg0->unk54 = 3.0f;
    } else {
        character_getCoords(character_getActiveIndex(), sp2C);
        if (func_800EA090() == 1 && arg0->position[1] <= sp2C[1]) {
            *(f32*)&arg0->actorData[1] = *(f32*)&arg0->actorData[1] - 2000.0f;
            *(f32*)&arg0->actorData[3] = 0.0f;
            arg0->unk54 = 3.0f;
            func_80101FDC(arg0, 9);
            func_800CE88C(0, 0);
        } else {
            func_800FFA88(arg0->unk0);
        }
    }
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/potogoldbits/func_80800188_chpotogoldbits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/potogoldbits/func_80800618_chpotogoldbits.s")

void chpotogoldbits_entrypoint_1(Actor* arg0, s32 arg1)
{
    event_sendToActorsOfType(0x408, 8, 0);
}

extern ActorData D_80800988_chpotogoldbits;
ActorData* chpotogoldbits_entrypoint_2()
{
    return &D_80800988_chpotogoldbits;
}
extern s32 _chdoormake_entrypoint_3(Actor*, f32, f32, f32, s32, s32);
extern void _chdoormake_entrypoint_5(Actor*, f32);
extern void _chdoormake_entrypoint_7(Actor*, f32);
extern void _chdoormake_entrypoint_8(Actor*, u32);

void func_80800810_chpotogoldbits(Actor* arg0)
{
    if (func_800EA090(arg0) == 0xD) {
        func_80101FDC(arg0, 4);
    }
    _chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, arg0->scale * 212.0f, 2, -1);
    _chdoormake_entrypoint_5(arg0, 1.0f);
    _chdoormake_entrypoint_7(arg0, 0.5f);
    _chdoormake_entrypoint_8(arg0, 2);
    if (arg0->unk70_10 == 4) {
        event_sendToActor(arg0, 8, 0);
    }
}

extern ActorData D_808009D0_chpotogoldbits;
ActorData* chpotogoldbits_entrypoint_3()
{
    return &D_808009D0_chpotogoldbits;
}
