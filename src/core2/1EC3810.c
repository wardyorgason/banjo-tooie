#include "core2/1EC3810.h"

extern s16 D_80132DC0;
extern u16 D_80132DC2;

extern s32 D_80127EF0;
extern s32 D_80127EF8;
extern s16 D_80132DCA;
extern s16 D_80132DC8;
extern s16 D_80132DCC;
extern u16 D_80132DCE;
extern s32 D_80127EF4;

void func_800E44FC(GraphicsBuffers*);
void func_800BE9B0(void);
void func_800BFD6C(GraphicsBuffers*, s32);
void func_800D2A44(GraphicsBuffers*);
void func_800BC8F8(GraphicsBuffers*);
void func_800BE9E4(GraphicsBuffers*);
void func_800BD594(GraphicsBuffers*);
void func_800EB51C(s32, GraphicsBuffers*);
void func_800F5008(GraphicsBuffers*);
void func_800B525C(GraphicsBuffers*);
s32 func_800BF3E4(void);
void func_800BEA24(GraphicsBuffers*);
void func_800B7BB0(void);
void func_800F50D0(GraphicsBuffers*);
void func_800B52EC(GraphicsBuffers*);
void func_800BC948(GraphicsBuffers*);
void _sufade_entrypoint_1(GraphicsBuffers*);
void func_800A8EF0(GraphicsBuffers*, s32);
void func_800F51CC(void);
void _cothemedll_entrypoint_0(void);
void func_800DBB5C(void);
void func_800BF8BC(s32);
void func_800C0064(s32);
void _gsworldDll_entrypoint_2(s16*, s32, s32, s32);
void func_800EA3A0(void);
void func_80103328(Actor*);
s32 func_800AAEF4(f32*, f32, s32, s32);
void func_800D8B80(s16, s32, f32*, f32*, f32, s32, s32, s32, f32*);
s32 func_800D89C8(s16, s32, f32*, f32*, f32, f32*, s32, f32*, f32*);

typedef struct {
    s32 unk0;
    s32 unk4;
    f32 vec[3];
} Unk80132DD0;

extern Unk80132DD0 D_80132DD0[];

typedef struct {
    f32 vec[3];
    s32 pad0;
    s32 pad1;
} Unk80132DD8;

extern Unk80132DD8 D_80132DD8[];

void func_800E9F20(s32 arg0, s32 arg1)
{
    GraphicsBuffers *buf;

    buf = graphics_getGraphicsBuffer();
    if (D_80132DCC == 0) {
        func_800E44FC(buf);
        return;
    }
    func_800BE9B0();
    func_800BFD6C(buf, arg0);
    func_800E44FC(buf);
    func_800D2A44(buf);
    func_800BC8F8(buf);
    func_800BE9E4(buf);
    func_800BD594(buf);
    func_800EB51C(1, buf);
    func_800EB51C(5, buf);
    func_800F5008(buf);
    func_800EB51C(0, buf);
    func_800B525C(buf);
    if (func_800BF3E4()) {
        func_800BEA24(buf);
    }
    func_800B7BB0();
    func_800F50D0(buf);
    func_800EB51C(2, buf);
    func_800B52EC(buf);
    func_800BC948(buf);
    func_800EB51C(6, buf);
    if (D_80127EF4 != NULL) {
        _sufade_entrypoint_1(buf);
    }
    func_800A8EF0(buf, arg0);
    func_800F51CC();
}

// Get World Section
MapId map_getCurrent(void) 
{
	return D_80132DC2;
}

s8 _gcsectionDll_entrypoint_3(s32, s32);
extern void* D_80132DC4;

s32 func_800EA068(s32 arg0) {
    _gcsectionDll_entrypoint_3(D_80132DC4, arg0);
}

s32 func_800EA090(void) {
    return D_80132DC8;
}

s32 func_800EA09C(void) {
    return D_80132DC0;
}

void func_800EA0A8()
{
    _gsworldDll_entrypoint_1(&D_80132DC0);
}

void func_800EA0CC(s32 arg0, s32 arg1, s32 arg2)
{
    _cothemedll_entrypoint_0();
    func_800DBB5C();
    func_800BF8BC(arg0);
    func_800C0064(arg0);
    _gsworldDll_entrypoint_2(&D_80132DC0, arg0, arg1, arg2);
}

void func_800EA124()
{
    _gsworldDll_entrypoint_4(&D_80132DC0);
}

s32 _gsworldDll_entrypoint_3(s16*, s32);

void func_800EA148(s32 arg0) {
    _gsworldDll_entrypoint_3(&D_80132DC0, arg0);
}

s32 func_800EA170(void)
{
    func_800C718C();
    func_800D8744();
    func_800FA2C0();
    if (func_800A8184() != 4)
    {
        func_800B7E38();
    }
    if (D_80132DCA == 0)
    {
        return 1;
    }
    else
    {
        func_800FFBE4();
        func_800EE718();
        if (D_80127EF8 != 0)
        {
            _idworld_entrypoint_5();
        }
        func_800E97C0();
        func_8010D7EC();
        func_800EE748();
        func_800F84FC();
        func_800BF710();
        func_800B592C();
        func_8008B850();
        func_800E1804();
        func_800A8E9C();
        func_800CF264();
        func_800CE628();
        func_800D2574();
        if (func_800EA09C() == 2)
        {
            func_800A1450();
            func_800DAE9C();
        }
        func_800C57F0();
        if (D_80127EF0 != 0)
        {
            _sulights_entrypoint_9();
        }
        func_800BFCC4(1);
        func_8001B50C();
        func_800D6E54(1);
        func_800ABA9C();
        func_800BFF70();
        func_800B50F0();
        func_800DBC68();
        func_800E8A68();
        func_800D5270();
        func_800C0438();
        func_800FFD10(1);
        func_800C7494();
        func_80100534();
        func_80100C74();
        func_800FFBEC();
        func_800BF7E0();
        func_800C8A08();
        func_800D154C();
    }
    return 1;
}

