#include "ch/crusher.h"
#include "core2/1EC8070.h"

s32 _subaddieaudioloop_entrypoint_4(Actor*, f32*, u32, u32*);
void _subaddieaudioquick_entrypoint_2(Actor*, f32[3], s32*);
s32 func_80101E14(Actor*, f32);
void func_80101FDC(Actor*, u32);
void func_80101EE4(Actor*, f32);
f32 time_getDelta(void);
void func_8010D254(f32*);
void func_8008FA94(s32, s32);
void func_80090494(s32, s32);
void func_80101CDC(Actor*, f32);
void func_8008FE94(s32, f32*);
s32 func_80090150();
void func_800904C8(s32);
s32 func_80090248(void);
void func_800907C0(f32[3]);
s32 func_800E1610(s32, f32, f32, f32*);
void func_80018820(s32, f32, f32);
void func_80800394_chcrusher(Actor*);
void func_808003E4_chcrusher(Actor*);
void func_80800508_chcrusher(Actor*);
extern u32 D_80800B30_chcrusher;
extern u32 D_80800BE0_chcrusher;
extern f32 D_80800B48_chcrusher[];
extern Vec3f D_80800C88_chcrusher;
extern Vec3f D_80800C94_chcrusher;
extern u32 D_80800CA0_chcrusher;
extern u32 D_80800D10_chcrusher;

s32 func_80800000_chcrusher(Actor* arg0, s32 arg1, f32 arg2)
{
    f32 sp1C[3];

    switch (arg1) {
    case 0x49:
        sp1C[0] = arg0->position[0];
        sp1C[2] = arg0->position[2];
        sp1C[1] = 0.0f;
        func_80108474(0x386, sp1C, -0x5A);
        break;
    default:
        return 0;
    }
    return 1;
}

extern ActorData D_80800B98_chcrusher;
ActorData* chcrusher_entrypoint_0()
{
    return &D_80800B98_chcrusher;
}
s32 func_800BABB8(s32, f32*, f32*, f32, s32*);
extern s32 D_80800BF0_chcrusher[];
void func_80101870(Actor*, void*);
s32 func_80104130();
void func_800DBEFC(void*, s32, f32*);

void func_80800068_chcrusher(Actor* arg0, void* arg1)
{
    func_80101870(arg0, arg1);
    if (arg0->unk7C_12) {
        func_800DBEFC((void*)func_80104130(), 6, (f32*)((u8*)arg0 + 0x18));
        func_800DBEFC((void*)func_80104130(), 4, (f32*)((u8*)arg0 + 0x28));
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/crusher/func_808000D4_chcrusher.s")
#else
// NONMATCHING: registers, scheduling, one beqz vs beqzl, and a b around the 0/1 flag arg (same calls/stores/constants)
void func_808000D4_chcrusher(Actor* arg0)
{
    switch (arg0->unk70_10) {
    case 1:
        if (!flag_getValue(FLAG_4FB_UNK)) {
            func_80101FDC(arg0, 3);
        }
        break;
    case 2:
        if (arg0->unk7C_12) {
            if (func_80101E14(arg0, 0.75f)) {
                func_80800394_chcrusher(arg0);
            }
        }
        if (func_80101E14(arg0, 0.9f)) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, (s32*)&D_80800B30_chcrusher);
            func_800E1610(2, 80.0f, 0.85f, arg0->position);
            func_80018820(0, 2.5f, 0.25f);
        }
        if (func_80101E14(arg0, 0.48f)) {
            if (flag_getValue(FLAG_4FB_UNK)) {
                func_80101FDC(arg0, 1);
            } else {
                func_80101FDC(arg0, 3);
                arg0->unk58 = 0.0f;
            }
        }
        break;
    case 3:
        arg0->unk64_20 = 0;
        arg0->unk58 += time_getDelta();
        if (D_80800B48_chcrusher[arg0->unk6C_0 * 4 + (s32)*(f32*)((u8*)arg0 + 0x34)] <= arg0->unk58) {
            if ((s32)*(f32*)((u8*)arg0 + 0x34) < 3) {
                *(f32*)((u8*)arg0 + 0x34) = *(f32*)((u8*)arg0 + 0x34) + 1.0f;
            } else {
                *(f32*)((u8*)arg0 + 0x34) = 0.0f;
            }
            if (flag_getValue(FLAG_4FB_UNK)) {
                func_80101FDC(arg0, 1);
            } else {
                func_80101FDC(arg0, 2);
            }
        }
        break;
    }

    if (arg0->unk7C_12) {
        if (!arg0->unk64_20 && arg0->unk70_10 == 2) {
            func_808003E4_chcrusher(arg0);
        }
        if (arg0->unk7C_12) {
            func_80800508_chcrusher(arg0);
        }
    }
    _subaddieaudioloop_entrypoint_4(arg0, arg0->position, (0.0f < *(f32*)((u8*)arg0 + 0x24)) ? 1 : 0, &D_80800BE0_chcrusher);
    if (0.0f < *(f32*)((u8*)arg0 + 0x24)) {
        *(f32*)((u8*)arg0 + 0x24) = *(f32*)((u8*)arg0 + 0x24) - time_getDelta();
    }
}
#endif

