#include "common.h"
#include "core1/1E29B60.h"
#include "core2/1E93440.h"
#include "core2/1EB2840.h"
#include "core2/1EB5980.h"
#include "core2/1EC8070.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDB4D0.h"
#include "core2/1EE06E0.h"
#include "core2/1EE27C0.h"
#include "su/baddiefind.h"
#include "su/baddiejoy.h"
#include "su/baddierouteDll.h"

extern s32 _subaddiefind_entrypoint_4(s32, Actor**, s32);
s32 func_800CC338(f32*, s32, s32);
extern Actor* func_80108528(s32, f32*, s32, Actor**);
extern void func_800C4140(u32, f32*, u32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/drums/func_80800000_chfactorydrums.s")
#else
// NONMATCHING: register allocation and the loop base address reload (`addiu s0,sp,72` in the original).
s32 func_80800000_chfactorydrums(Actor *arg0)
{
    Actor *sp48[10];
    s32 count;
    Actor **end;
    Actor **p;
    s32 n;

    count = 0;
    n = _subaddiefind_entrypoint_4(0x3FF, sp48, 10);
    if (n > 0) {
        p = sp48;
        end = &sp48[n];
        do {
            if (func_800CC338(&(*p)->position[0], arg0->unk70_25 - 1, arg0->unk70_4 - 1)) {
                count++;
            }
            p++;
        } while (p < end);
    }
    n = _subaddiefind_entrypoint_4(0x3F0, sp48, 10);
    if (n > 0) {
        p = sp48;
        end = &sp48[n];
        do {
            if ((*p)->unk70_10 == 5 && func_800CC338(&(*p)->position[0], arg0->unk70_25 - 1, arg0->unk70_4 - 1)) {
                count++;
            }
            p++;
        } while (p < end);
    }
    return count < (s32)arg0->unk74_7 - 0x32;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/drums/func_80800130_chfactorydrums.s")
#else
// NONMATCHING: register allocation only (s6/s7/s8 and the sp+88/100/112 base regs differ).
s32 func_80800130_chfactorydrums(Actor *arg0)
{
    Actor *sp88[10];
    f32 sp70[3];
    f32 sp64[3];
    f32 sp58[3];
    s32 n;
    s32 i;
    s32 ret;

    ret = 1;
    n = _subaddiefind_entrypoint_4(0x3F0, sp88, 10);
    for (i = 0; i < n; i++) {
        if (sp88[i]->unk70_10 == 3 || sp88[i]->unk70_10 == 5) {
            if (arg0 == sp88[i]) {
                continue;
            }
            character_getCoords(character_getActiveIndex(), sp70);
            ml_vec3f_copy(sp58, sp88[i]->position);
            ml_vec3f_copy(sp64, arg0->position);
            ml_vec3f_subtract(sp58, sp70);
            ml_vec3f_subtract(sp64, sp70);
            ml_vec3f_normalizeMagnitude(sp58);
            ml_vec3f_normalizeMagnitude(sp64);
            ret = ret && (sp58[0] * sp64[0] + sp58[1] * sp64[1] + sp58[2] * sp64[2]) <= 0.0f;
            if (!ret) {
                return 0;
            }
        }
    }
    return ret;
}
#endif

void func_808002B8_chfactorydrums(Actor *arg0)
{
    if (arg0->unk64_29) {
        if (!func_8001210C(7) || arg0->unk74_7 == 0x32) {
            return;
        }
        if (func_80800000_chfactorydrums(arg0) && _subaddiejoy_entrypoint_6(arg0, 1)) {
            func_80102424(arg0, 5);
        }
    } else {
        if (!timer_reachedZero_dupe(&arg0->unk58) || !func_8001210C(7)) {
            return;
        }
        if (arg0->unk74_7 != 0x32) {
            if (func_80800000_chfactorydrums(arg0)) {
                func_80102424(arg0, 5);
            }
        }
        arg0->unk58 = rand_fBounded(3.0f, 5.0f);
    }
}

void func_808003A8_chfactorydrums(Actor *arg0)
{
    _subaddierouteDll_entrypoint_3(arg0, actor_getAdditionalMem(arg0, 0), (f32 *)((u8 *)arg0 + 4));
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/drums/func_808003DC_chfactorydrums.s")

extern s32 D_808011CC_chfactorydrums;
extern s32 D_80801208_chfactorydrums;

void chfactorydrums_entrypoint_0(Actor *arg0, f32 *arg1)
{
    func_800BBCB8(arg1, 0, 1.0f, 1, &D_808011CC_chfactorydrums);
}

void chfactorydrums_entrypoint_1(Actor *arg0, f32 *arg1)
{
    func_800BBCB8(arg1, 0, 1.0f, 1, &D_80801208_chfactorydrums);
}

void func_80800CD0_chfactorydrums(Actor *arg0, s32 arg1)
{
    switch (arg1) {
    case 1:
        actor_enableCollision(arg0);
        arg0->unk64_16 = 1;
        arg0->unk58 = rand_fBounded(0.5f, 2.0f);
        *(f32 *)((u8 *)arg0 + 0x24) = 0.0f;
        break;
    case 3:
        func_80101CDC(arg0, 0.467f);
        *(f32 *)((u8 *)arg0 + 0x24) = 0;
        arg0->unk50 = 500.0f;
        break;
    case 7:
        func_80107070(arg0, 3);
        break;
    }
    func_80102424(arg0, arg1);
}

typedef struct {
    /* 0x00 */ u8 pad78[0x78];
    /* 0x78 */ u32 pad78_31_3 : 29;
    /* 0x78 */ u32 unk78_2 : 1;
    /* 0x78 */ u32 pad78_1_0 : 2;
} DrumsBits78;

extern s32 D_80801044_chfactorydrums;
extern s32 D_80801250_chfactorydrums;

s32 func_80800D90_chfactorydrums(Actor *arg0, s32 arg1, s32 arg2)
{
    Actor *sp1C;

    switch (arg1) {
    case 0x3E:
    case 0x3F:
        if (!arg0->unk64_29 && !((DrumsBits78 *)arg0)->unk78_2) {
            func_80800CD0_chfactorydrums(arg0, 4);
        }
        if (arg0->unk70_10 != 4) {
            func_800C4140(0x7FEFA417, arg0->position, 0x04B000FA);
        }
        return 1;
    case 0x40:
        func_80800CD0_chfactorydrums(arg0, 6);
        return 1;
    case 1:
        func_80800CD0_chfactorydrums(arg0, 2);
        return 1;
    case 2:
        func_80800CD0_chfactorydrums(arg0, 8);
        return 1;
    case 0x3D:
        sp1C = func_80108528(0x3FF, arg0->position, 0, &arg0);
        sp1C->position[1] += func_80103EF4(arg0);
        return 1;
    case 0x38:
        func_80101074(&D_80801044_chfactorydrums);
        return 5;
    case 0x39:
    case 0x3A:
    case 0x3B:
    case 0x3C:
        break;
    case 0x95:
        _subaddierouteDll_entrypoint_1(arg0);
        if (arg0->unk74_7 == 0x32) {
            func_80103140(arg0, 0x7D0, arg0->unk0->unk16);
        }
        func_80800CD0_chfactorydrums(arg0, 1);
        return 1;
    case 0x97:
        func_80101010(&D_80801250_chfactorydrums);
        return 1;
    }
    return 0;
}

extern ActorData D_8080125C_chfactorydrums;
ActorData* chfactorydrums_entrypoint_2()
{
    return &D_8080125C_chfactorydrums;
}
