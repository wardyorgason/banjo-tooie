#include "common.h"
#include "core2/1EB3750.h"
#include "core2/1ED8C80.h"
#include "core2/1E93440.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1EDCA30.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDA900.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC7B0.h"
#include "core2/1EE27C0.h"
#include "core2/1EDFED0.h"
#include "ca/pod.h"
#include "ch/glowbo.h"
#include "fx/rain.h"
#include "su/baddieDll.h"
#include "su/baddiefind.h"

typedef struct {
    s16 unk0;
    u8 pad2[0xD];
    u8 unkF;
} RainbowCol;

void func_80800270_chrainbow(Actor*, s32);
void func_808005E0_chrainbow(f32*, s32);
void func_80800EB4_chrainbow(Actor*, void*);
void func_80800CD4_chrainbow(Actor*);
s32 func_80800D88_chrainbow(Actor*, s32, s32);
void func_80800440_chrainbow(Actor*);
void chrainbow_entrypoint_0(Actor*, RainbowCol*, RainbowCol*, s32, Unk80132ED0*);
void func_8080063C_chrainbow(Actor*, f32, s32);

extern s32 D_80800FD0_chrainbow[];
extern Vec3f D_80801004_chrainbow;
extern void func_800B99CC(void*, s32, Vec3f*);

void func_80800000_chrainbow(Actor* arg0)
{
    func_80800270_chrainbow(arg0, flag_getValue(FLAG_1E1_PHYSICAL_CCL_RainbowSpawned) ? 0xD : 1);
}

extern void _chrainbow_entrypoint_0();
void func_80800838_chrainbow(Actor*);

void func_8080003C_chrainbow(Actor* arg0)
{
    switch (arg0->unk70_10)
    {
        case 1:
            if (func_801065A4(arg0))
            {
                func_80103110(arg0, 0);
            }
            break;
        case 2:
            if (flag_getValue(0x9DE))
            {
                func_80800270_chrainbow(arg0, 3);
            }
            break;
        case 3:
            if (timer_reachedValueInc(&arg0->unk58, 5.0f))
            {
                func_80800270_chrainbow(arg0, 4);
            }
            break;
        case 4:
            if (timer_reachedValueInc(&arg0->unk58, 6.5f))
            {
                func_80800270_chrainbow(arg0, 5);
            }
            ((f32*)arg0->actorData)[7] = ml_map_f(arg0->unk58, 5.0f, 6.5f, 0.0f, 1.0f);
            break;
        case 5:
            if (timer_reachedValueInc(&arg0->unk58, 10.5f))
            {
                func_80800270_chrainbow(arg0, 6);
            }
            break;
        case 6:
            if (timer_reachedValueInc(&arg0->unk58, 13.5f))
            {
                func_80800270_chrainbow(arg0, 7);
            }
            break;
        case 8:
            if (timer_reachedValueInc(&arg0->unk58, 18.5f))
            {
                func_80800270_chrainbow(arg0, 9);
            }
            break;
        case 12:
            if (timer_reachedValueInc(&arg0->unk58, 20.5f))
            {
                func_80800270_chrainbow(arg0, 0xD);
            }
            ((f32*)arg0->actorData)[7] = ml_map_f(arg0->unk58, 18.5f, 20.5f, 1.0f, 0.0f);
            break;
        case 13:
            if (func_801065A4(arg0))
            {
                if (!arg0->unk64_20)
                {
                    arg0->unk64_20 = 1;
                    _glid_entrypoint_0(func_801065A4(arg0), 1, _chrainbow_entrypoint_0, arg0->unk0);
                }
            }
            break;
        case 7:
        case 9:
        case 10:
        case 11:
        default:
            break;
    }
    func_80800838_chrainbow(arg0);
    if (func_801065A4(arg0))
    {
        _glid_entrypoint_0(func_801065A4(arg0), 1, _chrainbow_entrypoint_0, arg0->unk0);
    }
}

extern s32 func_800B7C54(void);
extern void _subaddieDll_entrypoint_0(Actor*);

