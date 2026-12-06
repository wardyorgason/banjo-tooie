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
s32 _glcutDll_entrypoint_1(void);
s32 func_800A9C98();
s32 _gcintrotext_entrypoint_1(void);
s32 _glcutDll_entrypoint_19(u32);
s32 _glcutDll_entrypoint_20();
s32 _gclevel_entrypoint_4(s32);
void _chintrotext_entrypoint_2(s32);
s32 _gcsectionDll_entrypoint_2(s32);
s32 _gcsectionDll_entrypoint_3(s32, s32);
s32 _gcsectionDll_entrypoint_4(s32);
s32 func_800A9CD0(void);
void _chbaddiesetup_entrypoint_0(u32*);
void _chjiggygamenew_entrypoint_1();
s32 func_800D3934(void);
void flag_setValueTrue(s32);
void func_80800104_suautobaddies(void);
void func_80800194_suautobaddies(void);
void func_80800258_suautobaddies(void);
void func_80800298_suautobaddies(void);
void func_8080036C_suautobaddies(void);
void func_808003DC_suautobaddies(void);
void suautobaddies_entrypoint_3(void);

void suautobaddies_entrypoint_0(void)
{
    func_80800104_suautobaddies();
    func_80800194_suautobaddies();
    func_80800258_suautobaddies();
    func_80800298_suautobaddies();
    func_8080036C_suautobaddies();
    func_808003DC_suautobaddies();
    suautobaddies_entrypoint_3();
    if (_gcsectionDll_entrypoint_3(_gcsectionDll_entrypoint_2(map_getCurrent()), 0x2000))
    {
        _chbaddiesetup_entrypoint_4(_chbaddiesetup_entrypoint_8, 0x374, 0, 0, 0);
    }
    if (func_800A9CD0() == 1)
    {
        _chbaddiesetup_entrypoint_0((u32*)_chjiggygamenew_entrypoint_1);
    }
}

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

void func_80800104_suautobaddies(void)
{
    if (!_glcutDll_entrypoint_1() && !flag_getValue(0x647) && !func_800A9C98() && !_gcintrotext_entrypoint_1()
        && !_glcutDll_entrypoint_19(0x6F) && !_glcutDll_entrypoint_20() && !_gclevel_entrypoint_4(0x40))
    {
        _chintrotext_entrypoint_2(0);
    }
}

void func_80800194_suautobaddies(void)
{
    s32 map;

    map = map_getCurrent();
    if (!func_800DB9B0() && !_glcutDll_entrypoint_1() && !flag_getValue(0x647) && !func_800A9C98()
        && (_gcsectionDll_entrypoint_4(map) != 0xD))
    {
        if (func_800D3934() || (map == 0xAF))
        {
            flag_setValueTrue(0x6A7);
            _chbaddiesetup_entrypoint_4(_chbaddiesetup_entrypoint_8, 0x153, 0, 0, 0);
        }
        else
        {
            flag_setValueFalse(0x6A7);
        }
    }
}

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
