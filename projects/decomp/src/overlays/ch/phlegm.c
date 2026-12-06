#include "common.h"
#include "core2/1EC8070.h"
#include "su/baddieaudioquick.h"

extern s32 func_800B53A4(s32);
extern void func_800BA3FC(s32, s32);
extern s32 func_800BABB8(s32, f32*, f32*, f32, s32[]);
extern void func_800DF744(s32, s32);
extern void func_80101870(Actor*, void*);
extern void func_80101FDC(Actor*, u32);
void func_80800A58_chphlegm(Actor*);
extern void activePlayer_getCoords(f32*);
extern Actor* func_80108528(s32, f32[3], s32, Actor**);
extern void func_80102FDC(Actor*, f32);
extern void ml_getdiff_vec3f(f32*, f32*, f32*);
extern void ml_vec3f_set_length(f32*, f32);
extern Actor* func_801084B0(s32, Actor**);
extern void func_80103140(Actor*, u32, u16);
extern void actor_mark_delete(Actor*);
void func_80800748_chphlegm(Actor*, f32, s32);
extern f32 func_8010CD28(Actor*);
extern f32 rand_fBounded(f32, f32);
extern int rand_percentChance(f32);
extern s32 actor_disableCollision(Actor*);
extern s32 D_80800C98_chphlegm[];
extern s32 D_80800C5C_chphlegm[];
extern s32 D_80800C88_chphlegm[];
extern s32 D_80800CD8_chphlegm[];
extern s32 D_80800CC4_chphlegm[];
extern s32 D_80800C50_chphlegm[];

/* prototypes for this unit */
s32 _subaddiefind_entrypoint_9(s32);
void func_80103DFC(Actor*, f32*);
void _chbaddiesetup_entrypoint_5(s32, s32, s32, s32, s32, s32);
void _chexploder_entrypoint_4(Actor*, s32*, s32);
void _chexploder_entrypoint_9(Actor*, s32, s32);
void _chexploder_entrypoint_10(Actor*, s32*);
void _subaddiefade_entrypoint_3(Actor*);
void* func_80101080(void);
Actor* func_80106790(Unk80132ED0*);
extern s32 _chbaddiesetup_entrypoint_10[];
s32 func_800C954C(void);
u32 character_getActiveIndex(void);
s32 func_800F55FC(s32);
s32 flag_getValue(s32);
void flag_setValueTrue(s32);
int position_isWithinRangeOf(f32*, f32, f32*);
s32 func_80090150(void);
void func_80108B04(Actor*, u32);
void func_8010D254(f32*);
s32 timer_reachedZero(f32*);
s32 _subaddiedialog_entrypoint_11(Unk80132ED0*, u32, u32, f32*, u32);
s32 func_8010B990(Actor*, s32);
f32 time_getDelta(void);
void func_808007EC_chphlegm(Actor*, s32);
s32 func_80101DDC(Actor*);
s32 actor_enableCollision(Actor*);
void func_80102424(Actor*, s32);
s32 func_8010D248(void);
f32 func_8010CD28(Actor*);
f32 _subaddiejoy_entrypoint_9(Actor*, f32*, s32);
void func_80102BF8(Actor*, f32, f32, f32);
s32 timer_reachedZero_dupe(f32*);
s32 _subaddiefind_entrypoint_4(s32, Actor**, s32);
s32 _suchase_entrypoint_1(Actor*);
f32 func_80101F24(Actor*);
f32 func_800F3780(f32, s32[], s32);
void ml_translateAngleDist(f32*, f32, f32);
s32 func_800C6A7C(f32*, f32*, f32*, s32);
extern s32 D_80800C30_chphlegm[];

extern ActorData D_80800B58_chphlegm;
ActorData* chphlegm_entrypoint_0()
{
    return &D_80800B58_chphlegm;
}
extern ActorData D_80800BA0_chphlegm;
ActorData* chphlegm_entrypoint_1()
{
    return &D_80800BA0_chphlegm;
}
extern ActorData D_80800BE8_chphlegm;
ActorData* chphlegm_entrypoint_2()
{
    return &D_80800BE8_chphlegm;
}
void func_80800024_chphlegm(Actor* arg0) {
    if (rand_percentChance(0.5f)) {
        arg0->unk50 = 600.0f;
    } else {
        arg0->unk50 = -600.0f;
    }
    if (rand_percentChance(0.5f)) {
        arg0->unk54 = 50.0f;
    } else {
        arg0->unk54 = -50.0f;
    }
    if (arg0->unk64_20) {
        actor_disableCollision(arg0);
    }
}