void func_80800270_chrainbow(Actor* arg0, s32 arg1)
{
    switch (arg1)
    {
        case 1:
            func_80103110(arg0, 0);
            arg0->unk64_20 = 0;
            arg0->unk64_16 = 0;
            arg0->unk58 = 0.0f;
            ((f32*)arg0->actorData)[7] = 0.0f;
            break;
        case 2:
            func_80800440_chrainbow(arg0);
            flag_setValueFalse(0x9DF);
            break;
        case 3:
            event_sendToActorsOfType(0x2B0, 0xBB, 0xC);
            _capod_entrypoint_13(arg0->unk0, arg0->unk0, 9, 0x810);
            arg0->unk58 = 0.0f;
            break;
        case 4:
            _fxrain_entrypoint_7(func_800B7C54());
            _chglowbo_entrypoint_6();
            flag_setValueTrue(0x580);
            break;
        case 8:
            arg0->unk64_16 = 1;
            ((f32*)arg0->actorData)[7] = 1.0f;
            _capod_entrypoint_13(arg0->unk0, arg0->unk0, 0xC, 0x4810);
            _subaddieDll_entrypoint_0(arg0);
            break;
        case 12:
            arg0->unk58 = 18.5f;
            _capod_entrypoint_13(arg0->unk0, arg0->unk0, 0x5A, 0x2810);
            break;
        case 13:
            _fxrain_entrypoint_8(func_800B7C54());
            flag_setValueFalse(0x9DE);
            flag_setValueTrue(0x9DF);
            flag_setValueTrue(0x1E1);
            func_80100074(arg0, 0, 0);
            _subaddieDll_entrypoint_0(arg0);
            func_8010A63C(arg0);
            arg0->unk64_20 = 0;
            ((f32*)arg0->actorData)[7] = 0.0f;
            arg0->unk58 = 20.5f;
            func_80103110(arg0, 0);
            break;
        case 5:
        case 6:
        case 7:
        case 9:
        case 10:
        case 11:
        default:
            break;
    }
    func_80101FDC(arg0, arg1);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/rainbow/func_80800440_chrainbow.s")
#else
// NONMATCHING: stack slot offsets and frame size only (8 bytes smaller)
void func_80800440_chrainbow(Actor* arg0)
{
    u8* seg;
    f32* p8;
    f32* p14;
    s32 i;
    f32 sp84[3];
    f32 sp78[3];

    seg = (u8*)func_80100074(arg0, 0, 0xC0);
    p8 = (f32*)(seg + 8);
    p14 = (f32*)(seg + 0x14);
    for (i = 0; i < 6; i++, seg += 0x20, p8 += 8, p14 += 8)
    {
        seg[0] = 1;
        ml_vec3f_clear(p8);
        *(f32*)(seg + 4) = 0.0f;
        func_800EEC70(sp84, arg0->rotation[0], arg0->rotation[1] - 90.0f, func_80103EAC(arg0));
        sp78[0] = sp84[0] + arg0->position[0];
        sp78[1] = arg0->position[1] - func_80103EF4(arg0);
        sp78[2] = sp84[2] + arg0->position[2];
        func_800EEC70(sp84, arg0->rotation[0], arg0->rotation[1] - 180.0f, arg0->scale * 800.0f * ((f32)i / 5.0f));
        ml_vec3f_sum(p14, sp78, sp84);
    }
}
#endif

void func_808005E0_chrainbow(f32* arg0, s32 arg1)
{
    s32 handle;

    handle = func_800B53A4(1);
    func_800BA3FC(handle, arg1 + 0x9DF);
    func_800BABB8(handle, arg0, NULL, 1.0f, D_80800FD0_chrainbow);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/rainbow/func_8080063C_chrainbow.s")
#else
// NONMATCHING: register choice, stack slot offsets and instruction scheduling only
void func_8080063C_chrainbow(Actor* arg0, f32 arg1, s32 arg2)
{
    s32 i;
    f32 f20;
    s32 s1;
    f32 sp9C[3];
    f32 sp90[3];
    f32 sp84[3];
    f32 f22;
    f32 f24;

    for (i = 0; i < arg2; i++)
    {
        f20 = ml_mapNormal_f(rand_f(), arg1, 1.0f);
        s1 = rand_iBounded(0, 6);
        func_800EEC70(sp9C, arg0->rotation[0], arg0->rotation[1] - 90.0f, func_80103EAC(arg0));
        sp90[0] = ml_mapNormal_f(f20, -sp9C[0], sp9C[0]) + arg0->position[0];
        f24 = func_80103EF4(arg0);
        f22 = func_800138D0(ml_mapNormal_f(f20, 90.0f, 270.0f));
        sp90[1] = (-func_80103EF4(arg0) * f22) + (arg0->position[1] - f24);
        sp90[2] = ml_mapNormal_f(f20, -sp9C[2], sp9C[2]) + arg0->position[2];
        func_800EEC70(sp84, arg0->rotation[0], arg0->rotation[1] - 180.0f, arg0->scale * 800.0f * ((f32)s1 / 5.0f));
        ml_vec3f_add(sp84, sp90);
        func_808005E0_chrainbow(sp84, s1);
    }
}
#endif

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 pos[3];
    f32 unk14[3];
} RainbowSeg;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/rainbow/func_80800838_chrainbow.s")
#else
// NONMATCHING: register choice, frame size (0xA8 vs 0xB0), operand order of float adds; jtbl label vs .rodata
void func_80800838_chrainbow(Actor* arg0)
{
    RainbowSeg* mem;
    f32 a;
    f32 b;
    f32 c;
    f32 yaw;
    f32 len;
    f32 yoff;
    f32 sp9C[3];
    f32 sp84[3];
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg0->unk70_10)
    {
        case 3:
        case 4:
        case 5:
            a = ml_map_f(arg0->unk58, 0.0f, 10.5f, 0.0f, 1.0f);
            b = ml_map_f(arg0->unk58, 0.0f, 5.0f, 0.0f, 200.0f);
            c = ml_map_f(arg0->unk58, 0.0f, 10.5f, 360.0f, 720.0f);
            yaw = a * c * 2.0f;
            for (i = 0; i < 6; i++)
            {
                ml_vec3f_copy(mem[i].pos, func_80106790(arg0->unk3C)->position);
                ml_vec3f_getVecFromYaw(sp9C, yaw + (f32)i * 60.0f, 100.0f);
                ml_vec3f_add(mem[i].pos, sp9C);
                mem[i].pos[1] += b;
                func_808005E0_chrainbow(mem[i].pos, i);
            }
            break;
        case 6:
            a = ml_map_f(arg0->unk58, 10.5f, 13.5f, 0.0f, 1.0f);
            len = a * 1000.0f + 100.0f;
            yoff = a * 1000.0f + 200.0f;
            yaw = (a * 720.0f) * 2.0f;
            for (i = 0; i < 6; i++)
            {
                ml_vec3f_copy(mem[i].pos, func_80106790(arg0->unk3C)->position);
                ml_vec3f_getVecFromYaw(sp84, yaw + (f32)i * 60.0f, len);
                ml_vec3f_add(mem[i].pos, sp84);
                mem[i].pos[1] += yoff;
                func_808005E0_chrainbow(mem[i].pos, i);
            }
            break;
        case 8:
            func_8080063C_chrainbow(arg0, 0.0f, 4);
            break;
        case 7:
        default:
            break;
    }
}
#endif

