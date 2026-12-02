#include "common.h"
#include "ba/playerstate.h"

typedef struct {
    s16 map;
    s16 id;
    s16 unk4[9];
} Struct_1E7F220;

typedef struct {
    s32 key;
    Struct_1E7F220 *table;
} Struct_1E7F220_Entry;

s32 map_getCurrent(void);

extern Struct_1E7F220 *D_801270F0;
extern u8 D_8012762C;
extern Struct_1E7F220 D_80119BC0[];
extern Struct_1E7F220_Entry D_80119BD8[];

Struct_1E7F220 *func_800A5930(s32 arg0)
{
    s32 map = map_getCurrent();
    s32 i;

    for (i = 0; D_801270F0[i].map != 0; i++)
    {
        if (map == D_801270F0[i].map && arg0 == D_801270F0[i].id)
        {
            return &D_801270F0[i];
        }
    }
    return &D_801270F0[i];
}

void func_800A59B8(s32 arg0, s32 *arg1, s32 *arg2, s32 *arg3, s32 *arg4, s32 *arg5, s32 *arg6, s32 *arg7, s32 *arg8, s32 *arg9)
{
    Struct_1E7F220 *entry = func_800A5930(arg0);

    *arg1 = entry->unk4[0];
    *arg2 = entry->unk4[1];
    *arg3 = entry->unk4[2];
    *arg4 = entry->unk4[3];
    *arg5 = entry->unk4[4];
    *arg6 = entry->unk4[5];
    *arg7 = entry->unk4[6];
    *arg8 = entry->unk4[7];
    *arg9 = entry->unk4[8];
}

void func_800A5A4C(void)
{
    s32 cur = D_8012762C;
    s32 i;

    D_801270F0 = D_80119BC0;
    for (i = 0; D_80119BD8[i].key != 0; i++)
    {
        if (cur == D_80119BD8[i].key)
        {
            D_801270F0 = D_80119BD8[i].table;
        }
    }
}