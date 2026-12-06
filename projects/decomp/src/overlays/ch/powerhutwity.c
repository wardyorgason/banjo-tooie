#include "common.h"

extern ActorData D_80800B28_chpowerhutwitchy;
extern s32 D_80800B00_chpowerhutwitchy;
extern s32 D_80800B14_chpowerhutwitchy;

void _chpowerhut_entrypoint_0(Actor*, s32*);
void* actor_getAdditionalMem(Actor*, u32);
s32 map_getCurrent(void);
s32 func_800BEA88(s32);
void _idworldmake_entrypoint_1(s32, s32, s32, s32);
Actor* func_80106790(Unk80132ED0*);
void func_800F2FD0(s32*, s32*, f32);
void _glid_entrypoint_0(s32, s32, void*, Unk80132ED0*);
void _chpowerhutwitchy_entrypoint_5();
void _chpowerhutwitchy_entrypoint_4();
s32 _chdoormake_entrypoint_3(Actor*, f32, f32, f32, s32, s32);
void _chdoormake_entrypoint_6(Actor*, f32);
void _chdoormake_entrypoint_8(Actor*, u32);
void func_8080024C_chpowerhutwitchy(Actor*);
void func_800BF744(s32, s32);
s32 flag_getValue(s32);
s32 _glcutDll_entrypoint_20();
s32 _chpowerhut_entrypoint_3(Actor*, s32, s32, s32*);
void func_80800890_chpowerhutwitchy(Actor*);
void func_808009FC_chpowerhutwitchy(Actor*);
f32 ml_map_f(f32, f32, f32, f32, f32);
s32 event_sendToActorsOfType(s32, s32, s32);
void _capod_entrypoint_13(Unk80132ED0*, Unk80132ED0*, u32, u32);
void _capod_entrypoint_14(void);
void func_800F3320(u8*, u8*, u8*, f32);
extern u8 D_80800C48_chpowerhutwitchy;

