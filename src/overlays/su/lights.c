#include "common.h"
#include "vector.h"

typedef struct {
    u8 type;
    u8 id;
    u8 pad2[2];
    s32 start[3];
    s32 delta[3];
    f32 fstart[3];
    f32 fdelta[3];
    f32 time;
    f32 duration;
} SuLight;

typedef struct {
    void (*update)(SuLight *);
    void (*finish)(SuLight *);
} SuLightFuncs;

extern Vector *D_80127EF0;
extern SuLightFuncs D_80800A00_sulights[];

f32 time_getDelta(void);
f32 rand_f(void);
void func_800C883C(s32, f32 *);
void func_800C8900(s32, s32 *);
void func_800C8D4C(s32, f32 *);
void func_800C8E84(s32, s32 *);
void ml_vec3i_copy(s32 dst[3], s32 src[3]);
void sulights_entrypoint_0(s32 id, s32 *arg1, s32 *arg2, f32 arg3);
void sulights_entrypoint_2(s32 id, f32 *arg1, f32 *arg2, f32 arg3);

SuLight *func_80800000_sulights(s32 type, s32 id) {
    SuLight *it;
    SuLight *end;

    if (D_80127EF0 == NULL) {
        D_80127EF0 = vector_new(0x3C, 1);
    }
    end = vector_end(D_80127EF0);
    for (it = vector_begin(D_80127EF0); it < end && it->type != 0; it++) {
    }
    if (it == end) {
        it = vector_push_back(&D_80127EF0);
    }
    it->type = type;
    it->id = id;
    it->time = 0.0f;
    return it;
}

void func_808000D0_sulights(SuLight *arg0) {
    arg0->type = 0;
}

void func_808000D8_sulights(SuLight *arg0) {
    s32 sp28[4];
    s32 i;
    f32 t;

    t = arg0->time / arg0->duration;
    for (i = 0; i < 3; i++) {
        sp28[i] = arg0->start[i] + arg0->delta[i] * t;
    }
    func_800C8E84(arg0->id, sp28);
}

void func_80800194_sulights(SuLight *arg0) {
    s32 i;
    f32 sp24[2];
    f32 t;

    t = arg0->time / arg0->duration;
    for (i = 0; i < 2; i++) {
        sp24[i] = arg0->fstart[i] + arg0->fdelta[i] * t;
    }
    func_800C8D4C(arg0->id, sp24);
}

void func_8080021C_sulights(SuLight *arg0) {
    s32 i;
    s32 sp40[3];
    f32 sign;

    sign = (rand_f() > 0.5f) ? 1.0f : -1.0f;
    func_800C8900(arg0->id, sp40);
    for (i = 0; i < 3; i++) {
        sp40[i] += sign * (arg0->duration * arg0->delta[i] * arg0->time);
        if (arg0->delta[i] + arg0->start[i] < sp40[i]) {
            sp40[i] = arg0->delta[i] + arg0->start[i];
        }
        if (sp40[i] < arg0->start[i] - arg0->delta[i]) {
            sp40[i] = arg0->start[i] - arg0->delta[i];
        }
    }
    func_800C8E84(arg0->id, sp40);
    arg0->time = 0.0f;
}

void func_80800340_sulights(SuLight *arg0) {
    s32 i;

    arg0->time = 0.0f;
    for (i = 0; i < 3; i++) {
        arg0->start[i] += arg0->delta[i];
        arg0->delta[i] *= -1;
    }
}

void func_8080038C_sulights(SuLight *arg0) {
    s32 i;

    arg0->time = 0.0f;
    for (i = 0; i < 2; i++) {
        arg0->fstart[i] += arg0->fdelta[i];
        arg0->fdelta[i] *= -1.0f;
    }
}

void sulights_entrypoint_0(s32 id, s32 *arg1, s32 *arg2, f32 arg3) {
    s32 i;
    SuLight *l;

    l = func_80800000_sulights(1, id);
    l->duration = (arg3 < 0.001f) ? 0.001f : arg3;
    ml_vec3i_copy(l->start, arg1);
    for (i = 0; i < 3; i++) {
        l->delta[i] = arg2[i] - arg1[i];
    }
    func_800C8E84(id, arg1);
}

