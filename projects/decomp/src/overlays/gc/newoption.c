/* the header declares _gczoombox_entrypoint_2 with one parameter; gcnewoption_entrypoint_1 passes two */
#define _gczoombox_entrypoint_2 _gczoombox_entrypoint_2_hdr
#include "gc/newoption.h"
#undef _gczoombox_entrypoint_2

s32 _gczoombox_entrypoint_2(s32, s32);
void _gczoombox_entrypoint_28(s32, s16);
s32 _gczoombox_entrypoint_29(s32);
void _gczoombox_entrypoint_38(s32, s32);
s32 _gczoombox_entrypoint_5(s32, s32, s32, s32, s32);
void _gczoombox_entrypoint_26(s32, s32, s32, s32, s32);
void _gczoombox_entrypoint_42(s32, f32);
void _gczoombox_entrypoint_40(ZoomboxStruct*, s32);
void _gczoombox_entrypoint_23(ZoomboxStruct*, s32);
void _gczoombox_entrypoint_41(ZoomboxStruct*, f32);
void _gczoombox_entrypoint_44(ZoomboxStruct*, s32);

void func_8080103C_gcnewoption(OptionState*);
void func_80802A9C_gcnewoption(OptionState*);
void _gczoombox_entrypoint_8(s32, s32);
void _gczoombox_entrypoint_21(s32, s32);
void _gczoombox_entrypoint_32(s32);
void _gczoombox_entrypoint_37(s32);
void _gczoombox_entrypoint_20(s32, f32, s32, s32, f32, s32, s32);
void gcnewoption_entrypoint_42(OptionState*, f32);
s32 _gczoombox_entrypoint_3(s32);
void _gczoombox_entrypoint_9(s32);
void _gczoombox_entrypoint_11(s32);
void gcnewoption_entrypoint_31(OptionState*, s32, s16);
s32 _gczoomboxdata_entrypoint_6(s32);
u16 _gczoomboxdata_entrypoint_5(s32);
void func_808027DC_gcnewoption(OptionState*, s32);
void func_80801B5C_gcnewoption(OptionState*);
void _gczoombox_entrypoint_4(s32);
u32 _gczoombox_entrypoint_22(ZoomboxStruct*);
void _gczoombox_entrypoint_27(ZoomboxStruct*, s16*);
void _gczoombox_entrypoint_36(s32, s32);

s32 func_80800000_gcnewoption(OptionState* arg0, s32 arg1) {
	s32 v = *(s16*)((u8*)arg0 + 0xA) + arg1;

	if (v >= arg0->unk2) {
		v -= arg0->unk2;
	} else if (v < 0) {
		v += arg0->unk2;
	}
	return v;
}

s32 func_80800038_gcnewoption(OptionState* arg0, s32 arg1) {
	s32 v = arg1 - arg0->unk8;

	if (v >= arg0->unk2) {
		return -1;
	}
	if (v < 0) {
		return -1;
	}
	return v;
}

s32 func_80800070_gcnewoption(OptionState* arg0, s32 arg1) {
	return arg0->unk8 + arg1;
}

typedef void (*OptionCb)(s32, OptionState*, s32, s32);
#define OPT_CB(o) (*(OptionCb*)((u8*)(o) + 0x244))
#define OPT_CBARG(o) (*(s32*)((u8*)(o) + 0x24C))
#define OPT_F10(o) (*(f32*)((u8*)(o) + 0x10))
#define OPT_FLAGS(o) (*(u32*)((u8*)(o) + 0x1C))

