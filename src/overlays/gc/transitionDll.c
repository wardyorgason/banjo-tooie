#include "common.h"

typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 unk2;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
} GcTransitionEntry;

typedef struct {
    u16 unk0;
    u8 unk2;
    u8 unk3;
} GcTransitionMapEntry;

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ GcTransitionEntry unk8;
    /* 0x1C */ u8 unk1C;
    /* 0x1D */ u8 unk1D;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28;
    /* 0x2C */ void *unk2C;
    /* 0x30 */ s32 unk30;
} GcTransition;

extern GcTransitionEntry D_80800CB0_gctransitionDll[];
extern GcTransitionEntry D_80800EA4_gctransitionDll[];
extern GcTransitionMapEntry D_8080105C_gctransitionDll[];

s32 map_getCurrent(void);
f32 func_800A8AF0(s32);
u8 func_800E6A00(void);
void func_808000D8_gctransitionDll(GcTransition *this, s32 arg1, GcTransitionEntry *arg2);

GcTransitionEntry *func_80800000_gctransitionDll(s32 arg0) {
    GcTransitionEntry *e;

    for (e = D_80800CB0_gctransitionDll; e->unk0 != 0; e++) {
        if (arg0 == e->unk0) {
            return e;
        }
    }
    return NULL;
}

GcTransitionMapEntry *func_8080004C_gctransitionDll(s32 arg0) {
    GcTransitionMapEntry *e;

    for (e = D_8080105C_gctransitionDll; e->unk0 != 0; e++) {
        if (arg0 == e->unk0) {
            return e;
        }
    }
    return e;
}

void func_80800098_gctransitionDll(GcTransition *this, f32 *arg1) {
    *arg1 *= func_800A8AF0(this->unk0) * 0.75f;
}

void func_8008ADBC(void *);
void *func_8008AD80(s32);
void aligned4_memcpy(void *dst, void *src, int length);
void anctrl_reset(void *);
void anctrl_setIndex(void *, s32);
void anctrl_setDuration(void *, f32);
void anctrl_setPlaybackType(void *, s32);
void anctrl_start(void *);
void func_8008B188(void *, s32);
void func_8008B10C(void *, f32);
void func_80090684(s32);
void func_800EA334(s32);
void osViBlack(u8);
void func_800FC6B0(u32);
void func_800FCB54(u32, s32, s32, f32);
void func_800FCA90(u32);
void func_800FC8EC(u32);
void _gcaudiolist_entrypoint_0(s32);
void func_800C9214(GcTransition *);

void func_808000D8_gctransitionDll(GcTransition *this, s32 arg1, GcTransitionEntry *arg2) {
    if (this->unk2C != NULL) {
        func_8008ADBC(this->unk2C);
        this->unk2C = NULL;
    }
    this->unk4 = 0;
    this->unk28 = 0.0f;
    if (arg2 != NULL) {
        aligned4_memcpy(&this->unk8, arg2, sizeof(GcTransitionEntry));
    } else {
        this->unk8.unk0 = 0;
    }
    if (arg1 == 2) {
        this->unk20 = 0xB45;
    } else if (arg1 == 7) {
        this->unk20 = 0xB46;
    } else if (arg2 != NULL && arg2->unk8 != 0) {
        this->unk20 = arg2->unk8;
    }
    if (arg2 != NULL && arg2->unkC != 0) {
        this->unk2C = func_8008AD80(0);
        anctrl_reset(this->unk2C);
        anctrl_setIndex(this->unk2C, arg2->unkC);
        anctrl_setDuration(this->unk2C, arg2->unk4);
        anctrl_setPlaybackType(this->unk2C, 1);
        if (arg1 == 6) {
            func_8008B188(this->unk2C, 0);
            func_80090684(1);
            func_800EA334(0);
        } else {
            osViBlack(1);
            func_8008B10C(this->unk2C, 0.25f);
        }
        anctrl_start(this->unk2C);
    }
    if (arg1 == 5) {
        func_800FC6B0(0x1D);
        func_800FCB54(0x1D, 0, 1000, 0.4f);
        func_800FCA90(0x1D);
        func_800FC8EC(0x1D);
    } else if (arg1 == 6) {
        if (this->unk8.unk0 == 10) {
            _gcaudiolist_entrypoint_0(1);
        } else {
            func_800FC6B0(0x1E);
            func_800FCB54(0x1E, 0, 1000, 0.2f);
            func_800FCA90(0x1E);
            func_800FC8EC(0x1E);
        }
    } else if (arg1 == 1 && this->unk1C != 0) {
        func_800C9214(this);
        return;
    }
    this->unk30 = 0;
    this->unk1C = arg1;
}

extern f32 D_808010E4_gctransitionDll;
extern f32 D_808010E8_gctransitionDll;
extern u8 D_808010D8_gctransitionDll[];
extern u8 D_808010CC_gctransitionDll[];

