#include "common.h"
#include "ch/doormake.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDCA30.h"

void _chdoormake_entrypoint_7(Actor *, f32);
void _chdoor_entrypoint_0(Actor *);
void _chdoor_entrypoint_1(Actor *, s32, s32);
void func_80800178_chtempleinternaldoor(Actor *arg0);

typedef struct {
    u16 unk0;
    u16 unk2;
    f32 unk4;
} Struct_80800208_chtempleinternaldoor;

typedef struct {
    f32 unk0;
    u32 unk4;
} Struct_8080020C_chtempleinternaldoor;

extern u8 D_8012762C;
extern Struct_80800208_chtempleinternaldoor D_80800208_chtempleinternaldoor[];
extern Struct_8080020C_chtempleinternaldoor D_8080020C_chtempleinternaldoor[];

extern ActorData D_808001C0_chtempleinternaldoor;
ActorData* chtempleinternaldoor_entrypoint_0()
{
    return &D_808001C0_chtempleinternaldoor;
}
void func_8080000C_chtempleinternaldoor(Actor *arg0)
{
    s32 idx;
    s32 flag;
    f32 t;

    idx = arg0->unk74_7 - 0x32;
    switch (idx)
    {
    case 0:
        flag = 0;
        break;
    case 1:
    case 10:
    case 11:
        if (D_8012762C == 0x1B)
        {
            flag = 0;
        }
        else
        {
            func_80101FDC(arg0, 4);
            flag = 0;
        }
        break;
    default:
        flag = 0x1060A;
        break;
    }
    t = D_8080020C_chtempleinternaldoor[idx].unk0;
    if (_chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, t, flag, -1))
    {
        _chdoormake_entrypoint_5(arg0, 2.0f);
        _chdoormake_entrypoint_7(arg0, 5.0f);
        _chdoormake_entrypoint_8(arg0, 5);
    }
}

void func_808000F8_chtempleinternaldoor(Actor *arg0)
{
    _chdoor_entrypoint_0(arg0);
    if (arg0->unk70_10 == 1)
    {
        _chdoormake_entrypoint_7(arg0, 5.0f);
    }
}

void func_80800138_chtempleinternaldoor(Actor *arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0x95)
    {
        func_80800178_chtempleinternaldoor(arg0);
    }
    _chdoor_entrypoint_1(arg0, arg1, arg2);
}

void func_80800178_chtempleinternaldoor(Actor *arg0)
{
    s32 idx;

    idx = arg0->unk74_7 - 0x32;
    func_80103140(arg0, D_80800208_chtempleinternaldoor[idx].unk0, arg0->unk0->unk16);
}
