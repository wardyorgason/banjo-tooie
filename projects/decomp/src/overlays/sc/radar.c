#include "common.h"
#include "core2/1ECE0B0.h"
#include "core2/1E77A20.h"

typedef struct {
    /* 0x0 */ s32 unk0;
    /* 0x4 */ s16 unk4;
    /* 0x6 */ s16 unk6;
    /* 0x8 */ u8 unk8;
    /* 0x9 */ u8 unk9;
    /* 0xA */ u8 unkA;
    /* 0xB */ u8 unkB;
    /* 0xC */ u8 unkC;
    /* 0xD */ u8 unkD;
    /* 0xE */ u8 unkE;
    /* 0xF */ u8 unkF;
} RadarItem;

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ u8 unk8;
    /* 0x09 */ u8 unk9;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ RadarItem unk10[6];
    /* 0x70 */ RadarItem unk70[6];
    /* 0xD0 */ u8 unkD0[0x20];
} RadarEntry;

extern RadarEntry B_80800E50_scradar[];
extern s16 D_80800E30_scradar[];
extern u8 D_80800E3C_scradar[][2];
extern void func_800B9990(GraphicsBuffers*);
extern void func_80800000_scradar(GraphicsBuffers*, RadarEntry*, void*);
extern s32 func_80800768_scradar(s32);
extern void func_808007D4_scradar(RadarItem*, void*, f32);
extern void func_800A8A04(s32, s32*, s32*, s32*, s32*);
extern s32 _gcstatusDll_entrypoint_16(s32);

extern s32 func_8001210C(s32);

#define RADAR_W(a, b) \
    g = arg0->gfx++; \
    g->words.w0 = (a); \
    g->words.w1 = (b)
#define RADAR_RECT(lx, ly, ux, uy) \
    RADAR_W(0xE4000000 | (((lx) & 0xFFF) << 12) | ((ly) & 0xFFF), (((ux) & 0xFFF) << 12) | ((uy) & 0xFFF))
#define RADAR_PAIR \
    RADAR_W(0xE1000000, 0); \
    RADAR_W(0xF1000000, 0x01000100)

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/sc/radar/func_80800000_scradar.s")
#else
// NONMATCHING: frame 40 vs 176 and spill slots, register allocation ($ra as temp in the original), scheduling of the display-list stores
void func_80800000_scradar(GraphicsBuffers* arg0, RadarEntry* arg1, void* arg2)
{
    RadarItem* it;
    Gfx* g;
    s32 x;
    s32 y;
    s32 sz;

    it = (RadarItem*)arg2;
    x = (it->unk4 + arg1->unk0) & ~3;
    y = (it->unk6 + arg1->unk4) & ~3;
    RADAR_W(0xE7000000, 0);
    switch (it->unkC) {
    case 0:
        RADAR_W(0xF8000000, 0xFFFFFF80);
        RADAR_RECT(x + 8, y + 4, x - 4, y);
        RADAR_PAIR;
        RADAR_RECT(x + 4, y + 8, x, y - 4);
        RADAR_PAIR;
        break;
    case 1:
        RADAR_W(0xF8000000, ((it->unk8 >> 2) << 24) | (((it->unk9 >> 2) & 0xFF) << 16) | (((it->unkA >> 2) & 0xFF) << 8) |
                                (((it->unkB >> 1) + (it->unkB >> 2)) & 0xFF));
        RADAR_RECT(x + 8, y + 8, x - 8, y - 8);
        RADAR_PAIR;
        RADAR_W(0xE7000000, 0);
        RADAR_W(0xF8000000, (it->unk8 << 24) | (it->unk9 << 16) | (it->unkA << 8) | it->unkB);
        RADAR_RECT(x + 4, y + 4, x - 4, y - 4);
        RADAR_PAIR;
        break;
    case 2:
        if (func_8001210C(4)) {
            RADAR_W(0xF8000000, (it->unk8 << 24) | (it->unk9 << 16) | (it->unkA << 8) | it->unkB);
            RADAR_RECT(x + 8, y + 4, x - 4, y);
            RADAR_PAIR;
            RADAR_RECT(x + 4, y + 8, x, y - 4);
            RADAR_PAIR;
        }
        break;
    case 4:
        sz = (s32)(*(f32*)arg2 * 8.0f);
        RADAR_W(0xF8000000, (it->unkB >> 1) & 0xFF);
        RADAR_RECT(x + 6, y + 14, x - 6, y - 14);
        RADAR_PAIR;
        RADAR_RECT(x + 10, y + sz + 6, x - 10, y + sz - 6);
        RADAR_PAIR;
        RADAR_W(0xE7000000, 0);
    case 3:
        sz = (s32)(*(f32*)arg2 * 8.0f);
        RADAR_W(0xF8000000, (it->unk8 << 24) | (it->unk9 << 16) | (it->unkA << 8) | it->unkB);
        RADAR_RECT(x + 2, y + 10, x - 2, y - 10);
        RADAR_PAIR;
        RADAR_RECT(x + 6, y + sz + 2, x - 6, y + sz - 2);
        RADAR_PAIR;
        break;
    }
}
#endif

