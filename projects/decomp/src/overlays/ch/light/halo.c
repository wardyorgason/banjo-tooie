#include "common.h"

void func_800E8830(u8, f32*);
void func_800E87E0(u8);
void _subaddiedraw25d_entrypoint_0(Actor*);
void* asset_load(s32);
s32 func_800A89F8(void);
s32 func_800E8918(u8, s32, s32, f32*);
void func_800E24F8(s32, s32, s32);
void func_800E257C(s32);
void func_800E2588(u32);
void func_800E2AA4(s32, void*, s32, s32, f32*, f32*);
f32 ml_map_f(f32, f32, f32, f32, f32);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
s32 func_800BF8E4();
s32 func_800C8A98(void);
void func_800C8CB8(s32, f32[3]);
void func_800C8D4C(s32, f32*);
void func_800C8F64(s32, s32);
void func_800C8FB0(s32, u32, u32, u32);
void func_800C8FE0(s32, s32);
s32 func_800E8714(s32);
void func_800E8870(u8, f32);
void _subaddiefade_entrypoint_11(Actor*, s32*);

void func_80800000_chlighthalo(u8* arg0)
{
    u8 v = arg0[0x34];

    if (v) {
        func_800E8830(v, (f32*)(arg0 + 4));
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/light/halo/func_80800030_chlighthalo.s")
#else
// NONMATCHING: only register numbers differ (v0/a1 vs a1/a2)
void func_80800030_chlighthalo(u8* arg0)
{
    s32 v = arg0[0x34];

    if (v != 0) {
        func_800E87E0(v);
        arg0[0x34] = 0;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/light/halo/func_80800068_chlighthalo.s")
#else
// NONMATCHING: register allocation, 0x50/0x54 stack slot order and -1.0f rematerialisation differ
void func_80800068_chlighthalo(Actor* arg0, s32 arg1)
{
    f32 d[2];
    s32 ret;
    s32 add;
    f32 light;
    f32 v18;
    f32 sp3C[3];

    add = 0;
    ret = func_800E8918(*(u8*)((u8*)arg0 + 0x34), func_800A89F8(), 0, d);
    switch (ret) {
    case -1:
        if (arg0->unk64_20) {
            light = 1.0f;
            v18 = 1.0f;
            if (d[0] < arg0->scale * -30.0f || 304.0f + arg0->scale * 30.0f < d[0]) {
                light = -1.0f;
            } else if (d[0] <= 0.0f && arg0->scale * -30.0f <= d[0]) {
                light = ml_map_f(d[0], 0.0f, arg0->scale * -30.0f, 1.0f, 0.0f);
            } else if (304.0f <= d[0] && d[0] <= 304.0f + arg0->scale * 30.0f) {
                light = ml_map_f(d[0], 304.0f, 304.0f + arg0->scale * 30.0f, 1.0f, 0.0f);
            }
            if (d[1] < arg0->scale * -30.0f || 228.0f + arg0->scale * 30.0f < d[1]) {
                v18 = -1.0f;
            } else if (d[1] <= 0.0f && arg0->scale * -30.0f <= d[1]) {
                v18 = ml_map_f(d[1], 0.0f, arg0->scale * -30.0f, 1.0f, 0.0f);
            } else if (228.0f <= d[1] && d[1] <= 228.0f + arg0->scale * 30.0f) {
                v18 = ml_map_f(d[1], 228.0f, 228.0f + arg0->scale * 30.0f, 1.0f, 0.0f);
            }
            if (v18 != -1.0f && v18 != -1.0f) {
                ret = 1;
                add = (s32)((light + v18) * 0.5f * 255.0f);
                goto done;
            }
        }
        /* fall through */
    case 0:
        add = (s32)((f32)arg0->alpha * 0.3f);
        if (add != 0) {
            ret = 1;
        }
        break;
    case 1:
        add = 0xFF;
        break;
    }
done:
    arg0->alpha = (arg0->alpha + add) >> 1;
    if (ret == 1) {
        _subaddiedraw25d_entrypoint_0(arg0);
        ml_vec3f_assign_value(sp3C, arg0->scale, arg0->scale, arg0->scale);
        func_800E2588(0);
        func_800E24F8(arg0->unk98, arg0->unk99, arg0->unk9A);
        func_800E257C(arg0->alpha);
        func_800E2AA4(arg1, asset_load(arg0->unk0->unk14), 0, 0, arg0->position, sp3C);
        *(u8*)((u8*)arg0 + 0x65) |= 0x10;
    } else {
        *(u8*)((u8*)arg0 + 0x65) &= ~0x10;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/light/halo/func_80800448_chlighthalo.s")
#else
// NONMATCHING: srl scheduling, one stack slot (pos spill) 32 vs 36, rodata labels
typedef struct {
    f32 v[2];
} HaloV2;

static const HaloV2 D_808006A0_chlighthalo = { { 250.0f, 400.0f } };

s32 func_80800448_chlighthalo(Actor* arg0, s32 arg1, s32 arg2)
{
    u32 color;
    s32 rgb[3];
    HaloV2 size;
    f32* pos;

    if (arg1 == 0x95) {
        switch ((s32)arg0->unk74_7 - 0x32) {
            case 0:
            case 10:
                color = 0xFFFF2000;
                break;
            case 1:
            case 11:
                color = 0x20FF0000;
                break;
            case 2:
            case 12:
                color = 0xFF202000;
                break;
            case 3:
            case 4:
            case 13:
            case 14:
                color = 0x20FFFF00;
                break;
            case 5:
            case 15:
                color = 0xFF802000;
                break;
            case 6:
            case 16:
                color = 0xFF60FF00;
                break;
            case 7:
            case 17:
                color = 0xFFFFFF00;
                break;
            case 8:
            case 9:
            default:
                color = 0xFFFFFF00;
                break;
        }
        rgb[0] = (color & 0xFF000000) >> 24;
        rgb[1] = (color & 0xFF0000) >> 16;
        rgb[2] = (color & 0xFF00) >> 8;
        _subaddiefade_entrypoint_11(arg0, rgb);
        if ((s32)arg0->unk74_7 < 0x3C) {
            if (func_800BF8E4() > 0) {
                size = D_808006A0_chlighthalo;
                size.v[0] *= arg0->scale;
                size.v[1] *= arg0->scale;
                arg0->actorData[3] = func_800C8A98();
                func_800C8FB0(arg0->actorData[3], rgb[0], rgb[1], rgb[2]);
                func_800C8CB8(arg0->actorData[3], arg0->position);
                func_800C8F64(arg0->actorData[3], 5);
                func_800C8D4C(arg0->actorData[3], size.v);
                func_800C8FE0(arg0->actorData[3], 1);
            }
        }
        pos = arg0->position;
        *(u8*)((u8*)arg0 + 0x34) = func_800E8714(1);
        func_800E8830(*(u8*)((u8*)arg0 + 0x34), pos);
        arg0->rotation[1] += 50.0f;
        func_800E8870(*(u8*)((u8*)arg0 + 0x34), 50.0f);
        arg0->alpha = 0;
        arg0->unk64_20 = 0;
        return 1;
    }
    return 0;
}
#endif

void func_80800630_chlighthalo(s32 arg0) 
{
}
extern ActorData D_808006A8_chlighthalo;
ActorData* chlighthalo_entrypoint_0()
{
    return &D_808006A8_chlighthalo;
}
