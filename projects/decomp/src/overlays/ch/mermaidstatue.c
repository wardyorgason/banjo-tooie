#include "common.h"
#include "ca/pod.h"
#include "ch/doormake.h"
#include "core2/1E97EF0.h"
#include "core2/1EB3750.h"
#include "core2/1EB5980.h"
#include "core2/1EB5E70.h"
#include "core2/1ED4E30.h"
#include "core2/1EDA900.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EE27C0.h"
#include "su/baddiesect.h"

s32 func_80800150_chmermaidstatue(void);
void func_808001B0_chmermaidstatue(Actor *arg0);
extern s16 D_80800330_chmermaidstatue[][6];

extern ActorData D_80800354_chmermaidstatue;
ActorData* chmermaidstatue_entrypoint_0()
{
    return &D_80800354_chmermaidstatue;
}
extern ActorData D_8080039C_chmermaidstatue;
ActorData* chmermaidstatue_entrypoint_1()
{
    return &D_8080039C_chmermaidstatue;
}
void func_80800018_chmermaidstatue(Actor *arg0) {
    s32 temp;

    temp = _subaddiesect_entrypoint_1(arg0);
    arg0->actorData[6] = temp;
    _subaddiesect_entrypoint_2(arg0, temp, 0);
    flag_setMultipleValue(0x6B1, 0, 3);
    func_80109EEC(arg0, 0x40);
    if (flag_getValue(0x18D)) {
        actor_disableCollision(arg0);
        func_80101FDC(arg0, 2);
    }
}

void func_80800094_chmermaidstatue(s32 arg0) 
{
}
void func_8080009C_chmermaidstatue(Actor *arg0, s32 arg1) {
    func_800DF744(3, arg0->unk74_7 - 0x31);
    func_80101870(arg0, (void *)arg1);
}

s32 func_808000E0_chmermaidstatue(Actor *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x40:
            func_808001B0_chmermaidstatue(arg0);
            break;
        case 0x95:
            func_800BF744(1, func_80800150_chmermaidstatue() + 1);
            break;
        default:
            return 0;
    }
    return 1;
}

s32 func_80800150_chmermaidstatue(void) {
    s32 sp1C;

    if (!flag_getValue(0x6AE)) {
        sp1C = rand_iBounded(0, 3);
        flag_setMultipleValue(0x6AF, sp1C, 2);
        flag_setValueTrue(0x6AE);
        return sp1C;
    }
    return flag_getMultipleValue(0x6AF, 2);
}

void func_808001B0_chmermaidstatue(Actor *arg0) {
    s32 sp24;
    s32 idx;
    s32 sp1C;

    sp24 = arg0->unk74_7 - 0x32;
    sp1C = flag_getMultipleValue(0x6B1, 3);
    if (sp1C == 6) {
        return;
    }
    idx = func_80800150_chmermaidstatue();
    if (sp24 == D_80800330_chmermaidstatue[idx][sp1C]) {
        sp1C++;
        flag_setMultipleValue(0x6B1, sp1C, 3);
        if (sp1C == 6) {
            if (!flag_getValue(0x18D)) {
                func_800FC660(0x10);
                _capod_entrypoint_13(arg0->unk0, NULL, 0x1E, 0x10);
                event_sendToActorsOfType(0x3C1, 7, 0);
                flag_setValueTrue(0x18D);
            }
        } else {
            func_800FC660(0xE);
        }
    } else {
        flag_setMultipleValue(0x6B1, 0, 3);
        func_800FC660(0xF);
    }
}

void func_808002C8_chmermaidstatue(Actor *arg0) {
    if (_chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, 400.0f, 1, 0x18D)) {
        _chdoormake_entrypoint_8(arg0, 0xD);
        _chdoormake_entrypoint_5(arg0, 2.0f);
        _chdoormake_entrypoint_6(arg0, 3.0f);
    }
}
