#include "core2/1E80A70.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    f32 unk8;
    f32 unkC;
    s16 mapValue;
    u8 unk12;
    s8 entranceIndex;
    u8 unk14;
    u8 unk15;
    u8 unk16;
    u8 unk17;
    s8 unk18;
    s8 unk19;
    u8 unk1A;
    u8 unk1B;
    u8 unk1C;
} D_80127630_unk;

typedef struct {
    s16 unk10;
    s8 unk12;
    s8 unk13;
    s8 unk14;
    s8 unk15;
    s8 unk16;
    s8 unk17;
    u8 unk18;
} D_80127630_local;
void func_800FE8EC(void);
void func_800C9610(void);
void func_800A7A18(s32, s32);
void func_800A7A6C(s32, s32);
extern s32 D_8011A3F0;
extern s32 D_8011A3F4;
extern f32 D_801255F8;
extern D_80127630_unk D_80127630;

extern GraphicsBuffers D_80127658;
extern s32 D_80127674;
extern void* D_801276BC;
typedef struct
{
    s32 unk0;
    f32* unk4;
    f32 unk8;
} unk_D_80127688;
extern unk_D_80127688 D_80127688[];

void func_800D58CC(void);
void func_8001A570(void);
void func_8001B840(void);
void func_8001B518(s32);
void func_800DF874(void);
void _cosectionstor_entrypoint_2(void);
void func_800C9484(void);
void func_800B5E3C(void);
void func_800D58AC(void);
void func_800E4C7C(void);
void func_800CA174(void);
void func_800FCD5C(void);
void func_800A9D00(void);
void func_800B4380(void);
void func_8008BA5C(void);
void func_800DA1E0(void);
void func_800E96E0(void);
void func_801101C0(void);
void func_800A8D70(s32, s32);
void func_80081724(void);
void func_800EA0CC(s32, s32, s32);
void _gcsectionDll_entrypoint_0(s32, s32);
void _gcsectionDll_entrypoint_1(s32);
void _gclevel_entrypoint_0(s32, s32);
void _gclevel_entrypoint_1(void);
void _gcgame_entrypoint_0(s32);
void _gcgame_entrypoint_1(void);
void func_8001A4B8(void**);
void func_80015410(void);
s32 func_8001BD50(f32);
void func_8001A270(s32, s32);
void func_80015878(void);
void func_800E4628(void);
void func_800E82EC(void);
void func_800A73F4(s32, s32);
extern u8 D_8012762C;
extern s16 D_80127634;
extern f32 D_801255F4;
extern s32 D_80127650;
void _glintrosyncDll_entrypoint_0(s16);
void _glintrosyncDll_entrypoint_1(void);
void _cosectionstor_entrypoint_3(s32);
void func_8001A2B0(void);
void func_800A5CF0(s32);
void func_800A5C94(void);
void func_80015768(void);
void func_800A7380(s32);

GraphicsBuffers* graphics_getGraphicsBuffer()
{
    return &D_80127658;
}

void func_800E3BFC(f32, f32, f32);
void func_800E3C58(f32, f32, f32);
void func_800E3900(f32);
void func_800E3CE8(void);
extern f32 D_801255F0;

void func_800A718C(void)
{
    func_800E3BFC(0.0f, 0.0f, 0.0f);
    func_800E3C58(-30.0f, 30.0f, 0.0f);
    func_800E3900(D_801255F0);
    func_800E3CE8();
}

void func_800A71E0(void)
{
    s32 i;

    func_800D58CC();
    func_8001A570();
    func_8001B840();
    for (i = 0; i < 15; i++) {
        func_8001B518(1);
        func_800DF874();
        _cosectionstor_entrypoint_2();
        func_800C9484();
        func_800B5E3C();
        func_800D58AC();
        func_800E4C7C();
        func_800CA174();
        func_800FCD5C();
        func_800A9D00();
        func_800C9484();
        func_800B4380();
        func_8008BA5C();
        func_800DA1E0();
        inventory_defrag();
    }
}

