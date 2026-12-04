#include "common.h"
#include "core1/1E29B60.h"
#include "core2/1E691A0.h"
#include "core2/1E9A960.h"
#include "core2/1EA1DA0.h"
#include "core2/1EC3810.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC070.h"
#include "su/baddielink.h"
#include "su/subgame.h"
#include "pl/camera.h"
#include "core2/1EB5980.h"
#include "core2/1EB3750.h"
#include "ch/light/fader.h"
#include "su/baddiedialog.h"
#include "su/baddiefade.h"
#include "core2/1EB45C0.h"
#include "core2/1EB2840.h"
#include "core2/1EE4020.h"
#include "core2/1EE92B0.h"
#include "core2/1EEF790.h"
#include "core2/1EE5DF0.h"
#include "core2/1EDCA30.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ s32 unkC;
} EvilSpiritLocal;

#define LOCAL(a) ((EvilSpiritLocal *)&(a)->actorData)

void func_80801458_chevilspirit(Actor *arg0);
void func_808013DC_chevilspirit(Actor *arg0);
s32 func_808015E0_chevilspirit(Actor *arg0, f32 arg1);

extern u16 D_808022E0_chevilspirit[1];
extern u16 D_808022E4_chevilspirit[2];
extern u8 D_808022E8_chevilspirit[];

s32 func_800D3934(void);
s32 func_800C07F4(void);
void func_80802090_chevilspirit(Actor *arg0, void *arg1);
extern u8 D_80802350_chevilspirit[];
extern u8 D_808022B8_chevilspirit[];
extern u8 D_808021EC_chevilspirit[];
extern u8 D_808022C8_chevilspirit[];
void func_80802118_chevilspirit(Actor *arg0);
void func_808012CC_chevilspirit(Actor *arg0);
void func_808015A4_chevilspirit(Actor *arg0);
s32 func_80801684_chevilspirit(Actor *arg0);
void func_80801398_chevilspirit(Actor *arg0);
void func_80801534_chevilspirit(Actor *arg0);
void func_801078DC(Actor *, void *);
s32 func_8008FFE8();
void func_8010297C(Actor *, f32, f32, f32);
void _subaddiefade_entrypoint_5(Actor *arg0);
s32 func_80801EC4_chevilspirit(Actor *arg0);
s32 func_8080104C_chevilspirit(Actor *arg0, s32 arg1);
s32 func_80801988_chevilspirit(Actor *arg0, s32 arg1, s32 arg2);

/* unit prototypes */
void func_8080000C_chevilspirit(Actor *arg0);
void func_80800718_chevilspirit(Actor *arg0, s32 arg1);
s32 func_80800F8C_chevilspirit(Actor *arg0);
void func_80801344_chevilspirit(Actor *arg0);
s32 func_80801840_chevilspirit(Actor *arg0);
s32 func_808018DC_chevilspirit(Actor *arg0);
s32 func_80801A6C_chevilspirit(Actor *arg0, s32 arg1);
void func_80801E18_chevilspirit(Actor *arg0);
u8 _subaddieaudioquick_entrypoint_1(Actor *, f32 *);
void _subaddieDll_entrypoint_0(Actor *);
s32 _subaddielink_entrypoint_2(s32 *);
s32 func_800BDC5C(void);
void func_800F3214(f32 *, f32 *, f32 *, f32);
void func_8010105C(f32);
void func_808007B4_chevilspirit(Actor *arg0, s32 arg1);
extern u8 D_808021E0_chevilspirit[];
extern f32 D_80802320_chevilspirit[];
extern f32 D_8080232C_chevilspirit[];
extern s32 D_80802338_chevilspirit[];

