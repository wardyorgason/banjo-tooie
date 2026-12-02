#include "core2/anctrl.h"

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    u32 unk18_16 : 16;
    u32 unk18_8 : 8;
    u32 unk18_7 : 1;
    u32 unk18_6 : 1;
    u32 unk18_5 : 1;
    u32 unk18_3 : 2;
    u32 unk18_2 : 1;
    u32 unk18_0 : 2;
    f32 unk1C[3];
} AnCtrlW;

typedef struct {
    f32 unk0[6];
    u16 unk18;
    u8 unk1A;
    u8 unk1B_7 : 1;
    u8 unk1B_0 : 7;
    f32 unk1C[3];
} AnCtrlB;

void func_8008C1D4(void *, s32);
void func_8008C1DC(void *, s32);
s32 func_8008C0C0(void *);
f32 func_8008C0C8(void *);
void func_8008C038(void *);
s32 func_8008C27C(void *);
s32 func_8008C0B8(void);
void func_8008C1C0(void *, f32);
void func_8008C0D8(void *);
void *heap_alloc(s32 size);
void func_8008B518(AnimCtrl *, s32);
void func_8008B5E8();
#pragma GLOBAL_ASM("asm/nonmatchings/core2/anctrl/func_8008A990.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/anctrl/func_8008AA0C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/anctrl/func_8008AAC0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/anctrl/func_8008AB84.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/anctrl/func_8008AC4C.s")

AnimCtrl *func_8008AD80(s32 arg0) {
    AnimCtrl *ret;

    ret = heap_alloc(func_8008C0B8() + 0x1C);
    func_8008B518(ret, arg0);
    return ret;
}

void func_8008ADBC(s32 arg0)
{
    func_8008B5E8();
    heap_free(arg0);
}
#pragma GLOBAL_ASM("asm/nonmatchings/core2/anctrl/func_8008ADE4.s")

AnimCtrl* func_8008AEB4(AnimCtrl* arg0)
{
    return defrag(arg0);
}
void anctrl_setIndex(AnimCtrl *arg0, AssetId arg1)
{
    ((AnCtrlW *)arg0)->unk18_16 = arg1;
}

s32 func_8008AEDC(AnimCtrl *arg0)
{
    return (s32)((AnCtrlW *)arg0)->unk1C;
}

void func_8008AEE4(AnimCtrl *arg0, s32 arg1)
{
    func_8008C1D4(((AnCtrlW *)arg0)->unk1C, arg1);
}

void func_8008AF04(AnimCtrl *arg0, s32 arg1)
{
    func_8008C1DC(((AnCtrlW *)arg0)->unk1C, arg1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/anctrl/anctrl_reset.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/anctrl/func_8008AFCC.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/anctrl/anctrl_start.s")

void func_8008B10C(AnimCtrl *arg0, f32 arg1) {
    func_8008C1C0(arg0->unk1C, arg1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/anctrl/anctrl_setPlaybackType.s")

void func_8008B188(AnimCtrl *arg0, s32 arg1)
{
    ((AnCtrlW *)arg0)->unk18_7 = arg1;
}

void anctrl_setSmoothTransition(AnimCtrl *arg0, s32 arg1)
{
    ((AnCtrlW *)arg0)->unk18_6 = arg1;
}

void anctrl_setDuration(AnimCtrl *arg0, f32 arg1)
{
    ((AnCtrlW *)arg0)->unkC = arg1;
}

void func_8008B1C8(AnimCtrl *arg0, f32 arg1)
{
    ((AnCtrlW *)arg0)->unk10 = arg1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/anctrl/anctrl_setSubrange.s")

void func_8008B238(AnimCtrl *arg0, f32 *arg1, f32 *arg2)
{
    *arg1 = ((AnCtrlW *)arg0)->unk4;
    *arg2 = ((AnCtrlW *)arg0)->unk8;
}

void anctrl_setStart(AnimCtrl *arg0, f32 arg1)
{
    ((AnCtrlW *)arg0)->unk18_5 = 0;
    ((AnCtrlW *)arg0)->unk14 = arg1;
}

AssetId anctrl_getIndex(AnimCtrl *arg0) {
    return func_8008C0C0(arg0->unk1C);
}

s32 anctrl_getPlaybackType(AnimCtrl *arg0)
{
    return ((AnCtrlW *)arg0)->unk18_8;
}

s32 func_8008B28C(AnimCtrl *arg0)
{
    return ((AnCtrlB *)arg0)->unk1B_7;
}

s32 func_8008B29C(AnimCtrl *arg0)
{
    return ((AnCtrlW *)arg0)->unk18_6;
}

f32 func_8008B2AC(AnimCtrl *arg0)
{
    return ((AnCtrlW *)arg0)->unkC;
}

f32 anctrl_getAnimTimer(AnimCtrl *arg0) {
    return func_8008C0C8(arg0->unk1C);
}

f32 func_8008B2D4(AnimCtrl *arg0)
{
    return ((AnCtrlW *)arg0)->unk0;
}

void func_8008B2DC(AnimCtrl *arg0, f32 arg1)
{
    ((AnCtrlW *)arg0)->unk0 = arg1;
}

void func_8008B2E8(AnimCtrl *arg0, s32 arg1)
{
    ((AnCtrlW *)arg0)->unk18_3 = arg1;
}

void func_8008B304(AnimCtrl *arg0) {
    func_8008C038(arg0->unk1C);
}

s32 anctrl_isStopped(AnimCtrl *arg0) {
    return anctrl_getPlaybackType(arg0) == 3;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/anctrl/anctrl_isAt.s")

void func_8008B4A8(AnimCtrl *arg0, s32 arg1)
{
    ((AnCtrlW *)arg0)->unk18_2 = arg1;
}

s32 func_8008B4C4(AnimCtrl *arg0)
{
    return ((AnCtrlW *)arg0)->unk18_2;
}

s32 func_8008B4D4(AnimCtrl *arg0) {
    return func_8008C27C(arg0->unk1C);
}

s32 func_8008B4F4(void) {
    return func_8008C0B8() + 0x1C;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/anctrl/func_8008B518.s")

void func_8008B5E8(AnimCtrl *arg0) {
    func_8008C0D8(arg0->unk1C);
}
