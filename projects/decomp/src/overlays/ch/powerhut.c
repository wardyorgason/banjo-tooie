#include "common.h"

#include "core1/1E29B60.h"
#include "core2/1E93440.h"
#include "core2/1ED8C80.h"
#include "core2/1EB3750.h"
#include "core2/1EDB4D0.h"
#include "core2/1EB2840.h"
#include "core2/1EC8070.h"
#include "gc/cubesearch.h"
#include "gl/cutDll.h"
#include "core2/1EB5980.h"
#include "core2/1EB5E70.h"
#include "core2/1EAF950.h"
#include "core2/1EDA900.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"
#include "su/baddieDll.h"

extern s32 D_808009C0_chpowerhut;
extern s32 D_80800988_chpowerhut;
extern s32 D_80800970_chpowerhut;
extern s32 D_808009A0_chpowerhut;
extern s32 D_808009B4_chpowerhut;

void func_80018820(s32, f32, f32);
s32 func_800E15CC(s32, f32, f32);
s32 timer_reachedZero(f32 *);
void func_80800870_chpowerhut(s32 *);

s32 _chmumbopad_entrypoint_0(s32);
s32 func_808005F4_chpowerhut(Actor *);
void _sumumbofx_entrypoint_0(void*, s32, s32, s32);
void _sumumbofx_entrypoint_1(void*, s32);
void _sumumbofx_entrypoint_2(void*);
void _sumumbofx_entrypoint_8(void*, s32);
void _sumumbofx_entrypoint_15(void*, f32);
void _sumumbofx_entrypoint_20(void*, f32);
f32 _sumumbofx_entrypoint_22(void*);
void _sumumbofx_entrypoint_24(void*, f32);

typedef struct {
    s16 unk0;    /* 0x0 */
    u8 pad2[2];
    f32 unk4;    /* 0x4 */
    f32 unk8;    /* 0x8 */
    s16 unkC;    /* 0xC */
    u8 unkE;     /* 0xE */
    u8 padF[1];
    f32 unk10;   /* 0x10 */
    f32 unk14;   /* 0x14 */
} ChPowerhutMem;

typedef struct {
    u16 unk0;    /* 0x0 */
    u8 pad2[4];
    u16 unk6;    /* 0x6 */
    f32 unk8;    /* 0x8 */
    f32 unkC;    /* 0xC */
    f32 unk10;   /* 0x10 */
} ChPowerhutSpawn;