void func_800EA334(s32 arg0) {
    D_80132DCA = arg0;
}

s32 func_800EA340(void) {
    return D_80132DCA;
}

void func_800EA34C(s32 arg0) {
    D_80132DCC = arg0;
}

s32 func_800EA358(void) {
    return D_80132DCC;
}

u16 func_800EA364(void) {
    return D_80132DCE;
}

void func_800EA370()
{
    func_800EA3A0();
}

void func_800EA390(void) {
}

void func_800EA398(void) {
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC3810/func_800EA3A0.s")

void func_800EA400(s32 arg0, s32 arg1, f32 *arg2, s32 arg3)
{
    ml_vec3f_copy(D_80132DD0[arg0].vec, arg2);
    D_80132DD0[arg0 + 1].unk0 = arg1;
    D_80132DD0[arg0 + 1].unk4 = arg3;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC3810/func_800EA45C.s")
#else
// NONMATCHING: frame 8 bytes small, coords slot and a0/s0 register differ
void func_800EA45C(void)
{
    s32 i;
    Actor *actor;
    s32 unk;
    f32 coords[3];

    for (i = 0; i < 8; i++) {
        actor = (Actor *)D_80132DD0[i + 1].unk0;
        if (actor != NULL) {
            actor = func_80106790((Unk80132ED0 *)actor);
            character_getCoords(i, coords);
            unk = func_80103C94(actor);
            func_800D8B80(actor->pad80, i, actor->position, actor->rotation,
                          actor->scale, 0, D_80132DD0[i + 1].unk4,
                          unk, D_80132DD0[i].vec);
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC3810/func_800EA51C.s")
#else
// NONMATCHING: coords stack slot 4 bytes off, a0 vs s0 register differ
void func_800EA51C(void)
{
    f32 coords[3];
    s32 i;
    Actor *actor;
    s32 unk;

    for (i = 0; i < 8; i++) {
        actor = (Actor *)D_80132DD0[i + 1].unk0;
        if (actor != NULL) {
            actor = func_80106790((Unk80132ED0 *)actor);
            character_getCoords(i, coords);
            unk = func_80103C94(actor);
            if (func_800D89C8(actor->pad80, i, actor->position,
                              actor->rotation, actor->scale, NULL, unk,
                              coords, coords)) {
                coords[1] -= 10.0f;
                func_800F8418(i, coords);
            }
            D_80132DD0[i + 1].unk0 = 0;
        }
    }
}
#endif

void func_800EA600(s32 arg0, s32 arg1) {
    D_80132DD0[0].unk0 = arg0;
    D_80132DD0[0].unk4 = arg1;
}

void func_800EA614(void) {
    D_80132DD0[0].unk0 = 0;
    D_80132DD0[0].unk4 = 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC3810/func_800EA628.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC3810/func_800EAA2C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC3810/func_800EADFC.s")

int func_800EB15C(Unk80132ED0* arg0)
{
	if (arg0->unk18_0)
	{
		return 0;
	}
	if (!arg0->unk24_22)
	{
		return 1;
	}
	if (!func_800D3948())
	{
		if (!func_800F6774(character_getActiveIndex()))
		{
			if ((arg0->unk18_16) && (func_80102F74(func_80106790(arg0), 0x88000000)))
			{
				return 1;
			}
			return 0;
		}
	}
	return 1;
}

void func_800EB210(Unk80132ED0* arg0, Unk80132ED0* arg1, s32 arg2)
{
	CallbackTable* temp_v0;

	if (func_800EB15C(arg0) != 0)
	{
		temp_v0 = func_800EC3C4(arg0);
		if (arg0) {}
		switch (arg2)
		{
		case 0:
			if (temp_v0->unk0 != 0)
			{
				temp_v0->unk0(arg0, arg1);
				return;
			}
			break;
		case 1:
			if (temp_v0->unk4 != 0)
			{
				temp_v0->unk4(arg0, arg1);
				return;
			}
			break;
		case 2:
			if (temp_v0->unk8 != 0)
			{
				temp_v0->unk8(arg0, arg1);
			}
			break;
		}
	}
}

typedef struct {
    void (*unk0)(Unk80132ED0*, Unk80132ED0*);
    void (*unk4)(Unk80132ED0*, Unk80132ED0*);
    void (*unk8)(Unk80132ED0*, Unk80132ED0*);
    void (*unkC)(Unk80132ED0*, s32, s32);
} HittableTable;

void func_800EB2DC(Unk80132ED0 *arg0, s32 arg1, s32 arg2)
{
    HittableTable *cb;

    if (func_800EB15C(arg0) != 0) {
        if (arg0->unk28_9) {
            cb = (HittableTable *)func_800EC3C4(arg0);
            if (arg0 != NULL) {
                if (cb->unkC != NULL) {
                    cb->unkC(arg0, arg1, arg2);
                }
            }
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC3810/func_800EB350.s")
#else
// NONMATCHING: instruction order, float reg and .rodata vs R_ label differ
s32 func_800EB350(Actor *arg0, s32 arg1, s32 arg2)
{
    f32 *pos;
    f32 scale;

    func_80103328(arg0);
    pos = arg0->position;
    scale = (f32)*(u16 *)((u8 *)arg0 + 0x6A) * arg0->scale * 1.1f;
    return func_800AAEF4(pos, scale, arg1, arg2) == 0;
}
#endif
