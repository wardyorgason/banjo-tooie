#include "nc/ba/dive.h"
#include "core2/1EB2840.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"

#define DIVE_VEC(p) (*(f32 **)((u8 *)(p) + 0x18))

void func_801120CC(PlayerState *, f32, f32, f32);
void func_801107F0(PlayerState *, f32 *);
s32 func_80111FD4(PlayerState *, f32 *);
void func_8011309C(PlayerState *, s32);
void func_80110A68(PlayerState *, f32 *, f32 *);
void func_80110790(PlayerState *, f32 *);

s32 ncbadive_entrypoint_0() 
{
    return 0x10;
}

void ncbadive_entrypoint_1(PlayerState *arg0)
{
    ml_vec3f_clear(DIVE_VEC(arg0));
    DIVE_VEC(arg0)[3] = 0.0f;
    func_801120CC(arg0, 4200.0f, 8400.0f, -8400.0f);
}

void ncbadive_entrypoint_2(PlayerState *arg0)
{
    func_801120CC(arg0, 2000.0f, 4000.0f, -4000.0f);
}

void func_80800080_ncbadive(PlayerState* arg0, f32* arg1)
{
    func_80112524(arg0,arg1);
}

void ncbadive_entrypoint_3(PlayerState *arg0)
{
    f32 sp74[3];
    f32 sp68[3];
    f32 sp5C[3];
    f32 sp50[3];
    f32 sp44[3];
    f32 sp38[3];
    s32 pad34;
    f32 sp30;

    func_801107F0(arg0, sp44);
    func_80800080_ncbadive(arg0, sp74);
    ml_getdiff_vec3f(sp5C, sp44, sp74);
    sp30 = ml_map_f(DIVE_VEC(arg0)[3], 0.2f, 0.5f, ml_vec3f_magnitude(sp5C), 300.0f);
    DIVE_VEC(arg0)[3] += time_getDelta();
    ml_getScaledVec3f(sp50, DIVE_VEC(arg0), sp30);
    ml_getdiff_vec3f(sp68, sp74, sp50);
    if (func_80111FD4(arg0, sp68)) {
        func_8011309C(arg0, 0);
    }
    func_80800080_ncbadive(arg0, sp74);
    func_80110A68(arg0, sp38, sp74);
    func_80110790(arg0, sp38);
}

void ncbadive_entrypoint_4(PlayerState *arg0, f32 *arg1)
{
    ml_vec3f_getNormalized(DIVE_VEC(arg0), arg1);
}
