#include "common.h"

extern ActorData D_80800C14_chflowerbaddie;
ActorData* chflowerbaddie_entrypoint_0()
{
    return &D_80800C14_chflowerbaddie;
}
extern void* actor_getAdditionalMem(Actor*, u32);
extern void _subaddierouteDll_entrypoint_3(Actor*, void*, f32*);

void func_8080000C_chflowerbaddie(Actor* arg0)
{
    _subaddierouteDll_entrypoint_3(arg0, actor_getAdditionalMem(arg0, 0), arg0->position);
    *(f32 *)&arg0->actorData[3] = 600.0f;
    arg0->unk64_20 = 0;
}

typedef struct {
    u8 pad0[0x78];
    u32 pad78 : 29;
    u32 unk78_2 : 1;
    u32 pad78_0 : 2;
} FlowerBaddieActor;

typedef struct {
    u8 pad0[6];
    u16 unk6;
    u8 pad8[4];
    s32 unkC;
} FlowerBaddieRoute;

extern void func_8010D254(f32*);
extern s32 timer_reachedZero(f32*);
extern f32 func_80101F24(Actor*);
extern s32 func_80101DDC(Actor*);
extern f32 func_800F3780(f32, s32[], s32);
extern f32 func_80102D78(Actor*, f32*);
extern f32 _subaddiejoy_entrypoint_9(Actor*, f32*, s32);
extern void func_80102B2C(Actor*, f32);
extern void func_80102424(Actor*, s32);
extern f32 time_getDelta(void);
extern s32 _subaddieaudioquick_entrypoint_3(Actor*, f32*, u32*, f32);
extern s32 func_808007F0_chflowerbaddie(Actor*);
extern void func_80800980_chflowerbaddie(Actor*, f32*);
extern s32 func_808009F0_chflowerbaddie(Actor*, FlowerBaddieRoute*, f32);
extern f32 D_80800C80_chflowerbaddie[];
extern f32 D_80800C94_chflowerbaddie[];
extern f32 D_80800CA8_chflowerbaddie[];
extern s32 D_80800C68_chflowerbaddie[];
extern u32 D_80800C5C_chflowerbaddie[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/flowerbaddie/func_8080005C_chflowerbaddie.s")
#else
// NONMATCHING: temp register numbers (t-regs); .rodata labels
void func_8080005C_chflowerbaddie(Actor* arg0)
{
    void* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (((FlowerBaddieActor*)arg0)->unk78_2) {
        return;
    }
    func_8010D254((f32*)arg0->actorData);
    timer_reachedZero(&arg0->unk58);
    switch (arg0->unk70_10) {
    case 1:
        if (func_808007F0_chflowerbaddie(arg0)) {
            func_80102424(arg0, 2);
        }
        break;
    case 2:
        if (0.1f < func_80101F24(arg0)) {
            *(u8*)((u8*)arg0 + 0x65) = *(u8*)((u8*)arg0 + 0x65) | 0x10;
        } else {
            *(u8*)((u8*)arg0 + 0x65) = *(u8*)((u8*)arg0 + 0x65) & 0xFFEF;
        }
        func_80800980_chflowerbaddie(arg0, D_80800C80_chflowerbaddie);
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800C5C_chflowerbaddie, 0.15f);
        if (0.5f < func_80101F24(arg0)) {
            if (!func_808009F0_chflowerbaddie(arg0, mem, func_800F3780(func_80101F24(arg0), D_80800C68_chflowerbaddie, 3))) {
                return;
            }
        } else {
            if (arg0->unk64_29) {
                _subaddiejoy_entrypoint_9(arg0, &arg0->unk54, 3);
            } else {
                arg0->unk54 = func_80102D78(arg0, (f32*)arg0->actorData);
            }
            func_80102B2C(arg0, time_getDelta() * 120.0f);
        }
        if (func_80101DDC(arg0)) {
            func_80102424(arg0, 3);
        }
        break;
    case 3:
        func_80800980_chflowerbaddie(arg0, D_80800C94_chflowerbaddie);
        if (!(0.0f < arg0->unk58)) {
            func_808009F0_chflowerbaddie(arg0, mem, func_800F3780(func_80101F24(arg0), D_80800C68_chflowerbaddie, 3));
        }
        break;
    case 4:
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800C5C_chflowerbaddie, 0.08f);
        if (0.7f < func_80101F24(arg0)) {
            *(u8*)((u8*)arg0 + 0x65) = *(u8*)((u8*)arg0 + 0x65) & 0xFFEF;
        } else {
            *(u8*)((u8*)arg0 + 0x65) = *(u8*)((u8*)arg0 + 0x65) | 0x10;
        }
        if (func_80101DDC(arg0)) {
            func_80102424(arg0, 1);
        }
        break;
    case 5:
        if (func_80101DDC(arg0)) {
            if (!func_808007F0_chflowerbaddie(arg0)) {
                func_80102424(arg0, arg0->unk64_20 ? 4 : 1);
            } else {
                func_80102424(arg0, arg0->unk64_20 ? 3 : 2);
            }
        }
        break;
    }
}
#endif