void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void ml_vec3f_clear(f32[3]);
void func_800E41CC(void);
void func_800E3C8C(f32, f32);
void func_800E3BAC(f32 *);
void func_800E3C30(f32 *);
void func_800E3CE8(void);
void func_800E44FC(Gfx **);
void func_8008B304(void *);
s32 func_8008B4D4(void *);
void func_800DF41C(s32);
void func_800DF830(s32);
void *asset_load(s32);
void *func_800DE448(f32 *, f32 *, f32, f32 *, s32);
f32 func_800F1480(void);
void func_800DE318(void);
void func_800E4208(void);
void func_800B99CC(Gfx **, s32, void *);
void func_80800098_gctransitionDll(GcTransition *this, f32 *arg1);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/transitionDll/gctransitionDll_entrypoint_0.s")
#else
// NONMATCHING: frame size 104 vs 112, f12/f0 register choice, Gfx temp regs, stack slot offsets
void gctransitionDll_entrypoint_0(GcTransition *this, Gfx **gfx) {
    f32 sp64[3];
    f32 sp58[3];
    f32 sp48[4];
    f32 sp44;
    f32 f12;
    Gfx *g;

    this->unk4++;
    if (this->unk1C == 1) {
        return;
    }
    func_800E41CC();
    if (this->unk2C != NULL) {
        ml_vec3f_assign_value(sp64, 0.0f, 0.0f, 350.0f);
    } else {
        ml_vec3f_assign_value(sp64, 0.0f, 0.0f, 300.0f);
    }
    ml_vec3f_clear(sp58);
    func_800E3C8C(D_808010E4_gctransitionDll, D_808010E8_gctransitionDll);
    func_800E3BAC(sp64);
    func_800E3C30(sp58);
    func_800E3CE8();
    func_800E44FC(gfx);
    ml_vec3f_clear(sp48);
    if (this->unk2C != NULL) {
        g = (*gfx)++;
        g->words.w1 = 0;
        g->words.w0 = 0xE3001201;
        g = (*gfx)++;
        g->words.w1 = 0xC0;
        g->words.w0 = 0xE3001801;
        func_8008B304(this->unk2C);
        func_800DF41C(func_8008B4D4(this->unk2C));
    }
    func_800DF830(0);
    if (this->unk1C == 2 || this->unk1C == 7) {
        func_800DE448(sp48, sp58, 1.0f, NULL, (s32)asset_load(this->unk20));
        if (this->unk2C != NULL) {
            g = (*gfx)++;
            g->words.w1 = 0x2000;
            g->words.w0 = 0xE3001201;
            g = (*gfx)++;
            g->words.w1 = 0;
            g->words.w0 = 0xE3001801;
        }
        func_800E4208();
        return;
    }
    f12 = this->unk28 / this->unk8.unk4;
    if (this->unk1C == 5) {
        switch (this->unk8.unk0) {
        default:
            sp58[2] = this->unk24 - 90.0f * f12;
            sp44 = *(f32 *)&this->unk8.unk10 * f12 + 0.1f;
            break;
        case 0x10:
            sp44 = *(f32 *)&this->unk8.unk10;
            break;
        case 0x16:
        case 0x18:
            sp58[2] = 0.0f;
            sp44 = *(f32 *)&this->unk8.unk10 * f12 + 0.1f;
            break;
        }
        func_80800098_gctransitionDll(this, &sp44);
        func_800DE448(sp48, sp58, sp44, NULL, (s32)asset_load(this->unk20));
    } else if (this->unk1C == 6) {
        switch (this->unk8.unk0) {
        default:
            sp58[2] = this->unk24 - 90.0f * f12;
            sp44 = (1.0f - f12) * *(f32 *)&this->unk8.unk10 + 0.1f;
            break;
        case 0x11:
            sp44 = *(f32 *)&this->unk8.unk10;
            break;
        case 0xA:
            sp58[2] = 0.0f;
            sp44 = (1.0f - func_800F1480()) * *(f32 *)&this->unk8.unk10 + 0.1f;
            break;
        case 0x17:
        case 0x19:
            sp58[2] = 0.0f;
            sp44 = (1.0f - f12) * *(f32 *)&this->unk8.unk10 + 0.1f;
            break;
        }
        if (this->unk30 >= 3 || this->unk8.unk0 != 0x11) {
            func_80800098_gctransitionDll(this, &sp44);
            func_800DE448(sp48, sp58, sp44, NULL, (s32)asset_load(this->unk20));
        } else {
            func_800DE318();
        }
    } else if (this->unk1C == 3) {
        func_800B99CC(gfx, (s32)((1.0f - f12) * 255.0f + 0.5f), D_808010D8_gctransitionDll);
    } else if (this->unk1C == 4) {
        func_800B99CC(gfx, (s32)(f12 * 255.0f + 0.5f), D_808010D8_gctransitionDll);
    } else if (this->unk1C == 8) {
        if (f12 <= 0.5f) {
            f12 = 1.0f;
        } else {
            f12 = 1.0f - (f12 - 0.5f) / 0.5f;
        }
        func_800B99CC(gfx, (s32)(f12 * 255.0f + 0.5f), D_808010CC_gctransitionDll);
    } else if (this->unk1C == 9) {
        func_800B99CC(gfx, (s32)(f12 * 255.0f + 0.5f), D_808010CC_gctransitionDll);
    }
    if (this->unk2C != NULL) {
        g = (*gfx)++;
        g->words.w1 = 0x2000;
        g->words.w0 = 0xE3001201;
    }
    func_800E4208();
}
#endif

