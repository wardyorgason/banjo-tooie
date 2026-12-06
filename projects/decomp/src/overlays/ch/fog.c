#include "common.h"

void func_800CF494();
void _subaddiefade_entrypoint_3(Actor*);

void func_80800000_chfog(Actor *arg0)
{
    func_800CF494();
}

void func_800CF2D4(s32);
void func_800E3980(f32*);
s32 map_getCurrent(void);
void ml_vec3f_clear(f32 vec[3]);
u32 character_getActiveIndex(void);
s32 func_800F6438(u32);
void func_80101FDC(Actor*, u32);
void _subaddiefade_entrypoint_2(Actor*);
s32 flag_getValue(s32);
void actor_mark_delete(Actor*);

typedef struct {
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    f32 unk28[3];
    f32 unk34;
} ChFogLocal;

typedef struct {
    u32 pad0 : 26;
    u32 bit5 : 1;
    u32 pad1 : 5;
} ChFogBits78;

#define FOG_LOCAL(a) ((ChFogLocal *)&(a)->actorData)

void func_80800020_chfog(Actor *arg0)
{
    func_800E3980(arg0->rotation);
    ml_vec3f_clear(arg0->position);
    ml_vec3f_clear(FOG_LOCAL(arg0)->unk28);
    FOG_LOCAL(arg0)->unk18 = 1.0f;
    FOG_LOCAL(arg0)->unk1C = 1.0f;
    switch (map_getCurrent()) {
    case 0x10D:
        if (!flag_getValue(0x1BD)) {
            actor_mark_delete(arg0);
        } else if (((ChFogBits78 *)&arg0->unk78)->bit5) {
            if (func_800F6438(character_getActiveIndex())) {
                FOG_LOCAL(arg0)->unk34 = 0.0f;
                func_800CF2D4(4);
            }
        }
        arg0->unk64_19 = 1;
        FOG_LOCAL(arg0)->unk24 = 0.0f;
        break;
    case 0x138:
        func_800CF2D4(6);
        break;
    case 0x162:
        func_80101FDC(arg0, 2);
        _subaddiefade_entrypoint_2(arg0);
        func_800CF2D4(7);
        break;
    case 0x19A:
        func_80101FDC(arg0, 2);
        _subaddiefade_entrypoint_2(arg0);
        func_800CF2D4(8);
        arg0->unk74_17 = 0;
        break;
    default:
        func_800CF2D4(2);
        break;
    }
}

void* func_800DE448(f32* position, f32* arg1, f32 scale, f32* arg3, s32 arg4);
void func_800DF410(s32 a0);
void func_800DF744(s32, s32);
void func_800DF830(s32);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void func_80101074(void*);
s32 func_8010114C(Unk80132ED0*, s32, s32);
void func_80101870(Actor* arg0, void* arg1);
s32 func_8010347C(Unk80132ED0*);
s32 _subaddiefade_entrypoint_0(Actor*);
Actor* _subaddiefind_entrypoint_2(s32 propId, s32);
void func_800E41CC(void);
void func_800E3BAC(f32*);
void func_800E3C30(f32*);
void func_800E3CE8(void);
void func_800E44FC(s32);
void func_800E4208(void);