void func_80800394_chcrusher(Actor* arg0)
{
    func_800BABB8(0, (f32*)((u8*)arg0 + 0x28), NULL, 1.0f, D_80800BF0_chcrusher);
    *(f32*)((u8*)arg0 + 0x24) = 0.3f;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/crusher/func_808003E4_chcrusher.s")
#else
// NONMATCHING: float registers and load/add scheduling differ
void func_808003E4_chcrusher(Actor* arg0)
{
    f32 sp3C[3];
    f32 sp30[3];
    f32 sp2C;
    f32 sp28;
    f32 sp1C[3];

    sp2C = (arg0->position[0] - *(f32*)((u8*)arg0 + 0x18)) + 25.0f;
    sp28 = (*(f32*)((u8*)arg0 + 0x20) - arg0->position[2]) + 25.0f;
    func_8008FE94(5, sp1C);
    sp3C[0] = arg0->position[0] + sp2C;
    sp30[0] = arg0->position[0] - sp2C;
    sp3C[1] = *(f32*)((u8*)arg0 + 0x1C);
    sp30[1] = *(f32*)((u8*)arg0 + 0x1C) + 100.0f;
    sp3C[2] = arg0->position[2] + sp28;
    sp30[2] = arg0->position[2] - sp28;
    if (sp1C[2] < sp3C[2] && *(f32*)((u8*)arg0 + 0x1C) < sp1C[1] && sp1C[0] < sp3C[0] && sp30[0] < sp1C[0]) {
        arg0->unk64_20 = 1;
        if (func_80090150()) {
            func_800904C8(0x59);
        }
    }
}
#endif

void func_8010D254(f32*);
void func_8008FA94(s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/crusher/func_80800508_chcrusher.s")
#else
// NONMATCHING: registers and the order of the second half's loads/ADDs differ
void func_80800508_chcrusher(Actor* arg0)
{
    f32 sp3C[3];
    f32 sp30[3];
    f32 sp2C;
    f32 sp28;
    f32 sp1C[3];

    sp2C = arg0->position[0] - *(f32*)((u8*)arg0 + 0x18);
    sp28 = (*(f32*)((u8*)arg0 + 0x20) - arg0->position[2]) + 25.0f;
    func_8010D254(sp1C);
    sp3C[0] = arg0->position[0] - sp2C;
    sp30[0] = arg0->position[0] + sp2C;
    sp3C[1] = *(f32*)((u8*)arg0 + 0x1C);
    sp30[1] = *(f32*)((u8*)arg0 + 0x1C) + 1000.0f;
    sp3C[2] = arg0->position[2] - sp28;
    sp30[2] = arg0->position[2] + sp28;
    func_8008FA94((s32)sp3C, (s32)sp30);
}
#endif

void func_808005C0_chcrusher(s32 arg0) 
{
}

void func_808005C8_chcrusher(Actor* arg0)
{
    switch (arg0->unk74_7) {
    case 0x32:
        *(u16*)((u8*)arg0 + 0x6E) &= 0xFE00;
        break;
    case 0x33:
        *(u16*)((u8*)arg0 + 0x6E) = (*(u16*)((u8*)arg0 + 0x6E) & 0xFE00) | 1;
        break;
    case 0x34:
        *(u16*)((u8*)arg0 + 0x6E) = (*(u16*)((u8*)arg0 + 0x6E) & 0xFE00) | 2;
        break;
    default:
        *(u16*)((u8*)arg0 + 0x6E) &= 0xFE00;
        break;
    }
    *(f32*)((u8*)arg0 + 0x34) = 0.0f;
    *(f32*)((u8*)arg0 + 0x0C) = -365.0f;
    *(f32*)((u8*)arg0 + 0x08) = 10.0f;
    func_80101FDC(arg0, 1);
    func_80101EE4(arg0, 0.48f);
}

void func_80090494(s32, s32);

s32 func_80800684_chcrusher(Actor* arg0, s32 arg1, f32 arg2)
{
    switch (arg1) {
    case 0x3E:
        if (arg0->unk70_10 == 2) {
            func_8010D254((f32*)arg0->actorData);
            if (((f32*)arg0->actorData)[2] < -50.0f) {
                ((f32*)arg0->actorData)[0] -= 50.0f;
                func_80090494(6, (s32)arg0->actorData);
            }
        }
        break;
    default:
        return 0;
    }
    return 1;
}

extern ActorData D_80800C40_chcrusher;
ActorData* chcrusher_entrypoint_1()
{
    return &D_80800C40_chcrusher;
}
void func_80800734_chcrusher(Actor* arg0)
{
    s32 f;
    Vec3f sp30;
    Vec3f sp24;

    f = flag_getValue(FLAG_4FB_UNK);
    if (arg0->unk74_7 == 0x32) {
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, f, &D_80800CA0_chcrusher);
        sp30 = D_80800C88_chcrusher;
        sp24 = D_80800C94_chcrusher;
        func_8008FA94((s32)&sp30, (s32)&sp24);
    }
    switch (arg0->unk70_10) {
    case 1:
        if (f) {
            func_80101FDC(arg0, 2);
        }
        break;
    case 2:
        if (!f) {
            func_80101FDC(arg0, 1);
        }
        *(f32*)((u8*)arg0 + 0x4C) = *(f32*)((u8*)arg0 + 0x4C) + arg0->unk54;
        break;
    }
}

void func_80800838_chcrusher(Actor* arg0)
{
    f32 d;

    if (arg0->unk74_7 != 0x32) {
        d = time_getDelta();
        arg0->unk54 = d * -240.0f;
        arg0->position[1] = 350.0f;
        arg0->rotation[2] = arg0->rotation[2] + 22.5f;
        arg0->position[2] = -635.0f;
    } else {
        d = time_getDelta();
        arg0->unk54 = d * 240.0f;
        arg0->position[1] = 100.0f;
        arg0->position[2] = -660.0f;
    }
    arg0->position[0] = -2350.0f;
}

extern ActorData D_80800CC8_chcrusher;
ActorData* chcrusher_entrypoint_2()
{
    return &D_80800CC8_chcrusher;
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/crusher/func_808008FC_chcrusher.s")
#else
// NONMATCHING: registers, mul.s operand order, and -2300.0f from .rodata instead of the late_rodata R_ label
void func_808008FC_chcrusher(Actor* arg0)
{
    s32 f;
    f32 v[3];

    f = flag_getValue(FLAG_4FB_UNK);
    _subaddieaudioloop_entrypoint_4(arg0, arg0->position, f, &D_80800D10_chcrusher);
    switch (arg0->unk70_10) {
    case 1:
        if (f) {
            func_80101FDC(arg0, 2);
            *(u8*)((u8*)arg0 + 0x74) |= 8;
        }
        break;
    case 2:
        if (!f) {
            func_80101FDC(arg0, 1);
            *(u8*)((u8*)arg0 + 0x74) &= ~8;
        }
        func_8010D254(v);
        if (func_80090248()) {
            if (v[0] < 2000.0f && -2300.0f < v[0] && v[2] < 0.0f) {
                if (flag_getValue(0)) {
                    v[0] = v[0] - time_getDelta() * 144.0f;
                } else {
                    v[0] = v[0] - time_getDelta() * 504.0f;
                }
                func_800907C0(v);
            }
        }
        if (flag_getValue(0)) {
            func_80101CDC(arg0, 33.0f);
        } else {
            func_80101CDC(arg0, 9.4285717f);
        }
        break;
    }
}
#endif

void func_80800A98_chcrusher(Actor* arg0)
{
    ml_vec3f_assign_value(arg0->position, 0.0f, -10.0f, 0.0f);
}

void func_80800ACC_chcrusher(s32 arg0) 
{
}
void func_80800AD4_chcrusher(s32 arg0)
{
    _chswitch_entrypoint_14(arg0,FLAG_4FB_UNK);
}

extern ActorData D_80800D20_chcrusher;
ActorData* chcrusher_entrypoint_3()
{
    return &D_80800D20_chcrusher;
}
extern ActorData D_80800D68_chcrusher;
ActorData* chcrusher_entrypoint_4()
{
    return &D_80800D68_chcrusher;
}
