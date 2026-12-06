#include "common.h"

#include "core2/1EB3750.h"
#include "core2/1EB2840.h"
#include "core2/1EB5980.h"
#include "core2/1E93440.h"
#include "core2/1EC8070.h"
#include "core2/1EDCA30.h"
#include "core2/1EE27C0.h"
#include "ch/switch.h"
#include "su/baddieaudioloop.h"
#include "su/baddieskeleton.h"
#include "su/baddiedialog.h"
#include "core2/1EA9160.h"
#include "core2/1EC3810.h"
#include "core2/1E97EF0.h"
#include "core2/1ECE0B0.h"
#include "core2/1EDA900.h"

extern s32 D_808013DC_choildrill;
extern u32 D_8080138C_choildrill;
extern u32 D_80801398_choildrill;
extern f32 D_808013D0_choildrill[3];
extern s32 D_80801404_choildrill;
extern void _choildrill_entrypoint_0();

f32 func_800C6920(s32, f32, f32, s32);
s32 func_800B53A4(s32);
s32 func_800F6B94(s32);
void func_808009F8_choildrill(Actor*, s32);
void func_80800B90_choildrill(Actor*);
void func_80101870(Actor*, void*);
void func_800EFE50(f32*, f32*, f32*, f32);
void _fxtwinkle_entrypoint_0(f32*);
void* func_800DE498(GraphicsBuffers*, f32*, f32*, f32, f32*, s32);
void func_800DF830(s32);
extern f32 D_80801490_choildrill;
extern f32 D_8080149C_choildrill;
extern s32 D_80801450_choildrill;
s32 func_8001210C(s32);
void func_800C4140(u32, f32*, u32);

void func_80800000_choildrill(Actor* arg0) {
    f32 sp34[3];
    f32 sp28[3];

    if (map_getCurrent() == 0x111) {
        if (collectable_isCollected(0x42, 1)) {
            actor_mark_delete(arg0);
            return;
        }
        if (collectable_isSpawned(0x42, 1)) {
            func_808009F8_choildrill(arg0, 8);
            return;
        }
        func_808009F8_choildrill(arg0, 1);
        return;
    }
    func_808009F8_choildrill(arg0, 2);
    if (flag_getValue(0x351)) {
        func_80103110(arg0, 0);
        return;
    }
    _subaddieskeleton_entrypoint_0(arg0, 0x2B, sp34);
    ml_vec3f_assign_value((f32*)arg0->actorData, sp34[0], sp34[1] - 5000.0f, sp34[2]);
    func_800BEF00(sp34, (f32*)arg0->actorData, sp28, 0);
}

typedef struct {
    f32 a;
    f32 b;
    u8 c;
    u8 pad9[3];
    f32 d;
} OildrillStep;

typedef struct {
    f32 v[3];
} OildrillVec3;

