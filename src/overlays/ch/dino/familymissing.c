#include "common.h"

f32 func_80101F24(Actor *);
f32 func_800F3780(f32, s32[], s32);
void func_80105A9C(Actor *, f32);
s32 map_getCurrent(void);
s32 _glcutDll_entrypoint_19(u32);
s32 _glcutDll_entrypoint_20();
void _glcutDll_entrypoint_17();
void _glcutDll_entrypoint_24(u32, u32, u32);
void actor_mark_delete(Actor *);
void func_80102424(Actor *, s32);
void *func_80105494(Actor *);
void _capod_entrypoint_13(Unk80132ED0 *, Unk80132ED0 *, u32, u32);
void _gcdialogcamera_entrypoint_4(f32 *);
void _gcdialogcamera_entrypoint_3(f32 *, f32);
s32 func_800DF744(s32, s32);
s32 func_801015D0(Actor *);
s32 flag_getValue(s32);

extern s32 D_808006AC_chdinofamilymissing[];
extern u8 D_808006CC_chdinofamilymissing;

typedef struct {
    /* 0x0 */ u16 unk0;
    /* 0x2 */ u16 unk2;
    /* 0x4 */ s32 unk4;
} Dh1DinoTable; /* size 8 */

extern Dh1DinoTable D_80800664_chdinofamilymissing[];

void func_80800000_chdinofamilymissing(Actor *arg0)
{
    switch (map_getCurrent()) {
        case 0x114:
            if (!_glcutDll_entrypoint_19(0x35)) {
                actor_mark_delete(arg0);
            }
            break;
        case 0x118:
            if (_glcutDll_entrypoint_20()) {
                if (func_80105494(arg0)) {
                    actor_mark_delete(arg0);
                } else {
                    func_80102424(arg0, 7);
                }
                break;
            }
            if (_glcutDll_entrypoint_19(0x35) && func_80105494(arg0)) {
                break;
            }
            if (flag_getValue(0x8A) && !func_80105494(arg0)) {
                func_80102424(arg0, 5);
                break;
            }
            actor_mark_delete(arg0);
            break;
        default:
            actor_mark_delete(arg0);
            break;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/familymissing/func_80800104_chdinofamilymissing.s")

s32 func_80800324_chdinofamilymissing(Actor *arg0, s32 arg1)
{
    Actor *a;

    a = arg0;
    switch (map_getCurrent()) {
        case 0x114:
            if (_glcutDll_entrypoint_19(0x35)) {
                func_80102424(a, 1);
                _capod_entrypoint_13(a->unk0, NULL, 5, 0x2831);
                return 1;
            }
            break;
        case 0x118:
            if (_glcutDll_entrypoint_19(0x35) && func_80105494(a)) {
                func_80102424(a, 2);
                _capod_entrypoint_13(a->unk0, NULL, 0xC, 0x2831);
                return 1;
            }
            if (_glcutDll_entrypoint_19(0x38) && func_80105494(a)) {
                actor_mark_delete(a);
                return 1;
            }
            break;
    }
    return 0;
}

void func_80800418_chdinofamilymissing(Actor *arg0)
{
    f32 speed;

    speed = func_800F3780(func_80101F24(arg0), D_808006AC_chdinofamilymissing, 4);
    func_80105A9C(arg0, ((arg0->unk70_10 == 1) ? 0.75f : 1.0f) * (speed * 1200.0f));
}

s32 func_808004A4_chdinofamilymissing(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
        case 0x49:
            return func_80800324_chdinofamilymissing(arg0, arg2);
        case 0x1F:
            func_801015D0(arg0);
            if (D_80800664_chdinofamilymissing[arg0->unk70_10].unk0 == 0x14D) {
                func_800DF744(3, 1);
                return 1;
            }
            func_800DF744(1, 0);
            func_800DF744(2, 1);
            func_800DF744(3, 2);
            return 1;
        case 0x52:
            _gcdialogcamera_entrypoint_4(arg0->position);
            _gcdialogcamera_entrypoint_3(&D_808006CC_chdinofamilymissing, arg0->scale);
            return 3;
        case 0xB:
            if (arg2 == 0xC && _glcutDll_entrypoint_19(0x35)) {
                if (flag_getValue(0x189) && flag_getValue(0x15E)) {
                    _glcutDll_entrypoint_24(0x114, -1, 0x38);
                    return 3;
                }
                if (!flag_getValue(0x15E) || flag_getValue(0x189)
                    || !flag_getValue(0x15F)) {
                    _glcutDll_entrypoint_17();
                }
            }
            return 3;
    }
    return 0;
}

extern ActorData D_808006DC_chdinofamilymissing;
ActorData* chdinofamilymissing_entrypoint_0()
{
    return &D_808006DC_chdinofamilymissing;
}
