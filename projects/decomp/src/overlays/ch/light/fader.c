#include "common.h"

typedef struct {
    f32 f[2];
    s32 c[3];
} LightFaderEntry;

typedef struct {
    s32 unk0;
    f32 unk4;
    s32 unk8;
    s32 unkC;
    f32 unk10;
    LightFaderEntry e[2];
} LightFaderMem;

extern ActorData D_808003A0_chlightfader;
ActorData* chlightfader_entrypoint_0()
{
    return &D_808003A0_chlightfader;
}
void func_8080000C_chlightfader(s32 arg0) 
{
}
void *actor_getAdditionalMem(Actor *, u32);
s32 timer_reachedZero(f32 *);
f32 ml_map_f(f32, f32, f32, f32, f32);
void func_800F2F60(s32 *, s32 *, f32);
void ml_vec3i_copy_dupe(s32 *, s32 *);
s32 func_8001210C(s32);
s32 func_800A946C(void);
s32 func_800F6438(u32);
s32 func_800A9420(s32);
f32 *func_800A93F8(s32);
s32 func_800CACEC(f32 *, f32 *, f32);
s32 func_800E3E8C(f32 *, f32);
void func_800C8E84(s32, s32 *);
void func_800C8D4C(s32, f32 *);
void func_800C8B84(s32);
void func_800FFA88(Unk80132ED0 *);

void func_80800014_chlightfader(Actor *arg0) {
    s32 done;
    LightFaderMem *mem;
    f32 t;
    f32 inv;
    s32 i;
    s32 color[3];
    s32 updated;
    s32 found;
    f32 *p;
    s32 j;

    mem = actor_getAdditionalMem(arg0, 0);
    updated = 0;
    done = timer_reachedZero(&arg0->unk58);
    t = ml_map_f(arg0->unk58, 0.0f, mem->unk4, 1.0f, 0.1f);
    inv = 1.0f - t;
    if (mem->unk8 & 1) {
        for (j = 0; j < 2; j++) {
            mem->e[1].f[j] = mem->e[0].f[j] * inv;
        }
        updated = 1;
    }
    if (mem->unk8 & 2) {
        func_800F2F60(mem->e[1].c, mem->e[0].c, 1.0f - t);
    }
    ml_vec3i_copy_dupe(color, mem->e[1].c);
    if (mem->unk8 & 4) {
        func_800F2F60(color, color, func_8001210C(1) ? 1.0f : 0.6f);
    }
    if (func_800A946C() >= 2) {
        found = 0;
        for (i = 0; i < 8; i++) {
            if (func_800F6438(i) && func_800A9420(i)) {
                p = func_800A93F8(i);
                if (p != NULL && func_800CACEC(p, arg0->position, mem->unk10)) {
                    found = 1;
                    break;
                }
            }
        }
    } else {
        found = func_800E3E8C(arg0->position, mem->unk10);
    }
    if (found) {
        mem->unk10 = mem->e[1].f[1];
        func_800C8E84(mem->unk0, color);
        if (updated) {
            func_800C8D4C(mem->unk0, mem->e[1].f);
        }
    }
    if (done) {
        func_800C8B84(mem->unk0);
        func_800FFA88(arg0->unk0);
    }
}

s32 func_800C954C(void);
void func_800C8B84(s32);
void _chbaddiesetup_entrypoint_3(void *, s32, f32, s32);
extern void _chlightfader_entrypoint_2(s32, f32, s32);

s32 chlightfader_entrypoint_1(s32 arg0, f32 arg1, s32 arg2) {
    if (!func_800C954C()) {
        _chbaddiesetup_entrypoint_3(_chlightfader_entrypoint_2, arg0, arg1, arg2);
    } else {
        func_800C8B84(arg0);
    }
    return 0;
}

void func_800C8800(s32, f32 *);
Actor *func_80108474(u32, f32 *, s32);
void *actor_getAdditionalMem(Actor *, u32);
s32 func_800C89A8(s32);
void func_800C8900(s32, s32 *);
void func_800C883C(s32, f32 *);

void chlightfader_entrypoint_2(s32 arg0, f32 arg1, s32 arg2) {
    Actor *actor;
    LightFaderMem *mem;
    f32 scale;
    f32 pos[3];
    s32 i;

    scale = *(f32 *)&arg1;
    func_800C8800(arg0, pos);
    actor = func_80108474(0x33C, pos, 0);
    mem = actor_getAdditionalMem(actor, 0);
    mem->unkC = func_800C89A8(arg0);
    for (i = 0; i < 2; i++) {
        func_800C8900(arg0, mem->e[i].c);
        func_800C883C(arg0, mem->e[i].f);
    }
    mem->unk0 = arg0;
    mem->unk4 = scale;
    mem->unk8 = arg2;
    mem->unk10 = mem->e[1].f[1];
    actor->unk58 = scale;
}
