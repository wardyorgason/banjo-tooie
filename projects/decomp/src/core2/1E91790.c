#include "core2/1E91790.h"


extern s8 D_8011A630;
extern s8 D_8011A668;
extern s8 D_8011A690;
extern s8 D_8011A6B0;
extern s8 D_80127148;
extern s8 D_80127154;
extern s8 D_801282C5;
extern u8 D_801282C6;
extern s32 D_801282D0;

s32 func_800D35D0(s32, s32);
s32 func_800D3574(s32);
s32 func_800D35BC(s32);
s32 func_800D3724(s32);

typedef struct {
	/* 0x0 */ void* ptr;
	/* 0x4 */ s32 unk4;
	/* 0x8 */ s32 unk8;
	/* 0xC */ s32 unkC;
	/* 0x10 */ f32 unk10[3];
	/* 0x1C */ f32 unk1C;
	/* 0x20 */ u8 pad20[0xC];
	/* 0x2C */ f32 unk2C;
	/* 0x30 */ f32 unk30;
	/* 0x34 */ s32 pad34;
	/* 0x38 */ f32 unk38;
	/* 0x3C */ s32 pad3C;
	/* 0x40 */ f32 unk40;
	/* 0x44 */ f32 unk44;
	/* 0x48 */ f32 unk48;
	/* 0x4C */ f32 unk4C;
	/* 0x50 */ f32 unk50;
	/* 0x54 */ void* unk54;
	/* 0x58 */ void* unk58;
} Unk80127128;

typedef struct {
	/* 0x00 */ f32 pos[3];
	/* 0x0C */ f32 vel[3];
} Unk80127128Elem;

typedef struct {
	/* 0x00 */ f32 unk0;
	/* 0x04 */ f32 unk4;
	/* 0x08 */ f32 unk8;
	/* 0x0C */ f32 unkC;
	/* 0x10 */ f32 unk10;
	/* 0x14 */ f32 unk14;
	/* 0x18 */ u8 unk18;
	/* 0x19 */ u8 pad19[3];
	/* 0x1C */ void* unk1C;
} Unk80127128Data;

extern Unk80127128 D_80127128;
extern s32 D_8012712C;

s32 func_800B8CFC(char*);
void func_800B8E28(GraphicsBuffers*, s32, s32, char*);
void func_800B9108(s32);

