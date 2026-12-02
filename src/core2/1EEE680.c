#include "common.h"

s32 func_80114D90() 
{
    return 0x8;
}

typedef struct {
    u8 pad0[8];
    s16* unk8;
} Struct_1EEE680;

void func_80112E50(Struct_1EEE680* arg0, f32 arg1, s32 arg2);

void func_80114D98(Struct_1EEE680* arg0, s32 arg1)
{
    if (arg1 == 0 || arg1 == 1)
    {
        arg0->unk8[arg1 + 2] = 1;
        arg0->unk8[arg1]++;
    }
}

void func_80114DD8(Struct_1EEE680* arg0)
{
    if (arg0->unk8[2] == 0)
    {
        if (arg0->unk8[0] >= 5)
        {
            func_80112E50(arg0, -5.0f, 2);
        }
        arg0->unk8[0] = 0;
    }
    if (arg0->unk8[3] == 0)
    {
        if (arg0->unk8[1] >= 5)
        {
            func_80112E50(arg0, 5.0f, 2);
        }
        arg0->unk8[1] = 0;
    }
    arg0->unk8[3] = 0;
    arg0->unk8[2] = arg0->unk8[3];
}