void func_808000C4_chphlegm(Actor* arg0) {
    s32 sp2C;
    f32 sp28;
    s32 sp24;

    switch (arg0->unk70_10) {
        case 1:
            sp2C = func_8010B990(arg0, 0x404007);
            sp28 = time_getDelta();
            sp24 = arg0->unk64_20 ? 0x95C : 0x95D;
            func_808007EC_chphlegm(arg0, sp24);
            arg0->rotation[0] = ml_normalizeAngle_f(arg0->rotation[0] + sp28 * arg0->unk50);
            arg0->rotation[1] = ml_normalizeAngle_f(arg0->rotation[1] + sp28 * arg0->unk54);
            if (sp2C & 0x28) {
                func_80800748_chphlegm(arg0, -20.0f, sp24);
                actor_disableCollision(arg0);
                func_80101FDC(arg0, 2);
                _subaddiefade_entrypoint_3(arg0);
                if (arg0->unk64_20) {
                    func_80108B04(arg0, 0);
                }
            }
            if (arg0->unk64_19) {
                return;
            }
            if (arg0->position[1] < -2000.0f || 20000.0f < ml_vec3f_magnitude(arg0->position)) {
                actor_mark_delete(arg0);
            }
            break;
        case 2:
            arg0->position[1] -= arg0->scale * time_getDelta() * 25.0f;
            break;
    }
}

s32 func_8080026C_chphlegm(Actor* arg0, s32 arg1, ActorData* arg2) {
    s32 pad;
    ActorData* data;

    switch (arg1) {
        case 0x3D:
            func_80102FDC(func_801084B0(0x399, &arg0), arg0->scale);
            break;
        case 0x40:
            data = *(ActorData**)&arg2;
            actor_disableCollision(arg0);
            func_80800748_chphlegm(arg0, 0.0f, 0x95D);
            if ((u32)data->unk24w >> 22) {
                actor_mark_delete(arg0);
            }
            break;
        case 0x95:
            func_80103140(arg0, (u16)(arg0->unk64_20 ? 0x6DC : 0x876), 0);
            break;
        default:
            return 0;
    }
    return 1;
}

void func_80800354_chphlegm(Actor* arg0) {
    f32 temp = func_8010CD28(arg0);

    arg0->unk54 = temp;
    arg0->rotation[1] = temp;
    *(f32*)&arg0->actorData[3] = arg0->scale * 150.0f;
    arg0->unk58 = rand_fBounded(0.8f, 1.0f);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/phlegm/func_808003B4_chphlegm.s")
#else
// NONMATCHING: frame is 8 bytes too big; locals land on different stack slots
void func_808003B4_chphlegm(Actor* arg0) {
    f32 sp2C;
    f32 sp38;
    Actor* sp48[10];
    f32 sp70;
    f32 sp74[3];
    f32 sp80[3];
    f32 sp8C[3];
    f32* pos;
    s32 count;
    s32 num;
    s32 i;

    switch (arg0->unk70_10) {
        case 1:
            if (!func_80101DDC(arg0)) {
                return;
            }
            actor_enableCollision(arg0);
            func_80102424(arg0, 2);
            break;
        case 2:
            if (!func_8010D248()) {
                return;
            }
            if (arg0->unk64_29) {
                sp38 = _subaddiejoy_entrypoint_9(arg0, &arg0->unk54, 3);
            } else {
                sp38 = 1.0f;
                arg0->unk54 = func_8010CD28(arg0);
            }
            func_80102BF8(arg0, 0.15f, 120.0f, 360.0f);
            if (!flag_getValue(0)) {
                return;
            }
            if (!timer_reachedZero_dupe(&arg0->unk58)) {
                return;
            }
            count = _subaddiefind_entrypoint_4(0x399, sp48, 0xA);
            num = count;
            for (i = 0; i < count; i++) {
                if (!sp48[i]->unk64_30) {
                    num--;
                }
            }
            if (!arg0->unk64_29 && num >= 4) {
                if (!_suchase_entrypoint_1(arg0)) {
                    return;
                }
            }
            sp2C = time_getDelta();
            pos = arg0->position;
            sp70 = func_800F3780(func_80101F24(arg0), D_80800C30_chphlegm, 4) * (sp2C * (*(f32*)&arg0->actorData[3] * sp38));
            ml_vec3f_copy(sp80, pos);
            ml_translateAngleDist(sp80, arg0->rotation[1], sp70);
            sp80[1] = sp80[1] - 80.0f;
            ml_vec3f_copy(sp8C, sp80);
            sp8C[1] = arg0->position[1] + 100.0f;
            if (func_800C6A7C(sp8C, sp80, sp74, arg0->unk14)) {
                ml_vec3f_copy(pos, sp80);
            }
            break;
    }
}
#endif

s32 func_808005E4_chphlegm(Actor* arg0, s32 arg1, ActorData* arg2) {
    f32 sp2C[3];
    Actor* sp28;

    switch (arg1) {
        case 0x40:
            if (_subaddiefind_entrypoint_9(arg0->unk6C_9) == 1) {
                func_80103DFC(arg0, sp2C);
                _chbaddiesetup_entrypoint_5((s32)_chbaddiesetup_entrypoint_10, 3, *(s32*)&sp2C[0], *(s32*)&sp2C[1], *(s32*)&sp2C[2], *(s32*)&arg0->rotation[1]);
            }
            func_80800748_chphlegm(arg0, -10.0f, 0x95C);
            _chexploder_entrypoint_4(arg0, (s32*)((u8*)*(void**)arg2 + 4), 0x1C);
            break;
        case 0x90:
            sp28 = func_80106790(func_80101080());
            _chexploder_entrypoint_9(sp28, 3, 0);
            _chexploder_entrypoint_9(sp28, 4, 1);
            _chexploder_entrypoint_10(sp28, D_80800C50_chphlegm);
            _subaddiefade_entrypoint_3(sp28);
            break;
        default:
            return 0;
    }
    return 1;
}

void func_80800704_chphlegm(Actor* arg0, void* arg1) {
    func_800DF744(3, 1);
    func_800DF744(4, 0);
    func_80101870(arg0, arg1);
}

void func_80800748_chphlegm(Actor* arg0, f32 arg1, s32 arg2) {
    f32 sp2C[3];
    s32 sp28;

    ml_vec3f_copy(sp2C, arg0->position);
    sp2C[1] += arg0->scale * arg1;
    sp28 = func_800B53A4(0xA);
    func_800BA3FC(sp28, arg2);
    func_800BABB8(sp28, arg0->position, sp2C, arg0->scale, D_80800C5C_chphlegm);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800C88_chphlegm);
}

