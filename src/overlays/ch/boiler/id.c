#include "common.h"

extern ActorData D_80800D5C_chboilerid;
ActorData* chboilerid_entrypoint_0()
{
    return &D_80800D5C_chboilerid;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boiler/id/func_8080000C_chboilerid.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boiler/id/func_80800128_chboilerid.s")

void _subaddielink_entrypoint_3(s32*);

s32 func_808003AC_chboilerid(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0x95) {
        _subaddielink_entrypoint_3((s32*)((u8*)actor_getAdditionalMem(arg0, 0) + 0x60));
        return TRUE;
    }
    return FALSE;
}

void func_808003EC_chboilerid(s32 arg0)
{
    flag_setValueFalse(0x66F);
    func_800CF494();
}

void _mlwave_entrypoint_1(void*);

void func_80800418_chboilerid(Actor* arg0)
{
    _mlwave_entrypoint_1(actor_getAdditionalMem(arg0, 0));
}

void func_80800440_chboilerid(Actor* arg0)
{
    _mlwave_entrypoint_1((u8*)actor_getAdditionalMem(arg0, 0) + 0x20);
}

void func_80800468_chboilerid(Actor* arg0)
{
    _mlwave_entrypoint_1((u8*)actor_getAdditionalMem(arg0, 0) + 0x3C);
}

void func_80800700_chboilerid(u8*, u8*, u8*);

void chboilerid_entrypoint_1(s32 arg0, u8* arg1, u8* arg2, s32 arg3, s32 arg4)
{
    u8* end;
    u8* mem;

    mem = actor_getAdditionalMem(func_80106790(arg4), 0);
    end = arg2 + arg3 * 16;
    for (; arg2 < end; arg2 += 16, arg1 += 16) {
        func_80800700_chboilerid(arg1, arg2, mem);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boiler/id/chboilerid_entrypoint_2.s")

void func_8080079C_chboilerid(u8*, u8*, u8*);

void chboilerid_entrypoint_3(s32 arg0, u8* arg1, u8* arg2, s32 arg3, s32 arg4)
{
    u8* end;
    u8* mem;

    mem = actor_getAdditionalMem(func_80106790(arg4), 0);
    end = arg2 + arg3 * 16;
    for (; arg2 < end; arg2 += 16, arg1 += 16) {
        func_8080079C_chboilerid(arg1, arg2, mem);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boiler/id/chboilerid_entrypoint_4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boiler/id/func_80800700_chboilerid.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boiler/id/func_8080079C_chboilerid.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boiler/id/func_8080084C_chboilerid.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boiler/id/func_80800918_chboilerid.s")
#else
// NONMATCHING: frame 0x28 vs 0x30, angle spilled to 0x22(sp), register allocation
f32 _mlwave_entrypoint_4(void*, f32, f32, f32);
void ml_vec3s_to_vec3f(f32*, s16*);
f32 ml_vec3f_magnitude(f32*);

void func_80800918_chboilerid(s16* arg0, s16* arg1, u8* arg2)
{
    f32 sp24[3];
    s16 angle;

    angle = *(s16*)(arg2 + 0x5C);
    ml_vec3s_to_vec3f(sp24, arg0);
    arg1[1] = arg0[1] + (s16)_mlwave_entrypoint_4(arg2 + 0x3C, ml_vec3f_magnitude(sp24), 0.0f, (f32)angle);
}
#endif

void func_80800998_chboilerid(s32 arg0) 
{
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boiler/id/chboilerid_entrypoint_5.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boiler/id/chboilerid_entrypoint_6.s")

s32* _subaddiefind_entrypoint_0(f32*, s32, s32, s32);

s32 func_80800C48_chboilerid(Actor* arg0)
{
    u8* mem;
    s32* found;

    mem = actor_getAdditionalMem(arg0, 0);
    found = _subaddiefind_entrypoint_0(arg0->position, 0x118, -1, 0);
    if (found != NULL) {
        _subaddielink_entrypoint_1((s32*)(mem + 0x60), found[0]);
        return TRUE;
    }
    _subaddielink_entrypoint_0((s32*)(mem + 0x60));
    return FALSE;
}

s32 func_80800CB0_chboilerid(Actor* arg0)
{
    switch (*(s16*)((u8*)arg0 + 0x5E)) {
    case 0xD1:
        return 0;
    case 0xE7:
        return 1;
    default:
        return 2;
    }
}
