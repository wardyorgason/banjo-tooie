#include "bs/drone/vanish.h"
#include "ba/playerstate.h"
#include "ba/anim.h"
#include "ba/data.h"
#include "ba/statemem.h"
#include "ba/timer.h"
#include "bs/state.h"
#include "core2/1E6B900.h"
#include "core2/1E6F080.h"
#include "core2/1E78BF0.h"
#include "core2/1E8DFA0.h"
#include "core2/1E93440.h"
#include "core2/1EB2840.h"
#include "core2/1ECA640.h"
#include "core2/1ECD170.h"
#include "core2/1ED4E30.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    u8 pad14[4];
    u8 unk18;
} BsDroneVanishMem;

#define VANISH_MEM(s) (*(BsDroneVanishMem **)((u8 *)(s) + 0x188))

extern s32 D_80800560_bsdronevanish[];
extern s32 D_8080056C_bsdronevanish[];
extern s32 D_80800578_bsdronevanish[];

void func_80092EBC(PlayerState *arg0, s32 arg1);
void func_800FC618(s32 arg0, s32 arg1);

void func_80800000_bsdronevanish(PlayerState *self, s32 arg1) {
    switch (arg1) {
    case 1:
        _batimer_set(self, 0, 0.3f);
        break;
    case 2:
        func_800FC618(0x1C, -1);
        func_800FCA90(0x1C);
        _batimer_set(self, 0, 0.4f);
        break;
    case 3:
        func_80093370(self, 0);
        func_800FCAE0(0x1C, 0, 0x7D0);
        _batimer_set(self, 0, 2.0f);
        break;
    }
    VANISH_MEM(self)->unk18 = arg1;
}

void func_808000CC_bsdronevanish(PlayerState *self) {
    f32 sp2C[3];

    player_getCoords_Dupe(self, sp2C);
    func_800BABB8(VANISH_MEM(self)->unk4, sp2C, NULL, 1.0f, D_80800560_bsdronevanish);
    func_800BABB8(VANISH_MEM(self)->unk0, sp2C, NULL, 1.0f, D_80800560_bsdronevanish);
    sp2C[1] += 130.0f;
    func_800BABB8(VANISH_MEM(self)->unk4, sp2C, NULL, 1.0f, D_8080056C_bsdronevanish);
    func_800BABB8(VANISH_MEM(self)->unk0, sp2C, NULL, 1.0f, D_8080056C_bsdronevanish);
}

void func_8080019C_bsdronevanish(s32 arg0, AssetId arg1) {
    func_800BABB8(arg0, NULL, NULL, 1.0f, D_80800578_bsdronevanish);
    func_800BA3FC(arg0, arg1);
}

void func_808001E4_bsdronevanish(PlayerState *self) {
    func_800B5450(VANISH_MEM(self)->unk4);
    func_800B5450(VANISH_MEM(self)->unk0);
}

void func_8080021C_bsdronevanish(PlayerState *self) {
    VANISH_MEM(self)->unk10 = 0.0f;
    VANISH_MEM(self)->unk8 = 0.0f;
    VANISH_MEM(self)->unkC = 1.0f;
    VANISH_MEM(self)->unk0 = func_800B53A4(0x3C);
    func_8080019C_bsdronevanish(VANISH_MEM(self)->unk0, 0x9E5);
    VANISH_MEM(self)->unk4 = func_800B53A4(0x3C);
    func_8080019C_bsdronevanish(VANISH_MEM(self)->unk4, 0x9E2);
}

void func_808002A4_bsdronevanish(PlayerState *self) {
    VANISH_MEM(self)->unk10 -= time_getDelta();
    while (VANISH_MEM(self)->unk10 < 0.0f) {
        func_808000CC_bsdronevanish(self);
        VANISH_MEM(self)->unk8 += 0.02f * VANISH_MEM(self)->unkC;
        VANISH_MEM(self)->unk10 += 0.02f;
    }
}

void bsdronevanish_entrypoint_0(PlayerState *self) {
    f32 duration;
    AssetId anim_id;

    _bastatemem_entrypoint_0(self, 0x1C);
    _badata_entrypoint_3(self, &anim_id, &duration);
    baanim_playForDuration_loopSmooth(self, anim_id, duration);
    func_8009FFD8(self, 1, 1, 3, 7);
    func_800961AC(self, 6);
    func_8080021C_bsdronevanish(self);
    VANISH_MEM(self)->unk18 = 0;
    func_80800000_bsdronevanish(self, 1);
}

void bsdronevanish_entrypoint_1(PlayerState *self) {
    BanjoStateId next_state = 0;
    s32 done;

    switch (VANISH_MEM(self)->unk18) {
    case 1:
        func_808002A4_bsdronevanish(self);
        if (_batimer_decrement(self, 0)) {
            func_80800000_bsdronevanish(self, 2);
        }
        break;
    case 2:
        func_808002A4_bsdronevanish(self);
        done = _batimer_decrement(self, 0);
        func_80092EBC(self, ml_map_f(_batimer_get(self, 0), 0.0f, 0.4f, 0.0f, 255.0f));
        if (done) {
            func_80800000_bsdronevanish(self, 3);
        }
        break;
    case 3:
        if (_batimer_decrement(self, 0)) {
            next_state = _badata_entrypoint_34(self);
        }
        break;
    }
    bs_setState(self, next_state);
}

void bsdronevanish_entrypoint_2(PlayerState *self) {
    func_808001E4_bsdronevanish(self);
    func_800961AC(self, 1);
    func_80092778(self);
    _bastatemem_entrypoint_1(self);
}
