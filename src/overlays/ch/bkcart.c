#include "common.h"

extern s32 inventory_getValue(s32);
extern s32 flag_getValue(s32);
extern void func_800FFA88(Unk80132ED0*);
extern void* actor_getAdditionalMem(Actor*, u32);
extern void _subaddierouteDll_entrypoint_3(Actor*, void*, f32*);
extern void func_80102424(Actor*, s32);

void func_80800000_chbkcart(Actor* arg0)
{
    switch (arg0->unk74_7 - 0x32) {
    case 0:
        if (inventory_getValue(0x53) != 0 || flag_getValue(0x3E2) != 0) {
            func_800FFA88(arg0->unk0);
            return;
        }
        break;
    case 1:
        if (flag_getValue(0x3E3) != 0 || flag_getValue(0x3E4) != 0) {
            func_800FFA88(arg0->unk0);
            return;
        }
        break;
    case 2:
        if (flag_getValue(0x3E5) != 0 || flag_getValue(0x3E6) != 0) {
            func_800FFA88(arg0->unk0);
            return;
        }
        break;
    default:
        break;
    }
    _subaddierouteDll_entrypoint_3(arg0, actor_getAdditionalMem(arg0, 0), arg0->position);
    if (flag_getValue(0x342) == 0) {
        func_80102424(arg0, 1);
    } else {
        func_80102424(arg0, 2);
    }
}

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

extern void func_80102424(Actor*, s32);
extern f32 func_8010CD50(Actor*, u32);
extern u32 character_getActiveIndex(void);
extern void _chbounce_entrypoint_3(f32);
extern Actor* _chbounce_entrypoint_5(s32, Actor*);
extern Actor* _chbounce_entrypoint_7(s32, f32*, s32);
extern void func_80108B04(Actor*, u32);
extern s32 actor_disableCollision(Actor*);
extern s32 actor_enableCollision(Actor*);
extern void func_800C4140(u32, f32*, u32);
extern void func_80103140(Actor*, u32, u16);
extern void flag_setValueTrue(s32);
extern void _subaddierouteDll_entrypoint_1(Actor*);
extern void _gcdialogcamera_entrypoint_3(f32*, s32);
extern void _gcdialogcamera_entrypoint_4(f32*);
extern s32 D_80800870_chbkcart;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bkcart/func_808004DC_chbkcart.s")
#else
// NONMATCHING: arg0 spilled to the stack instead of living in s0; scheduling of li a1; jump table label
s32 func_808004DC_chbkcart(Actor* arg0, s32 arg1, s32 arg2)
{
    Actor* obj;

    switch (arg1) {
    case 0x40:
        if ((s32)(*(u32*)((u8*)arg0 + 0x78) << 29) >= 0) {
            func_80102424(arg0, 4);
            _chbounce_entrypoint_3(func_8010CD50(arg0, character_getActiveIndex()) + 210.0f);
            arg0 = _chbounce_entrypoint_5(0x13, arg0);
            func_80108B04(arg0, 0);
            actor_disableCollision(arg0);
            func_800C4140(0x7FFB5C16, arg0->position, 0x4B000FA);
        }
        return 1;
    case 0x3F:
        if ((s32)(*(u32*)((u8*)arg0 + 0x78) << 29) >= 0) {
            func_80102424(arg0, 3);
            func_800C4140(0x7FFB5C16, arg0->position, 0x4B000FA);
        }
        return 1;
    case 0x95:
        _subaddierouteDll_entrypoint_1(arg0);
        return 1;
    case 0x3D:
        _chbounce_entrypoint_3(func_8010CD50(arg0, character_getActiveIndex()) + 150.0f);
        switch (arg0->unk74_7 - 0x32) {
        case 0:
            obj = _chbounce_entrypoint_7(0x14, arg0->position, 0x513);
            obj->rotation[0] = 90.0f;
            obj->scale = 0.5f;
            break;
        case 1:
            obj = _chbounce_entrypoint_7(0x12, arg0->position, 0x517);
            func_80103140(obj, 0x975, *(u16*)((u8*)arg0->unk0 + 0x16));
            func_80102424(obj, 1);
            break;
        case 2:
            obj = _chbounce_entrypoint_7(0x12, arg0->position, 0x517);
            func_80103140(obj, 0x974, *(u16*)((u8*)arg0->unk0 + 0x16));
            func_80102424(obj, 1);
            break;
        default:
            break;
        }
        actor_enableCollision(obj);
        return 1;
    case 0x2E:
        flag_setValueTrue(0x342);
        func_80102424(arg0, 2);
        return 1;
    case 0x52:
        _gcdialogcamera_entrypoint_4(arg0->position);
        _gcdialogcamera_entrypoint_3((f32*)&D_80800870_chbkcart, *(s32*)((u8*)arg0 + 0x38));
        return 3;
    case 0x2F:
    case 0x30:
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x36:
    case 0x37:
    case 0x38:
    case 0x39:
    case 0x3A:
    case 0x3B:
    case 0x3C:
    case 0x3E:
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x45:
    case 0x46:
    case 0x47:
    case 0x48:
    case 0x49:
    case 0x4A:
    case 0x4B:
    case 0x4C:
    case 0x4D:
    case 0x4E:
    case 0x4F:
    case 0x50:
    case 0x51:
    default:
        return 0;
    }
}
#endif

extern ActorData D_80800880_chbkcart;
ActorData* chbkcart_entrypoint_0()
{
    return &D_80800880_chbkcart;
}