void func_808007EC_chphlegm(Actor* arg0, s32 arg1) {
    s32 sp24;

    sp24 = func_800B53A4(2);
    func_800BA3FC(sp24, arg1);
    func_800BABB8(sp24, arg0->position, NULL, arg0->scale, D_80800C98_chphlegm);
}

void func_80800848_chphlegm(s32 arg0) 
{
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/phlegm/func_80800850_chphlegm.s")
#else
// NONMATCHING: two locals are 4 bytes lower on the stack (sp+0x28/sp+0x34 vs sp+0x2C/sp+0x30)
void func_80800850_chphlegm(Actor* arg0) {
    f32* sp2C;
    s32 sp34;

    sp2C = (f32*)((u8*)arg0 + 0x18);
    func_8010D254(sp2C);
    switch (arg0->unk70_10) {
        case 1:
            if (func_800C954C() != 0) {
                return;
            }
            func_80101FDC(arg0, 2);
            break;
        case 2:
            sp34 = func_800F55FC(character_getActiveIndex());
            if (!flag_getValue(0x1A6)) {
                if (position_isWithinRangeOf((f32*)((u8*)arg0 + 4), 1000.0f, sp2C)) {
                    flag_setValueTrue(0x1A6);
                    _subaddiedialog_entrypoint_11(arg0->unk0, 0x1800, 4, 0, 0x57);
                }
            }
            if ((sp34 & 0x8000000) == 0) {
                return;
            }
            if (!func_80090150()) {
                return;
            }
            if (!flag_getValue(0x170)) {
                flag_setValueTrue(0x170);
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x17FF, 4, 0, 0x57);
                func_80101FDC(arg0, 4);
            } else {
                func_80108B04(arg0, 0);
                func_80101FDC(arg0, 3);
                arg0->unk58 = rand_fBounded(3.0f, 4.0f);
            }
            break;
        case 3:
            if (timer_reachedZero(&arg0->unk58)) {
                func_80101FDC(arg0, 2);
            }
            break;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/phlegm/func_808009DC_chphlegm.s")
#else
// NONMATCHING: the 0x3D and 0x2E case bodies are emitted in the other order
s32 func_808009DC_chphlegm(Actor* arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x2E:
            func_80101FDC(arg0, 2);
            break;
        case 0x3D:
            func_80800A58_chphlegm(arg0);
            break;
        case 0x95:
            func_80101FDC(arg0, 1);
            break;
        default:
            return 0;
    }
    return 1;
}
#endif

void func_80800A58_chphlegm(Actor* arg0) {
    f32 sp44[3];
    f32 sp38[3];
    f32 sp2C[3];
    Actor* sp24;

    _subaddieaudioquick_entrypoint_2(arg0, D_80800CD8_chphlegm, D_80800CC4_chphlegm);
    activePlayer_getCoords(sp2C);
    ml_vec3f_copy(sp38, sp2C);
    ml_vec3f_copy(sp44, sp2C);
    sp44[1] += 2500.0f;
    sp24 = func_80108528(0x398, sp44, NULL, &arg0);
    func_80102FDC(sp24, rand_fBounded(3.0f, 4.0f));
    ml_getdiff_vec3f((f32*)&sp24->actorData[4], sp38, sp44);
    ml_vec3f_set_length((f32*)&sp24->actorData[4], 3500.0f);
    sp24->unk64_19 = 1;
}
