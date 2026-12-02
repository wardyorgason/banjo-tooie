#include "ba/sub.h"

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ u8 unkC;
    u8 padD[3];
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ Unk80132ED0 *unk2C[10];
    /* 0x54 */ f32 unk54;
    /* 0x58 */ f32 unk58;
    /* 0x5C */ u8 unk5C;
    /* 0x5D */ u8 unk5D;
    /* 0x5E */ u8 unk5E;
    /* 0x5F */ u8 unk5F;
    /* 0x60 */ f32 unk60;
    /* 0x64 */ f32 unk64;
    /* 0x68 */ f32 unk68;
} BaSub;

typedef struct {
    u8 pad0[0x130];
    /* 0x130 */ BaSub *sub;
} PlayerStateBaSub;

#define SUB(ps) (((PlayerStateBaSub *)(ps))->sub)

PlayerState *character_getPlayerState();
s32 func_800C2FDC(u8 id);
void _chping_entrypoint_0(s32);
void _bawobble_entrypoint_2(PlayerState *);
void func_80800008_basub(PlayerState *arg0, s32 arg1);
void func_80800834_basub(PlayerState *arg0);
f32 time_getDelta(void);
f32 yaw_get(PlayerState *self);
void _baeggcursor_entrypoint_8(PlayerState*);
void _baeggfire_entrypoint_3(PlayerState*, f32*, f32*);
s32 func_80092CDC(PlayerState*, f32*, s32);
s32 func_80092EB0(PlayerState*);
f32 player_getWaterHeight(PlayerState *);
f32 func_8009BFCC(PlayerState *);
void ml_vec3f_sum(f32 dst[3], f32 a[3], f32 b[3]);
void func_800EEC30(f32[3], f32, f32, f32);
void ml_vec3f_set_length(f32 vec[3], f32 target_length);
void func_800F3BD0(PlayerState*, s32, f32[3]);
Unk80132ED0 *_chtorpedo_entrypoint_0(f32 *, f32 *, f32 *, s32 *, s32, f32);
extern s32 _basub_entrypoint_6;
void *func_80092AD8(PlayerState *);
void func_800C31DC(u8 id, f32);
void func_800C33DC(u8 id, s32);
void func_800C35E8(u8, s32);
void func_800C368C(u8 id, s32);
void func_800C3BDC(u8 id);
void func_800E0AF0(void *, f32);
void func_800E0AFC(void *, u8, f32, f32, f32, f32);
int ml_timer_update(f32* timer, f32 delta);
f32 func_800F15F8(f32, f32, f32);
void func_80800110_basub(PlayerState *arg0);
void basub_entrypoint_15(PlayerState *arg0, s32 arg1);
void _bawobble_entrypoint_3(PlayerState *);
s32 func_8009D454(PlayerState *, u8, s32 *);
extern s32 D_80800C30_basub;

void _chbaddiesetup_entrypoint_1(s32*, s32);
void _chbaddiesetup_entrypoint_2(s32*, Unk80132ED0*, s32);
void func_8008F880(Unk80132ED0*, f32*);
void player_getCoords(PlayerState *, f32[3]);
void func_8009DB04(PlayerState *, s32, f32, s32);
s32 func_8010114C(Unk80132ED0*, ActorEventId, s32);
void func_8010D930(s32, s32, f32*, s32*);
extern s32 _basub_entrypoint_4;
extern s32 _basub_entrypoint_7;
extern s32 D_80800C10_basub;
extern s32 D_80800C24_basub;
void func_80800458_basub();

s32 basub_entrypoint_0() 
{
    return 0x6C;
}

void func_80800008_basub(PlayerState *arg0, s32 arg1) {
    switch (arg1) {
        case 1:
            if (SUB(arg0)->unk5D == 2) {
                SUB(arg0)->unk5E = 0;
                SUB(arg0)->unk54 = SUB(arg0)->unk60 - SUB(arg0)->unk64;
            }
            break;
        case 2:
            if (SUB(arg0)->unk5D == 1) {
                SUB(arg0)->unk5C = SUB(arg0)->unk5F - 1;
            } else {
                SUB(arg0)->unk5C--;
            }
            SUB(arg0)->unk54 += SUB(arg0)->unk64;
            func_80800834_basub(arg0);
            break;
    }
    SUB(arg0)->unk5D = arg1;
}

void func_808000CC_basub(PlayerState *arg0) {
    SUB(arg0)->unk58 = 0.0f;
    SUB(arg0)->unk5E = 0;
    SUB(arg0)->unk54 = 0.0f;
    SUB(arg0)->unk5D = 0;
    func_80800008_basub(arg0, 1);
}

