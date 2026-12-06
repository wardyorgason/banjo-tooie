#include "common.h"

extern f32 D_80800968_chfriendlystonehead;

void flag_setValueFalse(s32);
void func_80102424(Actor*, s32);
s32 func_8010C9B0(f32[3], u32);
f32 func_8010CD28(Actor*);
void func_80102BF8(Actor*, f32, f32, f32);
void func_800C01A8(s32, s32);
void _capod_entrypoint_13(Unk80132ED0*, Unk80132ED0*, u32, u32);
void func_800DF744(s32, s32);
void func_80101870(Actor*, void*);
s32 _subaddiedialog_entrypoint_11(Unk80132ED0*, s16, u32, f32*, u32);
s32 _subaddiedialog_entrypoint_8(Actor*, f32[3], s32, s32, s32);
void _gcdialogcamera_entrypoint_3(f32*, f32);
void func_808006C4_chfriendlystonehead(Actor*, s32, s32);
s32 flag_getValue(s32);
void flag_setValueTrue(s32);
s32 func_800DA9E4(s32, s32);
s32 collectable_isSpawned(s32, s32);
void collectable_spawnItem(u32, s32, f32*, u32, Unk80132ED0*);
void func_80800680_chfriendlystonehead(Actor*, s32);
void func_80800830_chfriendlystonehead(Actor*, s32);
extern s32 D_808008C0_chfriendlystonehead;
extern s32 D_808008E0_chfriendlystonehead;
extern s32 D_80800978_chfriendlystonehead;
extern s32 D_80800988_chfriendlystonehead;

void func_80800000_chfriendlystonehead(s32 arg0)
{
    func_80102424(arg0,1);
}

void func_8010C820(Actor*, s32, s32);
s32 func_80101DDC(Actor*);
s32 _subaddieaudioquick_entrypoint_3(Actor*, f32*, u32*, f32);
s32 func_80800540_chfriendlystonehead(Actor*);
void func_80800238_chfriendlystonehead(Actor*);
void func_80800284_chfriendlystonehead(Actor*);
void func_808002BC_chfriendlystonehead(Actor*);
extern u32 D_80800950_chfriendlystonehead[];
extern u32 D_8080095C_chfriendlystonehead[];

void func_80800020_chfriendlystonehead(Actor* arg0)
{
    func_8010C820(arg0, 0xA0, 0x50);
    switch (arg0->unk70_10)
    {
    case 1:
        func_80800238_chfriendlystonehead(arg0);
        break;
    case 2:
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800950_chfriendlystonehead, 0.2f);
        func_80800284_chfriendlystonehead(arg0);
        func_808002BC_chfriendlystonehead(arg0);
        if (func_80101DDC(arg0) != 0)
        {
            func_80102424(arg0, 3);
        }
        break;
    case 3:
        func_80800284_chfriendlystonehead(arg0);
        func_808002BC_chfriendlystonehead(arg0);
        func_80800540_chfriendlystonehead(arg0);
        break;
    case 4:
        func_808002BC_chfriendlystonehead(arg0);
        break;
    case 5:
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_8080095C_chfriendlystonehead, 0.15f);
        func_80800238_chfriendlystonehead(arg0);
        if (func_80101DDC(arg0) != 0)
        {
            func_80102424(arg0, 1);
            arg0->unk0->unk28_13 = 0;
        }
        break;
    case 6:
        func_808002BC_chfriendlystonehead(arg0);
        break;
    default:
        break;
    }
}

void func_80800160_chfriendlystonehead(Actor* arg0, s32 arg1)
{
    func_800DF744(3, arg0->unk0->unk28_13);
    func_80101870(arg0, (void*)arg1);
}

s32 func_808001A8_chfriendlystonehead(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
    case 0x2E:
        func_80102424(arg0, 3);
        break;
    case 0x2F:
        func_808006C4_chfriendlystonehead(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
        break;
    case 0x52:
        _gcdialogcamera_entrypoint_3(&D_80800968_chfriendlystonehead, arg0->scale);
        break;
    default:
        return 0;
    }
    return 1;
}