extern OildrillStep D_8080130C_choildrill[];
extern OildrillVec3 D_80801300_choildrill;
void func_808007DC_choildrill(Actor*, f32, s32);
void func_808008AC_choildrill(Actor*);
void func_8080097C_choildrill(Actor*);
void func_80800CF0_choildrill(s32, u8, f32);
void func_800C3F48(u32);
f32 ml_normalizeAngle_f(f32);
s32 func_8010262C(Unk80132ED0*, u32);
void ml_translateAngleDist_3D(f32[3], f32, f32, f32);
void _fxtwinkle_entrypoint_2(f32*, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/oildrill/func_80800104_choildrill.s")
#else
// NONMATCHING: stack slot offsets of sp5C/sp7C, temp register numbers, branch-likely vs plain branch scheduling, .rodata labels
void func_80800104_choildrill(Actor* arg0) {
    OildrillVec3 sp7C;
    f32 sp74;
    f32 sp70;
    f32 sp64[3];
    f32 sp5C;
    f32 sp58;
    s32 i;
    s32 s1;
    s32 s0;
    s32 v0;
    s32 flagsA;
    f32 fa;

    switch (arg0->unk70_10) {
    case 1:
        actor_mark_delete(arg0);
        break;
    case 4:
        s1 = timer_reachedValueInc(&arg0->unk58, D_8080130C_choildrill[arg0->unk74_7].a);
        ((f32*)arg0->actorData)[7] = ml_map_f(arg0->unk58, D_8080130C_choildrill[arg0->unk74_7 - 1].a, D_8080130C_choildrill[arg0->unk74_7].a, D_8080130C_choildrill[arg0->unk74_7 - 1].b, D_8080130C_choildrill[arg0->unk74_7].b) * 180.0f;
        if (3.0f < arg0->unk58) {
            func_808007DC_choildrill(arg0, ml_map_f(((f32*)arg0->actorData)[7], 0.0f, 180.0f, 0.2f, 0.5f), 1);
        }
        if (s1 != 0) {
            if (D_8080130C_choildrill[arg0->unk74_7].c != 0) {
                func_80800CF0_choildrill((s32)arg0, D_8080130C_choildrill[arg0->unk74_7].c, D_8080130C_choildrill[arg0->unk74_7].d);
            }
            arg0->unk74_7 = arg0->unk74_7 + 1;
            if (-1.0f == D_8080130C_choildrill[arg0->unk74_7].a) {
                func_808009F8_choildrill(arg0, 5);
            }
        }
        break;
    case 5:
        if (timer_reachedZero_dupe((f32*)&arg0->actorData[3])) {
            func_800C3F48(0x8CBB5BE9);
            fa = rand_fBounded(0.4f, 0.5f);
            ((f32*)arg0->actorData)[5] = fa;
            ((f32*)arg0->actorData)[3] = fa;
        }
        timer_reachedZero_dupe(&arg0->unk58);
        func_808007DC_choildrill(arg0, 0.5f, 1);
        break;
    case 6:
        sp7C = D_80801300_choildrill;
        if (timer_reachedZero_dupe(&arg0->unk58)) {
            arg0->unk79_4 = arg0->unk79_4 - 1;
            if (arg0->unk79_4 == 0) {
                func_800C3F48(0x7FFFFC09);
                func_808009F8_choildrill(arg0, 7);
                ml_vec3f_copy(arg0->position, (f32*)arg0->actorData);
            } else {
                func_800C3F48(0x7FFFFC0A);
                arg0->unk58 = 0.75f;
            }
            func_808008AC_choildrill((Actor*)arg0->position);
        }
        if (arg0->unk79_4 != 0) {
            sp5C = ml_map_f(arg0->unk58, 0.75f, 0.0f, 0.25f, 0.0f);
            func_800EFE50(arg0->position, (f32*)arg0->actorData, sp7C.v, ml_map_f((f32)arg0->unk79_4 - 1.0f, 3.0f, 0.0f, 1.0f, 0.0f) + sp5C);
            arg0->position[1] += func_80013970(ml_map_f(arg0->unk58, 0.75f, 0.0f, 0.0f, 180.0f)) * (f32)arg0->unk79_4 * 50.0f;
        }
        break;
    case 7:
        func_8080097C_choildrill(arg0);
        break;
    case 8:
        func_8080097C_choildrill(arg0);
        break;
    case 9:
        ((f32*)arg0->actorData)[7] = ml_map_f(arg0->unk58, 4.0f, 0.0f, 180.0f, 0.0f);
        if (timer_reachedZero_dupe(&arg0->unk58)) {
            func_808009F8_choildrill(arg0, 2);
            func_80103110(arg0, 0);
        }
        break;
    case 2:
    case 3:
        break;
    }
    if (arg0->unk0->unk14 == 0x91F) {
        arg0->unk50 += ((f32*)arg0->actorData)[7] * time_getDelta();
        if (360.0f <= arg0->unk50) {
            arg0->unk50 = arg0->unk50 - 360.0f;
        }
        v0 = 0;
        if (272.0f < arg0->unk50 && arg0->unk54 < 272.0f) {
            v0 = 9;
        }
        s1 = 0;
        if (92.0f < arg0->unk50 && arg0->unk54 < 92.0f) {
            s1 = 5;
        }
        s0 = 0;
        if (180.0f < arg0->unk50 && arg0->unk50 < 270.0f) {
            s0 = 2;
        }
        flagsA = s0 | s1 | v0;
        func_80800CF0_choildrill((s32)arg0, (u8)flagsA, ml_map_f(((f32*)arg0->actorData)[7], 0.0f, 180.0f, 0.8f, 1.1f));
        arg0->unk54 = arg0->unk50;
        s0 = func_8010262C(arg0->unk0, 2);
        if (s0 != 0) {
            sp74 = ml_normalizeAngle_f(func_80013970(arg0->unk50) * 20.0f);
            sp70 = ml_normalizeAngle_f(-sp74);
            func_800E0AFC((Unkfunc_800E0960_1*)s0, 0x2A, -1.0f, sp74, 0.0f, 0.0f);
            func_800E0AFC((Unkfunc_800E0960_1*)s0, 0x2B, -1.0f, sp70, 0.0f, 0.0f);
        }
    } else {
        s1 = 0;
        if (arg0->unk7C_12) {
            for (i = 0; i < 4; i++) {
                if (rand_f() < 0.015f) {
                    func_80103DFC(arg0, sp64);
                    sp58 = rand_fBounded(0.0f, 360.0f);
                    ml_translateAngleDist_3D(sp64, sp58, rand_fBounded(0.0f, 360.0f), 40.0f);
                    _fxtwinkle_entrypoint_2(sp64, 0x9E2);
                }
            }
        }
        arg0->rotation[1] += time_getDelta() * 230.0f;
        arg0->rotation[1] = ml_normalizeAngle_f(arg0->rotation[1]);
    }
}
#endif

void func_808007DC_choildrill(Actor* arg0, f32 arg1, s32 arg2) {
    if (arg2 != 0) {
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, &D_8080138C_choildrill);
        _subaddieaudioloop_entrypoint_0(arg0, arg1);
        if (rand_f() < 0.4f) {
            func_800BBCB8(D_808013D0_choildrill, NULL, 1.0f, 1, &D_80801398_choildrill);
        }
    } else {
        _subaddieaudioloop_entrypoint_2(arg0);
    }
}