void func_80800110_basub(PlayerState *arg0) {
    f32 dt = time_getDelta();

    if (0.0f < SUB(arg0)->unk58) {
        SUB(arg0)->unk58 -= dt;
        if (SUB(arg0)->unk58 <= 0.0f) {
            SUB(arg0)->unk5E = 0;
        }
    }
    switch (SUB(arg0)->unk5D) {
        case 1:
            if (0.0f < SUB(arg0)->unk54) {
                SUB(arg0)->unk54 -= dt;
            }
            if (SUB(arg0)->unk54 <= 0 && SUB(arg0)->unk5E) {
                func_80800008_basub(arg0, 2);
            }
            break;
        case 2:
            SUB(arg0)->unk54 -= dt;
            if (SUB(arg0)->unk54 <= 0) {
                if (SUB(arg0)->unk5C) {
                    if (SUB(arg0)->unk5E) {
                        func_80800008_basub(arg0, 2);
                    } else {
                        func_80800008_basub(arg0, 1);
                    }
                } else {
                    func_80800008_basub(arg0, 1);
                }
            }
            break;
    }
}

void func_80800254_basub(PlayerState *arg0, Unk80132ED0 *arg1) {
    s32 i;

    for (i = 0; i < 10; i++) {
        if (SUB(arg0)->unk2C[i] == NULL) {
            SUB(arg0)->unk2C[i] = arg1;
            SUB(arg0)->unk28++;
            return;
        }
    }
}

void func_80800358_basub(PlayerState *arg0, Unk80132ED0 *arg1) {
    s32 i;

    for (i = 0; i < 10; i++) {
        if (arg1 == SUB(arg0)->unk2C[i]) {
            SUB(arg0)->unk2C[i] = NULL;
            SUB(arg0)->unk28--;
            return;
        }
    }
}

void func_80800458_basub(PlayerState *arg0, s32 arg1) {
    s32 i;

    for (i = 0; i < 10; i++) {
        if (SUB(arg0)->unk2C[i] != NULL) {
            func_8010114C(SUB(arg0)->unk2C[i], arg1, arg0->unk184);
        }
    }
}

void func_808004C8_basub(PlayerState *arg0) {
    s32 i;

    for (i = 0; i < 10; i++) {
        SUB(arg0)->unk2C[i] = NULL;
    }
    SUB(arg0)->unk28 = 0;
}

void basub_entrypoint_1(s32 arg0)
{
    func_80800458_basub(arg0, 0x5);
}

f32 basub_entrypoint_2(PlayerState *arg0) {
    BaSub *sub = SUB(arg0);

    if (0.0f < sub->unk4) {
        return sub->unk0;
    }
    return 0.0f;
}

void basub_entrypoint_3(PlayerState *arg0, f32 arg1, f32 arg2) {
    if (!(0.0f < SUB(arg0)->unk4)) {
        SUB(arg0)->unk0 = arg1;
        SUB(arg0)->unk4 = arg2;
        SUB(arg0)->unk8 = SUB(arg0)->unk4;
    }
}

void basub_entrypoint_4(void) {
    _chping_entrypoint_0(character_getPlayerState()->unk184);
}

void basub_entrypoint_5(PlayerState *arg0) {
    BaSub *sub = SUB(arg0);

    if (sub->unk1C == 0.0f) {
        sub->unk1C = 3.0f;
        func_8009DB04(arg0, 0x52A, 1.0f, 0x7FFF);
        _chbaddiesetup_entrypoint_1(&_basub_entrypoint_4, arg0->unk184);
    }
}

void basub_entrypoint_6(s32 arg0, s32 arg1, s32 arg2) {
    f32 sp24[3];
    PlayerState *ps;

    ps = character_getPlayerState(arg2);
    switch (arg1) {
        case 5:
            func_8008F880((Unk80132ED0 *)arg0, sp24);
            func_8010D930(6, -1, sp24, &D_80800C10_basub);
            break;
        case 0x78:
            break;
    }
    func_80800358_basub(ps, arg0);
}

void basub_entrypoint_7(s32 arg0, s32 arg1) {
    f32 sp5C[3];
    f32 sp50[3];
    f32 sp44[3];
    s32 sp40;
    s32 v;
    PlayerState *ps;

    ps = character_getPlayerState(arg0);
    sp40 = func_80092CDC(ps, sp50, 5);
    v = func_80092EB0(ps);
    if (sp40 && v) {
        func_800F3BD0(ps, 5, sp5C);
        func_800EEC30(sp44, -func_8009BFCC(ps), yaw_get(ps), SUB(ps)->unk68);
    } else {
        _baeggfire_entrypoint_3(ps, sp5C, sp44);
        ml_vec3f_set_length(sp44, 100.0f);
        ml_vec3f_sum(sp50, sp5C, sp44);
        ml_vec3f_set_length(sp44, SUB(ps)->unk68);
        _baeggcursor_entrypoint_8(ps);
    }
    SUB(ps)->unk5E--;
    func_80800254_basub(ps, _chtorpedo_entrypoint_0(sp50, sp5C, sp44, &_basub_entrypoint_6, ps->unk184, player_getWaterHeight(ps)));
}