void func_800A72A4(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    s32 sp1C;
    s32 sp18;

    sp1C = D_8012762C;
    sp18 = _gcsectionDll_entrypoint_4(arg0);
    func_800E96E0();
    _gcsectionDll_entrypoint_1(1);
    if (arg3 != 0 || arg2 != 0 || sp18 != sp1C) {
        _gclevel_entrypoint_1();
        if (arg3 != 0) {
            _gcgame_entrypoint_1();
            _gcgame_entrypoint_0(1);
        }
        _gclevel_entrypoint_0(arg0, arg1);
    }
    _gcsectionDll_entrypoint_0(arg0, arg1);
    func_801101C0();
    func_800A8D70(arg0, arg1);
    func_80081724();
    func_800EA0CC(arg0, arg1, 0);
    func_800A718C();
}

void func_800EA0A8(s32);
void func_800A8F68(void);
void func_800C2AB8(void);
void func_800FB968(void);
void func_8001A2B0(void);
void func_800D6C64(void);
void func_800D58CC(void);
void func_8008B768(void);
void func_80081724(void);
void func_800A71E0(void);

void func_800A7380(s32 arg0)
{
    func_800EA0A8(arg0);
    func_800A8F68();
    func_800C2AB8();
    func_800FB968();
    func_8001A2B0();
    func_800D6C64();
    func_800D58CC();
    func_8008B768();
    func_80081724();
    if (arg0 != 0) {
        func_800A71E0();
    }
}

typedef struct {
    Gfx *gfx;
    Mtx *unk4;
    void *unk8;
} GB_80127658;

extern void func_800A8670(void);
extern void func_800A8BA8(Gfx **, s32);
extern s32 func_800A8BD4(s32, s32, s32);
extern void func_800A8CCC(s32, s32);
extern void func_800A9378(void);
extern void func_800A9AA4(void *);
extern void func_800C0130(void *);
extern void func_800C0984(void *);
extern void func_800C9358(void *, s32);
extern void func_800C940C(void *, s32);
extern void func_800E7EF4(void *);
extern s32 func_800EA358(void);
extern void func_800F5184(void);
extern void func_800F51A8(void);
extern void func_800D36A8(void);
extern void func_800FA508(void *);
extern void osWritebackDCache(void *, s32);
extern s16 D_80127632;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E80A70/func_800A73F4.s")
#else
// NONMATCHING: frame 48 vs 40 (extra stack word), base pointer re-materialised (lui) for the two final loads
void func_800A73F4(s32 arg0, s32 arg1)
{
    GB_80127658 *p;
    Mtx *sp24;
    void *sp20;

    p = (GB_80127658 *)&D_80127658;
    sp24 = p->unk4;
    sp20 = p->unk8;
    func_800A8670();
    func_800A9378();
    func_800F5184();
    func_800A8BA8(&p->gfx, arg1);
    if (func_800A8BD4((s32)p, -1, arg1) != 0) {
        do {
            func_800E9F20(func_800A89F8(), arg1);
        } while (func_800A8BD4((s32)p, -1, arg1) != 0);
    }
    func_800A8CCC((s32)p, arg1);
    if (D_80127632 == 5) {
        func_800A9AA4(p);
    }
    if (func_800EA358() != 0) {
        func_800EB51C(3, (GraphicsBuffers *)p);
    }
    func_800C0984(p);
    func_800C9358(p, arg1);
    func_800C0130(p);
    if (func_800EA358() != 0) {
        func_800EB51C(4, (GraphicsBuffers *)p);
    }
    func_800FA508(p);
    func_800B7448((GraphicsBuffers *)p);
    func_800C940C(p, arg1);
    func_800E7EF4(p);
    osWritebackDCache(sp24, (((s32)p->unk4 - (s32)sp24) >> 6) << 6);
    osWritebackDCache(sp20, (((s32)p->unk8 - (s32)sp20) >> 4) << 4);
    func_800F51A8();
    func_800D36A8();
    func_800FFC90();
    func_800A89BC(0);
}
#endif

void func_800A7584(s32 arg0, s32 arg1)
{
    D_80127630.unk1A = arg0 + 1;
    D_80127630.unk1B = arg1;
}

extern s16 D_80127632;
extern u8 D_80127647;
extern f32 D_8012763C;
void func_800C9B84(void);
void func_800C0920(void);
void func_800A9AF8(void);
void func_800EA148(s32);
void func_800C08F8(void);
void func_800A9998(void);
void func_800C9598(void);

