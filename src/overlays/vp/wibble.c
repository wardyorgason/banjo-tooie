#include "common.h"

/* --- prototypes and data used by this overlay --- */
typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ s16 unkE;
} VpWibbleEntry;

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28;
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ u8 unk30;
    /* 0x31 */ u8 unk31;
    /* 0x32 */ u8 unk32;
    /* 0x33 */ u8 unk33;
    /* 0x34 */ s32 unk34;
    /* 0x38 */ s16 unk38[1];
} VpWibble;

typedef struct {
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ s32 unk14;
} VpWibbleArg;

typedef struct {
    /* 0x00 */ u8 pad0[0x1C];
    /* 0x1C */ s32 unk1C;
} VpWibbleArg2;

extern VpWibbleEntry D_80800700_vpwibble[];
extern VpWibbleEntry D_80800710_vpwibble[];
extern s16 D_8080070E_vpwibble;
extern s16 D_8080071E_vpwibble;

extern void *heap_alloc(s32);
extern f32 time_getDelta(void);
extern void ml_vec3s_to_vec3f(f32 *, s16 *);
extern f32 ml_vec3f_magnitude(f32 *);
extern f32 ml_cos2f(f32);
extern f32 func_800136D0(f32);
extern f32 func_800137D4(f32);
extern void func_808000B0_vpwibble(VpWibble *, s32);

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/vp/wibble/func_80800000_vpwibble.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/vp/wibble/func_808000B0_vpwibble.s")

VpWibble *vpwibble_entrypoint_0(VpWibbleArg *arg0, u8 *arg1) {
    VpWibble *v;
    u8 *base;
    u8 *end;
    u8 *p;

    v = heap_alloc(arg0->unk14 * 2 + 0x38);
    base = arg1 + 0x14;
    end = arg1 + arg0->unk14 * 4 + 0x14;
    v->unk34 = 0;
    p = base;
    if (p < end) {
        do {
            if (*(u16 *)(p + 2) != 0) {
                v->unk38[v->unk34] = (p - base) >> 2;
                v->unk34++;
            }
            p += 4;
        } while (p < end);
    }
    ml_vec3s_to_vec3f(&v->unk0, (s16 *)(arg1 + 8));
    ml_vec3s_to_vec3f(&v->unkC, (s16 *)(arg1 + 0xE));
    func_808000B0_vpwibble(v, *(s32 *)arg1);
    return v;
}

void vpwibble_entrypoint_1(void* arg0) 
{
    heap_free(arg0);
}
void vpwibble_entrypoint_2(VpWibble *arg0, VpWibbleArg2 *arg1) {
    f32 d;
    s32 i;
    u8 *p;
    s16 *q;

    d = time_getDelta();
    arg0->unk24 = arg0->unk24 + d * arg0->unk2C;
    p = (u8 *)arg1 + arg1->unk1C;
    q = arg0->unk38;
    for (i = 0; i < arg0->unk34; i++) {
        p[q[i] * 0x14 + 3] = 1;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/vp/wibble/func_808003F0_vpwibble.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/vp/wibble/vpwibble_entrypoint_3.s")
