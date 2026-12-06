#include "common.h"
#include "su/baddieaudioquick.h"
#include "su/baddielink.h"
#include "gl/hittabledll.h"
#include "core2/1E93440.h"
#include "core2/1EB5980.h"
#include "core2/1EC3810.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDFED0.h"
#include "core2/1EE27C0.h"

extern s32 D_80800300_sufreezy;
extern s32 D_80800314_sufreezy;
extern s32 D_80800328_sufreezy;

s32 _sueggmisc_entrypoint_0(Unk80132ED0 *);
void func_800EB2DC(Unk80132ED0 *, Unk80132ED0 *, s32);

void sufreezy_entrypoint_0(arg0)
    Actor *arg0;
{
    arg0->unk58 = rand_fBounded(6.0f, 10.0f);
}

void sufreezy_entrypoint_1()
{
    sufreezy_entrypoint_0();
}

void sufreezy_entrypoint_2(Actor *arg0) {
    Actor *other;

    other = (Actor *)_subaddielink_entrypoint_4(actor_getAdditionalMem(arg0, 1));
    actor_disableCollision(arg0);
    if (other != NULL) {
        other->unk7A_2 = 0;
        func_80102190(other, 0);
        actor_enableCollision(other);
        event_sendToActor(other, 4, 0);
    }
    _subaddielink_entrypoint_0(actor_getAdditionalMem(arg0, 1));
}

void sufreezy_entrypoint_3(Actor *arg0) {
    _subaddieaudioquick_entrypoint_2(arg0, NULL, &D_80800300_sufreezy);
}

void sufreezy_entrypoint_4(Unk80132ED0 *arg0, s32 arg1) {
    Actor *actor;

    actor = func_80106790(arg0);
    func_800BBCB8(actor->position, actor->position, actor->scale, arg1, &D_80800328_sufreezy);
    _subaddieaudioquick_entrypoint_2(actor, NULL, &D_80800314_sufreezy);
    func_801094E0(actor->position, actor->scale * 1.4f);
}

void sufreezy_entrypoint_5(Unk80132ED0 *arg0, Unk80132ED0 *arg1) {
    actor_disableCollision(func_80106790(arg0));
    if (_sueggmisc_entrypoint_0(arg1)) {
        func_8010114C(arg1, 5, 0);
    }
}

void sufreezy_entrypoint_6(Unk80132ED0 *arg0, s32 arg1) {
    Actor *actor;

    actor = func_80106790(arg0);
    actor->unk58 = rand_fBounded(6.0f, 10.0f);
}

void sufreezy_entrypoint_7(Unk80132ED0 *arg0, s32 arg1) {
    Actor *actor;
    Actor *other;
    s32 sp24;
    s32 pad;

    actor = func_80106790(arg0);
    other = (Actor *)_subaddielink_entrypoint_4(actor_getAdditionalMem(actor, 1));
    actor_disableCollision(actor);
    actor_enableCollision(other);
    func_80102190(other, 0);
    other->unk7A_2 = 0;
    event_sendToActor(other, 4, 0);
    sp24 = _glhittableDll_entrypoint_4(arg0, other->unk0);
    if (_glhittableDll_entrypoint_2(sp24)) {
        func_800EB2DC(other->unk0, arg0, sp24);
    } else {
        func_800EB210(other->unk0, arg0, 2);
    }
    _subaddielink_entrypoint_0(actor_getAdditionalMem(actor, 1));
}
