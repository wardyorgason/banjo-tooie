#include "common.h"

extern void* actor_getAdditionalMem(Actor*, u32);
extern void ml_vec3f_copy(f32*, f32*);
extern void func_800C8B84(s32);
extern void func_800CF494();
extern s32 func_800BEA88(s32);
extern void _glid_entrypoint_0(s32, s32, void*, Unk80132ED0*);
extern void _chvolcanobits_entrypoint_4();
extern s32 _subaddiefind_entrypoint_10(Actor*, s32, s32);
extern s32 _chswitch_entrypoint_7(Actor*, s32);
extern void _chswitch_entrypoint_9(Actor*);
extern void* func_80101080(void);
extern Actor* func_80106790(Unk80132ED0*);
extern void _chexploder_entrypoint_6(Actor*, f32, f32);
extern void _subaddiefade_entrypoint_3(Actor*);

void* func_8080108C_chvolcanobits(s32* arg0);

extern ActorData D_80801154_chvolcanobits;
ActorData* chvolcanobits_entrypoint_0()
{
    return &D_80801154_chvolcanobits;
}
extern ActorData D_8080119C_chvolcanobits;
ActorData* chvolcanobits_entrypoint_1()
{
    return &D_8080119C_chvolcanobits;
}
extern ActorData D_808011E4_chvolcanobits;
ActorData* chvolcanobits_entrypoint_2()
{
    return &D_808011E4_chvolcanobits;
}
extern ActorData D_8080122C_chvolcanobits;
ActorData* chvolcanobits_entrypoint_3()
{
    return &D_8080122C_chvolcanobits;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/volcanobits/func_80800030_chvolcanobits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/volcanobits/func_80800170_chvolcanobits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/volcanobits/func_8080027C_chvolcanobits.s")

void func_8080061C_chvolcanobits(Actor* arg0)
{
    if (arg0->unk64_20) {
        func_800CF494();
        *(u8*)((u8*)arg0 + 0x65) &= ~0x10;
    }
}

void func_8080065C_chvolcanobits(s32 arg0) 
{
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/volcanobits/func_80800664_chvolcanobits.s")

void func_8080086C_chvolcanobits(Actor* arg0)
{
    if (*(s32*)((u8*)arg0 + 0x18) != 0) {
        func_800C8B84(*(s32*)((u8*)arg0 + 0x18));
        *(s32*)((u8*)arg0 + 0x18) = 0;
    }
}

s32 func_808008A4_chvolcanobits(Actor* arg0, s32 arg1, s32 arg2)
{
    Actor* a;

    if (arg1 == 0x90) {
        a = func_80106790(func_80101080());
        _chexploder_entrypoint_6(a, 1200.0f, 1400.0f);
        _subaddiefade_entrypoint_3(a);
        return 1;
    }
    if (arg1 == 0x95) {
        *(s32*)((u8*)arg0 + 0x18) = 0;
        return 1;
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/volcanobits/func_80800914_chvolcanobits.s")

void func_808009A8_chvolcanobits(Actor* arg0)
{
    void* p = func_8080108C_chvolcanobits((s32*)arg0);

    _subaddiefind_entrypoint_10(arg0, 0x42A, ((u32)*(u16*)((u8*)arg0 + 0x76)) >> 7);
    _chswitch_entrypoint_7(arg0, *(s16*)((u8*)p + 6));
    _chswitch_entrypoint_9(arg0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/volcanobits/func_80800A04_chvolcanobits.s")

void func_80800AEC_chvolcanobits(Actor* arg0)
{
    ml_vec3f_copy(actor_getAdditionalMem(arg0, 0), arg0->position);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/volcanobits/func_80800B20_chvolcanobits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/volcanobits/func_80800C5C_chvolcanobits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/volcanobits/func_80800D6C_chvolcanobits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/volcanobits/chvolcanobits_entrypoint_4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/volcanobits/func_80800EF0_chvolcanobits.s")

void func_80801040_chvolcanobits(Actor* arg0)
{
    Unk80132ED0* v0 = (Unk80132ED0*)func_800BEA88(0);

    if (v0 != NULL) {
        _glid_entrypoint_0((s32)v0, ((u32)*(u16*)((u8*)arg0 + 0x76) >> 7) - 0x31, _chvolcanobits_entrypoint_4, arg0->unk0);
    }
}

u8 D_8080110C_chvolcanobits[];

void* func_8080108C_chvolcanobits(s32* arg0)
{
    s32 idx = ((u32)(*(u16*)((u8*)arg0 + 0x76)) >> 7) - 0x32;
    return &D_8080110C_chvolcanobits[idx * 0xC];
}