void func_80800174_chfog(Actor *arg0, s32 arg1)
{
    f32 sp3C[3];
    f32 sp30[3];
    Actor *found;
    Actor *found2;

    switch (map_getCurrent()) {
    case 0x10D:
        found = _subaddiefind_entrypoint_2(0x416, 0);
        if (found != NULL) {
            func_80101870(found, (void *)arg1);
        }
        func_800DF744(3, 1);
        break;
    case 0xDB:
        found2 = _subaddiefind_entrypoint_2(0x176, 0);
        if (found2 != NULL) {
            func_80101074((void *)arg1);
            func_8010114C(found2->unk0, 0xAB, 0);
        }
        func_800DF744(3, 1);
        break;
    case 0x138:
        func_800DF744(3, 2);
        break;
    case 0x162:
        func_800DF744(3, 2);
        break;
    case 0x19A:
        func_800DF744(3, 3);
        break;
    default:
        func_800DF744(3, 1);
        break;
    }
    func_800E41CC();
    ml_vec3f_assign_value(sp3C, 0.0f, 0.0f, 300.0f);
    ml_vec3f_clear(sp30);
    func_800E3BAC(sp3C);
    func_800E3C30(sp30);
    func_800E3CE8();
    func_800E44FC(arg1);
    sp30[0] = -90.0f;
    func_800DF410(_subaddiefade_entrypoint_0(arg0));
    func_800DF830(0);
    func_800DE448(arg0->position, sp30, 0.2f, 0, func_8010347C(arg0->unk0));
    func_800E4208();
    func_800E44FC(arg1);
}