void choildrill_entrypoint_0(s32 arg0, f32* arg1) {
    func_800BBCB8(arg1, NULL, 1.0f, 1, &D_808013DC_choildrill);
}

void func_808008AC_choildrill(Actor* arg0) {
    s32 obj;
    f32 savedY;

    obj = func_800B53A4(8);
    savedY = ((f32*)arg0)[1];
    ((f32*)arg0)[1] = func_800C6920((s32)arg0, 200.0f, -200.0f, 0) + 5.0f;
    func_800BABB8(obj, (f32*)arg0, (f32*)arg0, 1.0f, &D_80801404_choildrill);
    func_800BA4D0(obj, (s16)(s32)((f32*)arg0)[1]);
    func_800BA544(obj, (s32)&_choildrill_entrypoint_0);
    func_800BA22C(obj, 8);
    choildrill_entrypoint_0(0, arg0);
    ((f32*)arg0)[1] = savedY;
}

void func_8080097C_choildrill(Actor* arg0) {
    f32 sp1C[3];

    if (timer_reachedZero_dupe(&arg0->unk58)) {
        ml_vec3f_copy(sp1C, arg0->position);
        sp1C[1] = func_800C6920((s32)sp1C, 200.0f, -200.0f, 0) + 5.0f;
        choildrill_entrypoint_0(0, sp1C);
        arg0->unk58 = rand_f() * 2.0f;
    }
}

void func_808009F8_choildrill(Actor* arg0, s32 arg1) {
    f32 r;

    switch (arg1) {
    case 1:
        func_80800B90_choildrill(arg0);
        arg0->unk64_16 = 0;
        break;
    case 2:
        arg0->unk50 = 0.0f;
        arg0->unk54 = 0.0f;
        ((f32*)arg0->actorData)[7] = 0.0f;
        break;
    case 4:
        arg0->unk58 = 0.0f;
        _capod_entrypoint_13(arg0->unk0, 0, 0x54, 0x810);
        func_800C3F48(0x7FFFFD1C);
        arg0->unk74_7 = 1;
        break;
    case 5:
        func_800FC6B0(0x18);
        ((f32*)arg0->actorData)[7] = 180.0f;
        r = rand_fBounded(0.4f, 0.5f);
        ((f32*)arg0->actorData)[5] = r;
        ((f32*)arg0->actorData)[3] = r;
        arg0->unk58 = 5.0f;
        break;
    case 6:
        ml_vec3f_copy((f32*)arg0->actorData, arg0->position);
        func_80800B90_choildrill(arg0);
        arg0->unk79_4 = 4;
        arg0->unk58 = 0.75f;
        break;
    case 7:
        arg0->unk58 = rand_f() * 2.0f;
        break;
    case 8:
        func_80800B90_choildrill(arg0);
        arg0->unk58 = rand_f() * 2.0f;
        break;
    case 9:
        ((f32*)arg0->actorData)[7] = 180.0f;
        arg0->unk58 = 4.0f;
        func_808007DC_choildrill(arg0, 0.0f, 0);
        break;
    case 3:
        break;
    }
    func_80102424(arg0, arg1);
}

void func_80800B90_choildrill(Actor* arg0) {
    func_8010A624(arg0);
    actor_enableCollision(arg0);
    func_80103140(arg0, 0x610, arg0->unk0->unk16);
}

void _glcutDll_entrypoint_6(u32, u32);
void _chjigsawcollect_entrypoint_1(Actor**, s32, s32);
void func_80108B04(Actor*, u32);