ActorData* chpowerhutwitchy_entrypoint_0()
{
    return &D_80800B28_chpowerhutwitchy;
}
extern ActorData D_80800B70_chpowerhutwitchy;
ActorData* chpowerhutwitchy_entrypoint_1()
{
    return &D_80800B70_chpowerhutwitchy;
}
extern ActorData D_80800BB8_chpowerhutwitchy;
ActorData* chpowerhutwitchy_entrypoint_2()
{
    return &D_80800BB8_chpowerhutwitchy;
}
extern ActorData D_80800C00_chpowerhutwitchy;
ActorData* chpowerhutwitchy_entrypoint_3()
{
    return &D_80800C00_chpowerhutwitchy;
}
void func_80800030_chpowerhutwitchy(Actor* arg0)
{
    _chpowerhut_entrypoint_0(arg0, &D_80800B00_chpowerhutwitchy);
    *(u8*)((u8*)actor_getAdditionalMem(arg0, 0) + 0x18) = 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/powerhutwity/func_80800068_chpowerhutwitchy.s")
#else
// NONMATCHING: only branch-likely vs delay-slot fill for the state check, plus one register (a0 setup placement)
void func_80800068_chpowerhutwitchy(Actor* arg0)
{
    s32 state;

    _chpowerhut_entrypoint_1(arg0, &D_80800B00_chpowerhutwitchy);
    state = arg0->unk70_10;
    if ((state != 1) && (state != 2) && (state != 3))
    {
        return;
    }
    if (*(s16*)((u8*)actor_getAdditionalMem(arg0, 0) + 0xC) == 2)
    {
        func_800BF744(1, 0);
        func_800BF744(2, 1);
        func_800BF744(3, 0);
        func_800BF744(4, 1);
        func_800BF744(7, 0);
        func_800BF744(8, 1);
        *(u8*)((u8*)actor_getAdditionalMem(arg0, 0) + 0x18) = 1;
    }
    if (*(s16*)((u8*)actor_getAdditionalMem(arg0, 0) + 0xC) == 3)
    {
        *(f32*)((u8*)arg0 + 0x28) = *(f32*)((u8*)actor_getAdditionalMem(arg0, 0) + 0x14);
        func_8080024C_chpowerhutwitchy(arg0);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/powerhutwity/func_80800168_chpowerhutwitchy.s")
#else
// NONMATCHING: register allocation, frame size (48 vs 32) and stack slots only
void func_80800168_chpowerhutwitchy(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 flag;
    s32 inv;

    if (arg1 == 0x95)
    {
        flag = (flag_getValue(0xEB) != 0);
        if (flag == 0)
        {
            flag = (_glcutDll_entrypoint_20() != 0);
        }
        inv = (flag == 0);
        func_800BF744(1, inv);
        func_800BF744(2, flag);
        func_800BF744(3, inv);
        func_800BF744(4, flag);
        func_800BF744(7, inv);
        func_800BF744(8, flag);
        *(f32*)((u8*)arg0 + 0x28) = *(f32*)((u8*)actor_getAdditionalMem(arg0, 0) + 0x14);
        if (flag == 0)
        {
            func_8080024C_chpowerhutwitchy(arg0);
        }
    }
    _chpowerhut_entrypoint_3(arg0, arg1, arg2, &D_80800B00_chpowerhutwitchy);
}
#endif

void func_8080024C_chpowerhutwitchy(Actor* arg0)
{
    s32 temp;

    temp = func_800BEA88(0);
    _glid_entrypoint_0(temp, 1, &_chpowerhutwitchy_entrypoint_4, arg0->unk0);
    _glid_entrypoint_0(temp, 2, &_chpowerhutwitchy_entrypoint_4, arg0->unk0);
    _glid_entrypoint_0(temp, 3, &_chpowerhutwitchy_entrypoint_4, arg0->unk0);
    _glid_entrypoint_0(temp, 6, &_chpowerhutwitchy_entrypoint_4, arg0->unk0);
    temp = func_800BEA88(1);
    _glid_entrypoint_0(temp, 1, &_chpowerhutwitchy_entrypoint_4, arg0->unk0);
    _glid_entrypoint_0(temp, 2, &_chpowerhutwitchy_entrypoint_4, arg0->unk0);
    _glid_entrypoint_0(temp, 6, &_chpowerhutwitchy_entrypoint_4, arg0->unk0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/powerhutwity/chpowerhutwitchy_entrypoint_4.s")
#else
// NONMATCHING: instruction scheduling only (loop body order), same instructions and registers
void chpowerhutwitchy_entrypoint_4(s32 arg0, u8* arg1, u8* arg2, s32 arg3, Unk80132ED0* arg4)
{
    f32 sc;
    f32 f;

    sc = *(f32*)((u8*)func_80106790(arg4) + 0x28);
    switch (arg0)
    {
        case 1:
            if (arg3 <= 0)
            {
                break;
            }
            do
            {
                func_800F2FD0((s32*)(arg2 + 0xC), (s32*)(arg1 + 0xC), sc);
                arg3--;
                arg1 += 0x10;
                arg2 += 0x10;
            } while (arg3 > 0);
            break;
        case 2:
            if (arg3 <= 0)
            {
                break;
            }
            do
            {
                func_800F3320(arg2 + 0xC, &D_80800C48_chpowerhutwitchy, arg1 + 0xC, sc);
                arg3--;
                arg1 += 0x10;
                arg2 += 0x10;
            } while (arg3 > 0);
            break;
        case 3:
            f = ml_map_f(sc, 0.0f, 1.0f, 0.3f, 1.0f);
            if (arg3 <= 0)
            {
                break;
            }
            do
            {
                *(u8*)(arg2 + 0xF) = (u8)(*(u8*)(arg1 + 0xF) * f);
                arg1 += 0x10;
                arg2 += 0x10;
                arg3--;
            } while (arg3 > 0);
            break;
        case 6:
            if (arg3 <= 0)
            {
                break;
            }
            do
            {
                *(u8*)(arg2 + 0xF) = (u8)(*(u8*)(arg1 + 0xF) * sc);
                arg1 += 0x10;
                arg2 += 0x10;
                arg3--;
            } while (arg3 > 0);
            break;
    }
}
#endif

void func_808005C8_chpowerhutwitchy(Actor* arg0)
{
    _chpowerhut_entrypoint_0(arg0, &D_80800B14_chpowerhutwitchy);
    *(u8*)((u8*)actor_getAdditionalMem(arg0, 0) + 0x18) = 0;
    *(u8*)((u8*)actor_getAdditionalMem(arg0, 0) + 0x19) = 0;
}

void func_80800610_chpowerhutwitchy(Actor* arg0)
{
    f32 f;
    s32 state;

    _chpowerhut_entrypoint_1(arg0, &D_80800B14_chpowerhutwitchy);
    state = arg0->unk70_10;
    if ((state == 3) || (state == 4))
    {
        if (*(s16*)((u8*)actor_getAdditionalMem(arg0, 0) + 0xC) == 2)
        {
            func_800BF744(5, 0);
            func_800BF744(6, 1);
            *(u8*)((u8*)actor_getAdditionalMem(arg0, 0) + 0x18) = 1;
        }
        if (*(u8*)((u8*)actor_getAdditionalMem(arg0, 0) + 0x19) == 0)
        {
            f = *(f32*)((u8*)actor_getAdditionalMem(arg0, 0) + 0x14);
            if (*(s16*)((u8*)actor_getAdditionalMem(arg0, 0) + 0xC) == 4)
            {
                func_808009FC_chpowerhutwitchy(arg0);
            }
            if (*(s16*)((u8*)actor_getAdditionalMem(arg0, 0) + 0xC) == 3)
            {
                *(f32*)((u8*)arg0 + 0x28) = ml_map_f(f, 0.0f, 1.0f, 0.3f, 1.0f);
                func_80800890_chpowerhutwitchy(arg0);
            }
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/powerhutwity/func_8080073C_chpowerhutwitchy.s")
#else
// NONMATCHING: register allocation only (flag kept in $a1 by the original, spilled in mine)
s32 func_8080073C_chpowerhutwitchy(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 flag;

    switch (arg1)
    {
        case 0xB:
            if (arg2 == 0x31)
            {
                _capod_entrypoint_14();
                _capod_entrypoint_13(arg0->unk0, 0, 0x35, 0x2010);
                event_sendToActorsOfType(0x39E, 7, 0);
                event_sendToActorsOfType(0x39F, 7, 0);
                return 4;
            }
            return 3;
        case 0x95:
            flag = (flag_getValue(0xEC) != 0);
            if (flag == 0)
            {
                flag = (_glcutDll_entrypoint_20() != 0);
            }
            func_800BF744(5, (flag == 0));
            func_800BF744(6, flag);
            *(f32*)((u8*)arg0 + 0x28) = ml_map_f(*(f32*)((u8*)actor_getAdditionalMem(arg0, 0) + 0x14), 0.0f, 1.0f, 0.3f, 1.0f);
            if (flag == 0)
            {
                func_80800890_chpowerhutwitchy(arg0);
            }
            else
            {
                func_808009FC_chpowerhutwitchy(arg0);
            }
            break;
    }
    return _chpowerhut_entrypoint_3(arg0, arg1, arg2, &D_80800B14_chpowerhutwitchy);
}
#endif

void func_80800890_chpowerhutwitchy(Actor* arg0)
{
    s32 temp;

    temp = func_800BEA88(0);
    _glid_entrypoint_0(temp, 4, &_chpowerhutwitchy_entrypoint_5, arg0->unk0);
    _glid_entrypoint_0(temp, 5, &_chpowerhutwitchy_entrypoint_5, arg0->unk0);
    temp = func_800BEA88(1);
    _glid_entrypoint_0(temp, 4, &_chpowerhutwitchy_entrypoint_5, arg0->unk0);
    _glid_entrypoint_0(temp, 5, &_chpowerhutwitchy_entrypoint_5, arg0->unk0);
}

void chpowerhutwitchy_entrypoint_5(s32 arg0, u8* arg1, u8* arg2, s32 arg3, Unk80132ED0* arg4)
{
    f32 sc;

    sc = *(f32*)((u8*)func_80106790(arg4) + 0x28);
    switch (arg0)
    {
        case 4:
            if (arg3 <= 0)
            {
                return;
            }
            do
            {
                func_800F2FD0((s32*)(arg2 + 0xC), (s32*)(arg1 + 0xC), sc);
                arg3--;
                arg1 += 0x10;
                arg2 += 0x10;
            } while (arg3 > 0);
            break;
        case 5:
            if (arg3 <= 0)
            {
                return;
            }
            do
            {
                func_800F2FD0((s32*)(arg2 + 0xC), (s32*)(arg1 + 0xC), sc);
                arg3--;
                arg1 += 0x10;
                arg2 += 0x10;
            } while (arg3 > 0);
            break;
    }
}

void func_808009FC_chpowerhutwitchy(Actor* arg0)
{
    s32 temp;

    if (map_getCurrent() == 0xD6)
    {
        temp = func_800BEA88(0);
        _idworldmake_entrypoint_1(temp, 0x89D, 4, 1);
    }
    *(u8*)((u8*)actor_getAdditionalMem(arg0, 0) + 0x19) = 1;
}

void func_80800A58_chpowerhutwitchy(Actor* arg0)
{
    f32 ang;
    s32 flag;

    ang = -90.0f;
    flag = 0;
    if (arg0->unk6C_9 == 0x39E)
    {
        ang = 90.0f;
        flag = 1;
    }
    if (_chdoormake_entrypoint_3(arg0, ang, 0.0f, 100.0f, 1, 0xEC) != 0)
    {
        _chdoormake_entrypoint_6(arg0, 0.75f);
        if (flag != 0)
        {
            _chdoormake_entrypoint_8(arg0, 0x10);
        }
    }
}