f32 rand_f(void);
void func_800E3B50(f32*, f32*, f32*);
void ml_getdiff_vec3f(f32*, f32*, f32*);
s32 func_800F690C(u32);
void ml_vec3f_copy(f32[3], f32[3]);
s32 timer_reachedZero_dupe(f32*);
f32 ml_map_f(f32, f32, f32, f32, f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fog/func_8080032C_chfog.s")
#else
// NONMATCHING: float literals come from .rodata instead of the late_rodata R_ labels; register numbers and scheduling
void func_8080032C_chfog(Actor *arg0)
{
    f32 sp5C;
    f32 sp58;
    f32 sp54;
    f32 sp48[3];
    f32 sp3C[3];
    s16 v1;

    if (rand_f() < 0.01f) {
        FOG_LOCAL(arg0)->unk18 = -FOG_LOCAL(arg0)->unk18;
    }
    if (rand_f() < 0.01f) {
        FOG_LOCAL(arg0)->unk1C = -FOG_LOCAL(arg0)->unk1C;
    }
    if (FOG_LOCAL(arg0)->unk18 == 1.0f) {
        if (FOG_LOCAL(arg0)->unk28[0] < 0.15f) {
            FOG_LOCAL(arg0)->unk28[0] += 0.05f;
        }
    } else if (-0.15f < FOG_LOCAL(arg0)->unk28[0]) {
        FOG_LOCAL(arg0)->unk28[0] -= 0.05f;
    }
    if (FOG_LOCAL(arg0)->unk1C == 1.0f) {
        if (FOG_LOCAL(arg0)->unk28[1] < 0.15f) {
            FOG_LOCAL(arg0)->unk28[1] += 0.05f;
        }
    } else if (-0.15f < FOG_LOCAL(arg0)->unk28[1]) {
        FOG_LOCAL(arg0)->unk28[1] -= 0.05f;
    }
    if (arg0->position[0] < -200.0f && FOG_LOCAL(arg0)->unk18 != 1.0f) {
        FOG_LOCAL(arg0)->unk18 = 1.0f;
    } else if (200.0f < arg0->position[0] && FOG_LOCAL(arg0)->unk18 != -1.0f) {
        FOG_LOCAL(arg0)->unk18 = -1.0f;
    } else {
        arg0->position[0] += FOG_LOCAL(arg0)->unk28[0];
    }
    if (arg0->position[1] < -200.0f && FOG_LOCAL(arg0)->unk1C != 1.0f) {
        FOG_LOCAL(arg0)->unk1C = 1.0f;
    } else if (200.0f < arg0->position[1] && FOG_LOCAL(arg0)->unk1C != -1.0f) {
        FOG_LOCAL(arg0)->unk1C = -1.0f;
    } else {
        arg0->position[1] += FOG_LOCAL(arg0)->unk28[1];
    }
    v1 = 0;
    func_800E3B50(&sp58, &sp54, &sp5C);
    func_800E3980(sp48);
    ml_getdiff_vec3f(sp3C, sp48, arg0->rotation);
    if (func_800F690C(character_getActiveIndex()) == 0) {
        if (135.0f < sp54 && sp54 < 5.0f) {
            if (sp3C[0] < 5.0f) {
                v1 = 1;
            } else if (5.0f < sp3C[0]) {
                v1 = -1;
            }
        }
        if (315.0f < sp54 || sp54 < 45.0f) {
            if (sp3C[0] < -5.0f) {
                v1 = -1;
            } else if (5.0f < sp3C[0]) {
                v1 = 1;
            }
        }
        if (45.0f < sp54 && sp54 < 315.0f) {
            if (sp3C[2] < -5.0f) {
                v1 = 1;
            } else if (5.0f < sp3C[2]) {
                v1 = -1;
            }
        }
        if (225.0f < sp54 && sp54 < 315.0f) {
            if (sp3C[2] < -5.0f) {
                v1 = -1;
            } else if (5.0f < sp3C[2]) {
                v1 = 1;
            }
        }
    } else {
        if (arg0->unk54 < sp54) {
            v1 = -1;
        } else if (sp54 < arg0->unk54) {
            v1 = 1;
        }
        if (sp58 < arg0->unk50) {
            sp3C[1] = -5.0f;
        }
        if (arg0->unk50 < sp58) {
            sp3C[1] = 5.0f;
        }
        arg0->unk54 = sp54;
        arg0->unk50 = sp58;
    }
    ml_vec3f_copy(arg0->rotation, sp48);
    if (v1 == 1) {
        FOG_LOCAL(arg0)->unk18 = -1.0f;
        FOG_LOCAL(arg0)->unk28[0] += (-5.0f - FOG_LOCAL(arg0)->unk28[0]) * 0.5f;
    } else if (v1 == -1) {
        FOG_LOCAL(arg0)->unk18 = 1.0f;
        FOG_LOCAL(arg0)->unk28[0] += (5.0f - FOG_LOCAL(arg0)->unk28[0]) * 0.5f;
    } else if (0.15f < FOG_LOCAL(arg0)->unk28[0] || FOG_LOCAL(arg0)->unk28[0] < 0.15f) {
        FOG_LOCAL(arg0)->unk28[0] *= 0.8f;
    }
    if (2.5f < sp3C[1]) {
        FOG_LOCAL(arg0)->unk1C = -1.0f;
        FOG_LOCAL(arg0)->unk28[1] += (-2.0f - FOG_LOCAL(arg0)->unk28[1]) * 0.5f;
    } else if (sp3C[1] < -2.5f) {
        FOG_LOCAL(arg0)->unk1C = 1.0f;
        FOG_LOCAL(arg0)->unk28[1] += (2.0f - FOG_LOCAL(arg0)->unk28[1]) * 0.5f;
    } else if (0.15f < FOG_LOCAL(arg0)->unk28[0] || FOG_LOCAL(arg0)->unk28[0] < 0.15f) {
        FOG_LOCAL(arg0)->unk28[0] *= 0.3f;
    }
    switch (arg0->unk70_10) {
    case 1:
        if (arg0->unk64_19) {
            if (!timer_reachedZero_dupe(&FOG_LOCAL(arg0)->unk34)) {
                _subaddiefade_entrypoint_1(arg0, (s32)ml_map_f(FOG_LOCAL(arg0)->unk34, 0.0f, 8.0f, 255.0f, 0.0f));
            }
        }
        break;
    case 2:
        break;
    }
}
#endif

s32 func_808009F0_chfog(Actor *arg0, s32 arg1, f32 arg2)
{
    switch (arg1) {
    case 0x4F:
        _subaddiefade_entrypoint_3(arg0);
        func_800CF494();
        break;
    default:
        return 0;
    }
    return 1;
}

extern ActorData D_80800A90_chfog;
ActorData* chfog_entrypoint_0()
{
    return &D_80800A90_chfog;
}
