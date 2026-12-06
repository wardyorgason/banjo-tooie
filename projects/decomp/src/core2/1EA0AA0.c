#include "core2/1EA0AA0.h"

typedef struct {
    u8 unk0;
    s8 unk1;
} D_8012760C_unk;
extern u8 D_8011A904;
extern s16 D_8011A910[];
extern D_8012760C_unk D_8012760C;
extern u8 D_8012AAF0;

typedef struct {
    s16 unk0;
    s32 unk4;
    void (*unk8)(void *);
    void (*unkC)(void *);
    void (*unk10)(void *);
} Struct_8011A8A0;

typedef struct {
    u8 pad0[6];
    u16 unk6_7 : 9;
    u16 unk6_0 : 7;
} Struct_800C71B0_inner;

typedef struct {
    s32 unk0;
    Struct_800C71B0_inner *unk4;
} Struct_800C71B0;

extern Struct_8011A8A0 D_8011A8A0[5];

void func_800FF000(s32);
s32 _gccubesearch_entrypoint_14(s32, s32);
void func_800FCDE0(s32, s32, f32);
void func_800FC788(s32, s32);
void func_800C7364(s32 arg0, s32 arg1, s32* arg2);

f32 func_800C71B0(s32 arg0, f32 arg1) {
    u32 v;
    f32 ret;

    v = ((Struct_800C71B0 *)arg0)->unk4->unk6_7;
    if (v == 0x32) {
        ret = arg1;
    } else {
        ret = ml_map_f(v, 50.0f, 100.0f, 0.0f, 1.0f);
    }
    return ret;
}

void func_800C7230(s32 arg0)
{
    func_800FF01C(func_800C71B0(arg0, 0.2f));
}

void func_800C725C(s32 arg0)
{
    func_800C4308(func_800C71B0(arg0, 0.51f), 1.0f);
}

void func_800C7290(s32 arg0) 
{
    func_800FC9B4(1, func_800C71B0(arg0, 0.2f));
}
void func_800C72C0(s32* arg0)
{
    if (D_8011A904 != 0)
    {
        D_8011A904 = 0;
        arg0[1] = 0;
    }
}

void func_800C72E4(s32 arg0) 
{
}
void func_800C72EC(s32* arg0)
{
    if (D_8011A904 != 0) {
        D_8011A904 = 0;
        arg0[1] = 0;
    }
}

void func_800C7310(s32 arg0) 
{
    _gcgoto_entrypoint_8(0, 0);
}

s32 func_800C7338(s32 arg0)
{
    f32 sp1C[3];

    if (_gccubesearch_entrypoint_3(arg0, sp1C) != 0)
    {
        return 1;
    }
    return 0;
}

void func_800C7364(s32 arg0, s32 arg1, s32* arg2)
{
    if ((func_800C7338(arg0) != 0) && (*arg2 == 0))
    {
        *arg2 = arg1;
    }
}
void func_800C73A4(void) {
    Struct_8011A8A0 *p = D_8011A8A0;
    s32 sp28;

    func_800FF000(0);
    func_800FC9B4(0, 0.0f);
    for (; p != D_8011A8A0 + 5; p++) {
        if ((p->unk4 = _gccubesearch_entrypoint_14(p->unk0, 0)) && p->unk8 != NULL) {
            p->unk8(p);
        }
    }
    sp28 = 0;
    func_800C7364(0x7B, 1, &sp28);
    func_800C7364(0x7C, 2, &sp28);
    func_800C7364(0x7D, 3, &sp28);
    func_800C7364(0x7E, 4, &sp28);
    func_800C7364(0x7F, 5, &sp28);
    if (sp28 == 0) {
        sp28 = 2;
    }
    func_80015178(sp28);
}

void func_800C7494(void) {
    Struct_8011A8A0 *p;

    if (D_8012AAF0) {
        for (p = D_8011A8A0; p != D_8011A8A0 + 5; p++) {
            if (p->unk4 && p->unkC != NULL) {
                p->unkC(p);
            }
        }
    }
}

