#include "gc/level.h"

extern u8 D_8012762C;
extern s8 D_8012762D;
extern u8 D_808003C0_gclevel[];

typedef struct {
    s16 map;
    u16 flag;
    s16 unk4;
    s8 unk6;
    s8 unk7;
} GcLevelFlagEntry;

extern GcLevelFlagEntry D_808003D0_gclevel[];

GcLevelFlagEntry *func_80800314_gclevel(s32 arg0);
void func_8080016C_gclevel(s32, s32, s32, s32);
s32 func_80800270_gclevel(s32, s32, s32);

void gclevel_entrypoint_0(s32 arg0, s32 arg1)
{
    s32 sp1C;
    s32 sp18;

    sp1C = D_8012762C;
    sp18 = gclevel_entrypoint_2(arg0);
    if (func_800A824C() != 0)
    {
        func_800A8240();
        return;
    }
    if (func_80800270_gclevel(arg0, arg1, sp18) != 0)
    {
        D_8012762D = sp18;
    }
    _cosectionstor_entrypoint_0();
    func_800A13A0();
    func_800CE524();
    func_800CEF7C();
    func_800DA104();
    func_8009E9A8();
    func_8080016C_gclevel(sp1C, sp18, arg0, arg1);
    func_800C75E8();
}

void gclevel_entrypoint_1(void)
{
    if (func_800A824C() == 0)
    {
        func_8009E9A0();
        func_800CF2B0();
        func_800CE7DC();
        _cosectionstor_entrypoint_1();
        func_800C75C0();
    }
}

s32 gclevel_entrypoint_2(s32 arg0)
{
    return D_8012762C = _gcsectionDll_entrypoint_4(arg0);
}

u32 gclevel_entrypoint_3(u32 a0) {
    GcLevelFlagEntry *e;

    e = func_80800314_gclevel(a0);
    if (e == NULL) {
        return 1;
    }
    return flag_getValue(e->flag);
}

void func_8080016C_gclevel(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s16 a;
    s16 b;

    if (arg0 != arg1 && (func_8009E958() == 1 || func_800D395C())) {
        switch (arg1) {
            case 0xD:
                return;
            case 0x1A:
                arg2 = 0x142;
                arg3 = 3;
                break;
            case 0x19:
                if (arg0 == 0xD) {
                    return;
                }
                break;
        }
        func_8009EB8C(arg2, arg3);
    }
    if (!func_8009EC7C()) {
        if (arg2 == 0x194) {
            arg3 = 1;
            a = 0x15D;
        } else {
            a = arg2;
        }
        b = arg3;
        func_8009EB8C(a, b);
    }
}

s32 gclevel_entrypoint_4(s32 arg0)
{
    if (D_8012762C >= 0xD && D_8012762C < 0x1C)
    {
        return (D_808003C0_gclevel[D_8012762C - 0xD]) & arg0;
    }
    return 0;
}

s32 func_80800270_gclevel(s32 arg0, s32 arg1, s32 arg2) {
    GcLevelFlagEntry *e;

    e = func_80800314_gclevel(arg2);
    if (e == NULL) {
        return 1;
    }
    if (e->unk4 == -1) {
        flag_setValueTrue(e->flag);
    } else if (arg0 == e->unk4 && (arg1 == e->unk6 || arg1 == e->unk7)) {
        flag_setValueTrue(e->flag);
    } else {
        return flag_getValue(e->flag);
    }
    return 1;
}

GcLevelFlagEntry *func_80800314_gclevel(s32 arg0) {
    s32 i;

    for (i = 0; i < 10; i++) {
        if (arg0 == D_808003D0_gclevel[i].map) {
            return &D_808003D0_gclevel[i];
        }
    }
    return NULL;
}