s32 func_80800BCC_choildrill(Actor* arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0xB:
            if (arg2 == 0x54) {
                func_808009F8_choildrill(arg0, 9);
                collectable_spawnItem(0x42, 1, arg0->position, 3, NULL);
                _glcutDll_entrypoint_6(0x111, 0x85);
            }
            return 3;
        case 0x49:
            if (arg2 == 0x85) {
                func_808009F8_choildrill(arg0, 6);
                _capod_entrypoint_13(arg0->unk0, 0, 8, 0x900);
                return 1;
            }
            return 0;
        case 0x3D:
            _chjigsawcollect_entrypoint_1(&arg0, 0x42, 0);
            actor_mark_delete(arg0);
            return 1;
        case 0x3E:
            func_80108B04(arg0, 0);
            collectable_collectItem(0x42, 1);
            return 1;
        case 0xA:
            func_808009F8_choildrill(arg0, 4);
            return 1;
    }
    return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/oildrill/func_80800CF0_choildrill.s")
#else
// NONMATCHING: rodata label (.rodata+96/100 vs R_808012A0/A4; earlier float funcs still pragmas); one extra sll copy register
void func_80800CF0_choildrill(s32 arg0, u8 arg1, f32 arg2) {
    if (arg1 & 4) {
        func_800C4140((((u32)(arg2 * 1023.0f)) << 21) + 0x9C608, (f32*)(arg0 + 4), 0x12C000FA);
    }
    if (arg1 & 8) {
        func_800C4140((((u32)(arg2 * 1023.0f)) << 21) + 0x9C609, (f32*)(arg0 + 4), 0x12C000FA);
    }
    if (arg1 & 2) {
        if (*(f32*)(arg0 + 0x34) > 135.0f) {
            if (func_8001210C(1) != 0) {
                func_800BBCB8((f32*)(arg0 + 0x18), (f32*)(arg0 + 0x18), 1.0f, 1, &D_80801450_choildrill);
            }
        }
    }
}
#endif

void func_80800F08_choildrill(Actor* arg0, GraphicsBuffers* arg1) {
    void* sp64;
    f32 sp60;
    f32 sp54[3];
    f32 sp48[3];
    f32 sp3C[3];
    s32 pad38;
    f32 sp34;

    func_80101870(arg0, arg1);
    if (arg0->unk70_10 == 5) {
        sp64 = asset_load(0x610);
        sp60 = ml_map_f(arg0->unk58, 5.0f, 0.0f, 0.0f, 1.0f);
        func_800EFE50(sp54, &D_80801490_choildrill, &D_8080149C_choildrill, sp60);
        sp48[2] = 0.0f;
        sp48[0] = sp48[2];
        sp48[1] = sp60 * 360.0f;
        sp60 = ml_map_f(((f32*)arg0->actorData)[3], ((f32*)arg0->actorData)[5], 0.0f, 0.0f, 1.0f);
        sp34 = ml_map_f(((f32*)arg0->actorData)[5], 0.5f, 0.4f, 300.0f, 200.0f);
        sp54[1] += func_80013970(180.0f * sp60) * sp34;
        sp34 = rand_fBounded(0.0f, 360.0f);
        func_800EEC30(sp3C, sp34, rand_fBounded(0.0f, 360.0f), 40.0f);
        ml_vec3f_add(sp3C, sp54);
        _fxtwinkle_entrypoint_0(sp3C);
        func_800DF830(1);
        func_800DE498(arg1, sp54, sp48, 1.0f, NULL, sp64);
    }
}

extern ActorData D_808014A8_choildrill;
ActorData* choildrill_entrypoint_1()
{
    return &D_808014A8_choildrill;
}

void func_808010C0_choildrill(Actor* arg0) {
    _chswitch_entrypoint_7(arg0, 0x351);
    _chswitch_entrypoint_9(arg0);
    arg0->unk64_20 = flag_getValue(0x351);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/oildrill/func_80801110_choildrill.s")
#else
// NONMATCHING: temp register allocation only (all temps one number off)
s32 func_80801110_choildrill(Actor* arg0, s32 arg1, s32 arg2) {
    if (arg1 != 7) {
        if (arg1 == 0x91) {
            if (func_800F6B94(character_getActiveIndex()) != 0) {
                if (!arg0->unk74_29 && flag_getValue(0x351) == 0) {
                    _subaddiedialog_entrypoint_11(arg0->unk0, 0x12BE, 0xC, arg0->position, 0x6F);
                    *(u8*)((u8*)arg0 + 0x74) |= 0x20;
                    return _chswitch_entrypoint_10(arg0, arg1, arg2);
                }
            } else if (!arg0->unk74_30 && flag_getValue(0x351) == 0) {
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x12BD, 4, arg0->position, 0x6F);
                *(u8*)((u8*)arg0 + 0x74) |= 0x40;
            }
            return 0;
        }
    } else {
        event_sendToActorsOfType(0x484, 0xA, 0);
    }
    return _chswitch_entrypoint_10(arg0, arg1, arg2);
}
#endif

extern ActorData D_808014F0_choildrill;
ActorData* choildrill_entrypoint_2()
{
    return &D_808014F0_choildrill;
}