void func_80800698_chpowerhut(Actor*, ChPowerhutSpawn*);
void func_8080047C_chpowerhut(Actor *, ChPowerhutSpawn *);
s32 _sumumbofx_entrypoint_5(void *, f32);
void _sumumbofx_entrypoint_6(void *, f32, f32, s32, s32, f32 *, f32 *, f32 *);
void _sumumbofx_entrypoint_14(void *);
void _sumumbofx_entrypoint_16(void *, f32);
void _sumumbofx_entrypoint_17(void *, f32);
f32 _sumumbofx_entrypoint_21(void *);
void _chglowbo_entrypoint_6(void);
extern s32 D_80800994_chpowerhut;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/powerhut/chpowerhut_entrypoint_0.s")
#else
// NONMATCHING: result lives in $v1 with a final `move v0,v1`, original keeps it in $v0
// on both exits (beqzl vs beqz).
s32 chpowerhut_entrypoint_0(Actor *arg0, ChPowerhutSpawn *arg1) {
    ChPowerhutMem *mem;
    s32 ret;

    mem = actor_getAdditionalMem(arg0, 0);
    ml_vec3s_to_vec3f((f32 *)((u8 *)arg0 + 0x18), (s16 *)_gccubesearch_entrypoint_0(0x154, arg0));
    mem->unk4 = arg1->unk8;
    mem->unk0 = func_800D9058(1.5f);
    mem->unkC = 1;
    mem->unkE = 0;
    mem->unk14 = 0.0f;
    if (flag_getValue(arg1->unk0) != 0 || _glcutDll_entrypoint_20() != 0) {
        func_80101FDC(arg0, 5);
        mem->unkC = 4;
        mem->unk14 = 1.0f;
        ret = 1;
    } else {
        ret = 0;
    }
    return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/powerhut/chpowerhut_entrypoint_1.s")
#else
// NONMATCHING: state value read into $v0 instead of $a2, plus one extra `b` before the
// final `move v0,zero`.
s32 chpowerhut_entrypoint_1(Actor *arg0, ChPowerhutSpawn *arg1) {
    s32 v;

    v = (flag_getValue(arg1->unk0) != 0);
    if (!v) {
        v = (_glcutDll_entrypoint_20() != 0);
    }
    _subaddieaudioloop_entrypoint_5(arg0, (s32 *)&arg0->position, v, 0x708, &D_80800970_chpowerhut);
    switch (arg0->unk70_10) {
        case 2:
            func_8080047C_chpowerhut(arg0, arg1);
            return 0;
        case 3:
            func_8080047C_chpowerhut(arg0, arg1);
            func_80800698_chpowerhut(arg0, arg1);
            return 0;
        case 4:
            func_8080047C_chpowerhut(arg0, arg1);
            if (func_808005F4_chpowerhut(arg0) != 0) {
                _subaddieDll_entrypoint_4(arg0, 0);
                return 1;
            }
            return 0;
    }
    return 0;
}
#endif

void chpowerhut_entrypoint_2(Actor *arg0, s32 arg1) {
    ChPowerhutMem *mem;
    s32 i;
    s32 r;

    mem = actor_getAdditionalMem(arg0, 0);
    if (actor_getAdditionalMem(arg0, 1) != 0) {
        _sumumbofx_entrypoint_8(actor_getAdditionalMem(arg0, 1), arg1);
    }
    if (mem->unkC != 3) {
        return;
    }
    r = rand_iBounded(0, 4);
    for (i = 0; i != 4; i++) {
        func_800DF744(i + 1, (r == i) ? 1 : 0);
    }
    func_800DF830(2);
    func_800DE448((f32 *)((u8 *)arg0 + 0x18), (f32 *)&D_80800988_chpowerhut, 2.5f, NULL, asset_load(0x742));
}

typedef struct {
    u16 unk0;    /* 0x0 */
    u16 unk2;    /* 0x2 */
    u16 unk4;    /* 0x4 */
} ChPowerhutSpawn3;

void _capod_entrypoint_13(Unk80132ED0*, Unk80132ED0*, u32, u32);
s32 func_800C8A98(void);
void func_800C8CB8(s32, f32[3]);
void func_800C8D4C(s32, f32*);
void func_800C8E84(s32, u32[3]);
void func_80103110(Actor*, u32);
void func_80800400_chpowerhut(Actor *);
extern s32 D_80800950_chpowerhut;
extern s32 D_80800958_chpowerhut;
extern s32 D_80800964_chpowerhut;

s32 chpowerhut_entrypoint_3(Actor *arg0, s32 arg1, s32 arg2, ChPowerhutSpawn3 *arg3) {
    switch (arg1) {
        case 0xA:
            if (flag_getValue(arg3->unk0) != 0 || _glcutDll_entrypoint_20() != 0) {
                return 0;
            }
            func_80101FDC(arg0, 2);
            _subaddieDll_entrypoint_4(arg0, 1);
            func_80103110(arg0, 1);
            func_80800400_chpowerhut(arg0);
            _capod_entrypoint_13(arg0->unk0, NULL, arg3->unk2, arg3->unk4);
            break;
        case 0x95:
            ((ChPowerhutMem *)actor_getAdditionalMem(arg0, 0))->unkE = 0;
            arg0->actorData[4] = (u32)func_800C8A98();
            func_800C8D4C((s32)arg0->actorData[4], (f32 *)&D_80800950_chpowerhut);
            func_800C8CB8((s32)arg0->actorData[4], (f32 *)((u8 *)arg0 + 0x18));
            func_800C8E84((s32)arg0->actorData[4],
                (u32 *)((flag_getValue(arg3->unk0) != 0 || _glcutDll_entrypoint_20() != 0)
                    ? &D_80800964_chpowerhut : &D_80800958_chpowerhut));
            func_80103110(arg0, flag_getValue(arg3->unk0));
            break;
        default:
            return 0;
    }
    return 1;
}

void func_80800400_chpowerhut(Actor *arg0) {
    void *mem;

    _sumumbofx_entrypoint_0(arg0, 1, 0x14, (s16)_chmumbopad_entrypoint_0(3));
    mem = actor_getAdditionalMem(arg0, 1);
    _sumumbofx_entrypoint_2(mem);
    _sumumbofx_entrypoint_24(mem, 2.25f);
    _sumumbofx_entrypoint_15(mem, 3.0f);
    _sumumbofx_entrypoint_20(mem, 3.0f);
}

void func_8080047C_chpowerhut(Actor *arg0, ChPowerhutSpawn *arg1) {
    f32 sp34[3];
    void *mem0;
    void *mem1;

    mem0 = actor_getAdditionalMem(arg0, 1);
    mem1 = actor_getAdditionalMem(arg0, 0);
    ml_vec3f_clear(sp34);
    if (flag_getValue(0x9DE) != 0) {
        _sumumbofx_entrypoint_6(mem0, 500.0f, (f32)(u32)arg1->unk6, 0, 0x14, sp34, arg0->position, (f32 *)&D_80800994_chpowerhut);
        switch (arg0->unk70_10) {
            case 2:
                if (_sumumbofx_entrypoint_21(mem0) == 0.0f) {
                    if (_sumumbofx_entrypoint_5(mem0, 1.85f) != 0) {
                        _sumumbofx_entrypoint_17(mem0, arg1->unk8);
                        func_80101FDC(arg0, 3);
                    }
                }
                break;
            case 3:
                *(f32 *)((u8 *)mem1 + 0x8) = arg1->unk8 - *(f32 *)((u8 *)mem1 + 0x4);
                if (timer_reachedZero((f32 *)((u8 *)mem1 + 0x4)) != 0) {
                    _chglowbo_entrypoint_6();
                    _sumumbofx_entrypoint_16(mem0, 1.5f);
                    func_80101FDC(arg0, 4);
                }
                break;
        }
        _sumumbofx_entrypoint_14(mem0);
    }
}

s32 func_808005F4_chpowerhut(Actor *arg0) {
    u16 *mem;

    if (_sumumbofx_entrypoint_22(actor_getAdditionalMem(arg0, 1)) < 0.05f) {
        mem = actor_getAdditionalMem(arg0, 0);
        if (*mem != 0) {
            *mem -= 1;
            return 0;
        }
        _sumumbofx_entrypoint_1(arg0, 1);
        func_80101FDC(arg0, 5);
        flag_setValueFalse(0x9DE);
        flag_setValueTrue(0x9DF);
        return 1;
    }
    return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/powerhut/func_80800698_chpowerhut.s")
#else
// NONMATCHING: frame 0x30 vs 0x40 (arg0->position pointer not hoisted to a spill slot),
// instruction scheduling in case 1, and .rodata offsets instead of R_80800944/948 labels.
void func_80800698_chpowerhut(Actor *arg0, ChPowerhutSpawn *arg1) {
    ChPowerhutMem *mem;
    s32 t;

    mem = actor_getAdditionalMem(arg0, 0);
    mem->unkE = _subaddieaudioloop_entrypoint_7(mem->unkE, (f32 *)arg0->actorData, mem->unkC == 3, &D_808009A0_chpowerhut, arg0->unk70_0);
    switch (mem->unkC) {
        case 1:
            if (arg1->unkC < arg1->unk8 - mem->unk4) {
                mem->unkC = 2;
            }
            break;
        case 2:
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_808009B4_chpowerhut);
            mem->unkC = 3;
            mem->unk10 = arg1->unk10;
            func_800C8E84(arg0->actorData[4], (u32 *)&D_80800964_chpowerhut);
            func_80018820(0, 2.0f, 1.0f);
            func_800E15CC(0, 20.0f, 0.9f);
            flag_setValueTrue(arg1->unk0);
            event_sendToActorsOfType(0x33D, 0xA, 0);
            break;
        case 3:
            t = timer_reachedZero(&mem->unk10);
            mem->unk14 = 1.0f;
            if (rand_percentChance(0.8f) != 0 && 0.15f < mem->unk10) {
                mem->unk14 *= rand_fBounded(0.25f, 0.5f);
            }
            if (t != 0) {
                mem->unkC = 4;
                mem->unk14 = 1.0f;
            }
            func_80800870_chpowerhut((s32 *)arg0);
            break;
    }
}
#endif

void func_80800870_chpowerhut(s32 *arg0) {
    f32 *p;

    if (func_8001210C(3) == 0) {
        p = (f32 *)(arg0 + 6);
        func_800BBCB8(p, p, 1.0f, 2, &D_808009C0_chpowerhut);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/powerhut/chpowerhut_entrypoint_4.s")
#else
// NONMATCHING: ret kept in $v1 and mem in $v0 (original the reverse), so an extra
// `move v0,v1` and sub.s moved after `move v1,zero`.
s32 chpowerhut_entrypoint_4(s32 arg0, f32 arg1, f32 *arg2) {
    s32 ret;
    void *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    ret = 0;
    if (arg1 < arg2[2] - ((f32 *)mem)[1]) {
        ret = 1;
    }
    if (ret) {
        ret = 0;
        if (((f32 *)mem)[2] <= arg1) {
            ret = 1;
        }
    }
    return ret;
}
#endif
