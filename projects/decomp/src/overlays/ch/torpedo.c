#include "common.h"

void func_800F1A88(f32 *, f32 *);
void* actor_getAdditionalMem(Actor *, u32);
s32 _fxairbub_entrypoint_1(f32[3], f32, f32, f32);
s32 _fxdlsmoke_entrypoint_0(f32 *);
s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
extern s32 D_808008F4_chtorpedo[];
extern s32 D_80800918_chtorpedo[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/torpedo/func_80800000_chtorpedo.s")
#else
// NONMATCHING: only the float registers differ (f0/f4/f6/f8 vs f0/f2/f4/f6)
void func_80800000_chtorpedo(Actor *arg0, u8 *arg1) {
    f32 lim = *(f32 *)(arg1 + 0x24);
    f32 y = arg0->position[1];

    if (lim > y) {
        func_800BABB8(_fxairbub_entrypoint_1(arg0->position, 5.0f, y + 200.0f, 1.0f),
                      arg0->position, NULL, 1.0f, D_808008F4_chtorpedo);
    } else {
        func_800BABB8(_fxdlsmoke_entrypoint_0(arg0->position), arg0->position,
                      NULL, 1.0f, D_80800918_chtorpedo);
    }
}
#endif

s32 func_800E1610(s32, f32, f32, f32 *);
void func_800EFA98(f32[3], f32[3], f32);
void ml_vec3f_add(f32[3], f32[3]);
extern s32 D_80800840_chtorpedo[];
extern s32 D_808008B4_chtorpedo[];

typedef struct {
    u8 pad[0x14];
    f32 unk14[3];
    f32 unk20;
    f32 unk24;
    s32 unk28;
    void (*unk2C)(Unk80132ED0 *, s32, void *);
    void *unk30;
} TorpedoMem;

void func_808000B8_chtorpedo(Actor *arg0) {
    TorpedoMem *mem = actor_getAdditionalMem(arg0, 0);
    f32 sp38[3];

    if (mem->unk28 == 0) {
        func_800E1610(0, 20.0f, 0.6f, arg0->position);
        func_800EFA98(sp38, (f32 *)&arg0->actorData[4], -70.0f);
        ml_vec3f_add(sp38, arg0->position);
        func_800BABB8(0, sp38, NULL, 1.0f, D_808008B4_chtorpedo);
        func_800EFA98(sp38, (f32 *)&arg0->actorData[4], -50.0f);
        ml_vec3f_add(sp38, arg0->position);
        if (arg0->position[1] < *(f32 *)((u8 *)mem + 0x24)) {
            func_800BABB8(_fxairbub_entrypoint_1(sp38, 100.0f, sp38[1] + 200.0f, 1.0f),
                          sp38, arg0->position, 1.0f, D_80800840_chtorpedo);
        }
    }
}

void func_80101FDC(Actor *, u32);
s32 func_800C8A98(void);
void func_800C8E84(s32, u32 *);
void func_800C8CB8(s32, f32[3]);
void func_800C8E54(s32, f32, f32);
void func_800CB840(s32, Actor *);
void func_800CB870(void);
void func_80109BEC(f32 *, f32, s32, s32, s32, Unk80132ED0 *);
s32 func_8010CC10(f32 *, f32);
void func_8010CCE0(void);
s32 func_8010CCEC(void);
void func_800F7A7C(s32, s32, s32, s32, f32 *);
s32 _chlightfader_entrypoint_1(s32, f32, s32);
extern s32 D_80800950_chtorpedo[];

void func_808001E0_chtorpedo(Actor *arg0, s32 arg1) {
    s32 handle;
    s32 i;
    f32 sp3C[3];

    if (arg1 != arg0->unk70_10) {
        func_80101FDC(arg0, arg1);
        if (arg0->unk70_10 == 3) {
            handle = func_800C8A98();
            func_800C8E84(handle, (u32 *)D_80800950_chtorpedo);
            func_800C8CB8(handle, arg0->position);
            func_800C8E54(handle, 300.0f, 750.0f);
            func_800CB840(6, arg0);
            func_80109BEC(arg0->position, 150.0f, 2, 0, 0, arg0->unk0);
            if (func_8010CC10(arg0->position, 150.0f) != 0) {
                func_800EFA98(sp3C, (f32 *)&arg0->actorData[4], -200.0f);
                ml_vec3f_add(sp3C, arg0->position);
                func_8010CCE0();
                i = func_8010CCEC();
                if (i != -1) {
                    do {
                        func_800F7A7C(i, *(s8 *)actor_getAdditionalMem(arg0, 0), 1, 7, sp3C);
                        i = func_8010CCEC();
                    } while (i != -1);
                }
            }
            _chlightfader_entrypoint_1(handle, 1.0f, 1);
            func_800CB870();
            func_808000B8_chtorpedo(arg0);
        }
    }
}

void func_80800350_chtorpedo(Actor *arg0) {
    f32 sp18[2];

    func_800F1A88((f32 *)&arg0->actorData[4], sp18);
    arg0->rotation[0] = -sp18[0];
    arg0->rotation[1] = sp18[1];
}

void func_80800394_chtorpedo(Actor *arg0) {
    TorpedoMem *mem = actor_getAdditionalMem(arg0, 0);

    if (mem->unk2C != NULL) {
        mem->unk2C(arg0->unk0, 5, mem->unk30);
    }
}

f32 time_getDelta(void);
s32 actor_enableCollision(Actor *);
s32 func_8010B990(Actor *, s32);
void func_8010AA78(f32[3]);
void func_80800000_chtorpedo(Actor *, u8 *);
void ml_vec3f_copy(f32[3], f32[3]);
s32 actor_disableCollision(Actor *);
void actor_mark_delete(Actor *);
s32 func_800CD820(Unk80132ED0 *, f32 *, f32 *, f32);
s32 func_8010D350(f32 *, f32 *, f32, s32);
void _sumissilehome_entrypoint_6(Actor *, void *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/torpedo/func_808003DC_chtorpedo.s")
#else
// NONMATCHING: only stack slot offsets differ (spills 4-8 bytes lower, frame smaller)
void func_808003DC_chtorpedo(Actor *arg0) {
    TorpedoMem *mem = actor_getAdditionalMem(arg0, 0);
    f32 unk20;
    f32 delta;
    s32 hit;
    s32 var;
    s32 st;

    unk20 = mem->unk20;
    delta = time_getDelta();
    switch (arg0->unk70_10) {
    case 2:
        _sumissilehome_entrypoint_6(arg0, mem);
        st = func_8010B990(arg0, 0x100004);
        if (st == 0x20) {
            func_8010AA78(arg0->position);
        }
        func_80800350_chtorpedo(arg0);
        arg0->rotation[2] += delta * 1200.0f;
        func_80800000_chtorpedo(arg0, (u8 *)mem);
        actor_enableCollision(arg0);
        func_800CB840(6, arg0);
        hit = func_800CD820(arg0->unk0, mem->unk14, arg0->position, 40.0f);
        func_800CB870();
        actor_disableCollision(arg0);
        var = hit != 0;
        if (func_8010D350(mem->unk14, arg0->position, 40.0f, *(s8 *)mem) != -1) {
            var = 1;
        }
        if (st == 0x20 || var || unk20 > 3.0f) {
            func_808001E0_chtorpedo(arg0, 3);
        }
        break;
    case 3:
        actor_mark_delete(arg0);
        break;
    }
    mem->unk20 = unk20 + delta;
    ml_vec3f_copy(mem->unk14, arg0->position);
}
#endif

s32 func_800C6A7C(f32 *, f32 *, f32 *, s32);
void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
void ml_vec3f_set_length(f32 *, f32);
Actor* func_80108474(u32, f32 *, s32);
void ml_vec3f_copy(f32[3], f32[3]);
s32 actor_disableCollision(Actor *);
s32 map_getCurrent(void);
s32 func_800EA068(s32);
void _sumissilehome_entrypoint_0(Actor *, void *);
void _sumissilehome_entrypoint_1(Actor *, void *, s32);
void _sumissilehome_entrypoint_2(Actor *, void *, f32);
void _sumissilehome_entrypoint_3(Actor *, void *, s32);
void _sumissilehome_entrypoint_4(Actor *, void *, s32);
void _sumissilehome_entrypoint_5(Actor *, void *, f32, f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/torpedo/chtorpedo_entrypoint_0.s")
#else
// NONMATCHING: s0/s1 swapped, stack slots sp+48/sp+32 vs sp+52/sp+40, one store order
Unk80132ED0 *chtorpedo_entrypoint_0(f32 *arg0, f32 *arg1, f32 *arg2, s32 arg3, s32 arg4, f32 arg5) {
    f32 sp30[3];
    f32 sp20[3];
    Actor *actor;
    TorpedoMem *mem;

    if (func_800C6A7C(arg1, arg0, sp30, 0x20020) != 0) {
        ml_getdiff_vec3f(sp20, arg1, arg0);
        ml_vec3f_set_length(sp20, 1.0f);
        ml_vec3f_add(arg0, sp20);
    }
    actor = func_80108474(0x168, arg0, 0);
    mem = actor_getAdditionalMem(actor, 0);
    *(f32 *)&actor->actorData[7] = 0.0f;
    ml_vec3f_copy((f32 *)&actor->actorData[4], arg2);
    func_80800350_chtorpedo(actor);
    ml_vec3f_copy(mem->unk14, arg0);
    mem->unk20 = 0.0f;
    mem->unk2C = (void (*)(Unk80132ED0 *, s32, void *))arg3;
    mem->unk30 = (void *)arg4;
    mem->unk28 = 0;
    mem->unk24 = arg5;
    actor_disableCollision(actor);
    _sumissilehome_entrypoint_0(actor, mem);
    _sumissilehome_entrypoint_3(actor, mem, arg4);
    if (map_getCurrent() == 0x181) {
        _sumissilehome_entrypoint_1(actor, mem, 0x1C7);
    } else if (func_800EA068(0x20) != 0) {
        _sumissilehome_entrypoint_4(actor, mem, 1);
    }
    _sumissilehome_entrypoint_2(actor, mem, 4000.0f);
    _sumissilehome_entrypoint_5(actor, mem, 4000.0f, 1200.0f);
    func_808001E0_chtorpedo(actor, 2);
    return actor->unk0;
}
#endif

void actor_mark_delete(Actor *);
void func_80109EEC(Actor *, s32);
void func_808001E0_chtorpedo(Actor *, s32);

s32 func_80800720_chtorpedo(Actor *arg0, s32 arg1, s32 arg2) {
    TorpedoMem *mem = actor_getAdditionalMem(arg0, 0);

    switch (arg1) {
    case 0x2C:
        mem->unk2C = NULL;
        actor_mark_delete(arg0);
        break;
    case 5:
        func_808001E0_chtorpedo(arg0, 3);
        break;
    case 0x95:
        func_80109EEC(arg0, 0x10);
        break;
    case 0x78:
        if (mem->unk2C != NULL) {
            mem->unk2C(arg0->unk0, 0x78, mem->unk30);
            mem->unk2C = NULL;
        }
        actor_mark_delete(arg0);
        break;
    case 0x98:
        mem->unk28 = 1;
        break;
    default:
        return 0;
    }
    return 1;
}

extern ActorData D_8080095C_chtorpedo;
ActorData* chtorpedo_entrypoint_1()
{
    return &D_8080095C_chtorpedo;
}