void func_8080074C_scradar(void* arg0, u8 arg1, u8 arg2, u8 arg3)
{
    ((u8*)arg0)[0] = arg1;
    ((u8*)arg0)[1] = arg2;
    ((u8*)arg0)[2] = arg3;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/sc/radar/func_80800768_scradar.s")
#else
// NONMATCHING: bnel vs beq for the transform==6 test and the order of the li constants
s32 func_80800768_scradar(s32 arg0)
{
    s32 t;

    t = character_getTransform(arg0);
    if (t == 6) {
        return 4;
    }
    if (t == 12) {
        return 3;
    }
    if (func_8009E674(character_getPlayerState(arg0), 0x20)) {
        return 2;
    }
    return 1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/sc/radar/func_808007D4_scradar.s")
#else
// NONMATCHING: frame 80 vs 72 (locals 8 bytes lower), .rodata vs R_ labels, fp register choice
#include "core1/1E2B200.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
extern f32 sqrtf(f32);

void func_808007D4_scradar(RadarItem* arg0, void* arg1, f32 arg2)
{
    s32 idx;
    f32 v[3];
    f32 dist;
    f32 ang;
    u8 t;

    idx = arg0->unkD;
    character_getCoords(idx, v);
    ml_getdiff_vec3f(v, (f32*)arg1, v);
    dist = sqrtf(v[2] * v[2] + v[0] * v[0]);
    ang = ml_normalizeAngle_f(func_80013B70(v[0], v[2], dist) - arg2);
    if (dist > 5000.0f) {
        dist = 5000.0f;
    }
    dist *= 0.01f;
    arg0->unk4 = -ml_sin2f(ang) * dist;
    arg0->unk6 = -ml_cos2f() * dist;
    t = func_80800768_scradar(idx);
    arg0->unkC = t;
    switch (t) {
    case 1:
    case 2:
        *(f32*)arg0 = 0.0f;
        break;
    case 3:
    case 4:
        *(f32*)arg0 = func_800F0DC0(v[1] * 0.001f, 1.0f);
        break;
    default:
        *(f32*)arg0 = 0.0f;
        break;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/sc/radar/scradar_entrypoint_0.s")
#else
// NONMATCHING: register allocation, frame layout, branch-likely and redundant reloads only
void scradar_entrypoint_0(void)
{
    s32 count;
    s32 i;
    s32 j;
    s32 ch;
    s32 idx;
    s32 mode;
    s32 other;
    RadarEntry* cur;
    RadarItem* item;
    s32 sp84;
    s32 sp80;
    s32 sp7C;
    s32 sp78;
    s32 sp6C[3];
    u8 val;
    f32 f20;

    count = func_800A946C();
    mode = 0;
    if (func_80800768_scradar(0) == 4) {
        mode = 1;
    }
    for (i = 0; i < count; i++) {
        idx = _gcstatusDll_entrypoint_16(i);
        cur = &B_80800E50_scradar[i];
        cur->unkC = 1;
        cur->unkE = 0;
        cur->unkA = D_80800E30_scradar[idx];
        cur->unk8 = D_80800E3C_scradar[idx][mode];
    }

    for (ch = 0; ch < 8; ch++) {
        if (!func_800F6438(ch)) {
            continue;
        }
        other = func_800A940C(ch);
        idx = _gcstatusDll_entrypoint_16(other);
        val = func_80092258(character_getPlayerState(ch));
        if (count <= 0) {
            continue;
        }
        for (i = 0; i < count; i++) {
            cur = &B_80800E50_scradar[i];
            if (_gcstatusDll_entrypoint_16(i) != idx) {
                cur->unkE++;
                item = &cur->unk70[cur->unkE - 1];
                item->unkB = val;
            } else if (i != other) {
                cur->unkC++;
                item = &cur->unk10[cur->unkC - 1];
                item->unkB = 0x60;
            } else if (func_800A9420(ch)) {
                item = &cur->unk10[0];
                item->unkB = 0xC0;
            } else {
                cur->unkC++;
                item = &cur->unk10[cur->unkC - 1];
                item->unkB = 0x60;
            }
            item->unkD = ch;
        }
    }

    for (i = 0; i < count; i++) {
        cur = &B_80800E50_scradar[i];
        func_800A8A04(i, &sp84, &sp80, &sp7C, &sp78);
        cur->unk0 = (sp7C + sp84 - 0x19) * 4;
        cur->unk4 = (sp78 + sp80 - 0x13) * 4;
        if (cur->unkC != 0) {
            cur->unk10[0].unk4 = 0;
            cur->unk10[0].unk6 = 0;
            cur->unk10[0].unkC = 0;
            character_getCoords(cur->unk10[0].unkD, sp6C);
            f20 = 180.0f + func_800F5F24(cur->unk10[0].unkD);
            for (j = 1; j < cur->unkC; j++) {
                func_808007D4_scradar(&cur->unk10[j], sp6C, f20);
                func_8080074C_scradar(&cur->unk10[j].unk8, 0xFF, 0xFF, 0xFF);
            }
            for (j = 0; j < cur->unkE; j++) {
                func_8080074C_scradar(&cur->unk70[j].unk8, 0xFF, 0x20, 0x20);
                func_808007D4_scradar(&cur->unk70[j], sp6C, f20);
            }
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/sc/radar/scradar_entrypoint_1.s")
#else
// NONMATCHING: register allocation/frame size and inner index strength-reduction only
void scradar_entrypoint_1(GraphicsBuffers* arg0)
{
    s32 count;
    s32 i;
    s32 j;
    RadarEntry* cur;
    GraphicsBuffers* buf;
    Gfx* g;

    count = func_800A946C();
    for (i = 0; i < count; i++) {
        cur = &B_80800E50_scradar[i];
        if (cur->unkC != 0) {
            func_800E253C(1.25f);
            func_800E257C(cur->unk8);
            func_800E2434(1);
            buf = graphics_getGraphicsBuffer();
            draw_2D_Image(buf, asset_load(cur->unkA), 0, (s32*)cur);
        }
    }

    func_800B9990(arg0);

    for (i = 0; i < count; i++) {
        cur = &B_80800E50_scradar[i];
        if (cur->unkC != 0) {
            for (j = 0; j < cur->unkC; j++) {
                func_80800000_scradar(arg0, cur, &cur->unk10[j]);
            }
            for (j = 0; j < cur->unkE; j++) {
                func_80800000_scradar(arg0, cur, &cur->unk70[j]);
            }
        }
    }

    g = arg0->gfx++;
    g->words.w0 = 0xE7000000;
    g->words.w1 = 0;
    g = arg0->gfx++;
    g->words.w0 = 0xE3000A01;
    g->words.w1 = 0x100000;
}
#endif