void func_80800238_chfriendlystonehead(Actor* arg0)
{
    if (func_8010C9B0(arg0->position, 0x1F4) != 0)
    {
        func_80102424(arg0, 2);
        arg0->unk0->unk28_13 = 1;
    }
}

void func_80800284_chfriendlystonehead(Actor* arg0)
{
    if (func_8010C9B0(arg0->position, 0x1F4) == 0)
    {
        func_80102424(arg0, 5);
    }
}

void func_808002BC_chfriendlystonehead(Actor* arg0)
{
    arg0->unk54 = func_8010CD28(arg0);
    func_80102BF8(arg0, 0.1f, 4.0f, 120.0f);
}

void func_808002F8_chfriendlystonehead(void)
{
    flag_setValueFalse(0x425);
    flag_setValueFalse(0x426);
    flag_setValueFalse(0x427);
}

void func_80800328_chfriendlystonehead(Actor* arg0)
{
    s32 cond;

    cond = flag_getValue(0x9CB) != 0;
    if (cond != 0)
    {
        cond = flag_getValue(0x5F) != 0;
    }
    if (cond != 0 && collectable_isSpawned(3, 1) == 0)
    {
        func_80800830_chfriendlystonehead(arg0, 0xF20);
        _capod_entrypoint_13(arg0->unk0, 0, 1, 0x2010);
        return;
    }
    if (func_800DA9E4(0x9CA, 0) != 0)
    {
        func_80800830_chfriendlystonehead(arg0, 0xF22);
        return;
    }
    if (func_800DA9E4(0x9CB, 0) != 0)
    {
        func_808002F8_chfriendlystonehead();
        if (flag_getValue(0x5E) == 0)
        {
            func_80800830_chfriendlystonehead(arg0, 0xF1E);
            return;
        }
        if (flag_getValue(0x5F) == 0)
        {
            func_80800830_chfriendlystonehead(arg0, 0xF1F);
            return;
        }
    }
    else
    {
        _subaddiedialog_entrypoint_8(arg0, arg0->position, (s32)&D_80800978_chfriendlystonehead, (s32)&D_808008C0_chfriendlystonehead, 4);
    }
}