void func_800A759C(s32 arg0, s32 arg1)
{
    s32 prev;

    prev = D_80127632;
    if ((D_80127632 == 3 && arg0 != 4) || (D_80127632 == 4 && arg0 != 3)) {
        func_800C9B84();
    }
    if (D_80127632 == 4 && arg0 != 4) {
        func_800C0920();
    }
    if (D_80127632 == 5) {
        func_800A9AF8();
    }
    D_80127632 = arg0;
    switch (D_80127632) {
    case 2:
        func_800EA148(3);
        break;
    case 5:
        func_800A9998();
    case 3:
        if (prev != 4) {
            func_800EA148(2);
        }
        if (arg1 != 0 && D_80127647 == 0) {
            func_800C9598();
        }
        D_8012763C = 0.0f;
        break;
    case 4:
        func_800EA334(0);
        func_8001608C();
        func_800C08F8();
        break;
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    f32 unk8;
    f32 unkC;
    s16 unk10;
    u8 unk12;
    u8 unk13;
    u8 unk14;
    u8 unk15;
    u8 unk16;
    u8 unk17;
    u8 unk18;
    u8 unk19;
    u8 unk1A;
    u8 unk1B;
    u8 unk1C;
} D_80127630_flat;

#define F76F4 ((D_80127630_flat *)&D_80127630)

void func_800A76F4(s32 arg0)
{
    s32 b16;
    s32 b15;
    s32 b14;
    s32 s10;
    s32 b13;
    s32 s0;

    func_800FB968();
    _glintrosyncDll_entrypoint_0(F76F4->unk10);
    func_8001A2B0();
    b16 = F76F4->unk16;
    b15 = F76F4->unk15;
    b14 = F76F4->unk14;
    s10 = F76F4->unk10;
    b13 = F76F4->unk13;
    s0 = F76F4->unk0;
    F76F4->unk16 = 0;
    F76F4->unk15 = 0;
    F76F4->unk14 = 0;
    F76F4->unk10 = 0;
    F76F4->unk13 = 0;
    func_800A759C(2, 0);
    F76F4->unk1C = arg0;
    func_800A5CF0(0);
    if ((func_800DA9E4(0x647, 0) == 0) ||
        (_gcsectionDll_entrypoint_4(F76F4->unk10) == D_8012762C)) {
        if (flag_getValue(0x650) == 0) {
            _cosectionstor_entrypoint_3(map_getCurrent());
        }
    }
    func_800A7380(1);
    func_800A72A4(s10, b13, b15, b16);
    func_800A5CF0(1);
    func_800A5C94();
    func_80081724();
    _glintrosyncDll_entrypoint_1();
    F76F4->unk0 = s0;
    F76F4->unk1C = 2;
    func_800A759C(arg0, b14);
    func_80015768();
}

void func_800A7840(s32 arg0)
{
    void* sp1C;
    void* sp18;

    func_8001A4B8((void**)&D_80127658);
    if (D_80127634 != 0) {
        func_8001A4B8((void**)&D_80127658);
    }
    sp1C = D_80127658.gfx;
    func_800A73F4(func_80014F58(), arg0);
    if (D_80127634 == 0) {
        sp18 = D_80127658.gfx;
        func_80015410();
        if (D_80127650 == 0) {
            if (func_8001BD50(D_801255F4) != 0) {
                func_800A7FD4();
            }
        }
        func_800E82EC();
        func_8001A270(sp1C, sp18);
    }
    func_80015878();
    func_800E4628();
    D_80127634 = 0;
    D_80127650 = 0;
}

void func_800A791C(s32 arg0, s32 arg1, s32 arg2)
{
    func_800A79D4(arg0, arg1);
    func_800A7A90(arg2);
    func_800A7B18(1U);
}

void func_800A794C(s32 arg0, s32 arg1, s32 arg2)
{
    func_800FE8EC();
    func_800A7A18(arg0, arg1);
    func_800A7A90(arg2);
    func_800A7B18(1);
}

void func_800A7990(s32 arg0, s32 arg1, s32 arg2)
{
    func_800FE8EC();
    func_800A7A6C(arg0, arg1);
    func_800A7A90(arg2);
    func_800A7B18(1);
}

void func_800A79D4(s32 arg0, s32 arg1)
{
    func_800FE4E4();
    ((D_80127630_local *)((u8 *)&D_80127630 + 0x10))->unk16 = 1;
    ((D_80127630_local *)((u8 *)&D_80127630 + 0x10))->unk15 = 0;
    ((D_80127630_local *)((u8 *)&D_80127630 + 0x10))->unk10 = arg0;
    ((D_80127630_local *)((u8 *)&D_80127630 + 0x10))->unk13 = arg1;
}

void func_800A7A18(s32 arg0, s32 arg1)
{
    func_800FE8EC();
    ((D_80127630_local *)((u8 *)&D_80127630 + 0x10))->unk16 = 0;
    ((D_80127630_local *)((u8 *)&D_80127630 + 0x10))->unk15 = 1;
    ((D_80127630_local *)((u8 *)&D_80127630 + 0x10))->unk10 = arg0;
    ((D_80127630_local *)((u8 *)&D_80127630 + 0x10))->unk13 = arg1;
}

void func_800A7A5C(void) 
{
    D_80127630.unk18 = 1;
}
void func_800A7A6C(s32 arg0, s32 arg1)
{
    ((D_80127630_local *)((u8 *)&D_80127630 + 0x10))->unk16 = 0;
    ((D_80127630_local *)((u8 *)&D_80127630 + 0x10))->unk15 = ((D_80127630_local *)((u8 *)&D_80127630 + 0x10))->unk18;
    ((D_80127630_local *)((u8 *)&D_80127630 + 0x10))->unk10 = arg0;
    ((D_80127630_local *)((u8 *)&D_80127630 + 0x10))->unk13 = arg1;
    ((D_80127630_local *)((u8 *)&D_80127630 + 0x10))->unk18 = 0;
}

void func_800A7A90(s32 arg0)
{
    ((D_80127630_local *)((u8 *)&D_80127630 + 0x10))->unk14 = arg0;
    ((D_80127630_local *)((u8 *)&D_80127630 + 0x10))->unk17 = 0;
    if (arg0 != 0)
    {
        if (func_800C9510() == 0)
        {
            func_800C9610();
        }
    }
}

void func_800A7AD4(s32 arg0, s32 arg1)
{
    ((D_80127630_local *)((u8 *)&D_80127630 + 0x10))->unk14 = arg0;
    ((D_80127630_local *)((u8 *)&D_80127630 + 0x10))->unk17 = arg1;
    if (arg0 != 0)
    {
        if (func_800C9510() == 0)
        {
            func_800C964C(arg1);
        }
    }
}

//Set Warp Bit To On
void func_800A7B18(u32 warpVal)
{
    D_80127630.unk12 = warpVal;
}

void func_80013430(void);
void func_800B5DF4(void);
void func_800CA060(void);
void func_800DF35C(void);
void _gcsectionDll_entrypoint_1(s32);
void _gclevel_entrypoint_1(void);
void _gcgame_entrypoint_1(void);
void func_8008B64C(void);
void func_800FB908(void);
void func_800C2A90(void);
void func_800A8710(void);
void func_800E4290(void);
void _glcutDll_entrypoint_2(void);

void func_800A7B24(void)
{
    func_800A759C(2, 0);
    func_80013430();
    func_800B5DF4();
    func_800CA060();
    func_800DF35C();
    func_800A7380(0);
    _gcsectionDll_entrypoint_1(0);
    _gclevel_entrypoint_1();
    _gcgame_entrypoint_1();
    func_8008B64C();
    func_800FB908();
    func_800C2A90();
    func_800A8710();
    func_800E4290();
    _glcutDll_entrypoint_2();
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E80A70/func_800A7BB8.s")
#else
// NONMATCHING: only the order of the first two stores differs (original sb unk12 before sh mapValue)
void func_800DA238(void);
void func_800DA268(void);
void _glglobaldata_entrypoint_0(void);
void _glglobalsettings_entrypoint_1(void);
void _glgamedata_entrypoint_0(void);
void func_800D3970(void);
void func_800E4278(void);
void func_800A861C(void);
void func_800C2A08(void);
void func_800FB808(void);
void _glcutDll_entrypoint_3(void);
void func_800CA098(void);
void func_800D34A0(void);
void func_800B5DD4(void);
void func_800133A0(void);
void func_800DF38C(void);
void func_8008B610(void);
void func_8001A290(void);
void func_800D8F84(void);
void _gsattract_entrypoint_4(void);
void func_800D8FA0(s32);

void func_800A7BB8(s32 arg0)
{
    func_800A5CF0(1);
    D_80127630.mapValue = D_80127630.unk14 = D_80127630.unk17 = D_80127630.unk15 = D_80127630.unk16 = D_80127630.unk12 = 0;
    D_80127630.entranceIndex = 0;
    D_80127630.unk1A = 0;
    D_80127630.unk1B = 0;
    D_80127630.unk4 = 0;
    func_800A8240();
    func_800DA238();
    func_800DA268();
    _glglobaldata_entrypoint_0();
    _glglobalsettings_entrypoint_1();
    _glgamedata_entrypoint_0();
    func_800D3970();
    func_800E4278();
    func_800A861C();
    func_800C2A08();
    func_800FB808();
    _glcutDll_entrypoint_3();
    func_800CA098();
    func_800D34A0();
    func_800B5DD4();
    func_800133A0();
    func_800DF38C();
    func_8008B610();
    rand_setInitSeed();
    func_8001A290();
    func_800D8F84();
    _gsattract_entrypoint_4();
    func_800EBB5C();
    _gcgame_entrypoint_0(0);
    D_80127630.unk2 = 2;
    D_80127630.unk8 = 0.0f;
    func_800D8FA0(0);
    _gclevel_entrypoint_0(arg0, 0);
    _gcsectionDll_entrypoint_0(arg0, 0);
    func_800A71E0();
    func_800A72A4(arg0, 0, 0, 0);
    D_80127630.unk0 = 0;
    func_800A759C(3, 1);
}
#endif

void func_800D8FA0(s32);
s32 func_80014F4C(void);
extern f32 D_80127638;

void func_800A7D30(void)
{
    if (D_80127638 == 0.0f)
    {
        func_800D8FA0(0);
    }
    else
    {
        func_800D8FA0(func_80014F4C());
    }
}

s32 func_800A7D84(void)
{
    s32 sp1C;
    s32 temp_v0;

    D_80127630.unk8 += time_getDelta();


    if (func_800C9510() == 0)
    {

        temp_v0 = D_80127630.unk12;
        D_80127630.unk12 = 0U;
        if (temp_v0 != 0)
        {
            switch (temp_v0)
            {
            case 1:
                func_800A76F4(3);
                return 0;
            case 2:
                func_800A76F4(D_80127630.unk2);
                return 0;
            case 3:
                func_800A9924(D_80127630.mapValue, D_80127630.entranceIndex);
                func_800A76F4(5);
                return 0;
            }
        }
        temp_v0 = D_80127630.unk1A;
    }

    if (D_80127630.unk1A != 0)
    {
        func_800A759C(D_80127630.unk1A - 1, D_80127630.unk1B);
        D_80127630.unk1A = 0U;
    }
    sp1C = func_800EA170();

    if ((D_8011A3F4 != 0) && (D_8011A3F0 == 0))
    {
        func_800A8278();
    }
    func_800C7900();
    func_800C427C();
    func_800FB968();
    switch (D_80127630.unk2)
    {
        case 5:
            func_800A9A14();
            break;
        case 3:
            D_80127630.unkC += time_getDelta();
            if ((D_801255F8 < D_80127630.unkC) && (func_800C0A34() != 0))
            {
                func_800A759C(4, 0U);
            }
            else if (sp1C == 0)
            {
                func_800A759C(3, 1U);
            }
            break;
        case 4:
            if (func_800C0948() != 0)
            {
                func_800EA334(1);
                func_800EA34C(1);
                func_800A759C(3, 0U);
                func_800FFC14();
                func_800F8850();
            }
    }
    if (func_800A819C() != 0)
    {
        func_800CA0A8();
    }
    func_800C92A8();
    return 1;

}

void func_800A7FB4(s32 arg0, s32 arg1)
{
    func_800A7584(arg0,arg1);
}


extern s32 D_80127650;

void func_8001B84C(void);
void func_8001B840(void);
void defragment_overlays(void);
void func_8001B518(s32);
void func_801015C8(void);
void func_80017840(void);
void func_800D8674(void);
void func_8008BA5C(void);
void func_800B5A6C(void);
void func_800A5654(void);
void func_800DF874(void);
void func_800A95C4(void);
void func_800F86D8(void);
void func_800F91EC(void);
void func_800B562C(void);
void func_800BF58C(void);
void func_800BD600(void);
void func_800CCFEC(void);
void func_800A5D6C(void);
void func_800B5E3C(void);
void func_800DA1E0(void);
void func_8010E030(void);
void func_800C075C(void);
void func_800C08C0(void);
void func_801005B8(void);
void func_800D6D68(void);
void func_80100E54(void);
void func_800BFFF4(void);
void func_800C9074(void);
void func_800DBB64(void);
void func_800E8B3C(void);
void func_800A86D8(void);
void func_800EE670(void);
void func_800ABA20(void);
void func_800FA608(void);
void func_800E8A20(void);
void func_800A9D00(void);
void func_800C9484(void);
void func_800B4380(void);
void func_800EB7A8(void);
void func_800D88C0(void);
void func_800FFE08(void);
void func_8001B858(void);

// do_tidy
void func_800A7FD4(void) {
    D_80127650 = 1;
    func_8001B84C();
    func_8001B840();
    defragment_overlays();
    func_8001B518(0);
    func_801015C8();
    func_80017840();
    func_800D8674();
    func_8008BA5C();
    func_800B5A6C();
    func_800A5654();
    func_800DF874();
    func_800A95C4();
    func_800F86D8();
    func_800F91EC();
    func_800B562C();
    func_800BF58C();
    func_800BD600();
    func_800CCFEC();
    func_800A5D6C();
    func_800B5E3C();
    func_800DA1E0();
    inventory_defrag();
    func_8010E030();
    func_800C075C();
    if (D_80127630.unk2 == 4) {
        func_800C08C0();
    }
    func_801005B8();
    func_800D6D68();
    func_80100E54();
    func_800BFFF4();
    func_800C9074();
    func_800DBB64();
    func_800E8B3C();
    func_800A86D8();
    func_800EE670();
    func_800ABA20();
    func_800FA608();
    func_800E8A20();
    func_800A9D00();
    func_800C9484();
    func_800B4380();
    func_800EB7A8();
    func_800D88C0();
    func_800FFE08();
    func_8001B858();
}

void func_800A8168(void) {
    D_80127630.unk4 = 1;
}

s16 func_800A8178(void) {
    return D_80127630.unk4;
}

s16 func_800A8184(void) {
    return D_80127630.unk2;
}

u8 func_800A8190(void) {
    return D_80127630.unk1C;
}

int func_800A819C(void) {
    return D_80127630.unk2 == 3 || D_80127630.unk2 == 5;
}

int func_800A81C4(void) {
    s32 a, b;
    if (D_80127630.mapValue == 0) {
        return 0;
    }
    a = _gcsectionDll_entrypoint_4(D_80127630.mapValue);
    b = _gcsectionDll_entrypoint_4(map_getCurrent());
    return b != a && D_80127630.unk6 == 0;
}

void func_800A8230(void) {
    D_80127630.unk6 = 1;
}

void func_800A8240(void) {
    D_80127630.unk6 = 0;
}

s16 func_800A824C(void) {
    return D_80127630.unk6;
}

f32 func_800A8258(void) {
    return D_80127630.unk8;
}

int func_800A8264(void) {
    return D_80127630.unk12 != 0;
}

extern s32 D_8011A3F8[];
extern s32 D_8011A418;
void func_80015E80(s32, s32*);
void func_80015F28(s32, s32*);
void func_80015FFC(s32, s32*);
s32 func_80015F84(s32);

void func_800A8278(void)
{
    s32 idx;
    s32 i;
    s32 buf[14];

    D_8011A3F4--;
    func_80015E80(0, buf);
    func_80015F28(0, &buf[6]);
    func_80015FFC(0, &buf[9]);
    buf[13] = func_80015F84(0);
    idx = D_8011A3F8[D_8011A418];
    if (buf[idx] == 1) {
        D_8011A418++;
    }
    for (i = 0; i < 14; i++) {
        if (i != idx && buf[i] == 1) {
            D_8011A418 = 0;
            break;
        }
    }
    if (D_8011A3F8[D_8011A418] == -1) {
        D_8011A3F0 = 1;
    }
}

extern s32 D_80127670;

s32 func_800A8380(s32 arg0)
{
    s32 var_v1;

    if ((&D_80127670)[2] == 0)
    {
        var_v1 = 1;
    }
    else
    {
        var_v1 = 7;
    }
    switch ((&D_80127670)[0])
    {
    case 2:
        return var_v1 + arg0;
    case 3:
        if (var_v1 == 1)
        {
            return (arg0 != 0) ? arg0 + 4 : var_v1;
        }
        return (arg0 != 0) ? (arg0 << 1) + 2 : var_v1;
    case 4:
        return arg0 + 3;
    }
    return 0;
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} unk_D_8011A420;
extern unk_D_8011A420 D_8011A420[];
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u32 unkC;
    u32 unk10;
} D_80127670_s;

void func_800A8424(s32 arg0, s32* arg1, s32* arg2, s32* arg3, s32* arg4)
{
    unk_D_8011A420* tbl = &D_8011A420[arg0];

    *arg1 = tbl->unk0 * ((D_80127670_s*)&D_80127670)->unkC;
    if (tbl->unk0 == 1)
    {
        *arg1 += 1;
    }
    *arg2 = tbl->unk2 * ((D_80127670_s*)&D_80127670)->unk10;
    if (tbl->unk2 != 0)
    {
        *arg2 += 1;
    }
    *arg3 = tbl->unk4 * ((D_80127670_s*)&D_80127670)->unkC;
    if (tbl->unk4 == 1)
    {
        *arg3 -= 1;
    }
    *arg4 = tbl->unk6 * ((D_80127670_s*)&D_80127670)->unk10;
    if (tbl->unk6 == 1)
    {
        *arg4 -= 1;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E80A70/func_800A84EC.s")
#else
// NONMATCHING: frame 8 bytes too big, stack slots off by 8, tail scheduled differently (beqzl vs beqz)
void func_800158E4(s32);
s32 func_8001592C(s32, s32, s32, s32);
void func_80015CE8(s32, s32);
void func_800C54CC(s32, f32, f32);

void func_800A84EC(s32 arg0, s32 arg1)
{
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    s32 *v1;
    s32 temp;

    v1 = &D_80127688[arg0].unk0;
    if (*v1 != 0) {
        func_800158E4(*v1);
    }
    func_800A8424(arg1, &x, &y, &w, &h);
    *v1 = func_8001592C(x, y, w, h);
    temp = (s32)D_80127688[arg0].unk4;
    D_80127688[arg0].unk8 = 40.0f;
    if (temp != 0) {
        func_80015CE8(*v1, temp);
    }
    func_800C54CC(arg0, 40.0f, 1.0f);
}
#endif

void func_800A84EC(s32, s32);

void func_800A85A8(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (D_80127688[i].unk0 != 0) {
            func_800A84EC(i, func_800A8380(i));
        }
    }
    func_800A84EC(4, 0);
}

void func_800A84EC(s32, s32);
void func_800C5464(void);
void func_800C54F0(s32);
extern s32 D_80127678;

void func_800A861C(void)
{
    D_80127678 = 0;
    D_80127688[4].unk4 = (f32*)func_800CA334();
    func_800E42B4(D_80127688[4].unk4);
    func_800A84EC(4, 0);
    func_800C5464();
    func_800A89BC(4);
}

void func_800A8670(void)
{
    s32 i;

    for (i = 0; i < 5; i++)
    {
        if ((D_80127688[i].unk0 != 0) && (D_80127688[i].unk4 != 0))
        {
            func_800C54F0(i);
        }
    }
}

void func_800A86D8(void)
{
    if (D_801276BC != 0)
    {
        D_801276BC = func_800CA384(D_801276BC);
    }
}


void func_800158E4(s32);

void func_800A8710(void)
{
    s32 i;

    func_800CA364(D_80127688[4].unk4);
    D_80127688[4].unk4 = 0;
    for (i = 0; i < 5; i++)
    {
        if (D_80127688[i].unk0 != 0)
        {
            func_800158E4(D_80127688[i].unk0);
            D_80127688[i].unk0 = 0;
        }
    }
}

s32 func_800A877C(s32 arg0)
{
    if (D_80127688[arg0].unk0 != 0) {
        return 1;
    }
    if (arg0 >= D_80127670) {
        D_80127670 = arg0 + 1;
        func_800A85A8();
    }
    func_800A84EC(arg0, func_800A8380(arg0));
    return 1;
}

extern s32 D_80127670;
void func_800158E4(s32);
void func_800A85A8();

s32 func_800A87FC(s32 arg0)
{
    s32 i;

    if (D_80127688[arg0].unk0 == 0) {
        return 0;
    }
    func_800158E4(D_80127688[arg0].unk0);
    D_80127688[arg0].unk0 = 0;
    D_80127688[arg0].unk4 = NULL;
    if (D_80127670 == arg0 + 1) {
        D_80127670 = 0;
        for (i = 0; i < 4; i++) {
            if (D_80127688[arg0].unk0 != 0) {
                D_80127670++;
            }
        }
        func_800A85A8();
    }
    if (D_80127670 == 0) {
        func_800E42B4(D_801276BC);
    }
    return 1;
}

s32 func_800A88C4(s32 arg0, f32 *arg1)
{
    s32 temp;

    if (D_80127688[arg0].unk0 == 0) {
        return 0;
    }
    temp = (s32)D_80127688[arg0].unk4;
    D_80127688[arg0].unk4 = arg1;
    func_80015CE8(D_80127688[arg0].unk0, (s32)arg1);
    if (arg0 == D_80127674) {
        func_800E42B4(D_80127688[arg0].unk4);
    }
    return temp;
}

f32* func_800A8948(s32 arg0)
{
    s32 temp_v0;

    if (D_80127688[arg0].unk0 == 0)
    {
        return 0;
    }
    temp_v0 = D_80127688[arg0].unk4;
    D_80127688[arg0].unk4 = 0;
    return temp_v0;
}

f32* func_800A8984(s32 arg0)
{
    return D_80127688[arg0].unk4;
}

s32 func_800A89A0(s32 arg0) 
{
    return D_80127688[arg0].unk0;
}

void func_800A89BC(s32 arg0)
{
    D_80127674 = arg0;
    func_800E42B4(D_80127688[arg0].unk4);
}

s32 func_800A89F8()
{
    return D_80127674;
}

void func_800A8A04(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    func_80015CC0(D_80127688[arg0].unk0, arg1, arg2, arg3, arg4);
}

s32 func_800A8380(s32);
void func_800A8424(s32, s32*, s32*, s32*, s32*);

void func_800A8A44(s32 arg0, s32* arg1, s32* arg2, s32* arg3, s32* arg4)
{
    func_800A8424(func_800A8380(arg0), arg1, arg2, arg3, arg4);
}

void func_800CA558(f32*, f32);

void func_800A8A88(s32 arg0, f32 arg1)
{
    f32* p = D_80127688[arg0].unk4;

    D_80127688[arg0].unk8 = arg1;
    if (p != 0)
    {
        func_800CA558(p, arg1);
    }
}

f32 func_800A8AD4(s32 arg0) 
{
    return D_80127688[arg0].unk8;
}

void func_800A8AF0(s32 arg0)
{
    func_80015D14(D_80127688[arg0].unk0);
}

void func_800A8B24(s32 arg0, s32 arg1)
{
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    s32 *unk0;

    unk0 = D_80127688[D_80127674].unk0;
    func_80015CC0((s32)unk0, (s32)&x, (s32)&y, (s32)&w, (s32)&h);
    func_800E7FB0(x, y, w, h);
    func_800E7EC0((Gfx **)arg0);
    func_800157EC(unk0, (Gfx **)arg0);
}

void func_800A8BA8(Gfx** arg0, s32 arg1)
{
    D_80127674 = -1;
    func_800E7E70(arg0);
}

#define P8BD4 ((D_80127670_s *)&D_80127670)

void func_800C5668(s32, s32);

s32 func_800A8BD4(s32 arg0, s32 arg1, s32 arg2)
{
    if (arg1 >= 0) {
        P8BD4->unk4 = arg1 - 1;
    }
    if (P8BD4->unk4 >= 0 && D_80127688[P8BD4->unk4].unk4 != NULL) {
        func_800C5668(P8BD4->unk4, arg0);
    }
    for (P8BD4->unk4++; P8BD4->unk4 < 4; P8BD4->unk4++) {
        if (D_80127688[P8BD4->unk4].unk0 != 0) {
            break;
        }
    }
    if (P8BD4->unk4 >= 4) {
        return 0;
    }
    func_800A89BC(P8BD4->unk4);
    func_800A8B24(arg0, arg2);
    return 1;
}

void func_800A8CCC(s32 arg0, s32 arg1)
{
    func_800A89BC(4);
    func_800A8B24(arg0, arg1);
}

void func_800A8D00(s32 arg0, s32 arg1)
{
    if ((arg0 != ((D_80127670_s *)&D_80127670)->unkC * 2) || (arg1 != ((D_80127670_s *)&D_80127670)->unk10 * 2)) {
        ((D_80127670_s *)&D_80127670)->unkC = arg0 / 2;
        ((D_80127670_s *)&D_80127670)->unk10 = arg1 / 2;
        func_800A85A8();
    }
}
