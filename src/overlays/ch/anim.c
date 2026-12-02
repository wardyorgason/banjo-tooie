#include "common.h"
#include "core2/1ED8C80.h"

typedef struct {
    s16 seq;
    s16 pad2;
    s32 unk4[1];
} ChAnimMem;

typedef struct {
    Unk80132ED0 *a;
    s32 b;
} ChAnimArgs;

typedef struct {
    s32 a;
    s32 b;
} ChAnimArgs2;

typedef struct {
    Unk80132ED0 *a;
    s32 b;
    s32 c;
} ChAnimArgs3;

typedef struct {
    s32 a;
    s32 b;
    s32 c;
} ChAnimArgs4;

void _anseq_entrypoint_2(s16 *pSeqIndx, f32 duration, void *func_ptr, s32 arg3, s32 arg4);
void _anseq_entrypoint_3(s16 *pSeqIndx, f32 duration, void *func_ptr, s32 arg3, s32 arg4, s32 arg5);
void _anseq_entrypoint_5(s16 arg0);
void _chanim_entrypoint_0();
void _chanim_entrypoint_1();
void _chanim_entrypoint_2();
void func_800DF758(void *);

void chanim_entrypoint_0(ChAnimArgs args) {
    ChAnimMem *mem = actor_getAdditionalMem(func_80106790(args.a), 0);
    mem->unk4[args.b] = 0;
}

void chanim_entrypoint_1(ChAnimArgs3 args) {
    ChAnimMem *mem = actor_getAdditionalMem(func_80106790(args.a), 0);
    mem->unk4[args.b] = args.c;
}

void chanim_entrypoint_2(ChAnimArgs3 args) {
    Actor *actor = func_80106790(args.a);
    ChAnimMem *mem = actor_getAdditionalMem(actor, 0);
    mem->unk4[args.b] = rand_iBounded(0, args.c + 1);
}

void chanim_entrypoint_3(s16 *arg0, f32 arg1, ChAnimArgs2 args) {
    _anseq_entrypoint_2(arg0, arg1, _chanim_entrypoint_0, args.a, args.b);
}

void chanim_entrypoint_4(s16 *arg0, f32 arg1, ChAnimArgs4 args) {
    _anseq_entrypoint_3(arg0, arg1, _chanim_entrypoint_1, args.a, args.b, args.c);
}

void chanim_entrypoint_5(s16 *arg0, f32 arg1, ChAnimArgs4 args) {
    _anseq_entrypoint_3(arg0, arg1, _chanim_entrypoint_2, args.a, args.b, args.c);
}

void chanim_entrypoint_6(Actor *arg0) {
    ChAnimMem *mem = actor_getAdditionalMem(arg0, 0);
    if (mem->seq) {
        _anseq_entrypoint_5(mem->seq);
    }
    mem->seq = 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anim/chanim_entrypoint_7.s")

void chanim_entrypoint_8(Actor *arg0) {
    ChAnimMem *mem;
    if (func_80104248(arg0)) {
        mem = actor_getAdditionalMem(arg0, 0);
        if (mem->seq) {
            func_800DF758(mem->unk4);
        }
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anim/chanim_entrypoint_9.s")
