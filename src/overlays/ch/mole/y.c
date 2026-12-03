#include "common.h"
#include "su/expression.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDFED0.h"
#include "gc/dialogcamera.h"

extern Actor* _chmolehill_entrypoint_5(Actor*);
extern f32 D_80800BD0_chmoley[];

s32 func_80800000_chmoley(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg0->unk64_17) {
        return 0;
    }
    switch (arg1) {
    case 0x2E:
    case 0x2F:
    case 0x30:
        return func_8010114C((Unk80132ED0*)_chmolehill_entrypoint_5(func_80106790(arg0->unk3C)), arg1, arg2);
    case 0x52:
        _gcdialogcamera_entrypoint_3(D_80800BD0_chmoley, 1.0f);
        break;
    default:
        return 0;
    }
    return 1;
}


extern void func_800DF744(s32, s32);
extern void func_80101870(Actor*, void*);

void func_808000AC_chmoley(Actor* arg0, s32 arg1)
{
    if (arg0->unk64_20) {
        func_800DF744(3, 1);
        func_800DF744(5, 0);
    } else {
        func_800DF744(3, 0);
        func_800DF744(5, 1);
    }
    if (arg0->unk64_19) {
        func_800DF744(4, 1);
        func_800DF744(6, 0);
        func_800DF744(7, 1);
    } else {
        func_800DF744(4, 0);
        func_800DF744(6, 1);
        func_800DF744(7, 0);
    }
    func_800DF744(8, 0);
    func_80101870(arg0, (void*)arg1);
}


s32 func_80800190_chmoley(Actor* arg0)
{
    if (func_80104248(arg0) == NULL) {
        return 1;
    }
    switch (func_801022E4(arg0)) {
    case 0x2BC:
    case 0x2C8:
        return 1;
    case 0x2BF:
        if (func_80101E14(arg0, 0.0909f)) {
            arg0->unk64_19 = 1;
        } else if (func_80101E14(arg0, 0.8295f)) {
            arg0->unk64_19 = 0;
        }
        if (func_80101DDC(arg0)) {
            return 1;
        }
        break;
    default:
        if (func_80101E14(arg0, 0.999f)) {
            return 1;
        }
        break;
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mole/y/func_80800274_chmoley.s")

void func_8080088C_chmoley(Actor* arg0) 
{
    if (actor_getAdditionalMem(arg0,1) != 0)
    {
        _suexpression_entrypoint_8(arg0, 1);
    }
}
extern void* actor_getAdditionalMem(Actor*, u32);

void func_808008C0_chmoley(Actor* arg0)
{
    arg0->scale = 0.5f;
    _suexpression_entrypoint_7(arg0, 1, 0x6F);
    _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 0.0f, 0.0f);
}


extern void _chmoley_entrypoint_0(Actor*, s32);
void chmoley_entrypoint_0(Actor* arg0, s32 arg1)
{
    arg0->unk79_4 = arg1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mole/y/chmoley_entrypoint_1.s")

extern ActorData D_80800C10_chmoley;
ActorData* chmoley_entrypoint_2()
{
    return &D_80800C10_chmoley;
}