void func_80015E80(s32, s32*);
void func_80800D28_gcnewoption(OptionState*);
void func_808019D0_gcnewoption(OptionState*);
void func_80802998_gcnewoption(OptionState*);
void func_80802B24_gcnewoption(OptionState*, s32);
s32 func_80801E68_gcnewoption(OptionState*);
s32 func_808020C4_gcnewoption(OptionState*);
s32 func_808022E0_gcnewoption(OptionState*);
s32 func_80802674_gcnewoption(OptionState*);
s32 func_8080241C_gcnewoption(OptionState*);
s32 func_80802534_gcnewoption(OptionState*);
s32 func_80801114_gcnewoption(OptionState*);
s32 func_80801190_gcnewoption(OptionState*);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/newoption/gcnewoption_entrypoint_0.s")
#else
// NONMATCHING: frame 0x60 vs 0x68 (stack slots differ), saved-register/temp numbering, a few delay slots, float constants and jump table via .rodata (buf has 6 words: func_80015E80 writes 6)
void gcnewoption_entrypoint_0(OptionState* arg0) {
	u8 prev24;
	s32 pad;
	s32 i;
	s32 idx;
	s32 buf[6];
	f32 stick[2];

	*(u8*)((u8*)arg0 + 0x1C) &= ~0x80;
	if (*(s32*)((u8*)arg0 + 0x20) != 0) {
		prev24 = arg0->unk24;
	}
	switch (*(u16*)&arg0->unk0) {
	case 0:
		break;
	case 1:
		func_80800D28_gcnewoption(arg0);
		OPT_CB(arg0)(OPT_CBARG(arg0), arg0, arg0->unk6, 0);
		arg0->unk0 = 2;
		break;
	case 2:
		arg0->unk0 = 3;
		break;
	case 3:
		if (func_80801E68_gcnewoption(arg0) != 0) {
			if ((*(u8*)((u8*)arg0 + 0x1C) & 7) == 3) {
				arg0->unk0 = 4;
			} else {
				arg0->unk0 = 5;
				OPT_CB(arg0)(OPT_CBARG(arg0), arg0, arg0->unk6, 8);
				OPT_CB(arg0)(OPT_CBARG(arg0), arg0, arg0->unk6, 10);
			}
		}
		func_808019D0_gcnewoption(arg0);
		break;
	case 4:
		for (i = 0; i < arg0->unk2; i++) {
			idx = func_80800000_gcnewoption(arg0, i);
			func_808027DC_gcnewoption(arg0, i);
			_gczoombox_entrypoint_4(*(s32*)((u8*)arg0 + 0x3C + idx * 4));
		}
		func_80801B5C_gcnewoption(arg0);
		if (*(s32*)((u8*)arg0 + 0x20) != 0) {
			_gczoombox_entrypoint_4(*(s32*)((u8*)arg0 + 0x20));
		}
		func_80802998_gcnewoption(arg0);
		break;
	case 5:
		func_808019D0_gcnewoption(arg0);
		func_80802998_gcnewoption(arg0);
		pad = *(s8*)((u8*)arg0 + 0x250);
		if (OPT_F10(arg0) <= 0.0f && pad >= 0) {
			func_80015E80(pad, buf);
			if (buf[1] == 1) {
				if ((*(u8*)((u8*)arg0 + 0x1C) & 7) == 2) {
					if (OPT_CB(arg0) != 0) {
						OPT_CB(arg0)(OPT_CBARG(arg0), arg0, arg0->unk6, 5);
					}
				} else {
					*(u8*)((u8*)arg0 + 0x1C) |= 0x20;
					func_80802A9C_gcnewoption(arg0);
					arg0->unk0 = 6;
				}
			} else if (buf[0] == 1) {
				switch (*(u8*)((u8*)arg0 + 0x1C) & 7) {
				case 0:
					if (*(s16*)((u8*)arg0 + 0xB0 + arg0->unk6 * 2) == -1) {
						if (OPT_CB(arg0) != 0) {
							OPT_CB(arg0)(OPT_CBARG(arg0), arg0, arg0->unk6, 3);
							return;
						}
					} else {
						func_80802A9C_gcnewoption(arg0);
						arg0->unk0 = 6;
					}
					break;
				case 1:
					if (OPT_CB(arg0) != 0) {
						OPT_CB(arg0)(OPT_CBARG(arg0), arg0, arg0->unk6, 1);
					}
					break;
				case 2:
					if (OPT_CB(arg0) != 0) {
						OPT_CB(arg0)(OPT_CBARG(arg0), arg0, arg0->unk6, 4);
					}
					break;
				}
				OPT_F10(arg0) = 0.6f;
			}
			if (arg0->unk0 == 5) {
				if ((OPT_FLAGS(arg0) >> 31) == 0 && !(OPT_FLAGS(arg0) & 0x08000000)
				    && *(s8*)((u8*)arg0 + 0x250) >= 0) {
					func_80016068(*(s8*)((u8*)arg0 + 0x250), stick);
					if (stick[1] > 0.8f) {
						if (func_80801114_gcnewoption(arg0) != 0) {
							OPT_F10(arg0) = 0.2f;
						}
					} else if (stick[1] < -0.8f) {
						if (func_80801190_gcnewoption(arg0) != 0) {
							OPT_F10(arg0) = 0.2f;
						}
					}
				}
				if ((*(u8*)((u8*)arg0 + 0x1C) & 7) == 2 && (OPT_FLAGS(arg0) & 0x08000000)) {
					func_80016068(*(s8*)((u8*)arg0 + 0x250), stick);
					if (OPT_FLAGS(arg0) & 0x40000000) {
						if (mlAbsF(stick[0]) < 0.8f) {
							*(u8*)((u8*)arg0 + 0x1C) &= ~0x40;
						}
					} else if (stick[0] > 0.8f) {
						if (OPT_CB(arg0) != 0) {
							OPT_CB(arg0)(OPT_CBARG(arg0), arg0, arg0->unk6, 7);
						}
						*(u8*)((u8*)arg0 + 0x1C) |= 0x40;
					} else if (stick[0] < -0.8f) {
						if (OPT_CB(arg0) != 0) {
							OPT_CB(arg0)(OPT_CBARG(arg0), arg0, arg0->unk6, 6);
						}
						*(u8*)((u8*)arg0 + 0x1C) |= 0x40;
					}
				}
			}
		} else if (OPT_F10(arg0) > 0.0f) {
			OPT_F10(arg0) = OPT_F10(arg0) - time_getDelta();
		}
		break;
	case 6:
		func_808019D0_gcnewoption(arg0);
		if (func_808020C4_gcnewoption(arg0) != 0) {
			arg0->unk0 = 0xB;
		}
		break;
	case 7:
		func_808019D0_gcnewoption(arg0);
		if (func_808022E0_gcnewoption(arg0) != 0) {
			func_80802A9C_gcnewoption(arg0);
			arg0->unk0 = 8;
		}
		break;
	case 8:
		func_808019D0_gcnewoption(arg0);
		if (func_80802674_gcnewoption(arg0) != 0) {
			arg0->unk0 = 0xB;
		}
		break;
	case 11:
		func_8080103C_gcnewoption(arg0);
		arg0->unk0 = 0xC;
		break;
	case 12:
		arg0->unk0 = 0xD;
		if (OPT_CB(arg0) != 0) {
			if (OPT_FLAGS(arg0) & 0x20000000) {
				OPT_CB(arg0)(OPT_CBARG(arg0), arg0, arg0->unk6, 2);
			} else {
				OPT_CB(arg0)(OPT_CBARG(arg0), arg0, arg0->unk6, 3);
			}
			return;
		}
		break;
	case 13:
		break;
	case 9:
		func_808019D0_gcnewoption(arg0);
		if (func_8080241C_gcnewoption(arg0) != 0) {
			arg0->unk0 = 5;
			if (OPT_CB(arg0) != 0) {
				OPT_CB(arg0)(OPT_CBARG(arg0), arg0, arg0->unk6, 10);
			}
		}
		break;
	case 10:
		func_808019D0_gcnewoption(arg0);
		if (func_80802534_gcnewoption(arg0) != 0) {
			arg0->unk0 = 5;
			func_80802B24_gcnewoption(arg0, 0);
			if (OPT_CB(arg0) != 0) {
				OPT_CB(arg0)(OPT_CBARG(arg0), arg0, arg0->unk6, 10);
			}
		}
		break;
	default:
		break;
	}
	if (*(s32*)((u8*)arg0 + 0x20) != 0) {
		if (arg0->unk0 == 3 || arg0->unk0 == 5 || arg0->unk0 == 10) {
			if (prev24 != 3 && arg0->unk24 == 3) {
				OPT_CB(arg0)(OPT_CBARG(arg0), arg0, arg0->unk6, 9);
			}
		}
	}
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/newoption/gcnewoption_entrypoint_1.s")
#else
// NONMATCHING: frame 48 vs 56 (no $f20 spill), the float position is reloaded from 0x80 instead of kept in $f20, float scratch regs differ and one add.s has its operands swapped
void gcnewoption_entrypoint_1(OptionState* arg0, s32 arg1) {
	s32 i;
	s32 idx;
	s32 sel;
	u8* p;

	if (arg0->unk0 < 2 || arg0->unk0 >= 0xC) {
		return;
	}
	for (i = 0; i < arg0->unk2; i++) {
		idx = func_80800000_gcnewoption(arg0, i);
		p = (u8*)arg0 + idx * 4;
		_gczoombox_entrypoint_2(*(s32*)((u8*)arg0 + 0x3C + i * 4), arg1);
		if (*(f32*)(p + 0x80) < arg0->unk14) {
			sel = _gczoombox_entrypoint_29(*(s32*)(p + 0x3C));
			_gczoombox_entrypoint_28(*(s32*)(p + 0x3C), *(s16*)((u8*)arg0 + 0x34));
			_gczoombox_entrypoint_38(*(s32*)(p + 0x3C),
			                         (s32)(*(f32*)(p + 0x80) + arg0->unk14 * arg0->unk2 + *(s16*)((u8*)arg0 + 0x256)));
			_gczoombox_entrypoint_2(*(s32*)(p + 0x3C), arg1);
			_gczoombox_entrypoint_38(*(s32*)(p + 0x3C),
			                         (s32)(*(s16*)((u8*)arg0 + 0x256) + *(f32*)(p + 0x80)));
			_gczoombox_entrypoint_28(*(s32*)(p + 0x3C), (s16)sel);
		}
		if (arg0->unk14 * arg0->unk2 < *(f32*)(p + 0x80)) {
			sel = _gczoombox_entrypoint_29(*(s32*)(p + 0x3C));
			_gczoombox_entrypoint_28(*(s32*)(p + 0x3C), *(s16*)((u8*)arg0 + 0x34));
			_gczoombox_entrypoint_38(*(s32*)(p + 0x3C),
			                         (s32)(*(f32*)(p + 0x80) - arg0->unk14 * arg0->unk2 + *(s16*)((u8*)arg0 + 0x256)));
			_gczoombox_entrypoint_2(*(s32*)(p + 0x3C), arg1);
			_gczoombox_entrypoint_38(*(s32*)(p + 0x3C),
			                         (s32)(*(s16*)((u8*)arg0 + 0x256) + *(f32*)(p + 0x80)));
			_gczoombox_entrypoint_28(*(s32*)(p + 0x3C), (s16)sel);
		}
	}
	if (*(s32*)((u8*)arg0 + 0x20) != 0) {
		_gczoombox_entrypoint_2(*(s32*)((u8*)arg0 + 0x20), arg1);
	}
}
#endif

int gcnewoption_entrypoint_2(void)
{
	return 0x260;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/newoption/gcnewoption_entrypoint_3.s")
#else
// NONMATCHING: base/index live in $v1/$a1 instead of $a1/$v1; instructions otherwise identical
s32 gcnewoption_entrypoint_3(OptionState* arg0) {
	s32 idx;
	u8* base;
	u8* p;
	u8* q;

	base = *(u8**)((u8*)arg0 + 0x23C);
	idx = 3;
	p = base + 3;
	q = base + 3;
	if (p[0] != 0x8D) {
		do {
			idx += q[1] + 2;
			q = base + idx;
		} while (q[0] != 0x8D);
	}
	return base[idx + 2] - 0x31;
}
#endif

void gcnewoption_entrypoint_5(OptionState*, void*, s32, s32, s32);

void gcnewoption_entrypoint_4(Actor* arg0, s16 arg1, u32* arg2, u32 arg3, s32 arg4) {
	OptionState* state;

	func_80100074(arg0, *(s16*)&arg1, 0x260);
	state = actor_getAdditionalMem(arg0, *(s16*)&arg1);
	gcnewoption_entrypoint_5(state, arg2, arg3, arg4, arg0->unk0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/newoption/gcnewoption_entrypoint_5.s")
#else
// NONMATCHING: scheduling of stores, a2/a3 and t0/t1 register choice, loop tail sb offset (535 after add vs 539 before)
void gcnewoption_entrypoint_40(OptionState*, s32, s32, s32, f32, f32);

void gcnewoption_entrypoint_5(OptionState* arg0, void* arg1, s32 arg2, s32 arg3, s32 arg4) {
	s32 i;

	arg0->unk0 = 0;
	*(u32*)((u8*)arg0 + 0x23C) = (u32)_gldbstring_entrypoint_0(*(u32**)((u8*)arg0 + 0x23C), arg3);
	*(s16*)((u8*)arg0 + 0x240) = arg3;
	*(u32*)((u8*)arg0 + 0x244) = (u32)arg1;
	*(u32*)((u8*)arg0 + 0x248) = arg2;
	*(u32*)((u8*)arg0 + 0x24C) = arg4;
	*(u8*)((u8*)arg0 + 0x1C) &= 0xFFEF;
	*(u8*)((u8*)arg0 + 0x1C) &= 0xF7;
	*(u8*)((u8*)arg0 + 0x1D) &= 0xFFEF;
	*(u8*)((u8*)arg0 + 0x1D) &= 0xBF;
	*(u8*)((u8*)arg0 + 0x1D) &= 0x7F;
	*(u8*)((u8*)arg0 + 0x1D) &= 0xDF;
	*(u8*)((u8*)arg0 + 0x1D) &= 0xF7;
	*(u8*)((u8*)arg0 + 0x1D) &= 0xFB;
	*(s16*)((u8*)arg0 + 0x238) = 0;
	*(s16*)((u8*)arg0 + 0x236) = 0xD;
	*(s16*)((u8*)arg0 + 0xC) = _gldialog_entrypoint_0();
	*(u8*)((u8*)arg0 + 0x1D) &= 0xFFFD;
	gcnewoption_entrypoint_40(arg0, 0x2C, 0x1C, 0x32, 1.0f, 1.0f);
	*(u8*)((u8*)arg0 + 0x250) = 0;
	*(s16*)((u8*)arg0 + 0xEC) = -1;
	*(s16*)((u8*)arg0 + 0xEE) = -1;
	*(s16*)((u8*)arg0 + 0x1DC) = 0xC;
	*(s16*)((u8*)arg0 + 0x1DE) = 0xC;
	*(s16*)((u8*)arg0 + 0x128) = 0xFF;
	*(s16*)((u8*)arg0 + 0x12A) = 0xFF;
	*(s16*)((u8*)arg0 + 0x12C) = 0xFF;
	*(s16*)((u8*)arg0 + 0x12E) = 0xFF;
	*(s16*)((u8*)arg0 + 0x130) = 0xFF;
	*(s16*)((u8*)arg0 + 0x132) = 0xFF;
	*(s16*)((u8*)arg0 + 0xB0) = 0;
	*(u8*)((u8*)arg0 + 0x218) = 0;
	*(s16*)((u8*)arg0 + 0xB2) = 0;
	*(u8*)((u8*)arg0 + 0x219) = 0;
	*(f32*)((u8*)arg0 + 0x18) = 0.0f;
	for (i = 2; i != 0x1E; i += 4) {
		*(s16*)((u8*)arg0 + i * 2 + 0xB0) = 0;
		*(s16*)((u8*)arg0 + i * 2 + 0xEC) = -1;
		*(s16*)((u8*)arg0 + i * 6 + 0x128) = 0xFF;
		*(s16*)((u8*)arg0 + i * 6 + 0x12A) = 0xFF;
		*(s16*)((u8*)arg0 + i * 6 + 0x12C) = 0xFF;
		*(s16*)((u8*)arg0 + i * 2 + 0x1DC) = 0xC;
		*(u8*)((u8*)arg0 + i + 0x218) = 0;
		*(s16*)((u8*)arg0 + i * 2 + 0xEE) = -1;
		*(s16*)((u8*)arg0 + i * 2 + 0xB2) = 0;
		*(s16*)((u8*)arg0 + i * 6 + 0x132) = 0xFF;
		*(s16*)((u8*)arg0 + i * 6 + 0x130) = 0xFF;
		*(s16*)((u8*)arg0 + i * 6 + 0x12E) = 0xFF;
		*(s16*)((u8*)arg0 + i * 2 + 0x1DE) = 0xC;
		*(u8*)((u8*)arg0 + i + 0x219) = 0;
		*(s16*)((u8*)arg0 + i * 2 + 0xF0) = -1;
		*(s16*)((u8*)arg0 + i * 2 + 0xB4) = 0;
		*(s16*)((u8*)arg0 + i * 6 + 0x138) = 0xFF;
		*(s16*)((u8*)arg0 + i * 6 + 0x136) = 0xFF;
		*(s16*)((u8*)arg0 + i * 6 + 0x134) = 0xFF;
		*(s16*)((u8*)arg0 + i * 2 + 0x1E0) = 0xC;
		*(u8*)((u8*)arg0 + i + 0x21A) = 0;
		*(s16*)((u8*)arg0 + i * 2 + 0xF2) = -1;
		*(s16*)((u8*)arg0 + i * 2 + 0xB6) = 0;
		*(s16*)((u8*)arg0 + i * 6 + 0x13E) = 0xFF;
		*(s16*)((u8*)arg0 + i * 6 + 0x13C) = 0xFF;
		*(s16*)((u8*)arg0 + i * 6 + 0x13A) = 0xFF;
		*(s16*)((u8*)arg0 + i * 2 + 0x1E2) = 0xC;
		*(u8*)((u8*)arg0 + i + 0x21B) = 0;
	}
}
#endif

void gcnewoption_entrypoint_6(Actor* arg0, s16 arg1) {
	OptionState* state;

	state = actor_getAdditionalMem(arg0, *(s16*)&arg1);
	gcnewoption_entrypoint_7(state);
	func_80100074(arg0, *(s16*)&arg1, 0);
}

void gcnewoption_entrypoint_7(OptionState* arg0) {
	if (arg0->unk0 != 0xD || *(s32*)((u8*)arg0 + 0x20) != 0) {
		func_8080103C_gcnewoption(arg0);
	}
	_gldbstring_entrypoint_2(*(s16*)((u8*)arg0 + 0x240));
}

void gcnewoption_entrypoint_8(OptionState* arg0, s32 arg1) {
	arg0->unk2 = arg1;
}

void gcnewoption_entrypoint_9(OptionState* arg0, s32 arg1) {
	arg0->unk4 = arg1;
}

void gcnewoption_entrypoint_10(OptionState* arg0, s32 arg1) {
	arg0->unk1C_0 = arg1;
}

void gcnewoption_entrypoint_11(OptionState* arg0) {
	arg0->unk0 = 1;
}

/* the 0x1C..0x1F flags are read as one 32-bit word by the original */
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/newoption/func_80800D28_gcnewoption.s")
#else
// NONMATCHING: the 0.1f/0.3f constants come from .rodata instead of the R_ labels, the loop pointers/constants occupy different saved registers (s0/s4/s5/s6/s7 vs s0/s4/s5/s6/s7 shifted by one), the zoombox pointer stays in $s0 instead of being reloaded from 0x3C each time, and the flag tests are `sll`+`bltz`/`bgez` vs the original's `sll`+`bgez` on a different shift
void func_80800D28_gcnewoption(OptionState* arg0) {
	s32 i;
	s32 z;

	for (i = 0; i < arg0->unk2; i++) {
		z = _gczoombox_entrypoint_5(
			(s32)((f32)(i + 1) * arg0->unk14 + (f32)*(s16*)((u8*)arg0 + 0x256)),
			*(s16*)((u8*)arg0 + 0x1DC + i * 2), 2,
			(*(u32*)((u8*)arg0 + 0x1C) >> 17) & 1, 0);
		*(s32*)((u8*)arg0 + 0x3C + i * 4) = z;
		_gczoombox_entrypoint_41((ZoomboxStruct*)z, 45.0f);
		_gczoombox_entrypoint_42(z, 0.3f);
		_gczoombox_entrypoint_26(z, *(s16*)((u8*)arg0 + 0x254),
		                        *(s32*)((u8*)arg0 + 0x258), *(s32*)((u8*)arg0 + 0x25C), 0);
		_gczoombox_entrypoint_44((ZoomboxStruct*)z, *(u8*)((u8*)arg0 + 0x1D) >> 7);
		_gczoombox_entrypoint_23((ZoomboxStruct*)z, (u32)*(s16*)((u8*)arg0 + 0x238) < 1);
		if (*(u32*)((u8*)arg0 + 0x1C) & 0x200000) {
			_gczoombox_entrypoint_20(z, 100.0f, 0, 2, 0.1f, 0, 0);
		}
		if ((*(u8*)((u8*)arg0 + 0x1C) & 7) == 3) {
			_gczoombox_entrypoint_41((ZoomboxStruct*)z, 1000.0f);
			_gczoombox_entrypoint_21(z, 0);
		}
		*(f32*)((u8*)arg0 + 0x80 + i * 4) = (f32)(i + 1) * arg0->unk14;
		*(s16*)((u8*)arg0 + 0x5A + i * 6) =
			*(s16*)((u8*)arg0 + 0x5C + i * 6) = *(s16*)((u8*)arg0 + 0x5E + i * 6) = 0xFF;
		*(s16*)((u8*)arg0 + 0x50 + i * 2) = -1;
		*(u8*)((u8*)arg0 + 0x78 + i) = *(s16*)((u8*)arg0 + 0x1DC + i * 2);
	}
	if ((*(u8*)((u8*)arg0 + 0x1C) & 7) == 3) {
		arg0->unk6 = -1;
	} else {
		arg0->unk6 = 0;
	}
	arg0->unk8 = 0;
	*(u8*)((u8*)arg0 + 0x1C) &= ~0x20;
	if (*(u32*)((u8*)arg0 + 0x1C) & 0x10000000) {
		*(s32*)((u8*)arg0 + 0x20) = 0;
	} else {
		*(s32*)((u8*)arg0 + 0x20) =
			_gczoombox_entrypoint_5(0x1C, *(s16*)((u8*)arg0 + 0x236), 0, 0, 0);
		if (!(*(u32*)((u8*)arg0 + 0x1C) & 0x100000)) {
			((u8*)arg0)[0x1D] |= 4;
			_gczoombox_entrypoint_8(*(s32*)((u8*)arg0 + 0x20),
			                        (s32)_gldbstring_entrypoint_1(*(u32**)((u8*)arg0 + 0x23C),
			                                                      *(s16*)((u8*)arg0 + 0x26)));
		}
		_gczoombox_entrypoint_23((ZoomboxStruct*)*(s32*)((u8*)arg0 + 0x20),
		                         (u32)*(s16*)((u8*)arg0 + 0x238) < 1);
		if (*(u32*)((u8*)arg0 + 0x1C) & 0x200000) {
			_gczoombox_entrypoint_20(*(s32*)((u8*)arg0 + 0x20), 30.0f, 0, 2, 0.1f, 0, 0);
		}
	}
	func_80802A9C_gcnewoption(arg0);
}
#endif

void func_8080103C_gcnewoption(OptionState* arg0) {
	s32 i;
	s32 p;

	for (i = 0; i < arg0->unk2; i++) {
		p = *(s32*)((u8*)arg0 + 0x3C + i * 4);
		if (p != 0) {
			_gczoombox_entrypoint_0(p);
			*(s32*)((u8*)arg0 + 0x3C + i * 4) = 0;
			*(s8*)((u8*)arg0 + 0x94 + i) = -1;
		}
	}
	p = *(s32*)((u8*)arg0 + 0x20);
	if (p != 0) {
		_gczoombox_entrypoint_0(p);
		*(s32*)((u8*)arg0 + 0x20) = 0;
		arg0->unk24 = 0xFF;
	}
}

void _gczoomboxdata_entrypoint_0(s32);

void func_808010E0_gcnewoption(OptionState* arg0, s32 arg1) {
	if (*(s16*)((u8*)arg0 + 0x238) == 0) {
		_gczoomboxdata_entrypoint_0(*(s16*)((u8*)arg0 + 0x1DC + arg1 * 2));
	}
}

s32 func_80801114_gcnewoption(OptionState* arg0) {
	if (arg0->unk6 <= 0) {
		return 0;
	}
	arg0->unk6--;
	if (func_80800038_gcnewoption(arg0, arg0->unk6) == -1) {
		arg0->unk8--;
		arg0->unkB--;
		if (arg0->unkB < 0) {
			arg0->unkB = arg0->unk2 - 1;
		}
	}
	return 1;
}

s32 func_80801190_gcnewoption(OptionState* arg0) {
	if (arg0->unk6 >= arg0->unk4 - 1) {
		return 0;
	}
	arg0->unk6++;
	if (func_80800038_gcnewoption(arg0, arg0->unk6) == -1) {
		arg0->unk8++;
		arg0->unkB++;
		if (arg0->unkB >= arg0->unk2) {
			arg0->unkB = 0;
		}
	}
	return 1;
}

void gcnewoption_entrypoint_12(OptionState* arg0, u32 optionIndex, s16 textIndex) {
	s16* p = (s16*)((u8*)arg0 + 0xEC + optionIndex * 2);

	if (*p != textIndex) {
		*p = textIndex;
	}
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/newoption/gcnewoption_entrypoint_13.s")
#else
// NONMATCHING: base pointer in $v0/$v1 swapped and the compared s16 in $v1 vs $v0; otherwise identical
void gcnewoption_entrypoint_13(OptionState* arg0, u32 arg1, s16* arg2) {
	s16* p = (s16*)((u8*)arg0 + arg1 * 6);

	if (arg2[0] != p[0x94] || arg2[1] != p[0x95] || arg2[2] != p[0x96]) {
		p[0x94] = arg2[0];
		p[0x95] = arg2[1];
		p[0x96] = arg2[2];
	}
}
#endif

void gcnewoption_entrypoint_14(OptionState* arg0, s16 arg1, s16 arg2, s16 arg3, f32 arg4) {
	arg0->unk26 = arg1;
	arg0->unk28 = arg2;
	arg0->unk2A = arg3;
	arg0->unk2C = arg4;
	arg0->unk30 = arg4;
}

void func_808012C8_gcnewoption(s32 arg0) {
	s32 id = 0;

	switch (arg0) {
	case 0:
		id = 0x96;
		break;
	case 1:
		id = 0x97;
		break;
	case -1:
		id = 0xF;
		break;
	}
	if (id != 0) {
		func_800FC6B0(id);
	}
}

typedef struct {
	u8 pad[0x248];
	void (*unk248)(s32);
	s32 unk24C;
} OptionCallbacks;

void gcnewoption_entrypoint_15(OptionState* arg0, OptionCallbacks* arg1, s32 arg2, s32 arg3) {
	if (arg3 == 1) {
		switch (*(s16*)((u8*)arg1 + 0xB0 + arg2 * 2)) {
		case 0:
			*(s16*)((u8*)arg1 + 0xB0 + arg2 * 2) = 1;
			arg1->unk248(arg1->unk24C);
			break;
		case 1:
			*(s16*)((u8*)arg1 + 0xB0 + arg2 * 2) = 0;
			arg1->unk248(arg1->unk24C);
			break;
		case -1:
			arg1->unk248(arg1->unk24C);
			break;
		}
		func_808012C8_gcnewoption(*(s16*)((u8*)arg1 + 0xB0 + arg2 * 2));
	} else {
		arg1->unk248(arg1->unk24C);
	}
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/newoption/gcnewoption_entrypoint_16.s")
#else
// NONMATCHING: one extra home-slot spill (sw a2,32(sp)) and the sw a0 spill sits before the branch
typedef struct {
	u8 pad[0x248];
	void (*unk248)(s32);
	s32 unk24C;
} LocalOptionCallbacks;

void gcnewoption_entrypoint_16(OptionState* arg0, LocalOptionCallbacks* arg1, s32 arg2, s32 arg3) {
	if (arg3 != 1) {
		arg1->unk248(arg1->unk24C);
	}
}
#endif

s32 gcnewoption_entrypoint_17(OptionState* arg0, s32 arg1) {
	return (u32)(&arg0->unkB0)[arg1] < 1;
}

s32 gcnewoption_entrypoint_18(OptionState* arg0, s32 arg1) {
	return (&arg0->unkB0)[arg1] == 1;
}

s32 gcnewoption_entrypoint_19(OptionState* arg0, s32 arg1) {
	return (&arg0->unkB0)[arg1] == -1;
}

s32 gcnewoption_entrypoint_20(OptionState* arg0, s32 arg1) {
	return *(s16*)((u8*)arg0 + 0xB0 + arg1 * 2);
}

void gcnewoption_entrypoint_21(OptionState* arg0, s32 arg1) {
	*(s16*)((u8*)arg0 + 0xB0 + arg1 * 2) = 0;
}

void gcnewoption_entrypoint_22(OptionState* arg0, s32 arg1) {
	*(s16*)((u8*)arg0 + 0xB0 + arg1 * 2) = 1;
}

void gcnewoption_entrypoint_23(OptionState* arg0, s32 arg1) {
	*(s16*)((u8*)arg0 + 0xB0 + arg1 * 2) = -1;
}

void gcnewoption_entrypoint_24(OptionState* arg0, s32 arg1, s32 arg2) {
	(&arg0->unkB0)[arg1] = arg2;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/newoption/gcnewoption_entrypoint_25.s")
#else
// NONMATCHING: register allocation of the two lbu/ori temporaries differs (t8/t9/t0 vs t9/t0)
void gcnewoption_entrypoint_25(OptionState* arg0, s32 arg1) {
	if (arg1 != 0) {
		((u8*)arg0)[0x1D] &= ~0x40;
	} else {
		((u8*)arg0)[0x1D] |= 0x40;
	}
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/newoption/gcnewoption_entrypoint_26.s")
#else
// NONMATCHING: $s0/$s1 swapped, spill order and the arg1!=0 test order differ
void gcnewoption_entrypoint_26(OptionState* arg0, s32 arg1) {
	s32 i;
	s32 idx;
	s32 p;
	s32 flag;

	if (arg1 != 0) {
		((u8*)arg0)[0x1D] &= ~0x80;
	} else {
		((u8*)arg0)[0x1D] |= 0x80;
	}
	for (i = 0; i < arg0->unk2; i++) {
		idx = func_80800000_gcnewoption(arg0, i);
		p = *(s32*)((u8*)arg0 + 0x3C + idx * 4);
		if (p != 0) {
			flag = 1;
			if (arg1 != 0) {
				flag = 0;
			}
			_gczoombox_entrypoint_44((ZoomboxStruct*)p, flag);
		}
	}
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/newoption/gcnewoption_entrypoint_27.s")
#else
// NONMATCHING: sel spills to sp+0x24 instead of sp+0x20 (same frame size)
void gcnewoption_entrypoint_27(OptionState* arg0, s32 arg1, s32 arg2) {
	s32 sel;

	*(u8*)((u8*)arg0 + 0x218 + arg1) = arg2;
	sel = func_80800038_gcnewoption(arg0, arg1);
	func_80800000_gcnewoption(arg0, sel);
	if (sel != -1) {
		sel = func_80800000_gcnewoption(arg0, sel);
		if (*(void**)((u8*)arg0 + 0x3C + sel * 4) != NULL) {
			_gczoombox_entrypoint_40(*(ZoomboxStruct**)((u8*)arg0 + 0x3C + sel * 4), arg2);
		}
	}
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/newoption/gcnewoption_entrypoint_28.s")
#else
// NONMATCHING: 0.1f lands in a different .rodata slot and the bitfield scratch regs are t6/t7 vs t7/t8
void gcnewoption_entrypoint_28(OptionState* arg0) {
	s32 i;
	s32 p;

	gcnewoption_entrypoint_42(arg0, 0.1f);
	((u8*)arg0)[0x1D] |= 0x20;
	p = *(s32*)((u8*)arg0 + 0x20);
	if (p != 0) {
		_gczoombox_entrypoint_20(p, 30.0f, 0, 2, 0.1f, 0, 0);
	}
	for (i = 0; i < arg0->unk2; i++) {
		p = *(s32*)((u8*)arg0 + 0x3C + i * 4);
		if (p != 0) {
			_gczoombox_entrypoint_20(p, 100.0f, 0, 2, 0.1f, 0, 0);
		}
	}
}
#endif

void gcnewoption_entrypoint_29(OptionState* arg0, s32 arg1) {
	arg0->unk1D_3 = arg1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/newoption/gcnewoption_entrypoint_30.s")
#else
// NONMATCHING: stack layout of the buffer/pointer, register choice and one delay-slot fill differ
void gcnewoption_entrypoint_30(OptionState* arg0, s16* arg1) {
	s16 buf[30];
	s16* p;
	s16* q;
	s32 i;
	s32 j;
	s32 found;
	s32 r;
	u16 v;

	p = buf;
	for (i = 0; i < arg0->unk4; i++) {
		do {
			found = 0;
			r = rand_iBounded(12, 210);
			if (_gczoomboxdata_entrypoint_6(r) == 0) {
				continue;
			}
			v = _gczoomboxdata_entrypoint_5(r);
			if (v == _gczoomboxdata_entrypoint_5(*(s16*)((u8*)arg0 + 0x236))) {
				continue;
			}
			if (arg1 != 0) {
				found = 1;
				if (arg1[0] != -1) {
					q = arg1;
					do {
						if (v == _gczoomboxdata_entrypoint_5(*q)) {
							found = 0;
							break;
						}
						q++;
					} while (*q != -1);
				}
			}
			if (found == 0) {
				continue;
			}
			j = i - 1;
			if (j >= 0) {
				q = &buf[j];
				do {
					if (v == _gczoomboxdata_entrypoint_5(*q)) {
						found = 0;
						break;
					}
					q--;
				} while (q >= buf);
			}
		} while (found == 0);
		gcnewoption_entrypoint_31(arg0, i, r);
		*p++ = r;
	}
}
#endif

void gcnewoption_entrypoint_31(OptionState* arg0, s32 arg1, s16 arg2) {
	*(s16*)((u8*)arg0 + 0x1DC + arg1 * 2) = arg2;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/newoption/gcnewoption_entrypoint_32.s")
#else
// NONMATCHING: the original spills $a1 and sign-extends before saving $ra; ours saves $ra first
void _gczoombox_entrypoint_37(s32);

void gcnewoption_entrypoint_32(OptionState* arg0, s16 arg1) {
	*(s16*)((u8*)arg0 + 0x236) = arg1;
	_gczoombox_entrypoint_37(*(s32*)((u8*)arg0 + 0x20));
}
#endif

void gcnewoption_entrypoint_33(OptionState* arg0) {
	s32 i;

	*(s16*)((u8*)arg0 + 0x238) = 1;
	if (*(void**)((u8*)arg0 + 0x20) != NULL) {
		_gczoombox_entrypoint_23(*(ZoomboxStruct**)((u8*)arg0 + 0x20), 0);
	}
	for (i = 0; i < arg0->unk2; i++) {
		_gczoombox_entrypoint_23(*(ZoomboxStruct**)((u8*)arg0 + 0x3C + i * 4), 0);
	}
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/newoption/gcnewoption_entrypoint_34.s")
#else
// NONMATCHING: the lbu/ori/sb bitfield scratch registers are t6/t7 vs t7/t8
void gcnewoption_entrypoint_34(OptionState* arg0, s16 arg1) {
	if (*(s32*)((u8*)arg0 + 0x20) == 0) {
		return;
	}
	_gczoombox_entrypoint_32(*(s32*)((u8*)arg0 + 0x20));
	_gczoombox_entrypoint_8(*(s32*)((u8*)arg0 + 0x20),
	                        (s32)_gldbstring_entrypoint_1(*(u32**)((u8*)arg0 + 0x23C), arg1));
	((u8*)arg0)[0x1D] |= 0x4;
	arg0->unk30 = arg0->unk2C;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/newoption/func_808019D0_gcnewoption.s")
#else
// NONMATCHING: the zoombox pointer is kept in $s4 vs $a0/$s0/$s1 and one delay slot is filled differently
typedef struct {
	u8 pad[0x1C];
	u32 unk1C_5 : 3;
	u32 unk1C_4 : 1;
	u32 unk1C_3 : 1;
	u32 unk1C_0 : 3;
	u32 unk1D_7 : 1;
	u32 unk1D_6 : 1;
	u32 unk1D_5 : 1;
	u32 unk1D_4 : 1;
	u32 unk1D_3 : 1;
	u32 unk1D_2 : 1;
	u32 unk1D_1 : 1;
	u32 unk1D_0 : 1;
	u32 unk1E;
	u32 unk1F;
} OptionFlagsWord;

void func_808019D0_gcnewoption(OptionState* arg0) {
	OptionFlagsWord* f = (OptionFlagsWord*)arg0;
	s32 i;
	s32 sel;
	s32 idx;
	s32 p;
	s32 st;
	s32 on;

	if (!f->unk1D_6) {
		sel = func_80800038_gcnewoption(arg0, arg0->unk6);
		for (i = 0; i < arg0->unk2; i++) {
			idx = func_80800000_gcnewoption(arg0, i);
			p = func_80800070_gcnewoption(arg0, i);
			func_808027DC_gcnewoption(arg0, i);
			if (f->unk1D_3) {
				on = 0;
				if (sel == i) {
					on = 1;
				}
				_gczoombox_entrypoint_40(*(ZoomboxStruct**)((u8*)arg0 + 0x3C + idx * 4), on);
			} else {
				_gczoombox_entrypoint_40(*(ZoomboxStruct**)((u8*)arg0 + 0x3C + idx * 4),
				                         *(u8*)((u8*)arg0 + 0x218 + p));
			}
			if (sel == i) {
				if (_gczoombox_entrypoint_22(*(ZoomboxStruct**)((u8*)arg0 + 0x3C + idx * 4)) == 0) {
					func_808010E0_gcnewoption(arg0, p);
				}
			}
			on = 0;
			if (sel == i) {
				on = 1;
			}
			_gczoombox_entrypoint_21(*(s32*)((u8*)arg0 + 0x3C + idx * 4), sel == i);
			_gczoombox_entrypoint_4(*(s32*)((u8*)arg0 + 0x3C + idx * 4));
		}
		func_80801B5C_gcnewoption(arg0);
	}
	p = *(s32*)((u8*)arg0 + 0x20);
	if (p != 0) {
		st = _gczoombox_entrypoint_3(p);
		_gczoombox_entrypoint_4(p);
		if (arg0->unk0 == 3 || arg0->unk0 == 4 || arg0->unk0 == 5) {
			arg0->unk24 = st;
		}
	}
	arg0->unkC = _gldialog_entrypoint_0();
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/newoption/func_80801B5C_gcnewoption.s")
#else
// NONMATCHING: 1.9f/0.66f land in .rodata instead of the R_ labels, the float scratch registers differ ($f20-$f30), the s16 store-back round-trip (`sh`/`lh` at 0x34) is folded out by the compiler, and a couple of blocks are scheduled differently
void func_80801B5C_gcnewoption(OptionState* arg0) {
	s32 i;
	s32 idx;
	s32 v;
	f32 pos;
	f32 t;

	for (i = 0; i < arg0->unk2; i++) {
		idx = func_80800000_gcnewoption(arg0, i);
		t = (f32)(i + 1) * arg0->unk14;
		pos = *(f32*)((u8*)arg0 + 0x80 + idx * 4);
		if (arg0->unk14 * 1.9f < t - pos) {
			*(f32*)((u8*)arg0 + 0x80 + idx * 4) = (f32)(arg0->unk2 + 1) * arg0->unk14;
			_gczoombox_entrypoint_28(*(s32*)((u8*)arg0 + 0x3C + idx * 4), 0);
			*(s16*)((u8*)arg0 + 0x34) = 0xFF;
		} else if (t - pos < -(arg0->unk14 * 1.9f)) {
			*(f32*)((u8*)arg0 + 0x80 + idx * 4) = 0.0f;
			_gczoombox_entrypoint_28(*(s32*)((u8*)arg0 + 0x3C + idx * 4), 0);
			*(s16*)((u8*)arg0 + 0x34) = 0xFF;
		}
		if (*(s16*)((u8*)arg0 + 0x34) >= 20.0f) {
			*(s16*)((u8*)arg0 + 0x34) = *(s16*)((u8*)arg0 + 0x34) - 20.0f;
		}
		pos = *(f32*)((u8*)arg0 + 0x80 + idx * 4);
		if (arg0->unk14 * 0.66f < pos && pos < arg0->unk14 * ((f32)arg0->unk2 + 0.66f)) {
			v = _gczoombox_entrypoint_29(*(s32*)((u8*)arg0 + 0x3C + idx * 4));
			if (v < 0xEC) {
				_gczoombox_entrypoint_28(*(s32*)((u8*)arg0 + 0x3C + idx * 4), (s16)(v + 0x14));
			}
		} else {
			v = _gczoombox_entrypoint_29(*(s32*)((u8*)arg0 + 0x3C + idx * 4));
			if (v >= 0x14) {
				_gczoombox_entrypoint_28(*(s32*)((u8*)arg0 + 0x3C + idx * 4), (s16)(v - 0x14));
			}
		}
		if (t != pos) {
			if (t < pos) {
				*(f32*)((u8*)arg0 + 0x80 + idx * 4) = pos - 4.0f;
				if (*(f32*)((u8*)arg0 + 0x80 + idx * 4) <= t) {
					*(f32*)((u8*)arg0 + 0x80 + idx * 4) = t;
				} else {
					((u8*)arg0)[0x1C] |= 0x80;
				}
			} else if (pos < t) {
				*(f32*)((u8*)arg0 + 0x80 + idx * 4) = pos + 4.0f;
				if (*(f32*)((u8*)arg0 + 0x80 + idx * 4) >= t) {
					*(f32*)((u8*)arg0 + 0x80 + idx * 4) = t;
				} else {
					((u8*)arg0)[0x1C] |= 0x80;
				}
			}
			pos = *(f32*)((u8*)arg0 + 0x80 + idx * 4);
			_gczoombox_entrypoint_38(*(s32*)((u8*)arg0 + 0x3C + idx * 4),
			                         (s32)(pos + *(s16*)((u8*)arg0 + 0x256)));
		}
	}
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/newoption/func_80801E68_gcnewoption.s")
#else
// NONMATCHING: one more saved register (s7), frame 0x48 vs 0x50, the loop base/counter live in s1/s3 vs s3/s0, ret spills to 0x44 vs 0x48, and st spills around the _gczoombox_entrypoint_11 call
s32 func_80801E68_gcnewoption(OptionState* arg0) {
	s32 ret;
	s32 i;
	s32 st;
	s32 p;

	ret = 1;
	for (i = 0; i < arg0->unk2; i++) {
		st = _gczoombox_entrypoint_3(*(s32*)((u8*)arg0 + 0x3C + i * 4));
		if (st == 0) {
			if (i == 0) {
				p = *(s32*)((u8*)arg0 + 0x20);
				if (p != 0) {
					if (_gczoombox_entrypoint_3(p) != 1 &&
					    _gczoombox_entrypoint_3(p) != 2 &&
					    _gczoombox_entrypoint_3(p) != 3 &&
					    !timer_reachedZero((f32*)((u8*)arg0 + 0x38))) {
						goto after;
					}
				}
				_gczoombox_entrypoint_9(*(s32*)((u8*)arg0 + 0x3C + i * 4));
				if (*(f32*)((u8*)arg0 + 0x9C + i * 4) == 0.0f) {
					*(f32*)((u8*)arg0 + 0x9C + i * 4) = *(f32*)((u8*)arg0 + 0x18);
				}
			} else {
				p = *(s32*)((u8*)arg0 + 0x38 + i * 4);
				if (_gczoombox_entrypoint_3(p) != 1 &&
				    _gczoombox_entrypoint_3(p) != 2 &&
				    _gczoombox_entrypoint_3(p) != 3 &&
				    !timer_reachedZero((f32*)((u8*)arg0 + 0x98 + i * 4))) {
					goto after;
				}
				_gczoombox_entrypoint_9(*(s32*)((u8*)arg0 + 0x3C + i * 4));
				if (*(f32*)((u8*)arg0 + 0x9C + i * 4) == 0.0f) {
					*(f32*)((u8*)arg0 + 0x9C + i * 4) = *(f32*)((u8*)arg0 + 0x18);
				}
			}
		} else if (st == 1) {
			_gczoombox_entrypoint_11(*(s32*)((u8*)arg0 + 0x3C + i * 4));
			*(u8*)((u8*)arg0 + 0x94 + i) = st;
		} else if (st == 2) {
			*(u8*)((u8*)arg0 + 0x94 + i) = st;
		} else if (st == 3) {
			*(u8*)((u8*)arg0 + 0x94 + i) = st;
		}
	after:
		if (*(s8*)((u8*)arg0 + 0x94 + i) <= 0) {
			ret = 0;
		}
	}
	p = *(s32*)((u8*)arg0 + 0x20);
	if (p != 0) {
		st = _gczoombox_entrypoint_3(p);
		if (st == 0) {
			ret = 0;
			if (st != arg0->unk24) {
				_gczoombox_entrypoint_9(*(s32*)((u8*)arg0 + 0x20));
				_gczoombox_entrypoint_11(*(s32*)((u8*)arg0 + 0x20));
				if (*(f32*)((u8*)arg0 + 0x38) == 0.0f) {
					*(f32*)((u8*)arg0 + 0x38) = *(f32*)((u8*)arg0 + 0x18);
				}
			}
		}
		arg0->unk24 = st;
	}
	return ret;
}
#endif

void _gczoombox_entrypoint_33(s32);
void _gczoombox_entrypoint_10(s32);
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/newoption/func_808020C4_gcnewoption.s")
#else
// NONMATCHING: s3/s4 swapped, delay slots/scheduling and shared tails differ, jump tables in .rodata
s32 func_808020C4_gcnewoption(OptionState* arg0) {
	s32 ret;
	s32 busy;
	s32 i;
	s32 st;

	ret = 1;
	busy = 0;
	for (i = 0; i < arg0->unk2; i++) {
		st = _gczoombox_entrypoint_3(*(s32*)((u8*)arg0 + 0x3C + i * 4));
		if (st == 0 || st == 2 || st == 3) {
			busy = 1;
		}
	}
	if (*(s32*)((u8*)arg0 + 0x20) != 0) {
		st = _gczoombox_entrypoint_3(*(s32*)((u8*)arg0 + 0x20));
		if (st == 0 || st == 2 || st == 3) {
			busy = 1;
		}
	}
	for (i = 0; i < arg0->unk2; i++) {
		st = _gczoombox_entrypoint_3(*(s32*)((u8*)arg0 + 0x3C + i * 4));
		switch (st) {
		case 0:
		case 2:
		case 3:
			ret = 0;
			if (st != *(s8*)((u8*)arg0 + 0x94 + i)) {
				_gczoombox_entrypoint_33(*(s32*)((u8*)arg0 + 0x3C + i * 4));
			}
			*(u8*)((u8*)arg0 + 0x94 + i) = st;
			break;
		case 4:
			ret = 0;
			if (busy == 0) {
				if (st != *(s8*)((u8*)arg0 + 0x94 + i)) {
					_gczoombox_entrypoint_10(*(s32*)((u8*)arg0 + 0x3C + i * 4));
				}
				*(u8*)((u8*)arg0 + 0x94 + i) = st;
			}
			break;
		case 5:
			*(u8*)((u8*)arg0 + 0x94 + i) = st;
			break;
		case 1:
		default:
			*(u8*)((u8*)arg0 + 0x94 + i) = st;
			break;
		}
	}
	if (*(s32*)((u8*)arg0 + 0x20) != 0) {
		st = _gczoombox_entrypoint_3(*(s32*)((u8*)arg0 + 0x20));
		switch (st) {
		case 0:
		case 2:
		case 3:
			ret = 0;
			if (st != arg0->unk24) {
				_gczoombox_entrypoint_33(*(s32*)((u8*)arg0 + 0x20));
			}
			arg0->unk24 = st;
			break;
		case 4:
			ret = 0;
			if (st != arg0->unk24) {
				_gczoombox_entrypoint_10(*(s32*)((u8*)arg0 + 0x20));
			}
			arg0->unk24 = st;
			break;
		case 1:
		case 5:
		case 6:
		default:
			arg0->unk24 = st;
			break;
		}
	}
	return ret;
}
#endif

void _gczoombox_entrypoint_12(s32);
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/newoption/func_808022E0_gcnewoption.s")
#else
// NONMATCHING: s2/s3 swapped, switch tail for case 5 and default merged (original has two), jump table in .rodata
s32 func_808022E0_gcnewoption(OptionState* arg0) {
	s32 i;
	s32 ret;
	s32 idx;
	s32 st;

	ret = 1;
	for (i = 0; i < arg0->unk2; i++) {
		if (func_80800070_gcnewoption(arg0, i) == arg0->unk6) {
			continue;
		}
		idx = func_80800000_gcnewoption(arg0, i);
		st = _gczoombox_entrypoint_3(*(s32*)((u8*)arg0 + 0x3C + idx * 4));
		switch (st) {
		case 0:
		case 2:
		case 3:
			ret = 0;
			if (st != *(s8*)((u8*)arg0 + 0x94 + idx)) {
				_gczoombox_entrypoint_12(*(s32*)((u8*)arg0 + 0x3C + idx * 4));
				_gczoombox_entrypoint_10(*(s32*)((u8*)arg0 + 0x3C + idx * 4));
			}
			break;
		case 4:
			if (st != *(s8*)((u8*)arg0 + 0x94 + idx)) {
				_gczoombox_entrypoint_10(*(s32*)((u8*)arg0 + 0x3C + idx * 4));
			}
			break;
		case 1:
		case 5:
		default:
			break;
		}
		*(u8*)((u8*)arg0 + 0x94 + idx) = st;
	}
	return ret;
}
#endif

void _gczoombox_entrypoint_33(s32);
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/newoption/func_8080241C_gcnewoption.s")
#else
// NONMATCHING: switch cases 4/5 and default share one tail (original has two) and jump table is in .rodata instead of its own label
s32 func_8080241C_gcnewoption(OptionState* arg0) {
	s32 i;
	s32 ret;
	s32 idx;
	s32 st;

	ret = 1;
	for (i = 0; i < arg0->unk2; i++) {
		if (func_80800070_gcnewoption(arg0, i) == arg0->unk6) {
			continue;
		}
		idx = func_80800000_gcnewoption(arg0, i);
		st = _gczoombox_entrypoint_3(*(s32*)((u8*)arg0 + 0x3C + idx * 4));
		switch (st) {
		case 0:
		case 2:
		case 3:
			ret = 0;
			if (st != *(s8*)((u8*)arg0 + 0x94 + idx)) {
				_gczoombox_entrypoint_33(*(s32*)((u8*)arg0 + 0x3C + idx * 4));
				*(s16*)((u8*)arg0 + 0x50 + idx * 2) = -1;
			}
			break;
		case 1:
		case 4:
		case 5:
		default:
			break;
		}
		*(u8*)((u8*)arg0 + 0x94 + idx) = st;
	}
	return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/newoption/func_80802534_gcnewoption.s")
#else
// NONMATCHING: same instructions, but one branch delay slot is a nop instead of addu s1,s2,s0
s32 func_80802534_gcnewoption(OptionState* arg0) {
	s32 i;
	s32 ret;
	s32 sel;
	s32 st;

	ret = 1;
	for (i = 0; i < arg0->unk2; i++) {
		if (func_80800070_gcnewoption(arg0, i) != arg0->unk6) {
			sel = func_80800000_gcnewoption(arg0, i);
			st = _gczoombox_entrypoint_3(*(s32*)((u8*)arg0 + 0x3C + sel * 4));
			switch (st) {
			case 0:
				ret = 0;
				if (st != *(s8*)((u8*)arg0 + 0x94 + sel)) {
					_gczoombox_entrypoint_9(*(s32*)((u8*)arg0 + 0x3C + sel * 4));
					_gczoombox_entrypoint_11(*(s32*)((u8*)arg0 + 0x3C + sel * 4));
				}
				break;
			case 2:
				break;
			case 4:
				ret = 0;
				if (st != *(s8*)((u8*)arg0 + 0x94 + sel)) {
					_gczoombox_entrypoint_11(*(s32*)((u8*)arg0 + 0x3C + sel * 4));
				}
				break;
			}
			*(s8*)((u8*)arg0 + 0x94 + sel) = st;
		}
	}
	return ret;
}
#endif

void _gczoombox_entrypoint_34(s32);
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/newoption/func_80802674_gcnewoption.s")
#else
// NONMATCHING: case 5/6 tail merged with default tail (original has two); jump tables in .rodata instead of own labels
s32 func_80802674_gcnewoption(OptionState* arg0) {
	s32 ret;
	s32 sel;
	s32 st;

	ret = 1;
	sel = func_80800000_gcnewoption(arg0, func_80800038_gcnewoption(arg0, arg0->unk6));
	st = _gczoombox_entrypoint_3(*(s32*)((u8*)arg0 + 0x3C + sel * 4));
	switch (st) {
	case 0:
	case 3:
		if (st != *(s8*)((u8*)arg0 + 0x94 + sel)) {
			_gczoombox_entrypoint_34(*(s32*)((u8*)arg0 + 0x3C + sel * 4));
		}
		ret = 0;
		break;
	case 4:
		if (st != *(s8*)((u8*)arg0 + 0x94 + sel)) {
			_gczoombox_entrypoint_10(*(s32*)((u8*)arg0 + 0x3C + sel * 4));
		}
		ret = 0;
		break;
	case 1:
	case 2:
	case 5:
	case 6:
	default:
		break;
	}
	*(u8*)((u8*)arg0 + 0x94 + sel) = st;
	if (*(s32*)((u8*)arg0 + 0x20) != 0) {
		st = _gczoombox_entrypoint_3(*(s32*)((u8*)arg0 + 0x20));
		switch (st) {
		case 0:
		case 2:
		case 3:
		case 6:
			ret = 0;
			if (st != arg0->unk24) {
				_gczoombox_entrypoint_34(*(s32*)((u8*)arg0 + 0x20));
			}
			break;
		case 4:
			ret = 0;
			if (st != arg0->unk24) {
				_gczoombox_entrypoint_10(*(s32*)((u8*)arg0 + 0x20));
			}
			break;
		case 1:
		case 5:
		default:
			break;
		}
		arg0->unk24 = st;
	}
	return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/newoption/func_808027DC_gcnewoption.s")
#else
// NONMATCHING: addu operand order (t9,s0 vs s0,t9) after second func_80800000 call
void func_808027DC_gcnewoption(OptionState* arg0, s32 arg1) {
	s32 v1;
	s32 v2;
	s32 t;
	s32 dlg;

	v1 = func_80800070_gcnewoption(arg0, arg1);
	v2 = func_80800000_gcnewoption(arg0, arg1);
	t = *(s16*)((u8*)arg0 + 0xEC + v1 * 2);
	dlg = _gldialog_entrypoint_0();
	if (t == *(s16*)((u8*)arg0 + 0x50 + func_80800000_gcnewoption(arg0, arg1) * 2)
	    && *(s16*)((u8*)arg0 + 0x5A + v2 * 6) == *(s16*)((u8*)arg0 + 0x128 + v1 * 6)
	    && *(s16*)((u8*)arg0 + 0x5C + v2 * 6) == *(s16*)((u8*)arg0 + 0x12A + v1 * 6)
	    && *(s16*)((u8*)arg0 + 0x5E + v2 * 6) == *(s16*)((u8*)arg0 + 0x12C + v1 * 6)
	    && *(u8*)((u8*)arg0 + 0x78 + v2) == *(s16*)((u8*)arg0 + 0x1DC + v1 * 2)
	    && dlg == *(s16*)((u8*)arg0 + 0xC)) {
		return;
	}
	_gczoombox_entrypoint_32(*(s32*)((u8*)arg0 + 0x3C + v2 * 4));
	_gczoombox_entrypoint_27(*(ZoomboxStruct**)((u8*)arg0 + 0x3C + v2 * 4), (s16*)((u8*)arg0 + 0x128 + v1 * 6));
	_gczoombox_entrypoint_8(*(s32*)((u8*)arg0 + 0x3C + v2 * 4),
	                        (s32)_gldbstring_entrypoint_1(*(u32**)((u8*)arg0 + 0x23C), t));
	_gczoombox_entrypoint_40(*(ZoomboxStruct**)((u8*)arg0 + 0x3C + v2 * 4),
	                         *(u8*)((u8*)arg0 + 0x218 + v1));
	_gczoombox_entrypoint_36(*(s32*)((u8*)arg0 + 0x3C + v2 * 4), *(s16*)((u8*)arg0 + 0x1DC + v1 * 2));
	*(s16*)((u8*)arg0 + 0x50 + v2 * 2) = t;
	*(s16*)((u8*)arg0 + 0x5A + v2 * 6) = *(s16*)((u8*)arg0 + 0x128 + v1 * 6);
	*(s16*)((u8*)arg0 + 0x5C + v2 * 6) = *(s16*)((u8*)arg0 + 0x12A + v1 * 6);
	*(s16*)((u8*)arg0 + 0x5E + v2 * 6) = *(s16*)((u8*)arg0 + 0x12C + v1 * 6);
	*(u8*)((u8*)arg0 + 0x78 + v2) = *(s16*)((u8*)arg0 + 0x1DC + v1 * 2);
}
#endif

void func_80802998_gcnewoption(OptionState* arg0) {
	s16 sel;
	s32 p;

	p = *(s32*)((u8*)arg0 + 0x20);
	if (p == 0) {
		return;
	}
	if (arg0->unk28 == 0 && arg0->unk2A == 0) {
		return;
	}
	if (arg0->unk30 <= 0.0f) {
		sel = arg0->unk26 + 1;
		if (arg0->unk2A < sel) {
			sel = arg0->unk28 - 1;
		}
		_gczoombox_entrypoint_32(p);
		_gczoombox_entrypoint_8(*(s32*)((u8*)arg0 + 0x20),
		                        (s32)_gldbstring_entrypoint_1(*(u32**)((u8*)arg0 + 0x23C), sel));
		arg0->unk1D_2 = 1;
		arg0->unk26 = sel;
		arg0->unk30 = arg0->unk2C;
	} else if (_gczoombox_entrypoint_3(p) == 3) {
		arg0->unk30 -= time_getDelta();
	}
}

void func_80802A9C_gcnewoption(OptionState* arg0) {
	s32 i;

	for (i = 0; i < arg0->unk2; i++) {
		*(s8*)((u8*)arg0 + 0x94 + i) = -1;
	}
	arg0->unk24 = 0xFF;
}

typedef struct {
    s16 unk0;
    s16 unk2;
} GcNewOptionPair;

void gcnewoption_entrypoint_35(OptionState* arg0, void* arg1, s32 arg2, s32 arg3) {
	GcNewOptionPair pair;

	pair.unk0 = arg2;
	pair.unk2 = arg3;
	func_80101074(arg1);
	func_8010114C((Unk80132ED0*)arg0, 0x20, *(s32*)&pair);
}

void gcnewoption_entrypoint_36(OptionState* arg0) {
	arg0->unk1C_4 = 1;
}

void func_80802B24_gcnewoption(OptionState* arg0, s32 arg1)
{
	if (arg1 != 0)
	{
		arg0->unk1C_3 = 1;
		return;
	}
	arg0->unk1C_3 = 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/newoption/gcnewoption_entrypoint_37.s")
#else
// NONMATCHING: lbu/ori/sb and li/sh scratch registers are one number lower than the original
u32 gcnewoption_entrypoint_37(OptionState* arg0, u32 arg1) {
	if (arg0->unk0 == 5 || arg0->unk0 == 4) {
		if (arg1 != 0) {
			((u8*)arg0)[0x1C] |= 0x20;
		} else {
			((u8*)arg0)[0x1C] &= ~0x20;
		}
		func_80802A9C_gcnewoption(arg0);
		arg0->unk0 = 6;
		return 1;
	}
	return 0;
}
#endif

s32 gcnewoption_entrypoint_38(OptionState* arg0, s32 arg1) {
	s32 idx;

	if (arg0->unk0 == 5 || arg0->unk0 == 0xA) {
		idx = func_80800000_gcnewoption(arg0, func_80800038_gcnewoption(arg0, arg0->unk6));
		func_80802A9C_gcnewoption(arg0);
		arg0->unk0 = 9;
		func_80802B24_gcnewoption(arg0, 1);
		if (arg1 != 0) {
			_gczoombox_entrypoint_41(*(ZoomboxStruct**)((u8*)arg0 + 0x3C + idx * 4), 1000.0f);
		}
		return 1;
	}
	return 0;
}

s32 gcnewoption_entrypoint_39(OptionState* arg0) {
	s32 idx;

	if (arg0->unk0 == 5 || arg0->unk0 == 9) {
		idx = func_80800000_gcnewoption(arg0, func_80800038_gcnewoption(arg0, arg0->unk6));
		func_80802A9C_gcnewoption(arg0);
		arg0->unk0 = 0xA;
		_gczoombox_entrypoint_41(*(ZoomboxStruct**)((u8*)arg0 + 0x3C + idx * 4), 45.0f);
		return 1;
	}
	return 0;
}

void gcnewoption_entrypoint_40(OptionState* arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4, f32 arg5) {
	arg0->unk254 = arg1;
	arg0->unk256 = arg2;
	arg0->unk14 = arg3;
	arg0->unk258 = arg4;
	arg0->unk25C = arg5;
}

void gcnewoption_entrypoint_41(OptionState* arg0, s32 arg1) {
	arg0->unk6 = arg1;
	arg0->unkB = 0;
	arg0->unk8 = arg1 - (arg0->unk2 - 1) / 2;
	if (arg0->unk8 < 0) {
		arg0->unk8 = 0;
	}
	if (arg0->unk4 - arg0->unk2 < arg0->unk8) {
		arg0->unk8 = arg0->unk4 - arg0->unk2;
	}
	func_808010E0_gcnewoption(arg0, arg1);
}

void gcnewoption_entrypoint_42(OptionState* arg0, f32 arg1) {
	arg0->unk18 = arg1;
}

u32 gcnewoption_entrypoint_43(OptionState* arg0, u32 arg1, s32 arg2) {
	s32 sel = func_80800038_gcnewoption(arg0, arg1);
	s32 idx;

	if (sel != -1) {
		idx = func_80800000_gcnewoption(arg0, sel);
		_gczoombox_entrypoint_21((s32)*(void**)((u8*)arg0 + 0x3C + idx * 4), arg2);
		return 1;
	}
	return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/newoption/gcnewoption_entrypoint_44.s")
#else
// NONMATCHING: float literals land in different .rodata slots and the flags word loads to v0 vs v1
typedef struct {
	u8 pad[0x1C];
	u32 unk1C_5 : 3;
	u32 unk1C_4 : 1;
	u32 unk1C_3 : 1;
	u32 unk1C_0 : 3;
	u32 unk1D_7 : 2;
	u32 unk1D_5 : 1;
	u32 unk1D_4 : 1;
	u32 unk1D_3 : 1;
	u32 unk1D_2 : 1;
	u32 unk1D_1 : 1;
	u32 unk1D_0 : 1;
} OptionFlags32;

void gcnewoption_entrypoint_44(OptionState* arg0, s32 arg1) {
	OptionFlags32* f = (OptionFlags32*)arg0;

	arg0->unk1D_4 = arg1;
	if (arg1 != 0) {
		_gczoombox_entrypoint_20(*(s32*)((u8*)arg0 + 0x20), 0.0f, 0, 2, 0.1f, 0, 0);
		return;
	}
	if (!f->unk1D_2) {
		_gczoombox_entrypoint_32(*(s32*)((u8*)arg0 + 0x20));
		_gczoombox_entrypoint_8(*(s32*)((u8*)arg0 + 0x20),
		                        (s32)_gldbstring_entrypoint_1(*(u32**)((u8*)arg0 + 0x23C), arg0->unk26));
		arg0->unk1D_2 = 1;
	}
	if (f->unk1D_5) {
		_gczoombox_entrypoint_20(*(s32*)((u8*)arg0 + 0x20), 30.0f, 0, 2, 0.1f, 0, 0);
	} else {
		_gczoombox_entrypoint_20(*(s32*)((u8*)arg0 + 0x20), 15.0f, 0, 2, 0.1f, 0, 0);
	}
}
#endif

s32 gcnewoption_entrypoint_45(OptionState* arg0) {
	return arg0->unk6;
}

void gcnewoption_entrypoint_46(OptionState* arg0, s32 arg1) {
	arg0->unk250 = arg1;
}

s32 gcnewoption_entrypoint_47(OptionState* arg0) {
	return arg0->unk24 == 3;
}

int gcnewoption_entrypoint_48(OptionState* arg0) {
	return arg0->unk0 >= 3 && arg0->unk0 < 0xB;
}

void gcnewoption_entrypoint_49(OptionState* arg0, s32 arg1) {
	arg0->unk1D_1 = arg1;
}