void basub_entrypoint_8(PlayerState *arg0, f32 arg1) {
    BaSub *sub = SUB(arg0);
    u8 n = sub->unk5E;

    if (sub->unk28 + n < 10) {
        sub->unk5E = n + 1;
        SUB(arg0)->unk58 = 0.35f;
    }
}

void func_80800834_basub(PlayerState *arg0) {
    f32 sp24;
    f32 sp18[3];

    sp24 = 0.0f;
    player_getCoords(arg0, sp18);
    func_8010D930(0xB, -1, sp18, &D_80800C24_basub);
    _chbaddiesetup_entrypoint_2(&_basub_entrypoint_7, (Unk80132ED0 *)arg0->unk184, *(s32 *)&sp24);
}

void basub_entrypoint_9(PlayerState *arg0) {
    func_80800458_basub(arg0, 0x2C);
    func_800C2FDC(SUB(arg0)->unkC);
    SUB(arg0)->unkC = 0;
    _bawobble_entrypoint_2(arg0);
}

void basub_entrypoint_10(PlayerState *arg0) {
    _bawobble_entrypoint_3(arg0);
    func_808000CC_basub(arg0);
    SUB(arg0)->unk0 = 0.0f;
    SUB(arg0)->unk8 = 0.0f;
    SUB(arg0)->unk4 = SUB(arg0)->unk8;
    SUB(arg0)->unkC = func_8009D454(arg0, 0, &D_80800C30_basub);
    SUB(arg0)->unk10 = 1.0f;
    SUB(arg0)->unk18 = 0;
    SUB(arg0)->unk14 = SUB(arg0)->unk18;
    SUB(arg0)->unk1C = 0.0f;
    SUB(arg0)->unk20 = 0.0f;
    SUB(arg0)->unk24 = 0.0f;
    func_808004C8_basub(arg0);
    basub_entrypoint_15(arg0, 0);
}

void basub_entrypoint_11(PlayerState *arg0, f32 arg1) {
    SUB(arg0)->unk10 = arg1;
}

void basub_entrypoint_12(PlayerState *arg0, f32 arg1) {
    SUB(arg0)->unk18 = arg1;
}

void basub_entrypoint_13(PlayerState *arg0, f32 arg1) {
    SUB(arg0)->unk24 = arg1;
}

void basub_entrypoint_14(PlayerState *arg0) {
    f32 dt;
    f32 f;
    f32 sp44[3];
    void *sp40;

    dt = time_getDelta();
    sp40 = func_80092AD8(arg0);
    func_800E0AF0(sp40, 1.0f);
    ml_timer_update(&SUB(arg0)->unk4, dt);
    if (dt < SUB(arg0)->unk1C) {
        f = dt;
    } else {
        f = SUB(arg0)->unk1C;
    }
    SUB(arg0)->unk1C -= f;
    SUB(arg0)->unk20 += SUB(arg0)->unk24 * dt;
    func_800E0AFC(sp40, 0x2A, 1.0f, 0.0f, 0.0f, SUB(arg0)->unk20);
    SUB(arg0)->unk14 = func_800F15F8(SUB(arg0)->unk14, SUB(arg0)->unk18, 450.0f * dt);
    func_800E0AFC(sp40, 0x41, 1.0f, SUB(arg0)->unk14, 0.0f, 0.0f);
    func_800E0AFC(sp40, 0x43, 1.0f, SUB(arg0)->unk14, 0.0f, 0.0f);
    player_getCoords(arg0, sp44);
    func_800C35E8(SUB(arg0)->unkC, (s32)sp44);
    func_800C33DC(SUB(arg0)->unkC, 0);
    func_800C368C(SUB(arg0)->unkC, 0);
    func_800C31DC(SUB(arg0)->unkC, SUB(arg0)->unk10);
    func_800C3BDC(SUB(arg0)->unkC);
    func_80800110_basub(arg0);
}

void basub_entrypoint_15(PlayerState *arg0, s32 arg1) {
    if (arg1) {
        SUB(arg0)->unk68 = 3000.0f;
        SUB(arg0)->unk5F = 6;
        SUB(arg0)->unk60 = 0.8f;
        SUB(arg0)->unk64 = 0.28f;
    } else {
        SUB(arg0)->unk68 = 1500.0f;
        SUB(arg0)->unk5F = 3;
        SUB(arg0)->unk60 = 0.8f;
        SUB(arg0)->unk64 = 0.28f;
    }
}
