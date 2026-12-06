#include "core2/1EDAEA0.h"


void* func_800DE448(f32*, f32*, f32, f32*, s32);
f32* func_801018D8(Actor*);
f32* func_801027F4(Actor*);
s32 func_801015D0(Actor*);
f32 *func_80101918(f32);

void func_800DF470(s32);
void *_subaddieskeleton_entrypoint_4(Actor *);
void _suexpression_entrypoint_11(s32, Actor *);
void _suexpression_entrypoint_19(s32, Actor *);
void func_8008C200(s16, void *, s32);
s32 func_8008C27C(s32);
void func_800ADD80(s16, void *);
void func_800DF7E8(u8);
void func_800DF818(s32);
s32 func_80103CDC(Actor *, s32);
void func_80103D48(Actor *);
s32 func_80103D70(Actor *);
void func_80101934(Actor *);
s32 func_800D2F20(void);

typedef struct {
    u8 pad0[0x10];
    u32 unk10;
} Local80101970;

typedef struct {
    u8 pad0[0x78];
    u32 pad78_14 : 18;
    u32 unk78_12 : 2;
    u32 unk78_9 : 3;
    u32 pad78_0 : 9;
    u32 pad7C_13 : 19;
    u32 unk7C_12 : 1;
    u32 pad7C_0 : 12;
} Local80101A50;

extern s32 D_80135A90;
extern s16 D_80135A94;
extern f32 D_801243E0[];
extern void (*D_801243E8[])(Actor *);

s32 *func_801015B0(void) {
    return &D_80135A90;
}

void func_801015BC(void) {
    D_80135A94 = 0;
}

void func_801015C8(void) {
}

s32 func_801015D0(Actor *arg0) {
    s32 pad;
    Unk80132ED0 *sp38;
    s32 sp34;
    s32 sp30;
    AnimCtrl *anim;
    void *sp28;
    AnimCtrl *sp24;
    u8 tmp;
    s32 ret;

    sp30 = func_801039E4(arg0->unk0);
    func_80103D48(arg0);
    anim = func_80104248(arg0);
    if (anim != NULL) {
        if (!arg0->unk7C_12) {
            func_8008B304(anim);
        }
        func_800DF41C(func_8008C27C(func_8008AEDC(anim)));
    }
    sp38 = arg0->unk0;
    sp34 = _suexpression_entrypoint_20(arg0);
    if (sp34 != 0) {
        _suexpression_entrypoint_19(sp34, arg0);
    }
    if (sp38->unk10 != 0) {
        sp24 = func_80104248(arg0);
        sp28 = func_800B27E0((void *)sp30);
        event_sendToActor(arg0, 0x9C, sp30);
        if (sp24 != NULL) {
            if (sp28 != NULL) {
                if (!arg0->unk7C_12) {
                    func_8008C200(sp38->unk10, sp28, func_8008AEDC(sp24));
                }
                func_800DF72C(func_800AE080(sp38->unk10));
            }
        } else if (sp28 != NULL) {
            func_800ADD80(sp38->unk10, sp28);
        }
    }
    if (sp34 != 0) {
        _suexpression_entrypoint_11(sp34, arg0);
    }
    func_800DF410(arg0->alpha);
    func_800DF830(arg0->unk7A_14);
    func_800DF738(_subaddieskeleton_entrypoint_4(arg0));
    if (arg0->unk70_24 || arg0->unk70_21) {
        func_800DF818(func_80103CDC(arg0, sp30));
    }
    func_80106A98(arg0, (void *)sp30);
    func_80101934(arg0);
    tmp = func_800D731C(arg0->unk0->unk14);
    if (tmp != 0) {
        func_800DF7E8(tmp);
    }
    ret = func_80103D70(arg0);
    arg0->unk7C_12 = 1;
    return ret;
}

s32 func_801017D0(Actor* arg0)
{
    s32 temp_v0[2];

    temp_v0[0] = func_801039E4(arg0->unk0);
    return event_sendToActor(arg0, EVENT_1F_ACTOR_ONSCREEN, temp_v0[0]);
}

// the real actor_draw?
s32 func_80101808(Actor* arg0, s32 (*arg1)(Actor*)) {
    s32 pad[2];
    f32* sp2C;
    f32* sp28;

    func_800DF47C(arg1, arg0);
    sp28 = func_801027F4(arg0);
    sp2C = func_801018D8(arg0);
    return (s32)func_800DE448(arg0->position, sp28, arg0->scale, sp2C, func_8010347C(arg0->unk0));
}

void func_80101870(Actor* arg0, void* arg1) {
    func_80101970(arg0);
    func_80101808(arg0, func_801015D0);
}

void func_801018A4(Actor *arg0, void *arg1) {
    func_80101970(arg0);
    func_80101808(arg0, func_801017D0);
}

f32 *func_801018D8(Actor *arg0) {
    f32 *ret;

    if (arg0->unk94_16) {
        ret = func_80101918(arg0->scale);
    } else {
        ret = NULL;
    }
    return ret;
}

f32 *func_80101918(f32 arg0) {
    D_801243E0[1] = -4.0f / arg0;
    return D_801243E0;
}

void func_80101934(Actor *arg0) {
    if (arg0->unk74_0) {
        D_801243E8[arg0->unk74_0](arg0);
    }
}

void func_80101970(Actor *arg0) {
    ActorData *data;
    f32 f;

    func_800DF470(arg0->unk70_20);
    data = actor_getActorData(arg0);
    f = data->unk1A;
    if (f != 0.0f) {
        func_800DF428(f);
    } else if (!(((Local80101970 *)arg0->unk0)->unk10 & 1)) {
        func_800DF428(func_800EA068(0x200) ? 29999.0f : (f32)func_800D2F20());
    }
    if (arg0->unk94_30) {
        func_800DF440(0);
    }
}

void func_80101A50(Local80101A50 *arg0) {
    if (!arg0->unk7C_12) {
        switch (arg0->unk78_12) {
            case 0:
                if (rand_f() < 0.03f) {
                    arg0->unk78_12 = 1;
                }
                break;
            case 1:
                if (arg0->unk78_9 == 3) {
                    arg0->unk78_12 = 2;
                } else {
                    arg0->unk78_9++;
                }
                break;
            case 2:
                arg0->unk78_9--;
                if (arg0->unk78_9 == 0) {
                    arg0->unk78_12 = 0;
                }
                break;
        }
    }
    func_800DF744(1, arg0->unk78_9 + 1);
    func_800DF744(2, arg0->unk78_9 + 1);
}

void func_80101BA0(s32 arg0) {
    func_800DF744(1, 4);
    func_800DF744(2, 4);
}