extern void _chexploder_entrypoint_4(Actor*, void*, s32);
extern void _chexploder_entrypoint_6(Actor*, f32, f32);
extern void _chexploder_entrypoint_7(Actor*, f32, f32);
extern void _chexploder_entrypoint_8(Actor*, f32, f32);
extern void _chexploder_entrypoint_9(Actor*, s32, s32);
extern void _chexploder_entrypoint_10(Actor*, void*);
extern s32 _subaddieDll_entrypoint_3(Actor*);
extern void _subaddieaudioquick_entrypoint_2(Actor*, f32[3], s32*);
extern void _subaddierouteDll_entrypoint_1(Actor*);
extern void _subaddieaudioloop_entrypoint_2(Actor*);
extern void func_80102424(Actor*, s32);
extern void actor_mark_delete(Actor*);
extern void func_80101010(f32*);
extern void func_80101074(void*);
extern void* func_80101080(void);
extern Actor* func_80106790(Unk80132ED0 *);
extern s32 func_80107070(Actor*, s32);
extern void ml_vec3f_assign_value(f32[3], f32, f32, f32);
extern void func_808006A0_chflowerbaddie(Actor*);
extern s32 D_80800BCC_chflowerbaddie;
extern s32 D_80800CC0_chflowerbaddie[];

s32 func_80800380_chflowerbaddie(Actor* arg0, s32 arg1, f32 arg2)
{
    Actor* other;
    s16 list[18];
    Actor* exploder;
    s32 i;
    f32 vec[3];

    switch (arg1) {
    case 0x3E:
        arg0->unk58 = 1.0f;
        break;
    case 0x3F:
        if (arg0->unk70_10 != 5 && !((FlowerBaddieActor*)arg0)->unk78_2) {
            _subaddieaudioloop_entrypoint_2(arg0);
            func_80102424(arg0, 5);
            arg0->unk58 = 1.0f;
        }
        break;
    case 0x40:
        other = *(Actor **)&arg2;
        _chexploder_entrypoint_4(arg0, (u8 *)other->unk0 + 4, 4);
        _subaddieaudioloop_entrypoint_2(arg0);
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800CC0_chflowerbaddie);
        break;
    case 0x90:
        exploder = func_80106790(func_80101080());
        for (i = 0x44; i < 0x53; i++) {
            list[i - 0x44] = i;
        }
        list[i++ - 0x44] = 0x5B;
        list[i++ - 0x44] = 0x5C;
        list[i - 0x44] = -1;
        _chexploder_entrypoint_9(exploder, 2, 0);
        _chexploder_entrypoint_9(exploder, 3, 0);
        _chexploder_entrypoint_9(exploder, 4, 1);
        _chexploder_entrypoint_9(exploder, 5, 2);
        _chexploder_entrypoint_9(exploder, 6, 1);
        _chexploder_entrypoint_10(exploder, list);
        _chexploder_entrypoint_6(exploder, 600.0f, 800.0f);
        _chexploder_entrypoint_7(exploder, -800.0f, -600.0f);
        _chexploder_entrypoint_8(exploder, 80.0f, 160.0f);
        func_808006A0_chflowerbaddie(arg0);
        if (!func_80107070(arg0, 3)) {
            actor_mark_delete(arg0);
        }
        break;
    case 0x95:
        _subaddierouteDll_entrypoint_1(arg0);
        break;
    case 0x38:
        func_80101074(&D_80800BCC_chflowerbaddie);
        return 6;
    case 0x97:
        ml_vec3f_assign_value(vec, 0.0f, 300.0f, 0.0f);
        func_80101010(vec);
        break;
    case 2:
        if (!_subaddieDll_entrypoint_3(arg0)) {
            func_80107070(arg0, 1);
            arg0->unk64_20 = 0;
        }
        break;
    default:
        return 0;
    }
    return 1;
}

extern void func_800DF744(s32, s32);
extern void func_80101870(Actor*, void*);

void func_80800610_chflowerbaddie(Actor* arg0, void* arg1)
{
    func_800DF744(3, arg0->unk64_20 ? 1 : 0);
    func_800DF744(4, arg0->unk64_20 ? 2 : 1);
    func_800DF744(5, 1);
    func_800DF744(6, 0);
    func_80101870(arg0, arg1);
}

extern void func_80103DFC(Actor*, f32*);
extern s32 func_800B53A4(s32);
extern s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
extern void func_800BA22C(s32, s32);
extern s32 D_80800CCC_chflowerbaddie[];
extern s32 D_80800CF0_chflowerbaddie[];
extern s32 D_80800D04_chflowerbaddie[];
extern s32 D_80800D18_chflowerbaddie[];

