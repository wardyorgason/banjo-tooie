#include "common.h"
#include "core2/1EB5980.h"
#include "core2/1EC8070.h"
#include "core2/1ECE0B0.h"
#include "gc/cubesearch.h"
#include "gs/propctrl.h"

extern Prop *B_80800300_sudeathmatch[];
extern u8 B_808003A0_sudeathmatch[];
extern s32 B_808003C8_sudeathmatch;
s32 _gspropctrl_entrypoint_12(Prop *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/deathmatch/sudeathmatch_entrypoint_0.s")
#else
// NONMATCHING: register allocation, frame size (-256 vs -272), stack slots, scheduling, .rodata vs R_ label
s32 sudeathmatch_entrypoint_0(s32 arg0, f32 *arg1, f32 *arg2) {
    f32 chars[8][3];
    f32 pos[3];
    f32 offset[3];
    f32 range;
    f32 fn;
    f32 r;
    s32 s4;
    s32 s3;
    s32 s1;
    s32 count;
    s32 i;
    s32 idx;
    s32 n;
    s32 m;
    s32 s5;
    s32 fp;
    Prop *prop;

    s1 = 0;
    s3 = 0;
    for (i = 0; i < character_getMaxCharacters(); i++) {
        if (i != arg0 && func_800F6438(i)) {
            character_getCoords(i, chars[s3]);
            s3++;
        }
    }
    count = _gccubesearch_entrypoint_9(0x2B7, B_80800300_sudeathmatch, 0x28);
    if (count == 0) {
        return 0;
    }
    idx = B_808003C8_sudeathmatch;
    for (i = 0; i < count; i++) {
        B_808003A0_sudeathmatch[i] = i;
    }
    s4 = count - 1;
    B_808003A0_sudeathmatch[idx] = B_808003A0_sudeathmatch[s4];
    range = 160000.0f;
    while (s4 > 0) {
        r = rand_f() * ((f32)s4 - 0.5f);
        s5 = (s32)r;
        fp = B_808003A0_sudeathmatch[s5];
        prop = B_80800300_sudeathmatch[fp];
        _gspropctrl_entrypoint_11(prop, pos);
        s1 = 0;
        while (s1 < s3) {
            if (func_800EFC7C(pos, chars[s1]) < range) {
                if (s4 < 2) {
                    s1 = s3;
                } else {
                    B_808003A0_sudeathmatch[s5] = B_808003A0_sudeathmatch[s4 - 1];
                    s4--;
                }
                break;
            }
            s1++;
        }
        if (s1 == s3) {
            n = _gspropctrl_entrypoint_8(prop);
            m = _gspropctrl_entrypoint_12(prop);
            fn = (f32)n;
            offset[1] = 0.0f;
            offset[0] = rand_fBounded(-1.0f, 1.0f) * fn;
            offset[2] = rand_fBounded(-1.0f, 1.0f) * fn;
            ml_vec3f_sum(arg1, pos, offset);
            arg2[2] = 0.0f;
            arg2[0] = 0.0f;
            arg2[1] = (f32)m;
            B_808003C8_sudeathmatch = fp;
            return 1;
        }
    }
    return 0;
}
#endif
