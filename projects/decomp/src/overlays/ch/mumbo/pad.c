#include "ch/mumbo/pad.h"

extern s16 D_80801086_chmumbopad[][2];
extern s16 D_808010C8_chmumbopad[];
extern s16 D_808010EC_chmumbopad[];
extern ActorData D_80801110_chmumbopad;

void func_80800674_chmumbopad(Actor*, s32);
void func_808008CC_chmumbopad(Actor*, s32);

s16 chmumbopad_entrypoint_0(s32 arg0)
{
    return D_80801086_chmumbopad[arg0][0];
}

void func_80800014_chmumbopad(s32 arg0, f32* arg1, PropId arg2)
{
    _gspropctrl_entrypoint_11(_gccubesearch_entrypoint_1(arg2, arg1), arg1);
}

s32 func_80800048_chmumbopad(Actor* arg0)
{
    s16 temp_a1;

    temp_a1 = D_808010C8_chmumbopad[arg0->unk6C_0];
    if (temp_a1 != -1)
    {
        return flag_getValue((enum flag_e)temp_a1);
    }
    return 0;
}

int func_80800098_chmumbopad(Actor* arg0)
{
    s16 temp_a0;

    switch (arg0->unk6C_0)
    {
    case 12:
        return flag_getValue(FLAG_358_UNK) && flag_getValue(FLAG_359_UNK);
    case 13:
        return flag_getMultipleValue(FLAG_1CA_PROGRESS_SABREMAN_STATE_1, 2) != 0;
    default:
        temp_a0 = D_808010EC_chmumbopad[arg0->unk6C_0];
        if (temp_a0 != -1)
        {
            return flag_getValue(temp_a0);
        }
        break;
    }
    return 0;
}