void func_808006A0_chflowerbaddie(Actor* arg0)
{
    f32 pos[3];
    s32 id;

    func_80103DFC(arg0, pos);
    id = func_800B53A4(1);
    func_800BABB8(id, pos, pos, arg0->scale, D_80800CCC_chflowerbaddie);
    func_800BABB8(id, pos, pos, arg0->scale, D_80800D18_chflowerbaddie);
    func_800BA22C(id, 1);
    id = func_800B53A4(2);
    func_800BABB8(id, pos, pos, arg0->scale, D_80800CCC_chflowerbaddie);
    func_800BABB8(id, pos, pos, arg0->scale, D_80800CF0_chflowerbaddie);
    func_800BA22C(id, 2);
    id = func_800B53A4(4);
    func_800BABB8(id, pos, pos, arg0->scale, D_80800CCC_chflowerbaddie);
    func_800BABB8(id, pos, pos, arg0->scale, D_80800D04_chflowerbaddie);
    func_800BA22C(id, 4);
    arg0->unk64_20 = 0;
}

extern s32 func_801072A8(Actor*);
extern s32 _subaddierouteDll_entrypoint_4(Actor*);
extern s32 func_8010C9FC(void*, s32, s32, s32);
extern s32 func_8010C668(Actor*, f32*, f32, f32);
extern Unk80132ED0* _suchase_entrypoint_0();

s32 func_808007F0_chflowerbaddie(Actor* arg0)
{
    if (0.0f < arg0->unk58) {
        return 0;
    }
    if (arg0->unk64_29) {
        return 1;
    }
    if (func_801072A8(arg0)) {
        return 0;
    }
    if (!_subaddierouteDll_entrypoint_4(arg0)) {
        return 0;
    }
    if (!func_8010C9FC(arg0->position, 0x3E8, 0x1F4, -0x32)) {
        return 0;
    }
    if (!func_8010C668(arg0, arg0->position, 1000.0f, -200.0f)) {
        return 0;
    }
    return _suchase_entrypoint_0() == (Unk80132ED0*)arg0->unk0;
}

extern s32 _subaddierouteDll_entrypoint_4(Actor*);
extern s32 func_8010C9FC(void*, s32, s32, s32);
extern s32 func_8010C668(Actor*, f32*, f32, f32);
extern Unk80132ED0* _suchase_entrypoint_0();

s32 func_808008D4_chflowerbaddie(Actor* arg0)
{
    if (arg0->unk64_29) {
        return 0;
    }
    if (!_subaddierouteDll_entrypoint_4(arg0)) {
        return 0;
    }
    if (!func_8010C9FC(arg0->position, 0x3E8, 0x1F4, -0x32)) {
        return 1;
    }
    if (!func_8010C668(arg0, arg0->position, 1000.0f, -200.0f)) {
        return 1;
    }
    return _suchase_entrypoint_0() != (Unk80132ED0*)arg0->unk0;
}

extern s32 func_80101E4C(Actor*, f32*);
extern u8 _subaddieaudioquick_entrypoint_1(Actor*, f32*);
extern u8 func_800C4350(u8, f32*, s16*);
extern void func_800C3BDC(u8 id);
extern s16 D_80800D28_chflowerbaddie[];

void func_80800980_chflowerbaddie(Actor* arg0, f32* arg1)
{
    if (func_80101E4C(arg0, arg1)) {
        if (arg0->unk5F == 0) {
            arg0->unk5F = _subaddieaudioquick_entrypoint_1(arg0, arg0->position);
            func_800C4350(arg0->unk5F, arg0->position, D_80800D28_chflowerbaddie);
        }
        func_800C3BDC(arg0->unk5F);
    }
}

extern f32 time_getDelta(void);
extern f32 _subaddiejoy_entrypoint_9(Actor*, f32*, s32);
extern void func_80102B2C(Actor*, f32);
extern void func_8010C3A8(Actor*, u32, f32);
extern f32 func_80102D78(Actor*, f32*);
extern void _subaddierouteDll_entrypoint_7(Actor*, void*, f32, f32, f32, s32);
extern void _subaddieaudioloop_entrypoint_2(Actor*);
extern void func_80102424(Actor*, s32);

s32 func_808009F0_chflowerbaddie(Actor* arg0, FlowerBaddieRoute* arg1, f32 arg2)
{
    f32 delta;
    f32 joy;

    delta = time_getDelta();
    if (arg0->unk64_29) {
        joy = _subaddiejoy_entrypoint_9(arg0, &arg0->unk54, 3);
        func_80102B2C(arg0, delta * 120.0f);
        func_8010C3A8(arg0, 0x205025, joy * arg2);
    } else {
        if (_subaddierouteDll_entrypoint_4(arg0)) {
            arg0->unk54 = func_80102D78(arg0, (f32*)arg0->actorData);
            _subaddierouteDll_entrypoint_7(arg0, arg1, arg0->rotation[1], arg0->unk54, 350.0f, 0x5000);
            arg1->unkC = arg1->unk6;
        }
        func_80102B2C(arg0, delta * 120.0f);
        func_8010C3A8(arg0, 0x5325, arg2);
    }
    if (func_808008D4_chflowerbaddie(arg0)) {
        _subaddieaudioloop_entrypoint_2(arg0);
        func_80102424(arg0, 4);
        return 0;
    }
    return 1;
}
