#include "common.h"
#include "core2/1EA9160.h"
#include "su/baddieaudioquick.h"

extern ActorData D_80801448_chtiptup;
ActorData* chtiptup_entrypoint_0()
{
    return &D_80801448_chtiptup;
}
extern ActorData D_80801490_chtiptup;
ActorData* chtiptup_entrypoint_1()
{
    return &D_80801490_chtiptup;
}
extern ActorData D_808014D8_chtiptup;
ActorData* chtiptup_entrypoint_2()
{
    return &D_808014D8_chtiptup;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tiptup/func_80800024_chtiptup.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tiptup/func_80800200_chtiptup.s")

extern s8 _subaddieaudioloop_entrypoint_3(u8);

void func_808002C8_chtiptup(Actor* arg0)
{
    *(u8*)((u8*)arg0 + 0x28) = _subaddieaudioloop_entrypoint_3(*(u8*)((u8*)arg0 + 0x28));
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tiptup/func_808002F4_chtiptup.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tiptup/func_808004C4_chtiptup.s")

void func_80800934_chtiptup(Actor*, s32, s32);

void func_80800534_chtiptup(Actor* arg0, s32 arg1, s32 arg2)
{
    func_80800934_chtiptup(arg0, 0x40, 0);
    collectable_spawnItem(0x20, 1, 0, 0, 0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tiptup/func_80800578_chtiptup.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tiptup/func_80800614_chtiptup.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tiptup/func_80800694_chtiptup.s")

extern s32 _gcdialogcamera_entrypoint_0(s32, s32);
void func_80800808_chtiptup(Actor*, s32, s32);

s32 func_80800774_chtiptup(Actor* arg0, s32 arg1, s32 arg2)
{
    if (_gcdialogcamera_entrypoint_0(arg1, arg2)) {
        if (arg0->actorData[5] != 2) {
            func_80800808_chtiptup(arg0, 2, 1);
        }
        return 2;
    }
    return 1;
}

extern void _capod_entrypoint_3(u32);

void func_808007CC_chtiptup(Actor* arg0)
{
    if (arg0->actorData[5] != 0) {
        _capod_entrypoint_3(0);
        arg0->actorData[5] = 0;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tiptup/func_80800808_chtiptup.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tiptup/func_808008B4_chtiptup.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tiptup/func_80800934_chtiptup.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tiptup/func_808009B4_chtiptup.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tiptup/func_80800C70_chtiptup.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tiptup/func_80800D78_chtiptup.s")

extern u32 D_8080165C_chtiptup[];
extern u32 D_80801668_chtiptup[];
extern u32 D_80801674_chtiptup[];
extern u32 D_8080167C_chtiptup[];

void func_80800E2C_chtiptup(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_3(arg0, (f32 *)arg0->actorData, D_8080165C_chtiptup, 0.02f);
    _subaddieaudioquick_entrypoint_3(arg0, (f32 *)arg0->actorData, D_80801668_chtiptup, 0.14f);
    _subaddieaudioquick_entrypoint_4(arg0, (f32 *)arg0->actorData, D_80801674_chtiptup, D_8080167C_chtiptup);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tiptup/func_80800E9C_chtiptup.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tiptup/func_80800FE8_chtiptup.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tiptup/func_808010CC_chtiptup.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tiptup/func_80801180_chtiptup.s")