void func_80800444_chfriendlystonehead(Actor* arg0)
{
    s32 cond;

    cond = flag_getValue(0xA17) != 0;
    if (cond != 0)
    {
        cond = flag_getValue(0x369) != 0;
    }
    if (cond != 0 && collectable_isSpawned(0x44, 1) == 0)
    {
        func_80800830_chfriendlystonehead(arg0, 0x127E);
        return;
    }
    if (func_800DA9E4(0xA16, 0) != 0)
    {
        func_80800830_chfriendlystonehead(arg0, 0x1280);
        return;
    }
    if (func_800DA9E4(0xA17, 0) != 0)
    {
        if (flag_getValue(0x368) == 0)
        {
            func_80800830_chfriendlystonehead(arg0, 0x127C);
            return;
        }
        if (flag_getValue(0x369) == 0)
        {
            func_80800830_chfriendlystonehead(arg0, 0x127D);
            return;
        }
    }
    else
    {
        _subaddiedialog_entrypoint_8(arg0, arg0->position, (s32)&D_80800988_chfriendlystonehead, (s32)&D_808008E0_chfriendlystonehead, 5);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/friendlystonehead/func_80800540_chfriendlystonehead.s")
#else
// NONMATCHING: val lives in a2 (original v1) and the 0xF30 path spills/reloads its copy differently
typedef struct {
    u16 unk0;
    u16 unk2;
} FriendlyStoneHeadEntry;

extern FriendlyStoneHeadEntry D_80800908_chfriendlystonehead[];
extern s16 D_8080099C_chfriendlystonehead;
extern s16 D_8080099E_chfriendlystonehead;
extern s16 D_808009A4_chfriendlystonehead;
extern s32 D_80800998_chfriendlystonehead;

s32 map_getCurrent(void);
u32 character_getActiveIndex(void);
s32 character_includedInTransformMask(s32, s32);
s32 flag_getMultipleValue(s32, s32);
void flag_setMultipleValue(s32, s32, s32);
s32 rand_iBounded(s32, s32);
s32 _subaddiedialog_entrypoint_7(Actor*, s32, s32*);
void func_80800328_chfriendlystonehead(Actor*);
void func_80800444_chfriendlystonehead(Actor*);

s32 func_80800540_chfriendlystonehead(Actor* arg0)
{
    u16 val;
    u16 unk;
    s32 idx;

    switch (map_getCurrent())
    {
    case 0xBB:
        func_80800328_chfriendlystonehead(arg0);
        return 1;
    case 0x12D:
        func_80800444_chfriendlystonehead(arg0);
        return 1;
    }
    idx = arg0->unk74_7 - 1;
    val = D_80800908_chfriendlystonehead[idx].unk2;
    if (character_includedInTransformMask(character_getActiveIndex(), 0x1000))
    {
        unk = 0xF5A;
    }
    else
    {
        unk = D_80800908_chfriendlystonehead[idx].unk0;
    }
    if (val == 0xF30)
    {
        if (!flag_getMultipleValue(0x32B, 2))
        {
            flag_setMultipleValue(0x32B, rand_iBounded(0, 3) + 1, 2);
        }
        val = val + flag_getMultipleValue(0x32B, 2) - 1;
    }
    D_8080099C_chfriendlystonehead = val;
    D_808009A4_chfriendlystonehead = unk;
    D_8080099E_chfriendlystonehead = val;
    return _subaddiedialog_entrypoint_7(arg0, (s32)arg0->position, &D_80800998_chfriendlystonehead);
}
#endif

void func_80800680_chfriendlystonehead(Actor* arg0, s32 arg1)
{
    func_800C01A8(0x6B, 0);
    _capod_entrypoint_13(arg0->unk0, 0, arg1, 0x2010);
}

void func_808006C4_chfriendlystonehead(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
    case 0xF1E:
        flag_setValueTrue(0x5E);
        func_80800680_chfriendlystonehead(arg0, 8);
        break;
    case 0xF1F:
        flag_setValueTrue(0x5F);
        func_80800680_chfriendlystonehead(arg0, 0xA);
        break;
    case 0xF19:
        flag_setValueTrue(0x576);
        func_80800680_chfriendlystonehead(arg0, 6);
        break;
    case 0xF20:
        collectable_spawnItem(3, 1, NULL, 1, NULL);
        break;
    case 0x127C:
        flag_setValueTrue(0x368);
        func_80800680_chfriendlystonehead(arg0, 2);
        break;
    case 0x127D:
        flag_setValueTrue(0x369);
        func_80800680_chfriendlystonehead(arg0, 4);
        break;
    case 0x1277:
        flag_setValueTrue(0x577);
        func_80800680_chfriendlystonehead(arg0, 0);
        break;
    case 0x127E:
        collectable_spawnItem(0x44, 1, NULL, 1, NULL);
        func_800C01A8(0x64, 0);
        _capod_entrypoint_13(arg0->unk0, NULL, 6, 0x2010);
        break;
    }
}

void func_80800830_chfriendlystonehead(arg0, arg1)
    Actor* arg0;
    s16 arg1;
{
    _subaddiedialog_entrypoint_11(arg0->unk0, arg1, 0xE, arg0->position, 0x35);
    func_80102424(arg0, 6);
    arg0->unk0->unk28_13 = 1;
}

extern ActorData D_808009B4_chfriendlystonehead;
ActorData* chfriendlystonehead_entrypoint_0()
{
    return &D_808009B4_chfriendlystonehead;
}
