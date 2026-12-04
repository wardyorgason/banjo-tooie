#include "common.h"
#include "core2/1EA5180.h"
#include "core2/1EB3750.h"
#include "gl/cutDll.h"
#include "ca/pod.h"
#include "core2/1EA9160.h"
#include "maps.h"

void _chbouncycastle_entrypoint_4(Actor*);
void _chappearfx_entrypoint_1(Actor*, u32, u32, f32);
u8 _subaddieaudioquick_entrypoint_1(Actor*, f32*);
s32 func_800CC338(f32*, s32, s32);
void func_800DF818(s32);
void func_80102B6C(Actor*, f32);
s32 func_80103AA0(Unk80132ED0*);
s32 func_80103CDC(Actor*, s32);
s32 func_80103D48(Actor*);
s32 func_80103D70(Actor*);
void func_8010B990(Actor*, s32);
void func_80800000_cheel(Actor*);
void func_80801200_cheel(Actor*);
extern s32 D_80800A50_chbouncycastle;
extern s32 D_80800A5C_chbouncycastle;

extern s32 func_80101E14(Actor*, f32);
extern void func_800C3868(u8, f32, f32, f32, f32);
extern u8 func_800C4350(u8, f32*, s16*);
extern f32 ml_map_f(f32, f32, f32, f32, f32);