void gctransitionDll_entrypoint_1(GcTransition *this) {
    GcTransitionEntry *e;

    e = func_80800000_gctransitionDll(func_8080004C_gctransitionDll(map_getCurrent())->unk2);
    func_808000D8_gctransitionDll(this, e->unk1, e);
}

s32 gctransitionDll_entrypoint_2(GcTransition *this) {
    return this->unk1C == 1;
}

s32 gctransitionDll_entrypoint_3(GcTransition *this) {
    return this->unk1C != 1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/transitionDll/gctransitionDll_entrypoint_4.s")
#else
// NONMATCHING: result in v1 + trailing move v0,v1 (original keeps it in v0); same instructions otherwise
s32 gctransitionDll_entrypoint_4(GcTransition *this) {
    return this->unk1C == 4 || (this->unk1C == 2 && this->unk4 < 2) || this->unk1C == 6 || this->unk1C == 9 || (this->unk1C == 7 && this->unk4 < 2);
}
#endif

void gctransitionDll_entrypoint_5(GcTransition *this) {
    func_808000D8_gctransitionDll(this, 1, NULL);
}

void gctransitionDll_entrypoint_6(GcTransition *this) {
    GcTransitionEntry *e;

    e = func_80800000_gctransitionDll(func_8080004C_gctransitionDll(map_getCurrent())->unk3);
    func_808000D8_gctransitionDll(this, e->unk1, e);
}

void gctransitionDll_entrypoint_7(GcTransition *this, s32 arg1) {
    func_808000D8_gctransitionDll(this, D_80800EA4_gctransitionDll[arg1].unk1, &D_80800EA4_gctransitionDll[arg1]);
}

void gctransitionDll_entrypoint_8(GcTransition *this, s32 arg1) {
    this->unk8.unk0 = 0;
    this->unk20 = 0;
    this->unk0 = arg1;
    this->unk1C = 0;
    this->unk24 = 0.0f;
    this->unk1D = func_800E6A00();
    func_808000D8_gctransitionDll(this, 1, NULL);
}

f32 time_getDelta(void);
f32 _glintrosyncDll_entrypoint_5(void);
s32 anctrl_isStopped(void *);
void func_8008ADE4(void *);
void func_800EA34C(s32);
void func_800EA170(void);

void gctransitionDll_entrypoint_9(GcTransition *this) {
    f32 delta;

    if (this->unk1D != 0) {
        delta = _glintrosyncDll_entrypoint_5();
    } else {
        delta = time_getDelta();
    }
    if (this->unk8.unk0 == 0) {
        return;
    }
    if (this->unk2C != NULL) {
        func_8008ADE4(this->unk2C);
        if (this->unk1C == 5) {
            switch (this->unk30) {
            case 1:
                func_80090684(1);
                func_800EA334(0);
                break;
            case 2:
                func_800EA34C(0);
                break;
            case 4:
                osViBlack(0);
                break;
            case 0:
            case 3:
                break;
            default:
                this->unk28 += delta;
                break;
            }
        } else if (this->unk30 == 0) {
        } else if (this->unk30 == 1) {
        } else if (this->unk30 != 2) {
            this->unk28 += delta;
        } else {
            func_800EA34C(0);
        }
    } else {
        this->unk28 += delta;
    }
    if (this->unk8.unk4 < this->unk28 || (this->unk2C != NULL && anctrl_isStopped(this->unk2C) != 0)) {
        this->unk28 = this->unk8.unk4;
        if (this->unk1C == 5 || this->unk1C == 6) {
            this->unk24 -= 90.0f;
            if (this->unk24 < -360.0f) {
                this->unk24 += 360.0f;
            }
            if (this->unk24 > 360.0f) {
                this->unk24 -= 360.0f;
            }
        }
        func_808000D8_gctransitionDll(this, this->unk8.unk2, NULL);
        if (this->unk2C != NULL) {
            func_800EA170();
        }
    }
    this->unk30++;
}