void func_800C7500(void) {
    Struct_8011A8A0 *p;

    for (p = D_8011A8A0; p != D_8011A8A0 + 5; p++) {
        if (p->unk4 && p->unk10 != NULL) {
            p->unk10(p);
        }
    }
    func_800C4308(0.0f, 1.0f);
}

void func_800C7574(s32 arg0, s32 arg1)
{
    if (arg1 == 2)
    {
        D_8012AAF0 = 1;
        return;
    }
    D_8012AAF0 = 0;
}

s32 func_800C75A0(s32 arg0)
{
    return D_8011A910[arg0];
}

u8 func_800C75B4(void) {
    return D_8012760C.unk0;
}

void func_800C75C0(void)
{
    func_800C77DC(1);
    func_800FC81C();
}

void func_800C75E8(void)
{
    D_8012760C.unk0 = 0;
    D_8012760C.unk1 = 0;
    func_800C77DC(1);
}

void func_800C7618(s32 arg0, s32 arg1) {
    if (arg1 != 0) {
        if (func_800FCCD4(arg0)) {
            if (arg1 == 1) {
                func_800FCDE0(arg0, 0, 1.5f);
            } else {
                func_800FCDE0(arg0, -1, 1.5f);
            }
            func_800FCAE0(arg0, arg1, 1000);
        } else {
            func_800FC660(arg0);
            func_800FC788(arg0, 1);
        }
    } else {
        func_800FCAE0(arg0, arg1, 1000);
        func_800FCA90(arg0);
        func_800FC788(arg0, 0);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA0AA0/func_800C76E8.s")
#else
// NONMATCHING: register allocation only (original keeps &D_8012760C in a1, unk1 in v1)
void func_800C76E8(void) {
    if (D_8012760C.unk1 == 0 && D_8012760C.unk0 != 0 && D_8012760C.unk0 != 1) {
        func_800C7618(func_800C75A0(D_8012760C.unk0), 1);
        func_800FECB8(10);
    }
    D_8012760C.unk1++;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA0AA0/func_800C775C.s")
#else
// NONMATCHING: register allocation only (original keeps &D_8012760C in a2, unk1 in v1; beql a0,a1 operand order)
void func_800C775C(void) {
    if (D_8012760C.unk1 == 1 && D_8012760C.unk0 != 0 && D_8012760C.unk0 != 1) {
        func_800C7618(func_800C75A0(D_8012760C.unk0), -1);
        func_800FEC60(10);
    }
    D_8012760C.unk1--;
    if (D_8012760C.unk1 < 0) {
        D_8012760C.unk1 = 0;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA0AA0/func_800C77DC.s")
#else
// NONMATCHING: original keeps &D_8012760C in v1 and reads unk1 through a separate D_8012760D symbol; second switch value loaded from stack (lbu a0) vs kept in a1; jump table labels
void func_800C77DC(s32 arg0)
{
    u8 var_a1;

    switch (D_8012760C.unk0)
    {
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        func_800C7618(func_800C75A0(D_8012760C.unk0), 0);
        break;
    case 1:
    default:
        if (D_8012760C.unk1 == 0)
        {
            func_800FEC60(0xA);
        }
        break;
    }
    D_8012760C.unk0 = arg0;
    if (D_8012760C.unk1 == 0)
    {
        var_a1 = arg0;
        switch (var_a1)
        {
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            func_800C7618(func_800C75A0(var_a1), -1);
            break;
        case 1:
        default:
            func_800FECB8(0xA);
            break;
        }
    }
}
#endif

void func_800C78CC(u32 arg0)
{
    if (arg0 != 0) {
        func_800C76E8();
        return;
    }
    func_800C775C();
}

void func_800C7900(void) 
{
    s32 sp1C;
    s32 temp_v0;

    if ((D_8012760C.unk1 == 0) && ((s32)D_8012760C.unk0 >= 2) && (func_8001210C(3) != 0))
    {
        temp_v0 = func_800C75A0(D_8012760C.unk0);
        sp1C = temp_v0;
        if (func_800FCCD4(temp_v0) == 0)
        {
            func_800C7618(sp1C, -1);
        }
    }
}
