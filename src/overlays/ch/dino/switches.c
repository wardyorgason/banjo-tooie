#include "common.h"

void func_801032B0(Actor*, s32, s32);
void func_80103140(Actor*, u32, u16);
typedef struct {
    u16 unk0;
    u8 pad[0x12];
} DinoSwitchEntry;

typedef struct {
    u16 unk0;
    u16 unk2;
    s32 unk4;
    u8 pad[0xC];
} DinoSwitchEntryA;

typedef struct {
    u16 unk0;
    u8 pad2[0xE];
    u16 unk10;
    u8 pad12[0x2];
} DinoSwitchEntryB;

extern DinoSwitchEntry D_80800B28_chdinoswitches[];
extern DinoSwitchEntry D_80800B2C_chdinoswitches[];
extern DinoSwitchEntry D_80800B22_chdinoswitches[];
extern DinoSwitchEntryA D_80800B20_chdinoswitches[];
extern DinoSwitchEntryB D_80800B70_chdinoswitches[];
extern u16 D_80800B34_chdinoswitches;
extern u16 D_80800B44_chdinoswitches;
extern u16 D_80800B48_chdinoswitches;
extern u16 D_80800B58_chdinoswitches;
extern u16 D_80800B5C_chdinoswitches;
extern u16 D_80800B6C_chdinoswitches;
extern u8 D_8011A248[];
extern u8 D_8011A270[];

s32 func_80800108_chdinoswitches(Actor*);
s32 flag_getValue(s32);
void flag_setValueTrue(s32);
void flag_setValueFalse(s32);
void func_80102424(Actor*, s32);
void func_80101EE4(Actor*, f32);
s32 func_80101E14(Actor*, f32);
s32 actor_disableCollision(Actor*);
void func_80109EEC(Actor*, s32);
void func_80103110(Actor*, u32);
s32 func_8010114C(Unk80132ED0*, s32, s32);
s32 collectable_isCollected(s32, s32);
s32 map_getCurrent(void);
s32 character_includedInTransformMask(s32, s32);
void func_800CE8D8(s32, f32, s32);
void func_800CE88C(s32, s32);
void func_800CE928(s32, s32, s32);
s32 func_800CEAA8(s32);
s32 func_800CE95C(s32);
s32 event_sendToActorsOfType(s32, s32, s32);
s32 event_sendToActor(Actor*, s32, s32);
Actor* _subaddiefind_entrypoint_11(s32, s32);
s32 _subaddiefind_entrypoint_10(Actor*, s32, s32);
s32 _chswitch_entrypoint_7(Actor*, s32);
void _chswitch_entrypoint_8(Actor*, s32);
void _chswitch_entrypoint_9(Actor*);
s32 _chswitch_entrypoint_10(Actor*, s32, s32);
void _glcutDll_entrypoint_6(u32, u32);
u32 _gcaudiolist_entrypoint_0(u32);
s32 _chdoormake_entrypoint_3(Actor*, f32, f32, f32, s32, s32);
void _chdoormake_entrypoint_5(Actor*, f32);
void _chdoormake_entrypoint_8(Actor*, u32);
void _chdoormake_entrypoint_9(Actor*, s32, s32, s32);
void _chdoormake_entrypoint_10(Actor*, s32, s32);
void _chdoormake_entrypoint_12(Actor*, s32, s32);
void func_8010A800(Actor*, s32);
void func_80101074(void*);

