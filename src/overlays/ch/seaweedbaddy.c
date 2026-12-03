#include "common.h"
#include "su/deflect.h"
#include "su/baddierouteDll.h"
#include "su/chase.h"
#include "core2/1EE5DF0.h"

extern ActorData D_80800EB4_chseaweedbaddy;
ActorData* chseaweedbaddy_entrypoint_0()
{
    return &D_80800EB4_chseaweedbaddy;
}
extern ActorData D_80800EFC_chseaweedbaddy;
ActorData* chseaweedbaddy_entrypoint_1()
{
    return &D_80800EFC_chseaweedbaddy;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/seaweedbaddy/func_80800018_chseaweedbaddy.s")

void func_8080043C_chseaweedbaddy(Actor* arg0)
{
    _sudeflect_entrypoint_1(arg0->position, arg0->scale * 120.0f, arg0->scale * 100.0f, 0.0f, 0xA);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/seaweedbaddy/func_80800498_chseaweedbaddy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/seaweedbaddy/func_80800554_chseaweedbaddy.s")

extern f32 rand_f(void);
extern void func_80101EE4(Actor*, f32);
extern void func_80102FDC(Actor*, f32);
void func_8080065C_chseaweedbaddy(Actor* arg0)
{
    func_80102FDC(arg0, arg0->scale * 0.7f);
    func_80101EE4(arg0, rand_f());
}

extern void func_800DF744(s32, s32);
extern void func_80101870(Actor*, void*);
void func_808006A8_chseaweedbaddy(Actor* arg0, void* arg1)
{
    func_800DF744(1, 0);
    func_800DF744(2, 0);
    func_800DF744(3, 1);
    func_800DF744(4, 0);
    func_800DF744(5, 1);
    func_80101870(arg0, arg1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/seaweedbaddy/func_80800710_chseaweedbaddy.s")

typedef struct {
    u8 pad0[0x72];
    u16 unk72;
    u8 pad74[4];
    u32 pad78 : 29;
    u32 unk78_2 : 1;
    u32 pad78_0 : 2;
} SeaweedActor;

extern void func_80800710_chseaweedbaddy(Actor*, s32);
void func_808007E4_chseaweedbaddy(Actor* arg0, s32 arg1)
{
    SeaweedActor* a = (SeaweedActor*)arg0;

    if (!a->unk78_2 && ((u32)a->unk72 >> 10) != 4) {
        func_80800710_chseaweedbaddy(arg0, 4);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/seaweedbaddy/func_8080082C_chseaweedbaddy.s")

extern s32 func_8010C668(Actor*, f32*, f32, f32);
s32 func_80800910_chseaweedbaddy(Actor* arg0)
{
    if (arg0->unk64_29) {
        return 0;
    }
    if (!_subaddierouteDll_entrypoint_4(arg0)) {
        return 0;
    }
    if (!func_8010C9FC(arg0->position, 0x3E8, 0x1F4, -0x32)) {
        return 1;
    }
    if (!func_8010C668(arg0, arg0->position, 1000.0f, -200.0f)) {
        return 1;
    }
    return _suchase_entrypoint_0() != (Unk80132ED0*)arg0->unk0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/seaweedbaddy/func_808009BC_chseaweedbaddy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/seaweedbaddy/func_80800BCC_chseaweedbaddy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/seaweedbaddy/func_80800CE0_chseaweedbaddy.s")