extern u16 D_80801084_chmumbopad[][2];
extern s16 D_80801060_chmumbopad[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mumbo/pad/func_80800140_chmumbopad.s")
#else
// NONMATCHING: one addiu (map - 0xB8) scheduled earlier in the original; jump tables via .rodata
void func_80800140_chmumbopad(Actor* arg0)
{
    switch (map_getCurrent())
    {
    case 0xD7:
        arg0->unk6C_0 = 0;
        break;
    case 0xC7:
        arg0->unk6C_0 = 1;
        break;
    case 0xB8:
        arg0->unk6C_0 = 2;
        break;
    case 0xE6:
        arg0->unk6C_0 = 3;
        break;
    case 0xD6:
        if (arg0->unk6C_21 == 0xB4)
        {
            arg0->unk6C_0 = 5;
        }
        else
        {
            arg0->unk6C_0 = 4;
        }
        break;
    case 0x1A7:
        arg0->unk6C_0 = 6;
        break;
    case 0x118:
        arg0->unk6C_0 = 7;
        break;
    case 0x112:
        if (arg0->unk6C_21 == 0x5D)
        {
            arg0->unk6C_0 = 8;
        }
        else
        {
            arg0->unk6C_0 = 9;
        }
        break;
    case 0x107:
        arg0->unk6C_0 = 0xA;
        break;
    case 0x10B:
        arg0->unk6C_0 = 0xB;
        break;
    case 0x136:
        arg0->unk6C_0 = 0xC;
        break;
    case 0x128:
        if (arg0->unk6C_21 == 0x144)
        {
            arg0->unk6C_0 = 0xD;
        }
        else if (flag_getValue((enum flag_e)0x376))
        {
            arg0->unk6C_0 = 0xF;
        }
        else
        {
            arg0->unk6C_0 = 0xE;
        }
        break;
    case 0x155:
        arg0->unk6C_0 = 0x10;
        break;
    }
    func_80103140(arg0, D_80801084_chmumbopad[arg0->unk6C_0][0], arg0->unk0->unk16);
    func_8010A654(arg0, flag_getValue((enum flag_e)0x64D));
    if (func_80800098_chmumbopad(arg0) != 0)
    {
        if (func_8010CB84(arg0->position, (s32)func_80103EAC(arg0)))
        {
            func_80101FDC(arg0, 2);
        }
        else
        {
            actor_mark_delete(arg0);
            return;
        }
    }
    func_80800014_chmumbopad((s32)arg0, (f32*)arg0->actorData, D_80801060_chmumbopad[arg0->unk6C_0]);
    if (character_getTransform(character_getActiveIndex()) != 0xD)
    {
        _subaddiefade_entrypoint_1(arg0, 0x87);
    }
}
#endif

void func_8080044C_chmumbopad(Actor* arg0)
{
    u32 temp_t6;

    switch (arg0->unk70_10)
    {
    case 1:
        if (!(arg0->unk74_29))
        {
            func_80103110(arg0, 0U);
            if (func_80800098_chmumbopad(arg0) != 0)
            {
                _subaddiefade_entrypoint_3(arg0);
                func_80101FDC(arg0, 3U);
            }
        }
        arg0->unk74_29 = 0;
        return;
    case 2:
        if (!(arg0->unk74_29))
        {
            _subaddiefade_entrypoint_3(arg0);
            func_80101FDC(arg0, 3U);
        }
        arg0->unk74_29 = 0;
        return;
    }
}

s32 func_80800514_chmumbopad(Actor* arg0, s32 arg1, s32 arg2)
{

    switch (arg1)
    {
    case EVENT_91_ACTOR_STOOD_ON:

        if (!(arg0->unk64_19) && !(arg0->unk74_29) && !(arg0->unk0->unk28_13))
        {
            func_808008CC_chmumbopad(arg0, arg2);
        }
        func_80103110(arg0, 1U);
        break;
    case 0x32:
        func_80800674_chmumbopad(arg0, arg2);
        break;
    case 0xBB:
        if (arg2 == (arg0->unk6C_0))
        {
            arg0->unk0->unk28_13 = 0;
        }
        break;
    case 0x2E:
        if (((s16*)&arg2)[0] == 0x11DE)
        {
            _chintrotext_entrypoint_1(0x18BD, arg0->unk6C_0, 0, 1);
            arg0->unk64_19 = 0;
        }
    default:
        return 0;
    }
    return 1;
}

void func_8080063C_chmumbopad(Actor* arg0, s32 arg1)
{
    func_800F7874(arg1, arg0->unk0, arg0->position);
    func_800F5FA8(arg1);
}

void func_80800674_chmumbopad(Actor* arg0, s32 arg1)
{
    func_800F7CF4(arg1, 0x43, (f32*)arg0->actorData);
    func_800C067C(0x11DD);
    if (func_80800048_chmumbopad(arg0) == 0)
    {
        _subaddiedialog_entrypoint_11(arg0->unk0, 0x11DE, 6, arg0->position, 0);
        arg0->unk64_19 = 1;
    }
    arg0->unk64_20 = 1;
    arg0->unk74_30 = 0;
    func_800C067C(0x11DD);
    switch (arg0->unk6C_0)
    {
    case 2:
        arg0->unk64_20 = 0;
        break;
    case 3:
        event_sendToActorsOfType(0x337, 0xA, 0);
        break;
    case 4:
        event_sendToActorsOfType(0x39D, 0xA, 0);
        break;
    case 5:
        event_sendToActorsOfType(0x39C, 0xA, 0);
        break;
    case 6:
        event_sendToActorsOfType(0x297, 0x4B, 0);
        break;
    case 7:
        event_sendToActorsOfType(0x292, 0x4B, 0);
        break;
    case 8:
        event_sendToActorsOfType(0x28E, 0x4B, 8);
        break;
    case 9:
        event_sendToActorsOfType(0x28D, 0x4B, 9);
        arg0->unk64_20 = 0;
        break;
    case 11:
        event_sendToActorsOfType(0x3EE, 0x4B, 0);
        arg0->unk64_20 = 0;
        break;
    case 10:
        event_sendToActorsOfType(0x3F5, 0x4B, 0);
        arg0->unk64_20 = 0;
        break;
    case 12:
        event_sendToActorsOfType(0x40E, 0x4B, 0xC);
        arg0->unk64_20 = 0;
        break;
    case 13:
        event_sendToActorsOfType(0x346, 0x4B, 0);
        break;
    case 14:
        event_sendToActorsOfType(0x45A, 0x4B, 0);
        break;
    case 15:
        event_sendToActorsOfType(0x457, 0x4B, 0);
        break;
    case 16:
        event_sendToActorsOfType(0x4D8, 0x4B, 0);
        break;
    case 0:
    case 1:
    default:
        break;
    }
    arg0->unk0->unk28_13 = !arg0->unk64_20;
}

void func_80015E80(s32, s32*);
void func_8080063C_chmumbopad(Actor*, s32);

void func_808008CC_chmumbopad(Actor* arg0, s32 arg1)
{
    s32 sp30[6];

    if (character_getActiveIndex() != arg1)
    {
        return;
    }
    if (character_getTransform(arg1) == 0xD)
    {
        func_80015E80(0, sp30);
        arg0->unk74_29 = 1;
        if (!flag_getValue((enum flag_e)0x9B))
        {
            flag_setValueTrue((enum flag_e)0x9B);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x11DD, 6, arg0->position, 0);
        }
        if (sp30[1] != 1)
        {
            return;
        }
        if (arg0->unk64_20)
        {
            return;
        }
        if (flag_getValue((enum flag_e)0x9DE))
        {
            return;
        }
        switch (arg0->unk6C_0)
        {
        case 0:
            if (!flag_getValue((enum flag_e)0x95))
            {
                func_8080063C_chmumbopad(arg0, arg1);
            }
            break;
        case 1:
            if (!flag_getMultipleValue((enum flag_e)0x4FC, 4))
            {
                func_8080063C_chmumbopad(arg0, arg1);
            }
            break;
        case 2:
            func_8080063C_chmumbopad(arg0, arg1);
            break;
        case 3:
            func_8080063C_chmumbopad(arg0, arg1);
            break;
        case 4:
            func_8080063C_chmumbopad(arg0, arg1);
            break;
        case 5:
            func_8080063C_chmumbopad(arg0, arg1);
            break;
        case 6:
            if (!flag_getValue((enum flag_e)0xE9))
            {
                func_8080063C_chmumbopad(arg0, arg1);
            }
            break;
        case 7:
            if (!flag_getValue((enum flag_e)0x15F))
            {
                func_8080063C_chmumbopad(arg0, arg1);
            }
            break;
        case 8:
            if (!flag_getValue((enum flag_e)0x160))
            {
                func_8080063C_chmumbopad(arg0, arg1);
            }
            break;
        case 9:
            func_8080063C_chmumbopad(arg0, arg1);
            break;
        case 11:
            if (flag_getValue((enum flag_e)0xA05))
            {
                return;
            }
            if (flag_getValue((enum flag_e)0x329))
            {
                return;
            }
            if (!flag_getValue((enum flag_e)0xA06))
            {
                func_8080063C_chmumbopad(arg0, arg1);
                return;
            }
            if (!arg0->unk74_30)
            {
                arg0->unk74_30 = 1;
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x11E9, 0xE, arg0->position, 0x10);
            }
            break;
        case 10:
            if (flag_getValue((enum flag_e)0xA06))
            {
                return;
            }
            if (!flag_getValue((enum flag_e)0xA05))
            {
                func_8080063C_chmumbopad(arg0, arg1);
                return;
            }
            if (!arg0->unk74_30)
            {
                arg0->unk74_30 = 1;
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x11E9, 0xE, arg0->position, 0x10);
            }
            break;
        case 12:
            if (!(flag_getValue((enum flag_e)0x1E1) && flag_getValue((enum flag_e)0x358) && flag_getValue((enum flag_e)0x359) && flag_getValue((enum flag_e)0x35A)))
            {
                func_8080063C_chmumbopad(arg0, arg1);
            }
            break;
        case 13:
            if (!flag_getMultipleValue((enum flag_e)0x1CA, 2))
            {
                func_8080063C_chmumbopad(arg0, arg1);
            }
            break;
        case 14:
            if (flag_getValue((enum flag_e)0x375) && !flag_getValue((enum flag_e)0x376))
            {
                func_8080063C_chmumbopad(arg0, arg1);
                return;
            }
            if (!arg0->unk74_30)
            {
                arg0->unk74_30 = 1;
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x11EC, 0xE, arg0->position, 0x10);
            }
            break;
        case 15:
            if (!flag_getValue((enum flag_e)0x373) && flag_getValue((enum flag_e)0x6B4))
            {
                func_8080063C_chmumbopad(arg0, arg1);
                return;
            }
            if (!arg0->unk74_30)
            {
                arg0->unk74_30 = 1;
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x11EC, 0xE, arg0->position, 0x10);
            }
            break;
        case 16:
            if (flag_getValue((enum flag_e)0x4F3) && !flag_getValue((enum flag_e)0x15E))
            {
                if (func_800C0638())
                {
                    return;
                }
                if (flag_getValue((enum flag_e)0x189))
                {
                    func_8080063C_chmumbopad(arg0, arg1);
                    return;
                }
                if (flag_getValue((enum flag_e)0x6DB))
                {
                    _subaddiedialog_entrypoint_11(arg0->unk0, 0x150E, 0xE, arg0->position, 0x10);
                }
                else
                {
                    _subaddiedialog_entrypoint_11(arg0->unk0, 0x150F, 0xE, arg0->position, 0x10);
                    flag_setValueTrue((enum flag_e)0x6DB);
                }
            }
            else
            {
                if (func_800C0638())
                {
                    return;
                }
                if (flag_getValue((enum flag_e)0x6DC))
                {
                    _subaddiedialog_entrypoint_11(arg0->unk0, 0x150D, 0xE, arg0->position, 0x10);
                }
                else
                {
                    _subaddiedialog_entrypoint_11(arg0->unk0, 0x150C, 0xE, arg0->position, 0x10);
                    flag_setValueTrue((enum flag_e)0x6DC);
                }
            }
            break;
        }
    }
    else
    {
        if (!flag_getValue((enum flag_e)0x9A))
        {
            flag_setValueTrue((enum flag_e)0x9A);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x11DC, 6, arg0->position, 0);
        }
    }
}

ActorData* chmumbopad_entrypoint_1()
{
    return &D_80801110_chmumbopad;
}
