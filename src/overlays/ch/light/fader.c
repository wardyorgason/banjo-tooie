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
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/light/fader/func_80800014_chlightfader.s")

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
