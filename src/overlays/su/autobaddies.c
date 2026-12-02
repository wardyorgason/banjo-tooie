#include "common.h"

s32 flag_getValue(s32 index);
int func_800DB9B0(void);
void _suquiz_entrypoint_27(void);
s32 _chlensflare_entrypoint_0(void);
void _chbaddiesetup_entrypoint_8();
void _chbaddiesetup_entrypoint_4(void*, s32, s32, s32, s32);
s32 _glcutDll_entrypoint_18(void);
Actor* actorList_getLast(s32*);
Actor* actorList_getNext(s32* currentIndex);
s32 event_sendToActor(Actor*, s32, s32);
s32 map_getCurrent(void);
void ml_vec3f_clear(f32 vec[3]);
Actor* func_80108474(u32, f32*, s32);
void flag_setValueFalse(s32);
void func_800C9DAC(f32, u32*);
void _suautobaddies_entrypoint_2();
s32 func_800D035C(s16 a0);
void func_800D1864(u32, u32, u32);
s32 inventory_getValue(s32 a0);
s32 func_800D395C();
s32 _gcfrontend_entrypoint_3(s32);

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/autobaddies/suautobaddies_entrypoint_0.s")

void suautobaddies_entrypoint_1(void)
{
    s32 val;
    s32 idx;
    Actor* actor;

    val = _glcutDll_entrypoint_18();
    for (actor = actorList_getLast(&idx); actor != NULL; actor = actorList_getNext(&idx))
    {
        event_sendToActor(actor, 0x49, val);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/autobaddies/func_80800104_suautobaddies.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/autobaddies/func_80800194_suautobaddies.s")

void func_80800258_suautobaddies(void)
{
    if (flag_getValue(0x6B6) && func_800DB9B0())
    {
        _suquiz_entrypoint_27();
    }
}

void func_80800298_suautobaddies(void)
{
    f32 sp1C[3];
    s32 map;

    if (flag_getValue(0x650))
    {
        map = map_getCurrent();
        if (map != 0x19C && map != 0x19D)
        {
            ml_vec3f_clear(sp1C);
            func_80108474(0x174, sp1C, 0);
        }
    }
}

void suautobaddies_entrypoint_2(void)
{
    if (inventory_getValue(0x4B))
    {
        func_800D1864(0x4B, 0, 1);
        if (inventory_getValue(0x4C))
        {
            func_800C9DAC(1.5f, (u32*)_suautobaddies_entrypoint_2);
        }
    }
    else if (inventory_getValue(0x4C))
    {
        func_800D1864(0x4C, 0, 1);
    }
}

void func_8080036C_suautobaddies(void)
{
    s32 map;

    map = map_getCurrent();
    if (!func_800DB9B0())
    {
        if (map == 0x154 || map == 0xCA || flag_getValue(0x6E7))
        {
            flag_setValueFalse(0x6E7);
            func_800C9DAC(1.5f, (u32*)_suautobaddies_entrypoint_2);
        }
    }
}

void func_808003DC_suautobaddies(void)
{
    if (_chlensflare_entrypoint_0())
    {
        _chbaddiesetup_entrypoint_4(_chbaddiesetup_entrypoint_8, 0x3FE, 0, 0, 0);
    }
}

void suautobaddies_entrypoint_3(void)
{
    if (!func_800D395C() && !func_800DB9B0() && !_gcfrontend_entrypoint_3(0x85) && (func_800D035C(1) == 0x5A))
    {
        _chbaddiesetup_entrypoint_4(_chbaddiesetup_entrypoint_8, 0x524, 0, 0, 0);
    }
}
