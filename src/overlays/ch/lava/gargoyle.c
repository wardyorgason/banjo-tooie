#include "common.h"

/* prototypes for this unit */
s32 func_800BBCB8(f32[3], f32[3], f32, s32, s32*);
void chlavagargoyle_entrypoint_1(s32, f32*);
extern s32 D_80800ED8_chlavagargoyle;
f32 rand_fBounded(f32, f32);
s32 func_80105010(Actor*);
void func_80800000_chlavagargoyle(Actor*);
s32 rand_iBounded(s32, s32);
void func_800C8CB8(s32, f32[3]);
void func_800C8E84(s32, u32[3]);
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} GargoyleVec3i;
extern GargoyleVec3i D_80800E44_chlavagargoyle;
void func_8080099C_chlavagargoyle(Actor*, f32*);
s32 func_8010C710(Actor*);
s32 func_8010CD88(Actor*, f32, f32);
u32 character_getActiveIndex(void);
s32 func_800F6478(s32);
s32 func_8080064C_chlavagargoyle(Actor*);
s32 func_800B53A4(s32);
void func_800BA544(s32, s32);
s32 func_800BABB8(s32, f32*, f32*, f32, s32*);
void func_800BA22C(s32, s32);
void func_800C4140(u32, f32*, u32);
void _subaddieaudioloop_entrypoint_2(Actor*);
s32 _chlightfader_entrypoint_1(s32, f32, s32);
void func_800FFA88(Unk80132ED0*);
extern s32 D_80800E50_chlavagargoyle;
extern s32 D_80800E98_chlavagargoyle;
extern void _chlavagargoyle_entrypoint_1();
void func_80800B8C_chlavagargoyle(Actor*, f32*, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lava/gargoyle/func_80800000_chlavagargoyle.s")
#else
// NONMATCHING: register numbers only (t6/t7 vs t7/t8) in the flag byte update
void func_80800000_chlavagargoyle(Actor* arg0)
{
    *(u8*)((u8*)arg0 + 0x64) |= 1;
    arg0->unk58 = rand_fBounded(5.0f, 8.0f);
    func_80105010(arg0);
    arg0->unk54 = arg0->rotation[1];
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lava/gargoyle/func_80800054_chlavagargoyle.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lava/gargoyle/func_80800394_chlavagargoyle.s")

s32 func_8080064C_chlavagargoyle(Actor* arg0)
{
    f32 f;

    f = func_8010C710(arg0);
    if (!func_8010CD88(arg0, 45.0f, 75.0f)) {
        return 0;
    }
    if (9000000.0f <= f || f < 90000.0f) {
        return 0;
    }
    return func_800F6478(character_getActiveIndex());
}

extern ActorData D_80800D7C_chlavagargoyle;
ActorData* chlavagargoyle_entrypoint_0()
{
    return &D_80800D7C_chlavagargoyle;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lava/gargoyle/func_808006EC_chlavagargoyle.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lava/gargoyle/func_8080099C_chlavagargoyle.s")
#else
// NONMATCHING: stack slot offsets only; vec3i temp and rand result swapped in frame
void func_8080099C_chlavagargoyle(Actor* arg0, f32* arg1)
{
    GargoyleVec3i sp18;
    s32 sp14;

    sp18 = D_80800E44_chlavagargoyle;
    sp14 = rand_iBounded(0, 10);
    func_800C8CB8(arg0->unk14, arg1);
    sp18.x -= sp14;
    sp18.y -= sp14;
    func_800C8E84(arg0->unk14, (u32*)&sp18);
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lava/gargoyle/func_80800A2C_chlavagargoyle.s")

void func_80800B8C_chlavagargoyle(Actor* arg0, f32* arg1, s32 arg2)
{
    s32 obj;

    obj = func_800B53A4(6);
    func_800BA544(obj, (s32)&_chlavagargoyle_entrypoint_1);
    func_800BABB8(obj, arg1, arg1, arg0->scale, &D_80800E50_chlavagargoyle);
    func_800BA22C(obj, 6);
    func_800BBCB8(arg1, arg1, arg0->scale, 2, &D_80800E98_chlavagargoyle);
    func_800C4140(0x7FFB5C13, arg0->position, 0x4B000FA);
    func_800C4140(0x7FFB5C17, arg0->position, 0x4B000FA);
    _subaddieaudioloop_entrypoint_2(arg0);
    _chlightfader_entrypoint_1(arg0->unk14, 1.5f, 5);
    func_800FFA88(arg0->unk0);
}

void chlavagargoyle_entrypoint_1(s32 arg0, f32* arg1)
{
    func_800BBCB8(arg1, 0, 1.0f, 1, &D_80800ED8_chlavagargoyle);
}

extern ActorData D_80800F20_chlavagargoyle;
ActorData* chlavagargoyle_entrypoint_2()
{
    return &D_80800F20_chlavagargoyle;
}