void chrainbow_entrypoint_0(Actor* arg0, RainbowCol* src, RainbowCol* dst, s32 count, Unk80132ED0* arg4)
{
    Actor* v;
    f32 a;
    f32 b;
    RainbowCol* end;
    f32 x;

    v = func_80106790(arg4);
    b = ml_map_f(v->unk58, 13.5f, 18.0f, -3200.0f, 3200.0f);
    a = ml_map_f(v->unk58, 14.0f, 18.5f, -3200.0f, 3200.0f);
    end = dst + count;
    for (; dst < end; dst++, src++)
    {
        x = (f32)src->unk0;
        if (x < a)
        {
            dst->unkF = src->unkF;
        }
        else if (x < b)
        {
            dst->unkF = ml_map_f(x, a, b, (f32)src->unkF, 0.0f);
        }
        else
        {
            dst->unkF = 0;
        }
    }
}

extern s32 _subaddiefind_entrypoint_4(s32, Actor**, s32);

void func_80800CD4_chrainbow(Actor* arg0)
{
    Actor* arr[3];
    s32 found;
    s32 i;

    i = _subaddiefind_entrypoint_4(0x480, arr, 3);
    found = 0;
    for (i--; i >= 0; i--) {
        if (func_8010114C(arr[i]->unk0, 0x4B, 0)) {
            found = 1;
            break;
        }
    }
    if (found) {
        func_80800270_chrainbow(arg0, 0xB);
    } else {
        func_80800270_chrainbow(arg0, 0xC);
    }
}

s32 func_80800D88_chrainbow(Actor* arg0, s32 event, s32 arg2)
{
    Actor* v;

    switch (event) {
    case 0xB:
        _capod_entrypoint_14();
        if (arg2 == 9) {
            if (flag_getValue(FLAG_1E1_PHYSICAL_CCL_RainbowSpawned)) {
                func_80800CD4_chrainbow(arg0);
                return 4;
            }
            func_80800270_chrainbow(arg0, 8);
            return 4;
        }
        if (arg2 == 0xC) {
            func_80800CD4_chrainbow(arg0);
        }
        return 4;
    case 0x4B:
        if (arg2 == 0xC) {
            func_80800270_chrainbow(arg0, 2);
            _subaddieDll_entrypoint_4(arg0, 1);
            func_80103110(arg0, 1);
            return 1;
        }
        return 0;
    case 0x4C:
        func_80800CD4_chrainbow(arg0);
        return 1;
    case 0x95:
        v = _subaddiefind_entrypoint_2(0x2B0, 0);
        if (v) {
            arg0->unk3C = v->unk0;
        }
        return 1;
    }
    return 0;
}
void func_80800EB4_chrainbow(Actor* arg0, void* arg1)
{
    Vec3f v;
    u32 state;

    func_80101870(arg0, arg1);
    state = *(u16*)((u8*)arg0 + 0x72);
    state >>= 10;
    if (state == 1 || state == 0xD)
        return;

    v = D_80801004_chrainbow;
    func_800B99CC(arg1, (s32)ml_mapNormal_f(*(f32*)&arg0->actorData[7], 0.0f, 100.0f), &v);
}

extern ActorData D_80801010_chrainbow;
ActorData* chrainbow_entrypoint_1()
{
    return &D_80801010_chrainbow;
}
