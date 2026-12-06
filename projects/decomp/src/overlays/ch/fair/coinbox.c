#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
} ChFairCoinboxFlags;

extern ChFairCoinboxFlags D_80800470_chfaircoinbox[];
extern s16 D_80800490_chfaircoinbox;
extern s16 D_80800494_chfaircoinbox;
extern s32 D_808004B8_chfaircoinbox;

s32 flag_getValue(s32);
void flag_setValueTrue(s32);
void func_8008FB10(f32*, f32, f32, f32);
void func_800904F4(s32, Unk80132ED0*);
void func_80090708(s32);
void func_80090734(s32, f32[3]);
void func_800C01A8(s32, s32);
void func_800FC660(s32);
void func_80101FDC(Actor*, u32);
Actor* func_80106790(Unk80132ED0 *);
void func_8010A63C(Actor*);
void _gcdialogcamera_entrypoint_3(f32*, f32);
s32 _subaddiedialog_entrypoint_7(Actor*, f32 *, s16 *);
s32 _subaddiedialog_entrypoint_11(Unk80132ED0*, u32, u32, f32*, u32);
s32 event_sendToActorsOfType(s32 propId, s32 eventId, s32);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
void func_808000A4_chfaircoinbox(Actor *arg0, s32 arg1);
void func_808002CC_chfaircoinbox(Actor *arg0);
void func_80800264_chfaircoinbox(Actor *arg0, s32 arg1, s32 arg2);

s16 func_80800000_chfaircoinbox(Actor *arg0)
{
    return (&D_80800490_chfaircoinbox)[arg0->unk74_7 - 0x32 - 4];
}

void func_8080001C_chfaircoinbox(Actor *arg0)
{
    flag_setValueTrue(D_80800470_chfaircoinbox[arg0->unk74_7 - 0x32].unk4);
}

s32 func_80800050_chfaircoinbox(Actor *arg0)
{
    s32 idx;

    idx = arg0->unk74_7 - 0x32;
    if (flag_getValue(D_80800470_chfaircoinbox[idx].unk4)) {
        flag_setValueTrue(D_80800470_chfaircoinbox[idx].unk0);
    }
    return D_80800470_chfaircoinbox[idx].unk0;
}

void func_808000A4_chfaircoinbox(Actor *arg0, s32 arg1)
{
    func_80101FDC(arg0, arg1);
    switch (arg0->unk70_10) {
        case 2:
            func_800904F4(0x46, arg0->unk0);
            break;
        case 3:
            func_800C01A8(0x64, 0);
            func_8080001C_chfaircoinbox(arg0);
            func_80090708(0);
            func_800FC660(0x10);
            switch (arg0->unk74_7 - 0x32) {
                case 0:
                    event_sendToActorsOfType(0x340, 0xA, 0);
                    break;
                case 1:
                    event_sendToActorsOfType(0x307, 0xA, 0);
                    break;
            }
            break;
    }
}

void func_8080016C_chfaircoinbox(s32 arg0) 
{
}
void func_80800174_chfaircoinbox(Actor *arg0)
{
    func_8010A63C(arg0);
    if (flag_getValue(func_80800050_chfaircoinbox(arg0))) {
        func_808000A4_chfaircoinbox(arg0, 4);
    } else {
        func_808000A4_chfaircoinbox(arg0, 1);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fair/coinbox/func_808001C8_chfaircoinbox.s")
#else
// NONMATCHING: register numbers only (lhu/srl into $v0 instead of $v1)
void func_808001C8_chfaircoinbox(Actor *arg0)
{
    func_8008FB10(arg0->position, 120.0f, 0.0f, 92.0f);
    switch (arg0->unk70_10) {
    case 1:
        if (flag_getValue(func_80800050_chfaircoinbox(arg0))) {
            func_808000A4_chfaircoinbox(arg0, 3);
        } else {
            func_808002CC_chfaircoinbox(arg0);
        }
        break;
    case 2:
    case 3:
    case 4:
        break;
    }
}
#endif

void func_80800264_chfaircoinbox(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 0x10B4:
        func_80090708(0);
        break;
    case 0x10B5:
    case 0x10B6:
    case 0x10B7:
        func_808000A4_chfaircoinbox(arg0, 2);
        break;
    case 0x10B8:
        func_808000A4_chfaircoinbox(arg0, 3);
        break;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fair/coinbox/func_808002CC_chfaircoinbox.s")

s32 chfaircoinbox_entrypoint_0(Unk80132ED0 *arg0, f32 *arg1)
{
    ml_vec3f_copy(arg1, func_80106790(arg0)->position);
    return 1;
}

void chfaircoinbox_entrypoint_1(Unk80132ED0 *arg0)
{
    Actor *actor;

    actor = func_80106790(arg0);
    _subaddiedialog_entrypoint_11(actor->unk0, 0x10B8, 4, actor->position, 0x8C);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fair/coinbox/func_808003C4_chfaircoinbox.s")

extern ActorData D_808004C8_chfaircoinbox;
ActorData* chfaircoinbox_entrypoint_2()
{
    return &D_808004C8_chfaircoinbox;
}
