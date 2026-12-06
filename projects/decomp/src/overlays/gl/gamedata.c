#include "common.h"

typedef struct {
    s32 (*unk0)(void);
    void (*unk4)(u8 *, s32);
    void (*unk8)(u8 *, s32);
} GlGameDataSection;

extern GlGameDataSection D_808004F0_glgamedata[7];
extern GlGameDataSection D_80800544_glgamedata[];

void _glcrc_entrypoint_0(u8 *, s32);
void func_80800098_glgamedata(u8 *, s32 *, u8);
s32 func_808001E4_glgamedata(u8 *);
u8 func_808001F0_glgamedata(u8 *, s32 *);
s32 func_808002CC_glgamedata(u32 *);
s32 glgamedata_entrypoint_3(u8 *, u8, s32 *, s32 *);
void glgamedata_entrypoint_6(u8 *);

s32 func_80800000_glgamedata() 
{
    return 0x2;
}

void func_80800008_glgamedata(u8 *arg0)
{
    *arg0 = 0x1E;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/gamedata/glgamedata_entrypoint_0.s")
#else
// NONMATCHING: pointer in s0 and total in s1 (original: pointer s1, total s0); same instructions otherwise
void glgamedata_entrypoint_0(void)
{
    s32 total;
    GlGameDataSection *p;

    p = D_808004F0_glgamedata;
    total = 4;
    do {
        total += (p->unk0 != NULL) ? p->unk0() : 0;
        total += 2;
        p++;
    } while (p != D_80800544_glgamedata);
}
#endif

s32 func_80800084_glgamedata(u32 *arg0)
{
    *arg0 = 0x4B484A43;
    return 4;
}

void func_80800098_glgamedata(u8 *arg0, s32 *arg1, u8 arg2)
{
    s32 len;
    u8 *p;

    len = (D_808004F0_glgamedata[arg2].unk0 != NULL) ? D_808004F0_glgamedata[arg2].unk0() : 0;
    p = arg0 + *arg1;
    p[0] = arg2;
    p[1] = len;
    p += 2;
    if (D_808004F0_glgamedata[arg2].unk8 != NULL) {
        D_808004F0_glgamedata[arg2].unk8(p, len);
    }
    *arg1 = *arg1 + len + 2;
}

void glgamedata_entrypoint_1(u8 *arg0)
{
    s32 i;
    s32 offset = 0;

    glgamedata_entrypoint_6(arg0);
    offset = func_80800084_glgamedata((u32 *)arg0);
    for (i = 1; i < 7; i++) {
        func_80800098_glgamedata(arg0, &offset, i);
    }
    func_80800098_glgamedata(arg0, &offset, 0);
    _glcrc_entrypoint_0(arg0, 0x1C0);
}

s32 func_808001E4_glgamedata(u8 *arg0)
{
    return 4;
}

u8 func_808001F0_glgamedata(u8 *arg0, s32 *arg1)
{
    s32 len;
    void (*fn)(u8 *, s32);
    u8 type;
    u8 *p;

    p = arg0 + *arg1;
    type = p[0];
    len = p[1];
    p += 2;
    fn = D_808004F0_glgamedata[type].unk4;
    if (fn != NULL) {
        fn(p, len);
    }
    *arg1 = *arg1 + len + 2;
    return type;
}

void glgamedata_entrypoint_2(u8 *arg0)
{
    s32 offset;

    offset = func_808001E4_glgamedata(arg0);
    while (func_808001F0_glgamedata(arg0, &offset)) {
    }
}

s32 func_808002CC_glgamedata(u32 *arg0)
{
    return (*arg0 == 0x4B484A43) ? 4 : 0;
}

s32 glgamedata_entrypoint_3(u8 *arg0, u8 arg1, s32 *arg2, s32 *arg3)
{
    u8 *p;
    u8 type;

    *arg2 = func_808002CC_glgamedata((u32 *)arg0);
    if (*arg2 == 0) {
        return 0;
    }
    do {
        p = arg0 + *arg2;
        type = *p++;
        *arg3 = *p;
        *arg2 += 2;
        if (type == arg1) {
            return 1;
        }
        *arg2 += *arg3;
    } while (type != 0);
    return 0;
}

s32 glgamedata_entrypoint_4(u8 *arg0)
{
    s32 offset;
    s32 len;

    if (glgamedata_entrypoint_3(arg0, 1, &offset, &len)) {
        return arg0[offset] == 0x1E;
    }
    return 0;
}

s32 glgamedata_entrypoint_5(u8 *arg0)
{
    s32 offset;
    u8 *p;
    u8 type;
    s32 n;
    s32 (*fn)(void);

    offset = func_808002CC_glgamedata((u32 *)arg0);
    if (offset == 0) {
        return 2;
    }
    do {
        p = arg0 + offset;
        type = *p++;
        if (type >= 7) {
            return 2;
        }
        fn = D_808004F0_glgamedata[type].unk0;
        n = (fn != NULL) ? fn() : 0;
        if (n != *p) {
            return 1;
        }
        offset += *p + 2;
    } while (type != 0);
    return 0;
}

void glgamedata_entrypoint_6(u8 *arg0)
{
    s32 i;

    for (i = 0; i < 0x1C0; i++) {
        arg0[i] = 0;
    }
}
