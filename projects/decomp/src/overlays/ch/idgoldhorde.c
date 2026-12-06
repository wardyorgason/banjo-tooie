#include "common.h"
#include "core2/1ED8C80.h"

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ f32 unk8;
} ChIdGoldHordeMem;

extern s32 func_800BEA88(s32);
extern s16 _glidmake_entrypoint_3(s32, s16);
extern void _glid_entrypoint_3(void*, s32, void*, s32);
extern void _chidgoldhorde_entrypoint_1(void);

extern ActorData D_808001F0_chidgoldhorde;
ActorData* chidgoldhorde_entrypoint_0()
{
    return &D_808001F0_chidgoldhorde;
}

void func_8080000C_chidgoldhorde(Actor* arg0)
{
    ChIdGoldHordeMem* mem;
    s32 unk;

    mem = actor_getAdditionalMem(arg0, 0);
    unk = func_800BEA88(0);
    mem->unk0 = (u32)(*(u16*)((u8*)arg0 + 0x76)) >> 7;
    mem->unk2 = _glidmake_entrypoint_3(unk, mem->unk0);
    mem->unk8 = arg0->rotation[1] * 0.0027777778f;
    arg0->unk64_16 = 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/idgoldhorde/chidgoldhorde_entrypoint_1.s")
#else
// NONMATCHING: stack slots 4 bytes high and .rodata vs R_ float label; same code otherwise
void chidgoldhorde_entrypoint_1(s16* arg0, u8* arg1, Unk80132ED0* arg2, s32 arg3)
{
    ChIdGoldHordeMem* mem;
    f32 vec[3];
    f32 scale[3];
    s32 i;

    mem = actor_getAdditionalMem(func_80106790(arg2), 0);
    if (mem->unk6 != mem->unk4++) {
        return;
    }
    ml_vec3s_to_vec3f(vec, arg0);
    for (i = 0; i < 3; i++) {
        scale[i] = ((s8*)arg3)[i] * 0.3937007785f;
    }
    ml_vec3f_add(vec, scale);
    _fxsparkle_entrypoint_1(vec, 9);
}
#endif

void func_8080015C_chidgoldhorde(Actor* arg0)
{
    ChIdGoldHordeMem* mem;
    void* glid;

    mem = actor_getAdditionalMem(arg0, 0);
    if (!(rand_f() < mem->unk8)) {
        return;
    }
    glid = func_800BEA88(0);
    mem->unk4 = 0;
    mem->unk6 = rand_iBounded(0, mem->unk2);
    _glid_entrypoint_3(glid, mem->unk0, _chidgoldhorde_entrypoint_1, arg0->unk0);
}