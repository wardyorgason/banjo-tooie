#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} Unk808000E0_sudialog;

extern Unk808000E0_sudialog D_808000E0_sudialog[];
extern Unk808000E0_sudialog D_808000E2_sudialog[];

s32 flag_getValue(s32);
void flag_setValueTrue(s32);
s32 func_800C05B8(s32, s32, f32 *, void *, s32, s32, s32);

s32 func_80800000_sudialog(Unk808000E0_sudialog *arg0, s32 arg1)
{
    s32 i;

    for (i = 0; arg0[i].unk0 >= 0; i++)
    {
        if (arg1 == arg0[i].unk0)
        {
            return i;
        }
    }
    return -1;
}

s32 sudialog_entrypoint_0(s32 arg0, s32 arg1)
{
    s32 idx;

    if (flag_getValue(arg0))
    {
        return 0;
    }
    idx = func_80800000_sudialog(D_808000E0_sudialog, arg0);
    if (idx != -1)
    {
        if (func_800C05B8(D_808000E2_sudialog[idx].unk0, arg1, NULL, NULL, 0, 0, 0))
        {
            flag_setValueTrue(arg0);
        }
        return flag_getValue(arg0);
    }
    return 0;
}
