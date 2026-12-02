#include "common.h"

#include "core2/1EABAC0.h"
#include "core2/1EB3750.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC7B0.h"
#include "core2/1EE1510.h"

typedef struct {
    f32 pos[3];
    f32 unkC;
    f32 unk10;
    f32 unk14;
} Marker_chdiggerbossinterior;

void func_800FE850(void);
s32 _subaddieaudioloop_entrypoint_4(Actor*, f32*, u32, u32*);
Actor* _subaddiefind_entrypoint_2(s32 propId, s32);
Actor* _subaddiefind_entrypoint_3(s32 propId, s32*);
void _sucoaster_entrypoint_5(Actor *);
s32 _subaddiemarker_entrypoint_1(Actor *, s32, s32, Marker_chdiggerbossinterior *, s32);
Actor *func_80800178_chdiggerbossinterior(Actor *arg0, s32 arg1);

extern u32 D_80800278_chdiggerbossinterior;
extern ActorData D_80800230_chdiggerbossinterior;
ActorData* chdiggerbossinterior_entrypoint_0()
{
    return &D_80800230_chdiggerbossinterior;
}
void func_8080000C_chdiggerbossinterior(Actor *arg0) {
    func_800FE850();
}

void func_8080002C_chdiggerbossinterior(Actor *arg0) {
    s32 pad;
    s32 sp30;
    Actor *actor;

    func_800D2498(0x10B, 2 - func_800DA980(0xA4F, 2), 0);
    _subaddieaudioloop_entrypoint_4(arg0, NULL, 1, &D_80800278_chdiggerbossinterior);
    if (arg0->unk70_10 == 2) {
        if (arg0->unk79_4-- == 0) {
            actor = _subaddiefind_entrypoint_2(0x131, (s32)&sp30);
            while (actor != NULL) {
                _sucoaster_entrypoint_5(actor);
                actor = _subaddiefind_entrypoint_3(0x131, &sp30);
            }
        }
    }
}

s32 func_808000F4_chdiggerbossinterior(Actor *arg0, s32 arg1, s32 arg2) {
    Actor *actor;

    if (arg1 == 0x49) {
        actor = func_80800178_chdiggerbossinterior(arg0, 0x32);
        if (func_800DA980(0xA4F, 2) > 0) {
            actor = func_80800178_chdiggerbossinterior(actor, 0x33);
        }
        func_80101FDC(actor, 2);
        actor->unk79_4 = 1;
    } else {
        return 0;
    }
    return 1;
}

Actor *func_80800178_chdiggerbossinterior(Actor *arg0, s32 arg1) {
    Marker_chdiggerbossinterior sp28;
    Actor *actor;

    if (_subaddiemarker_entrypoint_1(arg0, 0x154, arg1, &sp28, 1)) {
        actor = func_80108528(0x131, sp28.pos, sp28.unk10, &arg0);
        actor->unk64_20 = 1;
        actor->unk74_17 = 0;
        actor->unk74_7 = 100;
        func_80102FDC(actor, sp28.unk14);
        func_80108658(actor, 0x20002000, 0, 0);
    }
    return arg0;
}
