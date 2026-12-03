#include "common.h"

typedef struct {
    /* 0x00 */ f32 pos[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
} Marker_subaddiemarker;

typedef struct {
    /* 0x00 */ s16 position[3];
    /* 0x06 */ u16 unk6;
    /* 0x08 */ u16 PropID;
    /* 0x0A */ u16 unkA;
    /* 0x0C */ u32 unkC;
} Marker_subaddiemarker_Prop;

s32 _gccubesearch_entrypoint_9(s32, Prop **, s32);
f32 _gspropmarker_entrypoint_3(s32 *);
void ml_vec3s_to_vec3f(f32 *, s16 *);

extern Prop *B_808001E0_subaddiemarker[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/marker/subaddiemarker_entrypoint_0.s")
#else
// NONMATCHING: register allocation, spill slots/frame size (-40 vs -56) and scheduling only
s32 subaddiemarker_entrypoint_0(void *arg0, s32 arg1, Marker_subaddiemarker *arg2, s32 arg3) {
    Prop **p;
    Prop **end;
    Marker_subaddiemarker *m;
    s32 count;

    count = _gccubesearch_entrypoint_9(arg1, B_808001E0_subaddiemarker, 0x28);
    if (count > 0) {
        p = B_808001E0_subaddiemarker;
        end = p + count;
        m = arg2;
        do {
            m->unk14 = _gspropmarker_entrypoint_3((s32 *)*p);
            m->unk10 = (f32)(((Marker_subaddiemarker_Prop *)*p)->unkC >> 23);
            m->unkC = ((Marker_subaddiemarker_Prop *)*p)->unk6 >> 7;
            ml_vec3s_to_vec3f(m->pos, (*p)->position);
            p++;
            m++;
        } while (p < end);
    }
    return count;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/marker/subaddiemarker_entrypoint_1.s")
#else
// NONMATCHING: register allocation, frame size (-48 vs -56), extra f20 spill and scheduling only
s32 subaddiemarker_entrypoint_1(s32 arg0, s32 arg1, s32 arg2, Marker_subaddiemarker *arg3) {
    Prop **p;
    Prop **end;
    Marker_subaddiemarker *m;
    u32 t;
    f32 f;
    s32 count;
    s32 ret;

    m = arg3;
    count = _gccubesearch_entrypoint_9(arg1, B_808001E0_subaddiemarker, 0x28);
    ret = 0;
    if (count > 0) {
        p = B_808001E0_subaddiemarker;
        end = p + count;
        do {
            if (arg2 == (u32)((Marker_subaddiemarker_Prop *)*p)->unk6 >> 7) {
                m->unk14 = _gspropmarker_entrypoint_3((s32 *)*p);
                t = ((Marker_subaddiemarker_Prop *)*p)->unkC >> 23;
                f = (f32)t;
                if ((s32)t < 0) {
                    f += 4294967296.0f;
                }
                m->unk10 = f;
                m->unkC = (u32)((Marker_subaddiemarker_Prop *)*p)->unk6 >> 7;
                ml_vec3s_to_vec3f(m->pos, (*p)->position);
                m++;
                ret++;
            }
            p++;
        } while (p < end);
    }
    return ret;
}
#endif

