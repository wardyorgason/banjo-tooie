#include "common.h"
#include "core1/1E32FE0.h"
#include "core2/1EB2840.h"
#include "core2/1EB5980.h"
#include "core2/1EB5E70.h"
#include "core2/1ECA640.h"
#include "core2/1ECB9F0.h"

typedef struct {
    f32 cur[2];
    f32 target[2];
    f32 rate[2];
    f32 timer;
    s32 idx;
    u8 pad20[4];
    s32 unk24;
    s32 unk28;
} Blink;

typedef struct {
    f32 time;
    u8 index;
    f32 target;
    f32 duration;
} BlinkFrame;

void chblink_entrypoint_0(Blink *this, s32 arg1);

void chblink_entrypoint_0(Blink *this, s32 arg1) {
    this->unk28 = arg1;
    this->timer = rand_fBounded(0.0f, 5.0f);
    this->idx = rand_iBounded(0, 20);
}

s16 chblink_entrypoint_1(s32 arg0) {
    s16 id;
    Blink *b;
    s32 i;

    id = func_8001B668(0, sizeof(Blink));
    b = (Blink *)func_8001B798(id);
    b->unk24 = arg0;
    for (i = 0; i < 2; i++) {
        b->rate[i] = 0.0f;
        b->target[i] = 0.0f;
        b->cur[i] = 0.0f;
    }
    chblink_entrypoint_0(b, 2);
    return id;
}

void func_808000CC_chblink(Blink *this, s32 i, f32 target, f32 duration) {
    this->target[i] = target;
    if (duration != 0.0f) {
        this->rate[i] = (this->target[i] - this->cur[i]) / duration;
    } else {
        this->cur[i] = this->target[i];
    }
}

void func_80800118_chblink(Blink *this, BlinkFrame *frames, s32 loop) {
    f32 dt;
    BlinkFrame *f;

    dt = time_getDelta();
    while (dt > 0.0f) {
        this->timer -= dt;
        if (this->timer > 0.0f) {
            return;
        }
        dt = mlAbsF(this->timer);
        f = &frames[this->idx];
        func_808000CC_chblink(this, f->index, f->target, f->duration);
        f++;
        if (f->index == 2) {
            if (!loop) {
                chblink_entrypoint_0(this, 1);
                return;
            }
            f = frames;
            this->idx = 0;
        } else {
            this->idx++;
        }
        this->timer = f->time;
    }
}

extern BlinkFrame D_80800430_chblink[];

void chblink_entrypoint_2(s16 arg0) {
    Blink *b;
    f32 dt;
    s32 i;

    b = (Blink *)func_8001B798(arg0);
    dt = time_getDelta();
    func_80800118_chblink(b, D_80800430_chblink, 1);
    for (i = 0; i < 2; i++) {
        if (b->target[i] != b->cur[i]) {
            b->cur[i] += b->rate[i] * dt;
            if (((b->rate[i] > 0.0f) && (b->target[i] < b->cur[i])) || ((b->rate[i] < 0.0f) && (b->cur[i] < b->target[i]))) {
                b->cur[i] = b->target[i];
            }
        }
    }
}

void chblink_entrypoint_3(s16 arg0) {
    func_8001B754(arg0);
}

typedef struct {
    s32 unk0[2];
    s32 unk8;
} BlinkTarget;

extern BlinkTarget D_80800580_chblink[];

void chblink_entrypoint_4(s16 arg0) {
    Blink *b;
    s32 i;
    s32 id;

    b = (Blink *)func_8001B798(arg0);
    for (i = 0; i < 2; i++) {
        id = D_80800580_chblink[b->unk24].unk0[i];
        if (id != -1) {
            func_800DF744(id, ml_mapNormal_f(b->cur[0], 1.0f, D_80800580_chblink[b->unk24].unk8));
        }
    }
}