extern ActorData D_80800C30_chdinoswitches;
ActorData* chdinoswitches_entrypoint_0()
{
    return &D_80800C30_chdinoswitches;
}
extern ActorData D_80800C78_chdinoswitches;
ActorData* chdinoswitches_entrypoint_1()
{
    return &D_80800C78_chdinoswitches;
}
extern ActorData D_80800CC0_chdinoswitches;
ActorData* chdinoswitches_entrypoint_2()
{
    return &D_80800CC0_chdinoswitches;
}
extern ActorData D_80800D08_chdinoswitches;
ActorData* chdinoswitches_entrypoint_3()
{
    return &D_80800D08_chdinoswitches;
}
void func_80800030_chdinoswitches(Actor* arg0)
{
    s32 idx;

    idx = func_80800108_chdinoswitches(arg0);
    arg0->actorData[0] = idx;
    if (idx == 4) {
        if (flag_getValue(0x676) || collectable_isCollected(0x18, 0)) {
            flag_setValueTrue(0xA10);
        }
    }
    _chswitch_entrypoint_7(arg0, D_80800B20_chdinoswitches[idx].unk2);
    _chswitch_entrypoint_8(arg0, D_80800B20_chdinoswitches[idx].unk4);
    if (arg0->actorData[0] == 4) {
        if (flag_getValue(D_80800B20_chdinoswitches[idx].unk2)) {
            func_80103110(arg0, 0);
        }
    } else {
        _chswitch_entrypoint_9(arg0);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/switches/func_80800108_chdinoswitches.s")
#else
// NONMATCHING: register allocation and instruction order only
s32 func_80800108_chdinoswitches(Actor* arg0)
{
    s32 cur;
    s32 i;
    DinoSwitchEntryB* p;

    cur = map_getCurrent();
    if (cur == D_80800B44_chdinoswitches && ((u32)*(u16*)((u8*)arg0 + 0x76) >> 7) == D_80800B34_chdinoswitches) {
        return 1;
    }
    if (cur == D_80800B58_chdinoswitches && ((u32)*(u16*)((u8*)arg0 + 0x76) >> 7) == D_80800B48_chdinoswitches) {
        return 2;
    }
    if (cur == D_80800B6C_chdinoswitches && ((u32)*(u16*)((u8*)arg0 + 0x76) >> 7) == D_80800B5C_chdinoswitches) {
        return 3;
    }
    p = D_80800B70_chdinoswitches;
    for (i = 4; i < 12; i += 4) {
        if (cur == p[0].unk10 && ((u32)*(u16*)((u8*)arg0 + 0x76) >> 7) == p[0].unk0) {
            return i;
        }
        if (cur == p[1].unk10 && ((u32)*(u16*)((u8*)arg0 + 0x76) >> 7) == p[1].unk0) {
            return i + 1;
        }
        if (cur == p[2].unk10 && ((u32)*(u16*)((u8*)arg0 + 0x76) >> 7) == p[2].unk0) {
            return i + 2;
        }
        if (cur == p[3].unk10 && ((u32)*(u16*)((u8*)arg0 + 0x76) >> 7) == p[3].unk0) {
            return i + 3;
        }
        p = p + 4;
    }
    return 0;
}
#endif

void func_80800270_chdinoswitches(Actor* arg0)
{
    s32 idx;

    idx = arg0->actorData[0];
    func_801032B0(arg0, D_80800B28_chdinoswitches[idx].unk0, *(u16*)((u8*)arg0->unk0 + 0x16));
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/switches/func_808002B0_chdinoswitches.s")
#else
// NONMATCHING: register allocation, one spill slot, instruction order
s32 func_808002B0_chdinoswitches(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 idx;
    u16 flag;

    switch (arg1) {
    case 7:
        if (arg0->unk3C != 0) {
            func_8010114C(arg0->unk3C, arg1, 0);
        }
        return 1;
    case 0x95:
        _subaddiefind_entrypoint_10(arg0, 0x364, ((u32)*(u16*)((u8*)arg0 + 0x76) >> 7));
        func_80800270_chdinoswitches(arg0);
        return _chswitch_entrypoint_10(arg0, arg1, arg2);
    case 0x99:
        if (arg0->unk74_21) {
            idx = arg0->actorData[0];
        } else {
            idx = func_80800108_chdinoswitches(arg0);
        }
        flag = D_80800B28_chdinoswitches[idx].unk0;
        if (flag == 0x7B8 || flag == 0x7B9 || flag == 0x942) {
            func_80101074(D_8011A270);
        } else {
            func_80101074(D_8011A248);
        }
        return 1;
    }
    return _chswitch_entrypoint_10(arg0, arg1, arg2);
}
#endif

void _chdinoswitches_entrypoint_4(Actor*, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/switches/func_808003E8_chdinoswitches.s")
#else
// NONMATCHING: the spilled entrypoint address sits at sp+0x1C instead of sp+0x18
s32 func_808003E8_chdinoswitches(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 ep;

    switch (arg1) {
    case 7:
        if (collectable_isCollected(0x18, 0)) {
            break;
        }
        func_80103110(arg0, 0);
        func_8010114C(arg0->unk3C, 7, 0);
        func_800CE8D8(0, 35.0f, 0x23);
        func_800CE88C(0, 1);
        func_800CE928(0, (s32)_chdinoswitches_entrypoint_4, 0);
        break;
    case 0x91:
        if (character_includedInTransformMask(arg2, 0x40000)) {
            if (func_800CEAA8(0)) {
                ep = (s32)_chdinoswitches_entrypoint_4;
                if (func_800CE95C(0) == ep) {
                    func_800CE8D8(0, 35.0f, 0x23);
                    func_800CE928(0, ep, 0);
                }
            }
        }
        return _chswitch_entrypoint_10(arg0, arg1, arg2);
    case 8:
        func_80103110(arg0, 1);
        break;
    case 0x99:
        func_80101074(D_8011A248);
        break;
    case 0xB7:
        if ((arg2 & 0xFFFF) == 0 && ((arg2 >> 16) & 0xFFFF) == 0x18) {
            if (func_800CEAA8(0)) {
                if (func_800CE95C(0) == (s32)_chdinoswitches_entrypoint_4) {
                    func_800CE928(0, 0, 0);
                    func_800CE88C(0, 0);
                }
            }
            if (arg0->unk3C != 0) {
                func_8010114C(arg0->unk3C, 7, 0);
            }
        }
        break;
    case 0x95:
        _subaddiefind_entrypoint_10(arg0, 0x364, ((u32)*(u16*)((u8*)arg0 + 0x76) >> 7));
        _chswitch_entrypoint_10(arg0, arg1, arg2);
        if (flag_getValue(D_80800B22_chdinoswitches[arg0->actorData[0]].unk0)) {
            func_80103110(arg0, 0);
        }
        break;
    default:
        return _chswitch_entrypoint_10(arg0, arg1, arg2);
    }
    return 1;
}
#endif

void chdinoswitches_entrypoint_4(Actor* arg0, s32 arg1)
{
    Actor* a;
    Actor* b;

    if (map_getCurrent() == 0x112) {
        a = _subaddiefind_entrypoint_11(0x364, 0x35);
        b = _subaddiefind_entrypoint_11(0x433, 0x35);
        event_sendToActorsOfType(0x433, 8, 0);
        event_sendToActor(a, 8, 0);
        func_80103110(b, 1);
        return;
    }
    if (flag_getValue(0xA3A) == 0) {
        _glcutDll_entrypoint_6(0x112, 0x37);
        return;
    }
    flag_setValueFalse(0xA10);
    flag_setValueFalse(0x676);
}

void func_80800714_chdinoswitches(Actor* arg0)
{
    s32 idx;

    idx = func_80800108_chdinoswitches(arg0);
    arg0->actorData[0] = idx;
    if (flag_getValue(D_80800B22_chdinoswitches[idx].unk0)) {
        func_80102424(arg0, 3);
        func_80101EE4(arg0, 0.3f);
        actor_disableCollision(arg0);
    }
    if (arg0->actorData[0] == 3) {
        func_80109EEC(arg0, 0x44);
    }
}

void func_808007A0_chdinoswitches(Actor* arg0)
{
    if (arg0->unk70_10 == 2) {
        if (func_80101E14(arg0, 0.3f)) {
            flag_setValueTrue(D_80800B22_chdinoswitches[arg0->actorData[0]].unk0);
            func_80102424(arg0, 3);
            func_80101EE4(arg0, 0.3f);
            func_80103110(arg0, 0);
            if (arg0->unk3C != 0) {
                func_8010114C(arg0->unk3C, 7, 0);
            }
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/switches/func_80800848_chdinoswitches.s")
#else
// NONMATCHING: branch-likely vs plain branch, tail instruction order
s32 func_80800848_chdinoswitches(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 0x40:
        _gcaudiolist_entrypoint_0(0);
        func_80102424(arg0, 2);
        actor_disableCollision(arg0);
        func_80103110(arg0, 1);
        return 1;
    case 0x95:
        _subaddiefind_entrypoint_10(arg0, 0x364, ((u32)*(u16*)((u8*)arg0 + 0x76) >> 7));
        func_80800270_chdinoswitches(arg0);
        return 1;
    }
    return 0;
}
#endif

typedef struct {
    u16 unk0;
    u16 unk2;
    s32 unk4;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    u16 unkE;
    u16 unk10;
    u16 unk12;
} DinoSwitchDoorEntry;

void func_808008F0_chdinoswitches(Actor* arg0)
{
    DinoSwitchDoorEntry* e;
    s32 idx;

    idx = func_80800108_chdinoswitches(arg0);
    arg0->actorData[0] = idx;
    e = (DinoSwitchDoorEntry*)&D_80800B20_chdinoswitches[idx];
    if (idx == 4) {
        if (collectable_isCollected(0x18, 0)) {
            flag_setValueTrue(e->unk12);
        }
    }
    if (_chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, arg0->scale * 350.0f, e->unkE, e->unk12)) {
        _chdoormake_entrypoint_5(arg0, 2.75f);
        _chdoormake_entrypoint_8(arg0, 0xE);
        if (e->unkA != -1) {
            _chdoormake_entrypoint_9(arg0, 0, e->unkA, 0x10);
        }
    }
    switch (arg0->actorData[0]) {
    case 3:
        func_8010A800(arg0, 0);
        break;
    case 4:
        _chdoormake_entrypoint_9(arg0, 1, 0x23, 0x810);
        _chdoormake_entrypoint_12(arg0, 1, 0x37);
        _chdoormake_entrypoint_10(arg0, 1, 0xA3A);
        _chdoormake_entrypoint_10(arg0, 0, 0xA23);
        break;
    }
}

void func_80800A48_chdinoswitches(Actor* arg0)
{
    s32 idx;

    idx = arg0->actorData[0];
    func_80103140(arg0, D_80800B2C_chdinoswitches[idx].unk0, *(u16*)((u8*)arg0->unk0 + 0x16));
}

s32 _glcutDll_entrypoint_19(u32);
void _glcutDll_entrypoint_17();
s32 _chdoor_entrypoint_1(Actor*, s32, s32);

s32 func_80800A88_chdinoswitches(Actor* arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0xB:
            if (arg0->actorData[0] == 4 && arg2 == 0x23) {
                if (_glcutDll_entrypoint_19(0x37)) {
                    _glcutDll_entrypoint_17();
                }
            }
            return 3;
        case 0x95:
            func_80800A48_chdinoswitches(arg0);
            break;
    }
    return _chdoor_entrypoint_1(arg0, arg1, arg2);
}