extern ActorData D_80800930_chbouncycastle;
ActorData* chbouncycastle_entrypoint_0()
{
    return &D_80800930_chbouncycastle;
}
extern ActorData D_80800978_chbouncycastle;
ActorData* chbouncycastle_entrypoint_1()
{
    return &D_80800978_chbouncycastle;
}
extern ActorData D_808009C0_chbouncycastle;
ActorData* chbouncycastle_entrypoint_2()
{
    return &D_808009C0_chbouncycastle;
}
extern ActorData D_80800A08_chbouncycastle;
ActorData* chbouncycastle_entrypoint_3()
{
    return &D_80800A08_chbouncycastle;
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bouncycastle/chbouncycastle_entrypoint_4.s")
#else
// NONMATCHING: stack spill slots 4 bytes higher than the original (frame size same)
void chbouncycastle_entrypoint_4(Actor* arg0) {
    s32* sp28;
    s32* sp24;
    AnimCtrl* anim;

    sp28 = (s32*)func_801039E4(arg0->unk0);
    sp24 = actor_getAdditionalMem(arg0, 0);
    func_80103D48(arg0);
    sp24[0] = sp28[10];
    if (arg0->unk8C != 0 && (arg0->unk70_10 == 2 || arg0->unk79_4 != 0)) {
        anim = func_80104248(arg0);
        func_8008B304(anim);
        func_800DF41C(func_8008B4D4(anim));
    } else {
        sp28[10] = 0;
    }
    if (arg0->unk79_4 != 1) {
        if (arg0->unk70_24 || arg0->unk70_21) {
            func_800DF818(func_80103CDC(arg0, (s32)sp28));
        }
    }
    func_800DF830(1);
    func_80103D70(arg0);
    *(u8*)((u8*)arg0 + 0x7E) |= 0x10;
}
#endif

void _glidmake_entrypoint_4(s32);
s32 _glidmake_entrypoint_5(s32, s32);
s32 func_801065A4(Actor*);
void func_8010647C(Actor*, s32);

void func_80800148_chbouncycastle(Actor* arg0) {
    s32 tmp;

    tmp = func_801065A4(arg0);
    if (tmp != 0) {
        _glidmake_entrypoint_4(tmp);
    }
    func_8010647C(arg0, _glidmake_entrypoint_5(arg0->unk0->unk14, 0));
}

typedef struct {
    s32 pad[10];
    s32 unk28;
} Unk80800198;

void func_80800198_chbouncycastle(Actor* arg0, s32 arg1) {
    s32* mem;
    s32 r;

    mem = actor_getAdditionalMem(arg0, 0);
    func_800DF47C(_chbouncycastle_entrypoint_4, arg0);
    r = func_8010347C(arg0->unk0);
    func_800DE448(NULL, NULL, arg0->scale, NULL, r);
    if (arg0->unk7C_12) {
        ((Unk80800198*)func_80103AA0(arg0->unk0))->unk28 = mem[0];
        if (arg0->unk79_4 != 0) {
            arg0->unk79_4--;
            if (arg0->unk79_4 == 0) {
                func_80800148_chbouncycastle(arg0);
            }
        }
    }
}

void func_8080051C_chbouncycastle();
s32 func_80101DDC(Actor*);
void func_80102424(Actor*, s32);

void func_80800254_chbouncycastle(Actor* arg0) {
    s32 state;

    state = arg0->unk70_10;
    if (state == 2) {
        func_8080051C_chbouncycastle();
        if (func_80101DDC(arg0) != 0) {
            func_80102424(arg0, 3);
            flag_setValueTrue(0xB2);
            arg0->unk79_4 = 3;
        }
        state = arg0->unk70_10;
    }
    if (state == 2 || arg0->unk79_4 != 0) {
        arg0->unk74_22 = 1;
    } else {
        arg0->unk74_22 = 0;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bouncycastle/func_80800308_chbouncycastle.s")
#else
// NONMATCHING: beql vs beq on case 0x49, default returns via a separate branch (original duplicates an
// unreachable b/move v0,zero tail after case 0x3D), and register allocation only
s32 func_80800308_chbouncycastle(Actor* arg0, s32 arg1, s32 arg2) {
    s32* mem;
    Actor* a;

    switch (arg1) {
        case 0xB:
            if (arg2 == 1) {
                _capod_entrypoint_14();
                _capod_entrypoint_13(arg0->unk0, NULL, 0xA, 0x2910);
                func_80108B04(arg0, 0x210);
                return 4;
            }
            return 3;
        case 0x49:
            if (arg2 == 0x20) {
                func_80102424(arg0, 2);
                func_80101EE4(arg0, 0.21590909f);
                *(u8*)((u8*)arg0 + 0x79) &= 0xFF0F;
                _capod_entrypoint_13(arg0->unk0, NULL, 1, 0x2830);
                return 1;
            }
            return 0;
        case 0x3D:
            mem = actor_getAdditionalMem(arg0, 0);
            a = func_80108528(0x210, (f32*)(mem + 1), (s32)*(f32*)((u8*)mem + 0x14), &arg0);
            *(u16*)((u8*)a + 0x76) = (*(u16*)((u8*)a + 0x76) & 0x7F) | (u16)(mem[4] << 7);
            _chappearfx_entrypoint_1(a, 0x22, 1, 1.0f);
            return 1;
        default:
            return 0;
    }
}
#endif

void func_80101EE4(Actor*, f32);
void func_80108A30(s32, s32*, f32, s32);
void func_8010A624(Actor*);
s32 _subaddiemarker_entrypoint_0(void*, s32, f32*, s32);

void func_8080045C_chbouncycastle(Actor* arg0) {
    s32* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    _subaddiemarker_entrypoint_0(arg0, 0x154, (f32*)(mem + 1), 1);
    if (flag_getValue(0xB2) == 0) {
        func_80102424(arg0, 1);
        func_80101EE4(arg0, 0.21590909f);
    } else {
        func_80108A30(0x210, mem + 1, *(f32*)(mem + 5), mem[4]);
        func_80102424(arg0, 3);
    }
    arg0->unk79_4 = 3;
    if (map_getCurrent() != MAP_E1_WW_CRAZY_CASTLE_STOCKADE) {
        func_8010A624(arg0);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bouncycastle/func_8080051C_chbouncycastle.s")
#else
// NONMATCHING: two prologue instructions scheduled differently, .rodata vs R_ labels
void func_8080051C_chbouncycastle(Actor* arg0) {
    s32 i;
    s32 n;
    f32* p;
    f32 val;
    u8 id;

    n = 4;
    p = (f32*)&D_80800A5C_chbouncycastle;
    for (i = 0; i < n; i++) {
        if (func_80101E14(arg0, *p)) {
            val = ml_map_f(i, 0.0f, n - 1, 0.3f, 0.5f);
            id = _subaddieaudioquick_entrypoint_1(arg0, arg0->position);
            func_800C3868(id, 0.15f, 0.25f, val, val + 0.12f);
            func_800C4350(id, arg0->position, (s16*)&D_80800A50_chbouncycastle);
        }
        p++;
    }
}
#endif

void func_80101FDC(Actor*, u32);
s32 timer_reachedZero(f32*);

void func_80800670_chbouncycastle(Actor* arg0) {
    arg0->actorData[4] = func_800CBDD4(arg0->position, 0x64, 1);
    if ((s32)arg0->actorData[4] != -1) {
        func_800CBB80(arg0->actorData[4], flag_getValue(0xB2));
    }
}

void func_808006C4_chbouncycastle(Actor* arg0) {
    switch (arg0->unk70_10) {
        case 2:
            if (timer_reachedZero(&arg0->unk58)) {
                collectable_spawnItem(0x19, 1, 0, 1, 0);
                func_80101FDC(arg0, 1);
            }
            break;
        case 3:
            if (timer_reachedZero(&arg0->unk58)) {
                collectable_spawnItem(0x15, 1, 0, 1, 0);
                func_80101FDC(arg0, 1);
            }
            break;
    }
}

s32 func_80800774_chbouncycastle(Actor* arg0, s32 arg1, f32 arg2) {
    if (arg1 == 0x49) {
        if (_glcutDll_entrypoint_19(0x22) != 0) {
            _capod_entrypoint_13(arg0->unk0, 0, 0xF, 0x2910);
            func_80101FDC(arg0, 2);
            arg0->unk58 = 0.15f;
            return 1;
        }
        if (_glcutDll_entrypoint_19(0x21) != 0) {
            _capod_entrypoint_13(arg0->unk0, 0, 0xC, 0x2910);
            func_80101FDC(arg0, 3);
            arg0->unk58 = 0.15f;
            return 1;
        }
    }
    return 0;
}

void func_80800828_chbouncycastle(s32 arg0) 
{
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bouncycastle/func_80800830_chbouncycastle.s")
#else
// NONMATCHING: frame 8 bytes too large, arg spill slots shifted, compare operands swapped
s32 func_80800830_chbouncycastle(Actor* arg0, s32 arg1, f32 arg2) {
    s32 v;
    s32 a;
    s32 b;

    if (arg1 == 0x95) {
        v = arg0->unk6C_9;
        a = (0x3C7 == v) ? 1 : 0xB;
        b = (0x3C7 == v) ? 2 : 1;
        if (func_8010D278() == a) {
            func_800BF744(b, 0);
            func_8010A624(arg0);
            *(u8*)((u8*)arg0 + 0x65) &= 0xFFFE;
            return 1;
        }
        func_800BF744(b, 1);
        return 1;
    }
    return 0;
}
#endif
