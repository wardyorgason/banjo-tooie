#include "common.h"
#include "core2/1EB3750.h"
#include "core2/1ED8C80.h"
#include "core2/1E93440.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1EDCA30.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDA900.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC7B0.h"
#include "core2/1EE27C0.h"
#include "core2/1EDFED0.h"
#include "ca/pod.h"
#include "ch/glowbo.h"
#include "fx/rain.h"
#include "su/baddieDll.h"
#include "su/baddiefind.h"

typedef struct {
    s16 unk0;
    u8 pad2[0xD];
    u8 unkF;
} RainbowCol;

void func_80800270_chrainbow(Actor*, s32);
void func_808005E0_chrainbow(f32*, s32);
void func_80800EB4_chrainbow(Actor*, void*);
void func_80800CD4_chrainbow(Actor*);
void func_80800D88_chrainbow(Actor*, s32, s32);
void func_80800440_chrainbow(Actor*);
void chrainbow_entrypoint_0(Actor*, RainbowCol*, RainbowCol*, s32, s32);
void func_8080063C_chrainbow(Actor*, f32, s32);

extern s32 D_80800FD0_chrainbow[];
extern Vec3f D_80801004_chrainbow;

void func_80800000_chrainbow(Actor* arg0)
{
    func_80800270_chrainbow(arg0, flag_getValue(FLAG_1E1_PHYSICAL_CCL_RainbowSpawned) ? 0xD : 1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/rainbow/func_8080003C_chrainbow.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/rainbow/func_80800270_chrainbow.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/rainbow/func_80800440_chrainbow.s")

void func_808005E0_chrainbow(f32* arg0, s32 arg1)
{
    s32 handle;

    handle = func_800B53A4(1);
    func_800BA3FC(handle, arg1 + 0x9DF);
    func_800BABB8(handle, arg0, NULL, 1.0f, D_80800FD0_chrainbow);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/rainbow/func_8080063C_chrainbow.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/rainbow/func_80800838_chrainbow.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/rainbow/chrainbow_entrypoint_0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/rainbow/func_80800CD4_chrainbow.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/rainbow/func_80800D88_chrainbow.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/rainbow/func_80800EB4_chrainbow.s")

extern ActorData D_80801010_chrainbow;
ActorData* chrainbow_entrypoint_1()
{
    return &D_80801010_chrainbow;
}