extern ActorData D_80802270_chevilspirit;
ActorData* chevilspirit_entrypoint_0()
{
    return &D_80802270_chevilspirit;
}
void func_8080000C_chevilspirit(Actor *arg0) {
    void *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (func_80800F8C_chevilspirit(arg0)) {
        _subaddieDll_entrypoint_0(arg0);
        func_8010A828(arg0, 9);
    }
    func_80801344_chevilspirit(arg0);
    ml_vec3f_copy(arg0->position, LOCAL(arg0)->unk0);
    arg0->unk58 = rand_fBounded(5.0f, 8.0f);
    _subaddielink_entrypoint_0(mem);
    LOCAL(arg0)->unkC = 0;
    if (func_800EA068(0x10)) {
        if (map_getCurrent() == 0x141 && !flag_getValue(0x38)) {
            func_80102424(arg0, 2);
            arg0->unk58 = 3.0f;
        } else {
            func_80102424(arg0, 3);
            arg0->unk58 = 2.0f;
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/evilspirit/func_80800104_chevilspirit.s")
#else
// NONMATCHING: stack slot of the spilled position pointer in case 13 (sp+0x2C vs sp+0x28)
void func_80800104_chevilspirit(Actor *arg0) {
    u8 *mem = actor_getAdditionalMem(arg0, 0);
    s32 t;

    switch (arg0->unk70_10) {
    case 1:
        func_80801344_chevilspirit(arg0);
        func_808012CC_chevilspirit(arg0);
        break;
    case 2:
        func_80801344_chevilspirit(arg0);
        if (func_800DB9B0()) {
            flag_setValueTrue(0x38);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x15CA, 0x44, NULL, 0xBB);
            func_80102424(arg0, 3);
        }
        break;
    case 3:
        func_80801344_chevilspirit(arg0);
        if (timer_reachedZero(&arg0->unk58)) {
            if (LOCAL(arg0)->unkC) {
                LOCAL(arg0)->unkC = _chlightfader_entrypoint_1(LOCAL(arg0)->unkC, 1.0f, 2);
            }
            func_80802090_chevilspirit(arg0, D_808022B8_chevilspirit);
            _subaddiefade_entrypoint_3(arg0);
            func_8010A828(arg0, 0xC);
            func_80102424(arg0, 4);
            flag_setValueFalse(0x6A7);
        }
        break;
    case 4:
        func_801078DC(arg0, mem + 0x3C);
        break;
    case 5:
        if (func_800C9510()) {
            func_80801A6C_chevilspirit(arg0, 0);
        } else if (!func_80801840_chevilspirit(arg0) || !func_80801EC4_chevilspirit(arg0)) {
            func_80102424(arg0, 8);
        } else {
            func_808015A4_chevilspirit(arg0);
        }
        break;
    case 6:
        func_80116088(func_80110014(func_8008FFE8()), arg0->position);
        if (func_800C9510()) {
            func_80801A6C_chevilspirit(arg0, 0);
        } else if (!func_80801840_chevilspirit(arg0)) {
            func_80102424(arg0, 7);
            *(f32 *)&arg0->actorData[4] = 1.5f;
        } else if (!func_80801EC4_chevilspirit(arg0) && func_80801A6C_chevilspirit(arg0, 3)) {
            func_80802090_chevilspirit(arg0, D_808021EC_chevilspirit);
            func_80102424(arg0, 8);
            *(f32 *)&arg0->actorData[4] = 1.5f;
        } else if (!func_808018DC_chevilspirit(arg0)) {
            func_80802090_chevilspirit(arg0, D_808021EC_chevilspirit);
            func_80102424(arg0, 8);
            *(f32 *)&arg0->actorData[4] = 1.5f;
        } else {
            func_80801684_chevilspirit(arg0);
            func_80801398_chevilspirit(arg0);
        }
        break;
    case 7:
        if (!func_8001210C(7)) {
            func_8010297C(arg0, arg0->unk54, 40.0f, 60.0f);
        }
        func_80102BF8(arg0, 0.2f, 15.0f, 1200.0f);
        if (timer_reachedZero((f32 *)&arg0->actorData[4])) {
            func_80802090_chevilspirit(arg0, D_808021EC_chevilspirit);
            func_80102424(arg0, 8);
        }
        func_808012CC_chevilspirit(arg0);
        break;
    case 8:
        func_80801534_chevilspirit(arg0);
        func_808012CC_chevilspirit(arg0);
        break;
    case 10:
        func_801078DC(arg0, mem + 0x3C);
        if (!_subaddiefade_entrypoint_0(arg0)) {
            func_80802090_chevilspirit(arg0, D_808022C8_chevilspirit);
            func_80103140(arg0, 0x90F, arg0->unk0->unk16);
            func_80102424(arg0, 0xB);
            _subaddiefade_entrypoint_2(arg0);
        }
        break;
    case 11:
        func_801078DC(arg0, mem + 0x3C);
        if (_subaddiefade_entrypoint_0(arg0) == 0xFF) {
            func_80102424(arg0, 0xC);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x15CB, 6, arg0->position, 0xBB);
        }
        break;
    case 13:
        t = timer_reachedZero_dupe(&arg0->unk58);
        if (func_8010D23C()) {
            arg0->unk54 = func_8010CD28(arg0);
            func_80102BF8(arg0, 0.2f, 15.0f, 1200.0f);
        }
        if (t && func_8010CAC0(arg0->position, 500)) {
            _subaddiedialog_entrypoint_11(arg0->unk0, rand_iBounded(0, 4) + 0x15C6, 0x44, arg0->position, 0xBB);
            func_80102424(arg0, 0xE);
        }
        break;
    case 14:
        if (func_8010D23C()) {
            arg0->unk54 = func_8010CD28(arg0);
            func_80102BF8(arg0, 0.2f, 15.0f, 1200.0f);
        }
        break;
    case 9:
    case 12:
    default:
        break;
    }
    func_80801E18_chevilspirit(arg0);
    func_80802118_chevilspirit(arg0);
}
#endif

void func_808005B4_chevilspirit(Actor *arg0) {
    if (LOCAL(arg0)->unkC != 0) {
        func_800C8B84(LOCAL(arg0)->unkC);
        LOCAL(arg0)->unkC = 0;
    }
}

extern s32 D_808021D0_chevilspirit[];
extern void _gcdialogcamera_entrypoint_3(f32 *, f32);
extern void func_80801F1C_chevilspirit(Actor *, s32, s32);
extern void func_80801C04_chevilspirit(Actor *);
extern void func_80802024_chevilspirit(Actor *, s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/evilspirit/func_808005EC_chevilspirit.s")
#else
// NONMATCHING: arg2 low half read with lhu instead of lw+andi, default-case delay slot, original has dead trailing returns
s32 func_808005EC_chevilspirit(Actor *arg0, s32 arg1, u32 arg2) {
    u8 *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
    case 0x2E:
        func_80801F1C_chevilspirit(arg0, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
        return 1;
    case 0x2F:
        func_80802024_chevilspirit(arg0, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
        return 1;
    case 0x95:
        func_80801C04_chevilspirit(arg0);
        return 1;
    case 0x1F:
        func_801015D0(arg0);
        return 1;
    case 0x57:
        return _susubgame_entrypoint_3(arg0, (s32)(mem + 0x40), (u16)arg2, (arg2 & 0xFFFF0000) >> 16);
    case 0x52:
        _gcdialogcamera_entrypoint_3((f32 *)D_808021D0_chevilspirit, arg0->scale);
        return 1;
    default:
        return 0;
    }
    return 0;
    return 1;
}
#endif

typedef struct {
    u8 pad0[0x10];
    u32 unk10_1 : 31;
    u32 unk10_0 : 1;
} EvilSpiritObj10;

typedef struct {
    u8 pad0[0x13];
    u8 unk13_1 : 7;
    u8 unk13_0 : 1;
} EvilSpiritObj13;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/evilspirit/func_80800718_chevilspirit.s")
#else
// NONMATCHING: unk0 in $v0 where the original uses $v1, and the saved flag spills to sp+0x18 vs sp+0x1C
void func_80800718_chevilspirit(Actor *arg0, s32 arg1) {
    Unk80132ED0 *obj;
    s32 flag;

    switch (func_800EB854()) {
    case 0:
    case 2:
        obj = arg0->unk0;
        flag = ((EvilSpiritObj10 *)obj)->unk10_0;
        ((EvilSpiritObj13 *)obj)->unk13_0 = 0;
        func_80101808(arg0, func_801017D0);
        obj = arg0->unk0;
        ((EvilSpiritObj13 *)obj)->unk13_0 = flag;
        break;
    case 3:
        func_808007B4_chevilspirit(arg0, arg1);
        break;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/evilspirit/func_808007B4_chevilspirit.s")
#else
// NONMATCHING: original keeps &sp88/&sp7C in s2/s4 (5 saved regs, frame 0xA8); ours uses 4 saved regs (frame 0xA0), offsets shift
void func_800A8A04(s32, s32 *, s32 *, s32 *, s32 *);
void func_800B9990(Gfx **);
void func_80800A4C_chevilspirit(Actor *, s32, s32, f32 *, Actor *, f32, u8 *);
void func_80800E20_chevilspirit(Actor *, Gfx **, s32 *);
extern u8 D_808022D4_chevilspirit[];
extern u8 D_808022D8_chevilspirit[];
extern u8 D_808022DC_chevilspirit[];

typedef struct {
    u8 pad0[8];
    s16 unk8;
    s16 unkA;
    s32 unkC[1];
} EvilSpiritMem;

void func_808007B4_chevilspirit(Actor *arg0, s32 arg1) {
    s32 spA4;
    s32 spA0;
    s32 sp9C;
    s32 sp98;
    s32 sp94;
    s32 sp88[2];
    f32 sp7C[3];
    f32 sp70[3];
    f32 sp64[3];
    EvilSpiritMem *mem;
    s32 obj;
    Gfx **gb;
    Gfx *gfx;
    s32 idx;
    Actor *link;
    Actor *actor;
    u8 *col;

    mem = actor_getAdditionalMem(arg0, 0);
    if (func_800DB9B0()) {
        return;
    }
    gb = (Gfx **)arg1;
    idx = character_getActiveIndex();
    character_getCoords(idx, sp7C);
    func_8010FFB0(func_800F5EF8(idx), (s32)sp70, (s32)sp64);
    func_800A8A04(func_800A89F8(), &spA4, &spA0, &sp9C, &sp98);
    sp88[0] = ((sp9C + spA4) - 0x19) << 2;
    sp88[1] = ((sp98 + spA0) - 0x15) << 2;
    func_800E253C(1.5f);
    func_800E257C((s32)(*(u8 *)((u8 *)arg0 + 0x9B) * 96) >> 8);
    func_800E2434(1);
    draw_2D_Image((GraphicsBuffers *)gb, asset_load(0xB81), 0, sp88);
    func_800B9990(gb);
    func_80800E20_chevilspirit(arg0, gb, sp88);
    link = NULL;
    if (mem->unk8 >= 2) {
        obj = mem->unkC[mem->unkA];
        if (obj != 0) {
            if (func_801069A4((Unk80132ED0 *)obj)) {
                link = func_80106790((Unk80132ED0 *)obj);
            }
        }
    }
    actor = actorList_getLast(&sp94);
    while (actor != NULL) {
        if (*(u8 *)((u8 *)actor + 0x64) & 1) {
            col = (link == actor) ? D_808022D8_chevilspirit : D_808022DC_chevilspirit;
            func_80800A4C_chevilspirit(arg0, (s32)gb, (s32)sp88, sp7C, actor, sp64[1], col);
        }
        actor = actorList_getNext(&sp94);
    }
    actor = (Actor *)_subaddielink_entrypoint_4((s32 *)mem);
    if (actor) {
        func_80800A4C_chevilspirit(arg0, (s32)gb, (s32)sp88, sp7C, actor, sp64[1], D_808022DC_chevilspirit);
    }
    func_80800A4C_chevilspirit(arg0, (s32)gb, (s32)sp88, sp7C, arg0, sp64[1], D_808022D4_chevilspirit);
    gfx = (*gb)++;
    gfx->words.w1 = 0;
    gfx->words.w0 = 0xE7000000;
    gfx = (*gb)++;
    gfx->words.w1 = 0x00100000;
    gfx->words.w0 = 0xE3000A01;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/evilspirit/func_80800A4C_chevilspirit.s")
#else
// NONMATCHING: frame 80 vs 64 and stack slot offsets, temp registers, compare tested the other way, .rodata vs R_ labels
extern void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
extern f32 func_80013B70(f32, f32, f32);
extern f32 ml_normalizeAngle_f(f32);
extern f32 ml_map_f(f32, f32, f32, f32, f32);
extern f32 ml_sin2f(f32);
extern f32 sqrtf(f32);
extern void func_80800BFC_chevilspirit(Actor *, s32, s32, s16 *, u8 *);

void func_80800A4C_chevilspirit(Actor *arg0, s32 arg1, s32 arg2, f32 *arg3, Actor *arg4, f32 arg5, u8 *arg6) {
    s16 sp28[2];
    f32 ang;
    f32 sp34[3];
    f32 dist;
    u8 vis;

    ml_getdiff_vec3f(sp34, arg3, arg4->position);
    sp34[1] = 0.0f;
    dist = sp34[2] * sp34[2] + sp34[0] * sp34[0];
    if (dist < 4000000.0f) {
        dist = sqrtf(dist);
        ang = ml_normalizeAngle_f(func_80013B70(sp34[0], sp34[2], dist) - arg5);
        vis = ml_map_f(dist, 1600.0f, 2000.0f, 255.0f, 0.0f);
        arg6[3] = vis;
        if (vis != 0) {
            dist *= 0.025f;
            sp28[0] = -ml_sin2f(ang) * dist;
            sp28[1] = -ml_cos2f() * dist;
            func_80800BFC_chevilspirit(arg0, arg1, arg2, sp28, arg6);
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/evilspirit/func_80800BFC_chevilspirit.s")
#else
// NONMATCHING: scheduling and constant reuse only (same stores/constants/arithmetic)
void func_80800BFC_chevilspirit(Actor *arg0, s32 arg1, s32 arg2, s16 *arg3, u8 *arg4) {
    Gfx **gfxp;
    s32 *pos;
    Gfx *gfx;
    s32 a;
    s32 b;
    s32 v;

    gfxp = (Gfx **)arg1;
    pos = (s32 *)arg2;
    a = (arg3[0] + pos[0]) & 0xFFFC;
    b = (arg3[1] + pos[1]) & 0xFFFC;
    gfx = (*gfxp)++;
    gfx->words.w0 = 0xE7000000;
    gfx->words.w1 = 0;
    v = (s32)(arg4[3] * arg0->alpha) >> 8;
    gfx = (*gfxp)++;
    gfx->words.w0 = 0xF8000000;
    gfx->words.w1 = (((arg4[2] >> 2) & 0xFF) << 8) | ((arg4[0] >> 2) << 24) | (((arg4[1] >> 2) & 0xFF) << 16) | (((v >> 1) + (v >> 2)) & 0xFF);
    gfx = (*gfxp)++;
    gfx->words.w0 = 0xE4000000 | (((a + 8) & 0xFFF) << 12) | ((b + 8) & 0xFFF);
    gfx->words.w1 = (((a - 8) & 0xFFF) << 12) | ((b - 8) & 0xFFF);
    gfx = (*gfxp)++;
    gfx->words.w0 = 0xE1000000;
    gfx->words.w1 = 0;
    gfx = (*gfxp)++;
    gfx->words.w0 = 0xF1000000;
    gfx->words.w1 = 0x01000100;
    gfx = (*gfxp)++;
    gfx->words.w0 = 0xE7000000;
    gfx->words.w1 = 0;
    gfx = (*gfxp)++;
    gfx->words.w0 = 0xF8000000;
    gfx->words.w1 = (arg4[2] << 8) | (arg4[0] << 24) | (arg4[1] << 16) | (v & 0xFF);
    gfx = (*gfxp)++;
    gfx->words.w0 = 0xE4000000 | (((a + 4) & 0xFFF) << 12) | ((b + 4) & 0xFFF);
    gfx->words.w1 = (((a - 4) & 0xFFF) << 12) | ((b - 4) & 0xFFF);
    gfx = (*gfxp)++;
    gfx->words.w0 = 0xE1000000;
    gfx->words.w1 = 0;
    gfx = (*gfxp)++;
    gfx->words.w0 = 0xF1000000;
    gfx->words.w1 = 0x01000100;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/evilspirit/func_80800E20_chevilspirit.s")
#else
// NONMATCHING: register allocation and scheduling only (same stores/constants)
void func_80800E20_chevilspirit(Actor *arg0, Gfx **arg1, s32 *arg2) {
    Gfx *gfx;
    s32 a;
    s32 b;
    s32 state;

    state = (u32)*(u16 *)((u8 *)arg0 + 0x72) >> 10;
    if (state == 1 || state == 2 || state == 3) {
        return;
    }
    a = arg2[0] & 0xFFFC;
    b = arg2[1] & 0xFFFC;
    gfx = (*arg1)++;
    gfx->words.w0 = 0xE7000000;
    gfx->words.w1 = 0;
    gfx = (*arg1)++;
    gfx->words.w0 = 0xF8000000;
    gfx->words.w1 = (((*(u8 *)((u8 *)arg0 + 0x9B) << 7) >> 8) & 0xFF) | 0xFFFFFF00;
    gfx = (*arg1)++;
    gfx->words.w0 = 0xE4000000 | (((a + 8) & 0xFFF) << 12) | ((b + 4) & 0xFFF);
    gfx->words.w1 = (((a - 4) & 0xFFF) << 12) | (b & 0xFFF);
    gfx = (*arg1)++;
    gfx->words.w1 = 0;
    gfx->words.w0 = 0xE1000000;
    gfx = (*arg1)++;
    gfx->words.w1 = 0x01000100;
    gfx->words.w0 = 0xF1000000;
    gfx = (*arg1)++;
    gfx->words.w0 = 0xE4000000 | (((a + 4) & 0xFFF) << 12) | ((b + 8) & 0xFFF);
    gfx->words.w1 = ((a & 0xFFF) << 12) | ((b - 4) & 0xFFF);
    gfx = (*arg1)++;
    gfx->words.w1 = 0;
    gfx->words.w0 = 0xE1000000;
    gfx = (*arg1)++;
    gfx->words.w1 = 0x01000100;
    gfx->words.w0 = 0xF1000000;
}
#endif

s32 func_80800F8C_chevilspirit(Actor *arg0) {
    s32 i;
    s32 map;

    map = map_getCurrent();
    if (!func_800D3934()) {
        return 0;
    }
    for (i = 0; i < 1; i++) {
        if (map == D_808022E0_chevilspirit[i]) {
            return 0;
        }
    }
    return 1;
}

s32 func_80800FF8_chevilspirit(Actor *arg0) {
    s32 map;
    s32 i;

    map = map_getCurrent();
    for (i = 0; i < 2; i++) {
        if (map == D_808022E4_chevilspirit[i]) {
            return 1;
        }
    }
    return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/evilspirit/func_8080104C_chevilspirit.s")
#else
// NONMATCHING: float literal resolves to .rodata not R_808021A0; registers/scheduling and spill slot offsets
extern s32 func_800BDC5C(void);
extern s32 func_801072A8(Actor *);
extern void func_8010D254(f32 *);
extern s32 *func_800BE444(f32 *);
extern void *func_800E9E88(s16 *);
extern void *func_800E9EB4(s16 *);

typedef struct {
    /* 0x00 */ void *unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ u32 unk8;
} EvilSpiritSect;

s32 func_8080104C_chevilspirit(Actor *arg0, s32 arg1) {
    f32 sp7C[3];
    u8 *mem;
    Actor *best;
    f32 bestDist;
    s32 *list;
    EvilSpiritSect *sect;
    EvilSpiritSect *end;
    void *obj;
    Actor *actor;
    f32 dist;
    s32 r;
    s32 ret;
    s32 i;
    s32 j;

    mem = actor_getAdditionalMem(arg0, 0);
    func_8010D254(sp7C);
    best = NULL;
    bestDist = 3.4028235e38f;
    list = func_800BE444(sp7C);
    *(s16 *)(mem + 8) = 0;
    while (*list != 0) {
        sect = func_800E9E88((s16 *)*list);
        end = func_800E9EB4((s16 *)*list);
        while (sect < end) {
            if (sect->unk8 & 1) {
                obj = sect->unk0;
                if (*(u16 *)((u8 *)obj + 0x18) & 1) {
                    actor = func_80106790((Unk80132ED0 *)obj);
                    if ((*(u8 *)((u8 *)actor + 0x64) & 1) && func_801072A8(actor) == 0) {
                        dist = ml_vec3f_distance_sq(sp7C, actor->position);
                        r = func_800BDC5C();
                        if (dist < (f32)(func_800BDC5C() * r)) {
                            if (dist < bestDist) {
                                best = actor;
                                bestDist = dist;
                            }
                            if (arg1 != 0) {
                                *(s32 *)(mem + 0xC + *(s16 *)(mem + 8) * 4) = (s32)obj;
                                *(s16 *)(mem + 8) = *(s16 *)(mem + 8) + 1;
                            }
                        }
                    }
                }
            }
            sect++;
        }
        list++;
    }
    ret = 0;
    if (arg1 != 0) {
        if (*(s16 *)(mem + 8) >= 2) {
            for (i = 1; i < *(s16 *)(mem + 8); i++) {
                j = i;
                while (j > 0 && (*(u16 *)(*(s32 *)(mem + 0xC + j * 4) + 0x1A) >> 5) <
                                    (*(u16 *)(*(s32 *)(mem + 0xC + (j - 1) * 4) + 0x1A) >> 5)) {
                    r = *(s32 *)(mem + 0xC + j * 4);
                    *(s32 *)(mem + 0xC + j * 4) = *(s32 *)(mem + 0xC + (j - 1) * 4);
                    *(s32 *)(mem + 0xC + (j - 1) * 4) = r;
                    j--;
                }
            }
        }
    }
    if (best != NULL) {
        ret = (s32)best->unk0;
    }
    return ret;
}
#endif

void func_808012CC_chevilspirit(Actor *arg0) {
    s32 v;

    if (!func_8001210C(3) && !func_800C954C() && func_80801EC4_chevilspirit(arg0)) {
        v = func_8080104C_chevilspirit(arg0, 0);
        if (v && func_80801988_chevilspirit(arg0, v, 0)) {
            func_80102424(arg0, 5);
        }
    }
}

void func_80801344_chevilspirit(Actor *arg0) {
    func_8008FE94(5, LOCAL(arg0)->unk0);
    LOCAL(arg0)->unk0[1] += 100.0f;
    arg0->unk54 = func_80090010();
    func_808013DC_chevilspirit(arg0);
}

void func_80801398_chevilspirit(Actor *arg0) {
    if (_subaddielink_entrypoint_4(actor_getAdditionalMem(arg0, 0))) {
        func_80801458_chevilspirit(arg0);
        func_808013DC_chevilspirit(arg0);
    }
}

void func_808013DC_chevilspirit(Actor *arg0) {
    arg0->position[0] += 0.3f * (LOCAL(arg0)->unk0[0] - arg0->position[0]);
    arg0->position[1] += 0.3f * (LOCAL(arg0)->unk0[1] - arg0->position[1]);
    arg0->position[2] += 0.3f * (LOCAL(arg0)->unk0[2] - arg0->position[2]);
    func_80102BF8(arg0, 0.2f, 15.0f, 1200.0f);
}

void func_80801458_chevilspirit(Actor *arg0) {
    Actor *link;

    link = (Actor *)_subaddielink_entrypoint_4(actor_getAdditionalMem(arg0, 0));
    func_8010105C(func_8010CD28(arg0));
    if (event_sendToActor(link, 0x97, 0) <= 0) {
        ml_vec3f_copy(LOCAL(arg0)->unk0, link->position);
        LOCAL(arg0)->unk0[1] += link->scale * (f32)*(u16 *)((u8 *)link + 0x6A) + *(f32 *)((u8 *)arg0 + 0x2C);
    } else {
        func_80101038(LOCAL(arg0)->unk0);
        ml_vec3f_apply_scale(LOCAL(arg0)->unk0, link->scale);
        ml_vec3f_add(LOCAL(arg0)->unk0, link->position);
    }
    arg0->unk54 = func_80101068();
}

void func_80801534_chevilspirit(Actor *arg0) {
    func_8008FE94(5, LOCAL(arg0)->unk0);
    LOCAL(arg0)->unk0[1] += 100.0f;
    if (func_808015E0_chevilspirit(arg0, 25.0f)) {
        func_80802090_chevilspirit(arg0, D_808022E8_chevilspirit);
        func_80102424(arg0, 1);
    }
}

void func_808015A4_chevilspirit(Actor *arg0) {
    func_80801458_chevilspirit(arg0);
    if (func_808015E0_chevilspirit(arg0, 100.0f)) {
        func_80102424(arg0, 6);
    }
}

s32 func_808015E0_chevilspirit(Actor *arg0, f32 arg1) {
    f32 angle[2];

    if (ml_vec3f_distance_sq(arg0->position, LOCAL(arg0)->unk0) < arg1 * arg1) {
        return 1;
    }
    func_800F18FC(arg0->position, LOCAL(arg0)->unk0, angle);
    ml_translateAngleDist_3D(arg0->position, angle[0], angle[1], arg1);
    arg0->unk54 = angle[1];
    func_80102BF8(arg0, 0.2f, 15.0f, 1200.0f);
    return 0;
}

typedef struct {
    /* 0x00 */ u8 pad0[0x8];
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s32 unkC[1];
} EvilSpiritList;

extern s32 func_80016B54(s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/evilspirit/func_80801684_chevilspirit.s")
#else
// NONMATCHING: register allocation only (a0/a1 for count vs 1/2, loop base s2 vs s2+12, delay slot)
void func_80801B00_chevilspirit(Actor *, Actor *, s32);

s32 func_80801684_chevilspirit(Actor *arg0) {
    EvilSpiritList *mem;
    s32 s3;
    s32 s1;
    s32 *p;
    s32 *link;
    s32 a1;
    s32 v1;

    mem = actor_getAdditionalMem(arg0, 0);
    func_8080104C_chevilspirit(arg0, 1);
    link = _subaddielink_entrypoint_4(actor_getAdditionalMem(arg0, 0));
    s3 = link ? *link : 0;
    if (link == 0) {
        _subaddielink_entrypoint_0(actor_getAdditionalMem(arg0, 0));
    }
    a1 = mem->unk8;
    if (a1 >= 2) {
        v1 = mem->unkA;
        if (v1 >= a1 || s3 == mem->unkC[v1]) {
            for (;;) {
                if (v1 >= a1) {
                    v1 = 0;
                }
                p = &mem->unkC[v1];
                if (s3 == *p) {
                    v1++;
                    p++;
                }
                if (v1 >= a1) {
                    continue;
                }
                if (s3 != *p) {
                    break;
                }
            }
        }
        mem->unkA = v1;
    }
    if (func_80016B54(1, 2) == 1 && mem->unk8 >= 2) {
        func_80801988_chevilspirit(arg0, mem->unkC[mem->unkA], 0);
        mem->unkA = mem->unkA + 1;
        return 1;
    }
    s1 = 0;
    p = mem->unkC;
    if (mem->unk8 > 0) {
        do {
            if (s3 != *p) {
                if (s1 == mem->unkA) {
                    func_80801B00_chevilspirit(arg0, func_80106790((Unk80132ED0 *)*p), 0x9DE);
                }
            }
            s1++;
            p++;
        } while (s1 < mem->unk8);
    }
    return 0;
}
#endif

s32 func_80801840_chevilspirit(Actor *arg0) {
    Actor *link;

    if (_subaddielink_entrypoint_2(actor_getAdditionalMem(arg0, 0)) == 0) {
        return 0;
    }
    link = _subaddielink_entrypoint_4(actor_getAdditionalMem(arg0, 0));
    if (!(*(u8 *)((u8 *)link + 0x64) & 1)) {
        *(u8 *)((u8 *)link + 0x64) &= 0xFFDF;
        _subaddielink_entrypoint_0(actor_getAdditionalMem(arg0, 0));
        event_sendToActor(link, 2, 0);
        return 0;
    }
    return 1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/evilspirit/func_808018DC_chevilspirit.s")
#else
// NONMATCHING: frame 8 bytes too big (sp-56 vs sp-48) and every spill slot shifted by 8
s32 func_808018DC_chevilspirit(Actor *arg0) {
    u8 *link;
    f32 pos[3];
    s32 a;
    s32 b;
    f32 dist;

    link = (u8 *)_subaddielink_entrypoint_4(actor_getAdditionalMem(arg0, 0));
    func_8010D254(pos);
    dist = ml_vec3f_distance_sq(pos, (f32 *)(link + 4));
    a = func_800BDC5C();
    b = func_800BDC5C();
    if (((f32)b + 300.0f) * ((f32)a + 300.0f) < dist) {
        return func_80801A6C_chevilspirit(arg0, 1);
    }
    return 1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/evilspirit/func_80801988_chevilspirit.s")
#else
// NONMATCHING: $s0/$s1 swapped (arg0 in $s1 not $s0); registers only
s32 func_80801988_chevilspirit(Actor *arg0, s32 arg1, s32 arg2) {
    Actor *link;

    link = func_80106790((Unk80132ED0 *)arg1);
    if (arg1 == *(s32 *)actor_getAdditionalMem(arg0, 0)) {
        return 1;
    }
    if (!func_80801A6C_chevilspirit(arg0, 2)) {
        return 0;
    }
    _subaddielink_entrypoint_1((s32 *)actor_getAdditionalMem(arg0, 0), arg1);
    *(s32 *)((u8 *)arg0 + 0x30) = 0;
    *(f32 *)((u8 *)arg0 + 0x2C) = 0.0f;
    *(u8 *)((u8 *)link + 0x64) |= 0x20;
    *(u8 *)((u8 *)link + 0x64) = (*(u8 *)((u8 *)link + 0x64) & 0xE7) | 0x8;
    if (arg2 == 0) {
        func_80802090_chevilspirit(link, D_808021E0_chevilspirit);
    }
    event_sendToActor(link, 1, 0);
    return 1;
}
#endif

s32 func_80801A6C_chevilspirit(Actor *arg0, s32 arg1) {
    Actor *link;

    if (func_80801840_chevilspirit(arg0)) {
        link = _subaddielink_entrypoint_4(actor_getAdditionalMem(arg0, 0));
        if (event_sendToActor(link, 0x46, arg1) > 0) {
            return 0;
        }
        *(u8 *)((u8 *)link + 0x64) &= 0xFFDF;
        event_sendToActor(link, 2, 0);
        _subaddielink_entrypoint_0(actor_getAdditionalMem(arg0, 0));
    }
    return 1;
}

extern s32 D_808022F4_chevilspirit[];
extern s32 _subaddievolume_entrypoint_0(Unk80132ED0 *, f32 *, s32, s32, s32 *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/evilspirit/func_80801B00_chevilspirit.s")
#else
// NONMATCHING: registers only, plus the unk12_1 mask computed before the call in the original
void func_80801B00_chevilspirit(Actor *arg0, Actor *arg1, s32 arg2) {
    f32 vec[15][3];
    s32 count;
    s32 handle;
    s32 i;

    if (func_8001210C(3) != (arg1->unk0->unk12_1 & 3)) {
        return;
    }
    count = _subaddievolume_entrypoint_0(arg1, vec[0], 1, 0xF, (s32 *)((u8 *)arg0 + 0x30));
    if (count <= 0) {
        return;
    }
    handle = func_800B53A4(count);
    func_800BA3FC(handle, arg2);
    func_800BABB8(handle, NULL, NULL, 1.0f, D_808022F4_chevilspirit);
    for (i = 0; i < count; i++) {
        func_800BABB8(handle, vec[i], NULL, 1.0f, NULL);
        func_800BA22C(handle, 1);
    }
}
#endif

extern s32 _subaddiemarker_entrypoint_1(Actor *, s32, s32, f32 *, s32);
extern s32 _subaddielink_entrypoint_3(void *);
extern s32 func_800D3934(void);
extern void _susubgame_entrypoint_0(Actor *, void *, s32);
extern void _susubgame_entrypoint_12(s32, s32 *);

typedef struct {
    /* 0x00 */ f32 pos[3];
    /* 0x0C */ f32 rot0;
    /* 0x10 */ f32 rot1;
} EvilSpiritMarker;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/evilspirit/func_80801C04_chevilspirit.s")
#else
// NONMATCHING: frame 88 vs 96 and stack slot offsets only (marker at sp+60 vs sp+64)
void func_80801C04_chevilspirit(Actor *arg0) {
    u8 *mem;
    u8 *sp30;
    f32 *sp2C;
    EvilSpiritMarker marker;
    u32 state;
    s32 temp;

    mem = actor_getAdditionalMem(arg0, 0);
    _susubgame_entrypoint_0(arg0, mem + 0x40, 0);
    sp30 = mem + 0x40;
    _susubgame_entrypoint_12((s32)sp30, D_808021D0_chevilspirit);
    if (_subaddielink_entrypoint_3(actor_getAdditionalMem(arg0, 0)) == 0) {
        state = (u32)*(u16 *)((u8 *)arg0 + 0x72) >> 10;
        if (state != 1 && state != 2 && state != 3) {
            func_80102424(arg0, 8);
        }
    }
    if (map_getCurrent() == MAP_AF_SM_SPIRAL_MOUNTAIN) {
        _subaddiemarker_entrypoint_1(arg0, 0x154, 0x32, marker.pos, 1);
        if (func_800D3934() == 0) {
            if (flag_getValue(FLAG_03B_PROGRESS_FINISHED_TOWER_OF_TRAGEDY) != 0) {
                actor_mark_delete(arg0);
                return;
            }
            ml_vec3f_copy(arg0->position, marker.pos);
            arg0->rotation[1] = marker.rot1;
            func_80103140(arg0, 0x90E, arg0->unk0->unk16);
            func_80102424(arg0, 0xD);
        } else if (flag_getValue(FLAG_0CA_SEEN_BOTTLES_REVENGE_INTRO) == 0) {
            sp2C = arg0->position;
            ml_vec3f_copy(arg0->position, marker.pos);
            arg0->rotation[1] = marker.rot1;
            func_80103140(arg0, 0x90E, arg0->unk0->unk16);
            func_80102424(arg0, 9);
            func_800F82D4(character_getActiveIndex(), 1);
            _susubgame_entrypoint_6(arg0, sp30, 8, 0x20, 0);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x15C5, 6, sp2C, 0xBB);
        }
    }
    if (func_800BF8E4() != 0 && func_80800FF8_chevilspirit(arg0) == 0) {
        *(f32 *)&arg0->actorData[7] = 0.0f;
        temp = func_800C8A98();
        arg0->actorData[3] = temp;
        func_800C8E54(temp, 150.0f, 450.0f);
        func_80801E18_chevilspirit(arg0);
        return;
    }
    arg0->actorData[3] = 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/evilspirit/func_80801E18_chevilspirit.s")
#else
// NONMATCHING: frame 64 vs 72 (stack slot offsets only)
void func_80801E18_chevilspirit(Actor *arg0) {
    f32 sp3C[3];
    f32 sp30[3];
    f32 sp28;

    if (LOCAL(arg0)->unkC != 0) {
        sp28 = func_800F3780(func_800F0F9C(((f32 *)arg0->actorData)[7], 0.5f), D_80802338_chevilspirit, 3);
        func_80103DFC(arg0, sp30);
        func_800F3214(sp3C, D_80802320_chevilspirit, D_8080232C_chevilspirit, sp28);
        func_800C8CB8(LOCAL(arg0)->unkC, sp30);
        func_800C8E84(LOCAL(arg0)->unkC, (u32 *)sp3C);
        ((f32 *)arg0->actorData)[7] += time_getDelta();
    }
}
#endif

s32 func_80801EC4_chevilspirit(Actor *arg0) {
    s32 id;

    id = character_getActiveIndex();
    if (func_800F6D24(id)) {
        return 0;
    }
    if (func_800F8004(id)) {
        return 0;
    }
    return 1;
}

void func_80801F1C_chevilspirit(Actor *arg0, s32 arg1, s32 arg2) {
    u8 *mem = actor_getAdditionalMem(arg0, 0);

    switch (arg1) {
    case 0x15C5:
        func_80802090_chevilspirit(arg0, D_80802350_chevilspirit);
        func_80102424(arg0, 0xA);
        _subaddiefade_entrypoint_5(arg0);
        break;
    case 0x15CB:
        func_80102424(arg0, 8);
        _susubgame_entrypoint_4(arg0, mem + 0x40);
        func_800F82D4(character_getActiveIndex(), 0);
        _plcamera_entrypoint_8(character_getActiveIndex());
        flag_setValueTrue(0xCA);
        break;
    case 0x15C6:
    case 0x15C7:
    case 0x15C8:
    case 0x15C9:
        func_80102424(arg0, 0xD);
        arg0->unk58 = rand_fBounded(5.0f, 8.0f);
        break;
    case 0x15CA:
    default:
        break;
    }
}

void func_80802024_chevilspirit(Actor *arg0, s32 arg1, s32 arg2) {
    u8 *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (!func_800C07F4() && arg1 == 0x15C5 && arg2 == 1) {
        _susubgame_entrypoint_6(arg0, mem + 0x40, 5, 0x20, 0);
    }
}

void func_80802090_chevilspirit(Actor *arg0, void *arg1) {
    if (arg0->unk5F == 0) {
        arg0->unk5F = _subaddieaudioquick_entrypoint_1(arg0, arg0->position);
        func_800C330C(arg0->unk5F, 3);
    }
    func_800C3058(arg0->unk5F, 0x55F0);
    func_800C31DC(arg0->unk5F, 1.0f);
    func_800C4350(arg0->unk5F, arg0->position, arg1);
    func_800C3BDC(arg0->unk5F);
}

void func_80802118_chevilspirit(Actor *arg0) {
    if (arg0->unk5F != 0) {
        if (!func_800C3D78(arg0->unk5F)) {
            func_800C2FDC(arg0->unk5F);
            arg0->unk5F = 0;
        }
    }
}