void func_800B7EA0(s32 arg0, s32 arg1)
{
	s32 sp3C;
	s32 sp38;
	s32 sp34;

	func_800AF614(arg0, asset_load(arg1), 0, 0x100, 1, 2, 2, &sp38, &sp34);
	D_801282C0.unkA = sp38;
	D_801282C0.unkB = sp34;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E91790/func_800B7F14.s")
#else
// NONMATCHING: identical instruction multiset; only instruction order (scheduling) and register allocation differ
void func_800B7F14(GraphicsBuffers* arg0)
{
	Gfx* p;

	p = arg0->gfx++;
	p->words.w0 = 0xDE000000;
	p->words.w1 = (u32)(&D_8011A630 - 0x80000000);
	p = arg0->gfx++;
	p->words.w0 = 0xE3001201;
	if (D_801282C0.font == 1) {
		p->words.w1 = 0x2000;
	} else {
		p->words.w1 = 0;
	}
	p = arg0->gfx++;
	p->words.w0 = 0xFA000000;
	p->words.w1 = (D_801282C0.red << 24) | (D_801282C0.green << 16) | (D_801282C0.blue << 8) | D_801282C0.alpha;
	if (D_801282C0.pattern != 0) {
		p = arg0->gfx++;
		p->words.w1 = 0x100000;
		p->words.w0 = 0xE3000A01;
		p = arg0->gfx++;
		p->words.w0 = 0xFC117E03;
		p->words.w1 = 0xFF0FF3FF;
		p = arg0->gfx++;
		p->words.w0 = 0xE200001C;
		p->words.w1 = 0x0C184A40;
		func_800B7EA0((s32)arg0, D_801282C0.pattern + 0xC24);
	} else {
		p = arg0->gfx++;
		p->words.w1 = 0;
		p->words.w0 = 0xE3000A01;
		p = arg0->gfx++;
		p->words.w1 = 0xFF2FFFFF;
		p->words.w0 = 0xFC119623;
		p = arg0->gfx++;
		p->words.w1 = 0x0504A40;
		p->words.w0 = 0xE200001C;
	}
	D_801282C0.unk5 = 1;
	D_801282C0.unkC = func_800D3724(D_801282C0.font);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E91790/func_800B80D0.s")
#else
// NONMATCHING: only the scratch register numbering differs (t0/t8/t3/t6 vs t2/t9/t6/t1); same instructions
void func_800B80D0(GraphicsBuffers* arg0)
{
	Gfx* temp_v1;

	temp_v1 = arg0->gfx;
	arg0->gfx++;
	temp_v1->words.w0 = 0xFA000000;
	temp_v1->words.w1 = (D_801282C0.red << 24) | (D_801282C0.green << 16) | (D_801282C0.blue << 8) | D_801282C0.alpha;
}
#endif

void func_800B811C(GraphicsBuffers* arg0) {
	Gfx* temp_v1;

	temp_v1 = arg0->gfx;
	arg0->gfx++;
	temp_v1->words.w0 = 0xDE000000; temp_v1->words.w1 = (u32)(&D_8011A668 - 0x80000000);

	D_801282C0.unk5 = 0;
}

s32 func_800B8148(u8* arg0)
{
	s32 idx;
	void* tex;

	idx = func_800D35D0(D_801282C6, arg0[0]);
	if (idx == -1) {
		return 0;
	}
	tex = (void*)func_800D3524(D_801282C6);
	if (tex == 0) {
		return 0;
	}
	D_801282D0 = func_800B0D58(tex);
	arg0[0] = idx;
	return tex;
}

typedef struct {
	/* 0x0 */ u8 w;
	/* 0x1 */ u8 yoff;
	/* 0x2 */ u8 tw;
	/* 0x3 */ u8 th;
	/* 0x4 */ s32 off;
} GlyphInfo800B81CC;

#define GLYPH_LINE(n) ((((n) + 7) >> 3) & 0x1FF)

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E91790/func_800B81CC.s")
#else
// NONMATCHING: register allocation (gfx pointer/scratch regs), frame 0x50 vs 0x38, scheduling of the command writes and clamp temporaries; same stores, constants and control flow
s32 func_800B81CC(GraphicsBuffers* arg0, s32 arg1, s32 arg2, char arg3)
{
	s32 tex;
	GlyphInfo800B81CC* gl;
	u8* data;
	u32 addr;
	Gfx* gfx;
	Gfx* p;
	Gfx* rect;
	Gfx* rect2;
	s32 fmt;
	f32 sx;
	f32 xf;
	f32 yf;
	f32 w;
	f32 h;
	s16 xh;
	s16 yh;
	s16 xl;
	s16 yl;
	s32 ylraw;
	s32 xhc;
	s32 yhc;
	s32 xlc;
	s32 ylc;
	s32 sOff;
	s32 tOff;
	s32 d;
	s32 v;
	s32 dd;

	tex = func_800B8148((u8*)&arg3);
	if (tex == 0) {
		return 0;
	}
	gl = (GlyphInfo800B81CC*)func_800B0D6C((unkStruct800B0D58*)tex, (u8)arg3);
	data = func_800B0D60((unkStruct800B0D58*)tex);
	fmt = *(s32*)&D_801282C0.unk10;
	addr = (u32)data + gl->off;
	gfx = arg0->gfx;

	if (fmt == 0x800) {
		p = gfx++; p->words.w0 = 0xFD180000 | ((gl->w - 1) & 0xFFF); p->words.w1 = addr + 0x80000000;
		p = gfx++; p->words.w0 = 0xF5180000 | (GLYPH_LINE(gl->tw * 2) << 9); p->words.w1 = 0x07080200;
		p = gfx++; p->words.w0 = 0xE6000000; p->words.w1 = 0;
		p = gfx++; p->words.w0 = 0xF4000000; p->words.w1 = ((((gl->th - 1) << 2) & 0xFFF) | 0x07000000) | ((((gl->tw - 1) << 2) & 0xFFF) << 12);
		p = gfx++; p->words.w0 = 0xE7000000; p->words.w1 = 0;
		p = gfx++; p->words.w0 = 0xF5180000 | (GLYPH_LINE(gl->tw * 2) << 9); p->words.w1 = 0x00080200;
		p = gfx++; p->words.w0 = 0xF2000000; p->words.w1 = ((((gl->tw - 1) << 2) & 0xFFF) << 12) | (((gl->th - 1) << 2) & 0xFFF);
	} else if (fmt == 0x200) {
		p = gfx++; p->words.w0 = 0xFD700000 | ((gl->w - 1) & 0xFFF); p->words.w1 = addr + 0x80000000;
		p = gfx++; p->words.w0 = 0xF5700000 | (GLYPH_LINE(gl->tw * 2) << 9); p->words.w1 = 0x07080200;
		p = gfx++; p->words.w0 = 0xE6000000; p->words.w1 = 0;
		p = gfx++; p->words.w0 = 0xF4000000; p->words.w1 = ((((gl->th - 1) << 2) & 0xFFF) | 0x07000000) | ((((gl->tw - 1) << 2) & 0xFFF) << 12);
		p = gfx++; p->words.w0 = 0xE7000000; p->words.w1 = 0;
		p = gfx++; p->words.w0 = 0xF5700000 | (GLYPH_LINE(gl->tw * 2) << 9); p->words.w1 = 0x00080200;
		p = gfx++; p->words.w0 = 0xF2000000; p->words.w1 = ((((gl->tw - 1) << 2) & 0xFFF) << 12) | (((gl->th - 1) << 2) & 0xFFF);
	} else if (fmt == 0x100) {
		p = gfx++; p->words.w0 = 0xFD680000 | ((gl->w - 1) & 0xFFF); p->words.w1 = addr + 0x80000000;
		p = gfx++; p->words.w0 = 0xF5680000 | (GLYPH_LINE(gl->tw) << 9); p->words.w1 = 0x07080200;
		p = gfx++; p->words.w0 = 0xE6000000; p->words.w1 = 0;
		p = gfx++; p->words.w0 = 0xF4000000; p->words.w1 = ((((gl->th - 1) << 2) & 0xFFF) | 0x07000000) | ((((gl->tw - 1) << 2) & 0xFFF) << 12);
		p = gfx++; p->words.w0 = 0xE7000000; p->words.w1 = 0;
		p = gfx++; p->words.w0 = 0xF5680000 | (GLYPH_LINE(gl->tw) << 9); p->words.w1 = 0x00080200;
		p = gfx++; p->words.w0 = 0xF2000000; p->words.w1 = ((((gl->tw - 1) << 2) & 0xFFF) << 12) | (((gl->th - 1) << 2) & 0xFFF);
	} else if (fmt == 0x40) {
		p = gfx++; p->words.w0 = 0xFD880000 | ((gl->w - 1) & 0xFFF); p->words.w1 = addr + 0x80000000;
		p = gfx++; p->words.w0 = 0xF5880000 | (GLYPH_LINE(gl->tw) << 9); p->words.w1 = 0x07080200;
		p = gfx++; p->words.w0 = 0xE6000000; p->words.w1 = 0;
		p = gfx++; p->words.w0 = 0xF4000000; p->words.w1 = ((((gl->th - 1) << 2) & 0xFFF) | 0x07000000) | ((((gl->tw - 1) << 2) & 0xFFF) << 12);
		p = gfx++; p->words.w0 = 0xE7000000; p->words.w1 = 0;
		p = gfx++; p->words.w0 = 0xF5880000 | (GLYPH_LINE(gl->tw) << 9); p->words.w1 = 0x00080200;
		p = gfx++; p->words.w0 = 0xF2000000; p->words.w1 = ((((gl->tw - 1) << 2) & 0xFFF) << 12) | (((gl->th - 1) << 2) & 0xFFF);
	} else if (fmt == 0x20) {
		p = gfx++; p->words.w0 = 0xFD880000 | (((gl->w >> 1) - 1) & 0xFFF); p->words.w1 = addr + 0x80000000;
		p = gfx++; p->words.w0 = 0xF5880000 | (GLYPH_LINE(gl->tw >> 1) << 9); p->words.w1 = 0x07080200;
		p = gfx++; p->words.w0 = 0xE6000000; p->words.w1 = 0;
		p = gfx++; p->words.w0 = 0xF4000000; p->words.w1 = ((((gl->th - 1) << 2) & 0xFFF) | 0x07000000) | ((((gl->tw - 1) << 1) & 0xFFF) << 12);
		p = gfx++; p->words.w0 = 0xE7000000; p->words.w1 = 0;
		p = gfx++; p->words.w0 = 0xF5800000 | (GLYPH_LINE(gl->tw >> 1) << 9); p->words.w1 = 0x00080200;
		p = gfx++; p->words.w0 = 0xF2000000; p->words.w1 = ((((gl->tw - 1) << 2) & 0xFFF) << 12) | (((gl->th - 1) << 2) & 0xFFF);
	} else {
		return 0;
	}

	sx = (f32)arg1;
	xf = sx;
	w = (f32)(u32)gl->tw * D_801282C0.size;
	h = (f32)(u32)gl->th * D_801282C0.size;
	if (D_801282C0.unk7 == 0 || D_801282C0.unk8 == 0) {
		xf = sx - w * 0.5f;
	}
	yf = (f32)arg2 - (f32)(u32)gl->yoff * 0.5f;
	if (D_801282C0.shaky != 0) {
		xf += rand_fBounded(-2.0f, 2.0f);
		yf += rand_fBounded(-2.0f, 2.0f);
	}

	rect = gfx++;
	rect2 = gfx++;
	xh = (s16)(s32)((xf + w) * 4.0f);
	yh = (s16)(s32)((yf + h) * 4.0f);
	xl = (s16)(s32)(xf * 4.0f);
	ylraw = (s32)(yf * 4.0f);
	yl = (s16)ylraw;
	xhc = (xh > 0) ? xh : 0;
	yhc = (yh > 0) ? yh : 0;
	xlc = (xl > 0) ? xl : 0;
	ylc = (yl > 0) ? yl : 0;
	rect->words.w0 = 0xE4000000 | ((xhc & 0xFFF) << 12) | (yhc & 0xFFF);
	rect->words.w1 = ((xlc & 0xFFF) << 12) | (ylc & 0xFFF);
	rect2->words.w0 = 0xE1000000;

	if (xl < 0) {
		d = (s16)(s32)(1024.0f / D_801282C0.size);
		if (d < 0) {
			v = (xl * d) >> 7;
			sOff = (v > 0) ? v : 0;
		} else {
			v = (xl * d) >> 7;
			sOff = (v < 0) ? v : 0;
		}
	} else {
		sOff = 0;
	}
	if (ylraw < 0) {
		d = (s16)(s32)(1024.0f / D_801282C0.size);
		if (d < 0) {
			v = (yl * d) >> 7;
			tOff = (v > 0) ? v : 0;
		} else {
			v = (yl * d) >> 7;
			tOff = (v < 0) ? v : 0;
		}
	} else {
		tOff = 0;
	}
	rect2->words.w1 = ((-sOff) << 16) | ((-tOff) & 0xFFFF);

	p = gfx++;
	p->words.w0 = 0xF1000000;
	dd = (s32)(1024.0f / D_801282C0.size);
	p->words.w1 = ((dd & 0xFFFF) << 16) | (dd & 0xFFFF);
	arg0->gfx = gfx;
	return (s32)w;
}
#endif

void graphics_resetTextParams(void)
{
	D_801282C0.alpha = D_801282C0.red = D_801282C0.green = D_801282C0.blue = 255;
	D_801282C0.pattern = 0;
	D_801282C0.unk7 = 0;
	D_801282C0.shaky = 0; //Shakiness
	D_801282C0.font = 0; //Font
	D_801282C0.size = 1.0f; //Size
}

//Set Text Transparency
void graphics_setTextAlpha(s32 Transparency)
{
	D_801282C0.alpha = Transparency;
}

//Set Text Font
void graphics_setTextFont(s32 Font)
{
	D_801282C0.font = Font;
}

//Set Text Shakiness
void graphics_setTextShaky(s32 shakiness)
{
	D_801282C0.shaky = shakiness;
}

void func_800B8CB0(s32 unk)
{
	D_801282C0.unk7 = unk;
}

void graphics_setTextColors(s8 arg0, s8 arg1, s8 arg2)
{
	D_801282C0.red = arg0;
	D_801282C0.green = arg1;
	D_801282C0.blue = arg2;
}

//Set Text Pattern
void graphics_setTextPattern(s32 pattern)
{
	D_801282C0.pattern = pattern -0xC24;
}

//Set Text Size
void graphics_setTextScale(f32 size)
{
	D_801282C0.size = size;
}

s32 func_800B8CFC(char* arg0)
{
	s32 total;
	s32 prev;
	s32 i;
	s32 w;

	total = 0;
	prev = 0;
	for (i = 0; i < string_length(arg0); i++) {
		w = func_800D36C4(D_801282C0.font, arg0[i]);
		total = (s32)((f32)total + (f32)(w + prev) * 0.5f);
		prev = w;
	}
	return (s32)((f32)total * D_801282C0.size);
}

void graphics_drawChar(GraphicsBuffers* arg0, s32 coordX, s32 coordY, char charToPrint)
{
	if (D_801282C0.unkC != 0)
	{
		D_801282C0.unk8 = 0;
		func_800B81CC(arg0, coordX, coordY, charToPrint);
	}

}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E91790/func_800B8E28.s")
#else
// NONMATCHING: frame 0x38 vs 0x40 and stack slots 0x38/0x3C; register numbering; my zero-init of the two width locals adds 2 `move sN,zero`
void func_800B8E28(GraphicsBuffers* arg0, s32 arg1, s32 arg2, char* arg3)
{
	s32 sp38 = 0;
	s32 sp3C = 0;
	s32 ret;

	if (D_801282C0.unkC == 0) {
		return;
	}
	if (D_801282C0.unk7 != 0) {
		sp3C = (s32)(func_800D3574(D_801282C0.font) * D_801282C0.size);
		D_801282C0.unk8 = 0;
	} else {
		sp38 = (s32)(func_800D35BC(D_801282C0.font) * D_801282C0.size);
		D_801282C0.unk8 = 0;
	}
	while (*arg3 != 0) {
		ret = func_800B81CC(arg0, arg1, arg2, *arg3);
		arg3++;
		if (D_801282C0.unk7 != 0 && D_801282C0.unk8 == 0) {
			arg1 += ret / 2;
			D_801282C0.unk8 = 1;
		} else if (D_801282C0.unk7 == 0) {
			arg1 += sp38;
		} else if (ret != 0) {
			arg1 += ret;
		} else {
			arg1 += sp3C;
		}
	}
}
#endif

void func_800B8F88(GraphicsBuffers* arg0, s32 arg1, char* arg2)
{
	func_800B8E28(arg0, (0x130 - func_800B8CFC(arg2)) / 2, arg1, arg2);
}

void func_800B8FE0(void)
{
	D_8012712C = 0;
}

void func_800B8FEC(void)
{
	if (D_80127128.ptr != 0) {
		heap_free(*(void**)((u8*)D_80127128.ptr + 0x1C));
		heap_free(D_80127128.ptr);
		D_80127128.ptr = 0;
		D_80127128.unk4 = 0;
	}
}

void func_800B9038(void)
{
	func_800B8FEC();
	D_80127128.ptr = heap_alloc(0x20);
	((Unk80127128Data*)D_80127128.ptr)->unk8 = 0.0f;
	((Unk80127128Data*)D_80127128.ptr)->unk0 = ((Unk80127128Data*)D_80127128.ptr)->unk4 = ((Unk80127128Data*)D_80127128.ptr)->unk8;
	((Unk80127128Data*)D_80127128.ptr)->unk14 = 0.0f;
	((Unk80127128Data*)D_80127128.ptr)->unkC = ((Unk80127128Data*)D_80127128.ptr)->unk10 = ((Unk80127128Data*)D_80127128.ptr)->unk14;
	D_80127128.unkC = 0;
	((Unk80127128Data*)D_80127128.ptr)->unk1C = heap_alloc(0x960);
	((Unk80127128Data*)D_80127128.ptr)->unk18 = 0;
}

void func_800B90C8(void)
{
	u8* p;

	p = D_80127128.ptr;
	if (p != 0) {
		p[0x18] = 1;
	}
}

void func_800B90E8(void)
{
	u8* p;

	p = D_80127128.ptr;
	if (p != 0) {
		p[0x18] = 2;
	}
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E91790/func_800B9108.s")
#else
// NONMATCHING: only register numbering differs (a3/t6/t7/t9/t1/t2 vs t0/v1/v1/a3/t7/t8); same instructions
void func_800B9108(s32 arg0)
{
	Unk80127128Data* data;
	s32 tmp;

	tmp = D_80127128.unk4 - 1;
	D_80127128.unk4 = tmp;
	if (arg0 < tmp) {
		data = D_80127128.ptr;
		aligned4_memcpy((u8*)data->unk1C + arg0 * 0x18, (u8*)data->unk1C + tmp * 0x18, 0x18);
	}
}
#endif

extern f32 D_80127138[3];
extern f32 D_801256A0;
extern f32 D_801256A4;
extern f32 D_801256A8;
f32 func_800E3A80(void);
s32 func_800E3F8C(f32, f32, f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E91790/func_800B9170.s")
#else
// NONMATCHING: register numbers, stack slots/frame size, scheduling, one float reload only
void func_800B9170(void)
{
	Unk80127128Data* d;
	Unk80127128Elem* e;
	f32 delta;
	s32 idx;
	s32 i;
	s32 k;
	s32 cnt;
	f32 sp58;
	f32 sp4C[3];
	f32 mag;
	f32 lim;
	f32 ang;
	Unk80127128Elem* ent;

	if (D_80127128.ptr == 0) {
		return;
	}
	if (func_800A5490() != 0) {
		D_80127128.unk4 = 0;
		return;
	}
	delta = time_getDelta();
	idx = (func_8001211C() & 1) * 2;
	activePlayer_getCoords(D_80127138);
	d = D_80127128.ptr;
	d->unkC = D_80127128.unk10[0] - d->unk0;
	d = D_80127128.ptr;
	d->unk10 = D_80127128.unk10[1] - d->unk4;
	d = D_80127128.ptr;
	d->unk14 = D_80127128.unk10[2] - d->unk8;
	d = D_80127128.ptr;
	d->unk0 = D_80127128.unk10[0];
	d = D_80127128.ptr;
	d->unk4 = D_80127128.unk10[1];
	d = D_80127128.ptr;
	d->unk8 = D_80127128.unk10[2];
	D_80127128.unk1C = D_80127128.unk10[1] - 300.0f;
	if (D_80127128.unk4 > 0) {
		i = 0;
		do {
			e = (Unk80127128Elem*)((Unk80127128Data*)D_80127128.ptr)->unk1C + i;
			for (k = 0; k < 3; k++) {
				e->pos[k] += e->vel[k] * delta;
			}
			e->vel[idx] += rand_f() * 30.0f - 15.0f;
			i++;
		} while (i < D_80127128.unk4);
	}
	D_80127128.unkC = D_80127128.unkC + 1;
	if (D_80127128.unkC < D_80127128.unk4) {
		if (D_801256A0 < ml_vec3f_distance((f32*)((Unk80127128Elem*)((Unk80127128Data*)D_80127128.ptr)->unk1C + D_80127128.unkC), D_80127138)) {
			func_800B9108(D_80127128.unkC);
		}
	} else {
		D_80127128.unkC = 0;
	}
	d = D_80127128.ptr;
	if (d->unk18 != 1) {
		return;
	}
	if (D_80127128.unk4 >= 100) {
		return;
	}
	ent = (Unk80127128Elem*)d->unk1C + D_80127128.unk4;
	D_80127128.unk4 = D_80127128.unk4 + 1;
	sp58 = rand_fBounded(100.0f, D_801256A4);
	ml_vec3f_assign_value(sp4C, 0, rand_f() * 200.0f + 200.0f, -sp58);
	if (ml_vec3f_magnitude_sq((f32*)&((Unk80127128Data*)D_80127128.ptr)->unkC) < 25.0f) {
		lim = 100.0f;
	} else {
		lim = 70.0f;
	}
	ang = func_800E3A80();
	func_800EF934(sp4C, sp4C, rand_fBounded(-lim, lim) + ang);
	ml_vec3f_add(sp4C, D_80127138);
	if (sp58 < D_801256A8) {
		lim = 10.0f;
		cnt = 0;
		while (func_800E3F8C(sp4C[0], sp4C[1] - lim, sp4C[2]) != 0) {
			sp4C[1] += 200.0f;
			cnt++;
			if (cnt >= 5) {
				break;
			}
		}
	}
	ml_vec3f_copy(ent->pos, sp4C);
	ml_vec3f_assign_value(ent->vel, 0.0f, rand_fBounded(-150.0f, -50.0f), 0.0f);
}
#endif

void func_800E39A8(void*, void*);
f32 func_800B2354(void*);
s32 func_800B97A4(GraphicsBuffers*, Mtx**, void*);
void* asset_load(s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E91790/func_800B956C.s")
#else
// NONMATCHING: register allocation (s6 extra vs spilled a2), frame size 56 vs 88, scheduling only
void func_800B956C(void)
{
	GraphicsBuffers* gb;
	u8* tbl;
	u8* data;
	Gfx* gfx;
	Gfx* p;
	Unk80127128Elem* e;

	if (D_80127128.ptr != 0 && D_80127128.unk4 != 0) {
		gb = graphics_getGraphicsBuffer();
		tbl = asset_load(0x9F4);
		func_800E39A8(&D_80127148, &D_80127154);
		D_80127128.unk54 = tbl + *(s32*)(tbl + 0xC) + 8;
		data = tbl + *(s32*)(tbl + 0x10);
		D_80127128.unk50 = func_800B2354(data);
		gfx = gb->gfx;
		p = gfx++;
		p->words.w0 = 0xDB060004;
		p->words.w1 = osVirtualToPhysical(data + 0x18);
		p = gfx++;
		p->words.w0 = 0xDB060008;
		p->words.w1 = osVirtualToPhysical(tbl + *(s16*)(tbl + 8) + 0x10);
		p = gfx++;
		p->words.w1 = 1;
		p->words.w0 = 0xD9FFFFFF;
		p = gfx++;
		p->words.w0 = 0xDE000000;
		p->words.w1 = (u32)(&D_8011A690 - 0x80000000);
		p = gfx++;
		p->words.w0 = 0xDB06000C;
		p->words.w1 = osVirtualToPhysical(&D_8011A6B0);
		gb->gfx = gfx;
		D_80127128.unk58 = tbl + *(s32*)(tbl + 4);
		e = ((Unk80127128Data*)D_80127128.ptr)->unk1C;
		while (e < (Unk80127128Elem*)((Unk80127128Data*)D_80127128.ptr)->unk1C + D_80127128.unk4) {
			if (func_800B97A4(gb, &gb->mtx, e) == 0 && e->pos[1] < D_80127128.unk1C) {
				func_800B9108(e - (Unk80127128Elem*)((Unk80127128Data*)D_80127128.ptr)->unk1C);
				e--;
			}
			e++;
		}
	}
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E91790/func_800B97A4.s")
#else
// NONMATCHING: float registers ($f0/$f2 swapped) and display-list store scheduling/registers only
extern f32 D_801256AC;
extern f32 D_801256B0;
extern f32 D_80127160[3];
extern f32 D_8012716C[10];
void mlMtx_set_translation(f32, f32, f32);
void func_800193C4(f32*, f32*);

s32 func_800B97A4(GraphicsBuffers* arg0, Mtx** arg1, void* arg2)
{
	f32* v = (f32*)arg2;
	Gfx* g;

	ml_getdiff_vec3f(D_80127160, v, (f32*)&D_80127148);
	if (D_801256AC < D_80127128.unk38 && D_80127128.unk38 < D_801256B0 &&
	    -200.0f < v[1] &&
	    D_801256AC < D_80127128.unk40 && D_80127128.unk40 < D_801256B0 &&
	    func_800E3E8C((s32)v, D_80127128.unk50) != 0) {
		mlMtx_set_translation(v[0], v[1], v[2]);
		mlMtxApply(*arg1);
		func_800193C4(D_8012716C, (f32*)D_80127128.unk58 + 3);
		mlMtx_set_translation(D_80127128.unk44, D_80127128.unk48, D_80127128.unk4C);
		mlMtxRotYaw(D_80127128.unk30);
		mlMtxRotPitch(D_80127128.unk2C);
		mlMtxTranslate(-((f32*)D_80127128.unk58)[3], -((f32*)D_80127128.unk58)[4], -((f32*)D_80127128.unk58)[5]);
		mlMtxApply(*arg1);
		g = arg0->gfx;
		g->words.w0 = 0xDA380002;
		g->words.w1 = (u32)*arg1;
		arg0->gfx = g + 1;
		*arg1 = (Mtx*)((u8*)*arg1 + 0x40);
		g = arg0->gfx;
		arg0->gfx = g + 1;
		g->words.w0 = 0xDE000000;
		g->words.w1 = osVirtualToPhysical(D_80127128.unk54);
		g = arg0->gfx;
		arg0->gfx = g + 1;
		g->words.w1 = 0x40;
		g->words.w0 = 0xD8380002;
		return 1;
	}
	return 0;
}
#endif
