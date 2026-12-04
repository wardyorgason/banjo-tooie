#include "common.h"

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bkcart/func_80800000_chbkcart.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bkcart/func_80800130_chbkcart.s")
#else
// NONMATCHING: registers, one spill slot (sp+0x34 vs sp+0x30), float literals .rodata vs R_ labels
typedef struct {
    s32 x, y, z;
} BkcartVec3s32;

extern s32 func_8010CA74(f32*, u32);
extern void func_8010CEAC(Actor*);
extern s32 func_8010C500(Actor*);
extern s32 func_8010C710(Actor*);
extern f32 func_8010CD50(Actor*, u32);
extern s32 func_8010CB84(f32*, u32);
extern void func_8010C3A8(Actor*, u32, f32);
extern s32 func_80101E4C(Actor*, f32*);
extern s32 func_80101E14(Actor*, f32);
extern s32 func_80101DDC(Actor*);
extern f32 func_80101F24(Actor*);
extern void func_801026CC(Actor*, BkcartVec3s32, f32);
extern f32 func_800F15F8(f32, f32, f32);
extern f32 func_800F3780(f32, s32[], s32);
extern void func_800C4140(u32, f32*, u32);
extern u32 character_getActiveIndex(void);
extern f32 time_getDelta(void);
extern s32 flag_getValue(s32);
extern void func_80102424(Actor*, s32);
extern s32 _subaddierouteDll_entrypoint_4(Actor*);
extern void _subaddierouteDll_entrypoint_5(Actor*, void*, s32, f32, f32, f32);
extern void _subaddierouteDll_entrypoint_6(Actor*, void*, s32, u32, f32, s32, s32);
extern void _subaddierouteDll_entrypoint_7(Actor*, void*, f32, f32, f32, s32);
extern s32 _subaddiedialog_entrypoint_11(Unk80132ED0*, u32, u32, f32*, u32);
extern void _subaddiefade_entrypoint_3(Actor*);
extern void* actor_getAdditionalMem(Actor*, u32);

extern BkcartVec3s32 D_80800864_chbkcart;
extern s32 D_80800828_chbkcart[];
extern f32 D_80800858_chbkcart[];

void func_80800130_chbkcart(Actor* arg0)
{
    void* mem;
    s32 state;

    mem = actor_getAdditionalMem(arg0, 0);
    state = (u32)*(u16*)((u8*)arg0 + 0x72) >> 10;
    switch (state) {
    case 1:
        if (func_8010CA74(arg0->position, 0x258) != 0) {
            if ((s32)(*(u32*)((u8*)arg0 + 0x74) << 1) >= 0) {
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x154B, 0xF, arg0->position, 0x6F);
                *(u8*)((u8*)arg0 + 0x74) |= 0x40;
            }
        }
        func_8010CEAC(arg0);
        if (flag_getValue(0x342) != 0) {
            func_80102424(arg0, 2);
        }
        break;
    case 2:
        if ((s32)(*(u32*)((u8*)arg0 + 0x78) << 29) >= 0) {
            if (_subaddierouteDll_entrypoint_4(arg0) != 0) {
                if (func_8010C500(arg0) != 0 || (f32)func_8010C710(arg0) < 1000000.0f) {
                    arg0->unk54 = func_8010CD50(arg0, character_getActiveIndex()) - 180.0f;
                } else {
                    _subaddierouteDll_entrypoint_6(arg0, mem, (s32)*(f32*)&arg0->actorData[4], 0x3F, 0.4f, 0x14, 0x28);
                }
                _subaddierouteDll_entrypoint_7(arg0, mem, arg0->rotation[1], arg0->unk54, 200.0f, 0x4803);
                *(f32*)&arg0->actorData[4] = (f32)(u32)*(u16*)((u8*)mem + 6);
            }
            _subaddierouteDll_entrypoint_5(arg0, mem, (s32)*(f32*)&arg0->actorData[4], 0.15f, 8.0f, 200.0f);
            if (func_8010CB84(arg0->position, 0x5DC) != 0) {
                *(f32*)&arg0->actorData[5] = 400.0f;
            } else {
                *(f32*)&arg0->actorData[5] = 150.0f;
            }
            *(f32*)&arg0->actorData[3] = func_800F15F8(*(f32*)&arg0->actorData[3], *(f32*)&arg0->actorData[5],
                time_getDelta() * 300.0f);
            func_801026CC(arg0, D_80800864_chbkcart, *(f32*)&arg0->actorData[3]);
            func_8010C3A8(arg0, 0x305425, func_800F3780(func_80101F24(arg0), D_80800828_chbkcart, 6));
            if (func_80101E4C(arg0, D_80800858_chbkcart) != 0) {
                func_800C4140(0xBFCFA447, arg0->position, 0x4B000FA);
            }
        }
        break;
    case 3:
        if (func_80101E14(arg0, 0.58f) != 0) {
            func_800C4140(0xBFD77447, arg0->position, 0x4B000FA);
        } else if (func_80101DDC(arg0) != 0) {
            func_80102424(arg0, 2);
        }
        break;
    case 4:
        if (func_80101E14(arg0, 0.58f) != 0) {
            func_800C4140(0xBFD77447, arg0->position, 0x4B000FA);
        } else if (func_80101DDC(arg0) != 0) {
            _subaddiefade_entrypoint_3(arg0);
        }
        break;
    }
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bkcart/func_808004DC_chbkcart.s")

extern ActorData D_80800880_chbkcart;
ActorData* chbkcart_entrypoint_0()
{
    return &D_80800880_chbkcart;
}
