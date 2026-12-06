#include "ba/hitspline.h"

void func_80095870(PlayerState*, f32*, f32*);
s32 func_8009588C(PlayerState*);
void player_setCoords(PlayerState*, f32[3]);
void player_getCoords(PlayerState *, f32[3]);
void func_8009C21C(PlayerState*);
s32 func_800C6C94(f32*, f32, f32*, s32);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
void ml_vec3f_sum(f32 dst[3], f32 a[3], f32 b[3]);
void ml_vec3f_add(f32[3], f32[3]);
void ml_getScaledVec3f(f32*, f32*, f32);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void ml_getdiff_vec3f(f32*, f32*, f32*);
s32 func_800FAB50(f32*, f32*, f32*, s32, f32);

void bahitspline_entrypoint_0(PlayerState *arg0) {
    s32 pad7C;
    f32 sp78;
    f32 sp74;
    f32 sp68[3];
    f32 sp5C[3];
    f32 sp50[3];
    f32 sp44[3];
    f32 sp38[3];
    s32 sp34;
    f32 sp28[3];

    func_80095870(arg0, &sp78, &sp74);
    player_getCoords(arg0, sp68);
    ml_vec3f_assign_value(sp5C, sp68[0], sp68[1] + sp78, sp68[2]);
    ml_vec3f_copy(sp38, sp5C);
    sp34 = func_8009588C(arg0);
    if (func_800C6C94(sp38, sp74, sp50, sp34)) {
        ml_getScaledVec3f(sp28, sp50, sp74 * 1.01f);
        ml_vec3f_sum(sp44, sp38, sp28);
        if (func_800FAB50(sp44, sp38, sp50, sp34, sp74)) {
            ml_getdiff_vec3f(sp28, sp38, sp5C);
            ml_vec3f_add(sp68, sp28);
            player_setCoords(arg0, sp68);
            func_8009C21C(arg0);
        }
    }
}

void bahitspline_entrypoint_1(s32 arg0) {}

void bahitspline_entrypoint_2(s32 arg0) {}