void sulights_entrypoint_1(s32 id, s32 *arg1, f32 arg2) {
    s32 sp1C[3];

    func_800C8900(id, sp1C);
    sulights_entrypoint_0(id, sp1C, arg1, arg2);
}

void sulights_entrypoint_2(s32 id, f32 *arg1, f32 *arg2, f32 arg3) {
    SuLight *l;
    s32 i;

    l = func_80800000_sulights(2, id);
    l->duration = (arg3 < 0.001f) ? 0.001f : arg3;
    for (i = 0; i < 2; i++) {
        l->fstart[i] = arg1[i];
        l->fdelta[i] = arg2[i] - arg1[i];
    }
    func_800C8D4C(id, arg1);
}

void sulights_entrypoint_3(s32 id, f32 *arg1, f32 arg2) {
    f32 sp18[2];

    func_800C883C(id, sp18);
    sulights_entrypoint_2(id, sp18, arg1, arg2);
}

void sulights_entrypoint_4(s32 id, s32 *arg1, s32 *arg2, f32 arg3) {
    SuLight *l;

    l = func_80800000_sulights(3, id);
    l->duration = 4.0f / ((arg3 < 0.001f) ? 0.001f : arg3);
    l->start[0] = arg1[0];
    l->start[1] = arg1[1];
    l->start[2] = arg1[2];
    l->delta[0] = arg2[0];
    l->delta[1] = arg2[1];
    l->delta[2] = arg2[2];
    func_800C8E84(id, arg1);
}

void sulights_entrypoint_5(s32 id, s32 *arg1, s32 *arg2, f32 arg3) {
    SuLight *l;
    s32 i;

    l = func_80800000_sulights(4, id);
    l->duration = (arg3 < 0.001f) ? 0.001f : arg3 * 0.5f;
    l->start[0] = arg1[0];
    l->start[1] = arg1[1];
    l->start[2] = arg1[2];
    for (i = 0; i < 3; i++) {
        l->delta[i] = arg2[i] - arg1[i];
    }
    func_800C8E84(id, arg1);
}

void sulights_entrypoint_6(s32 id, f32 *arg1, f32 *arg2, f32 arg3) {
    SuLight *l;
    s32 i;

    l = func_80800000_sulights(5, id);
    l->duration = (arg3 < 0.001f) ? 0.001f : arg3 * 0.5f;
    for (i = 0; i < 2; i++) {
        l->fstart[i] = arg1[i];
        l->fdelta[i] = arg2[i] - arg1[i];
    }
    func_800C8D4C(id, arg1);
}

void sulights_entrypoint_7(s32 id) {
    SuLight *end;
    SuLight *it;

    if (D_80127EF0 != NULL) {
        end = vector_end(D_80127EF0);
        for (it = vector_begin(D_80127EF0); it < end; it++) {
            if (it->type != 0 && id == it->id) {
                func_808000D0_sulights(it);
            }
        }
    }
}

void sulights_entrypoint_8(void) {
    if (D_80127EF0 != NULL) {
        vector_free(D_80127EF0);
        D_80127EF0 = NULL;
    }
}

void sulights_entrypoint_9(void) {
    f32 dt;
    SuLight *end;
    SuLight *it;

    dt = time_getDelta();
    end = vector_end(D_80127EF0);
    for (it = vector_begin(D_80127EF0); it < end; it++) {
        if (it->type != 0) {
            it->time += dt;
            if (it->duration < it->time) {
                it->time = it->duration;
            }
            D_80800A00_sulights[it->type - 1].update(it);
            if (it->duration <= it->time) {
                if (D_80800A00_sulights[it->type - 1].finish != NULL) {
                    D_80800A00_sulights[it->type - 1].finish(it);
                }
            }
        }
    }
}
