#include "core2/1EC3810.h"

extern s16 D_80132DC0;
extern u16 D_80132DC2;

extern s32 D_80127EF0;
extern s32 D_80127EF8;
extern s16 D_80132DCA;
extern s16 D_80132DC8;
extern s16 D_80132DCC;
extern u16 D_80132DCE;
extern s32 D_80127EF4;

void func_800E44FC(GraphicsBuffers*);
void func_800BE9B0(void);
void func_800BFD6C(GraphicsBuffers*, s32);
void func_800D2A44(GraphicsBuffers*);
void func_800BC8F8(GraphicsBuffers*);
void func_800BE9E4(GraphicsBuffers*);
void func_800BD594(GraphicsBuffers*);
void func_800EB51C(s32, GraphicsBuffers*);
void func_800F5008(GraphicsBuffers*);
void func_800B525C(GraphicsBuffers*);
s32 func_800BF3E4(void);
void func_800BEA24(GraphicsBuffers*);
void func_800B7BB0(void);
void func_800F50D0(GraphicsBuffers*);
void func_800B52EC(GraphicsBuffers*);
void func_800BC948(GraphicsBuffers*);
void _sufade_entrypoint_1(GraphicsBuffers*);
void func_800A8EF0(GraphicsBuffers*, s32);
void func_800F51CC(void);
void _cothemedll_entrypoint_0(void);
void func_800DBB5C(void);
void func_800BF8BC(s32);
void func_800C0064(s32);
void _gsworldDll_entrypoint_2(s16*, s32, s32, s32);
void func_800EA3A0(void);
void func_80103328(Actor*);
s32 func_800AAEF4(f32*, f32, s32, s32);
void func_800D8B80(s16, s32, f32*, f32*, f32, s32, s32, s32, f32*);
s32 func_800D89C8(s16, s32, f32*, f32*, f32, f32*, s32, f32*, f32*);

typedef struct {
    s32 unk0;
    s32 unk4;
    f32 vec[3];
} Unk80132DD0;

extern Unk80132DD0 D_80132DD0[];

typedef struct {
    f32 vec[3];
    s32 pad0;
    s32 pad1;
} Unk80132DD8;

extern Unk80132DD8 D_80132DD8[];

void func_800E9F20(s32 arg0, s32 arg1)
{
    GraphicsBuffers *buf;

    buf = graphics_getGraphicsBuffer();
    if (D_80132DCC == 0) {
        func_800E44FC(buf);
        return;
    }
    func_800BE9B0();
    func_800BFD6C(buf, arg0);
    func_800E44FC(buf);
    func_800D2A44(buf);
    func_800BC8F8(buf);
    func_800BE9E4(buf);
    func_800BD594(buf);
    func_800EB51C(1, buf);
    func_800EB51C(5, buf);
    func_800F5008(buf);
    func_800EB51C(0, buf);
    func_800B525C(buf);
    if (func_800BF3E4()) {
        func_800BEA24(buf);
    }
    func_800B7BB0();
    func_800F50D0(buf);
    func_800EB51C(2, buf);
    func_800B52EC(buf);
    func_800BC948(buf);
    func_800EB51C(6, buf);
    if (D_80127EF4 != NULL) {
        _sufade_entrypoint_1(buf);
    }
    func_800A8EF0(buf, arg0);
    func_800F51CC();
}

// Get World Section
MapId map_getCurrent(void) 
{
	return D_80132DC2;
}

s8 _gcsectionDll_entrypoint_3(s32, s32);
extern void* D_80132DC4;

s32 func_800EA068(s32 arg0) {
    _gcsectionDll_entrypoint_3(D_80132DC4, arg0);
}

s32 func_800EA090(void) {
    return D_80132DC8;
}

s32 func_800EA09C(void) {
    return D_80132DC0;
}

void func_800EA0A8()
{
    _gsworldDll_entrypoint_1(&D_80132DC0);
}

void func_800EA0CC(s32 arg0, s32 arg1, s32 arg2)
{
    _cothemedll_entrypoint_0();
    func_800DBB5C();
    func_800BF8BC(arg0);
    func_800C0064(arg0);
    _gsworldDll_entrypoint_2(&D_80132DC0, arg0, arg1, arg2);
}

void func_800EA124()
{
    _gsworldDll_entrypoint_4(&D_80132DC0);
}

s32 _gsworldDll_entrypoint_3(s16*, s32);

void func_800EA148(s32 arg0) {
    _gsworldDll_entrypoint_3(&D_80132DC0, arg0);
}

s32 func_800EA170(void)
{
    func_800C718C();
    func_800D8744();
    func_800FA2C0();
    if (func_800A8184() != 4)
    {
        func_800B7E38();
    }
    if (D_80132DCA == 0)
    {
        return 1;
    }
    else
    {
        func_800FFBE4();
        func_800EE718();
        if (D_80127EF8 != 0)
        {
            _idworld_entrypoint_5();
        }
        func_800E97C0();
        func_8010D7EC();
        func_800EE748();
        func_800F84FC();
        func_800BF710();
        func_800B592C();
        func_8008B850();
        func_800E1804();
        func_800A8E9C();
        func_800CF264();
        func_800CE628();
        func_800D2574();
        if (func_800EA09C() == 2)
        {
            func_800A1450();
            func_800DAE9C();
        }
        func_800C57F0();
        if (D_80127EF0 != 0)
        {
            _sulights_entrypoint_9();
        }
        func_800BFCC4(1);
        func_8001B50C();
        func_800D6E54(1);
        func_800ABA9C();
        func_800BFF70();
        func_800B50F0();
        func_800DBC68();
        func_800E8A68();
        func_800D5270();
        func_800C0438();
        func_800FFD10(1);
        func_800C7494();
        func_80100534();
        func_80100C74();
        func_800FFBEC();
        func_800BF7E0();
        func_800C8A08();
        func_800D154C();
    }
    return 1;
}

void func_800EA334(s32 arg0) {
    D_80132DCA = arg0;
}

s32 func_800EA340(void) {
    return D_80132DCA;
}

void func_800EA34C(s32 arg0) {
    D_80132DCC = arg0;
}

s32 func_800EA358(void) {
    return D_80132DCC;
}

u16 func_800EA364(void) {
    return D_80132DCE;
}

void func_800EA370()
{
    func_800EA3A0();
}

void func_800EA390(void) {
}

void func_800EA398(void) {
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC3810/func_800EA3A0.s")
#else
// NONMATCHING: order of the three lui/addiu base setups (scheduling) only
extern u8 D_80132E78[];

void func_800EA3A0(void)
{
    Unk80132DD0* q;
    f32* v;

    q = D_80132DD0;
    v = D_80132DD8[0].vec;
    do {
        ml_vec3f_clear(v);
        v += 5;
        q++;
        q->unk0 = 0;
        q->unk4 = 0;
    } while (v != (f32*)D_80132E78);
}
#endif

void func_800EA400(s32 arg0, s32 arg1, f32 *arg2, s32 arg3)
{
    ml_vec3f_copy(D_80132DD0[arg0].vec, arg2);
    D_80132DD0[arg0 + 1].unk0 = arg1;
    D_80132DD0[arg0 + 1].unk4 = arg3;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC3810/func_800EA45C.s")
#else
// NONMATCHING: frame 8 bytes small, coords slot and a0/s0 register differ
void func_800EA45C(void)
{
    s32 i;
    Actor *actor;
    s32 unk;
    f32 coords[3];

    for (i = 0; i < 8; i++) {
        actor = (Actor *)D_80132DD0[i + 1].unk0;
        if (actor != NULL) {
            actor = func_80106790((Unk80132ED0 *)actor);
            character_getCoords(i, coords);
            unk = func_80103C94(actor);
            func_800D8B80(actor->pad80, i, actor->position, actor->rotation,
                          actor->scale, 0, D_80132DD0[i + 1].unk4,
                          unk, D_80132DD0[i].vec);
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC3810/func_800EA51C.s")
#else
// NONMATCHING: coords stack slot 4 bytes off, a0 vs s0 register differ
void func_800EA51C(void)
{
    f32 coords[3];
    s32 i;
    Actor *actor;
    s32 unk;

    for (i = 0; i < 8; i++) {
        actor = (Actor *)D_80132DD0[i + 1].unk0;
        if (actor != NULL) {
            actor = func_80106790((Unk80132ED0 *)actor);
            character_getCoords(i, coords);
            unk = func_80103C94(actor);
            if (func_800D89C8(actor->pad80, i, actor->position,
                              actor->rotation, actor->scale, NULL, unk,
                              coords, coords)) {
                coords[1] -= 10.0f;
                func_800F8418(i, coords);
            }
            D_80132DD0[i + 1].unk0 = 0;
        }
    }
}
#endif

void func_800EA600(s32 arg0, s32 arg1) {
    D_80132DD0[0].unk0 = arg0;
    D_80132DD0[0].unk4 = arg1;
}

void func_800EA614(void) {
    D_80132DD0[0].unk0 = 0;
    D_80132DD0[0].unk4 = 0;
}

typedef struct {
    u32 pad : 27;
    u32 b4 : 1;
    u32 b3 : 1;
    u32 pad2 : 1;
    u32 b1 : 1;
    u32 b0 : 1;
} PropEntFlags;

typedef struct {
    /* 0x0 */ Unk80132ED0 *unk0;
    /* 0x4 */ s16 unk4;
    /* 0x6 */ s16 unk6;
    /* 0x8 */ s16 unk8;
    /* 0xA */ u8 unkA;
    /* 0xB */ u8 unkB;
} PropEnt;

typedef s32 (*PropHitFn)(Unk80132ED0 *, f32 *, f32, f32 *, s32);

typedef struct {
    void *unk0;
    void *unk4;
    PropHitFn unk8;
} PropHitTable;

typedef PropHitTable *(*PropHitGetter)(void);

extern PropEnt *func_800E9E88(void *);
extern PropEnt *func_800E9EB4(void *);
extern void *_gsproplookup_entrypoint_0(PropEnt *);
extern void *func_800BFC54(void *);
extern void *func_800B2720(void *);
extern s32 func_800AD1AC(void *, void *, f32 *, f32 *, f32, f32 *, f32, f32 *, s32);
extern s32 func_80103AA0(Unk80132ED0 *);
extern s32 func_80103CDC(Actor *, s32);
extern void func_80103508(Actor *);

typedef s32 (*PropHitFn2)(Unk80132ED0 *, f32 *, f32 *, f32 *, s32);
typedef struct {
    PropHitFn2 unk0;
} PropHitTable2;
typedef PropHitTable2 *(*PropHitGetter2)(void);

extern s32 func_800CB854(s32 *);
extern void *func_800BFC34(void *);
extern void func_800BFC74(void *);
extern f32 func_800B2354(s32);
extern s32 func_800AB868(void *, void *, f32 *, f32 *, f32, f32 *, f32 *, f32 *, s32);
extern s32 func_800EB350(Actor *, s32, s32);
extern s32 func_801039E4(Unk80132ED0 *);
extern void func_800EA400(s32, s32, f32 *, s32);
extern s32 D_80132DD4;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC3810/func_800EA628.s")
#else
// NONMATCHING: frame 0xB8 vs 0xC0 (locals spread differently), register choice for temps, .rodata vs D_80125E50 for 0.01f
s32 func_800EA628(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, s32 arg4) {
    PropEnt *e;
    PropEnt *end;
    Actor *actor;
    Unk80132ED0 *s3;
    PropHitTable2 *tbl;
    void *s1;
    void *s2;
    void *s0;
    f32 sp98[3];
    f32 sp8C[3];
    f32 scale;
    s32 sp74;
    s32 ret;
    s32 r;
    void (*cb)(Unk80132ED0 *, s32);
    extern void func_800D62E4();

    ret = 0;
    e = func_800E9E88(arg0);
    end = func_800E9EB4(arg0);
    for (; e < end; e++) {
        if (!((PropEntFlags *)((u8 *)e + 8))->b4) {
            continue;
        }
        if (!((PropEntFlags *)((u8 *)e + 8))->b0) {
            if (((PropEntFlags *)((u8 *)e + 8))->b1) {
                s1 = _gsproplookup_entrypoint_0(e);
                s2 = func_800BFC54(s1);
                if (s2 == NULL) {
                    if (func_800CB854(NULL) != 1) {
                        continue;
                    }
                    s2 = (void *)func_800BFC34(s1);
                    if (s2 == NULL) {
                        continue;
                    }
                }
                s0 = func_800B2720(s2);
                if (s0 != NULL) {
                    e->unkB |= 8;
                    sp98[0] = e->unk4;
                    sp98[1] = e->unk6;
                    sp8C[0] = 0.0f;
                    sp98[2] = e->unk8;
                    sp8C[1] = *((u8 *)e + 2) * 2.0f;
                    sp8C[2] = *((u8 *)e + 3) * 2.0f;
                    scale = e->unkA * 0.01f;
                    if (func_800AAEF4(sp98, func_800B2354(func_800B2840(s2)) * scale, (s32)arg1, (s32)arg2) != 0) {
                        r = func_800AB868(s0, (void *)func_800B2840(s2), sp98, sp8C, scale, arg1, arg2, arg3, arg4);
                        if (r != 0) {
                            ret = r;
                        }
                    }
                }
                if (s2 != NULL) {
                    func_800BFC74(s1);
                }
            }
        } else if (((PropEntFlags *)((u8 *)e + 8))->b3) {
            s3 = e->unk0;
            if (s3->unk18_16) {
                if (s3->unkC != 0) {
                    tbl = ((PropHitGetter2)s3->unkC)();
                    if (tbl->unk0 != NULL) {
                        r = tbl->unk0(s3, arg1, arg2, arg3, arg4);
                        if (r != 0) {
                            ret = r;
                        }
                        continue;
                    }
                }
                actor = func_80106790(s3);
                if (!actor->unk64_17) {
                    if (func_800EB350(actor, (s32)arg1, (s32)arg2) == 0) {
                        if (func_800CB854(NULL) == 1) {
                            func_80103508(actor);
                        }
                        s2 = (void *)func_80103AA0(s3);
                        if (s2 != NULL) {
                            s0 = func_800B2720(s2);
                            if (s0 != NULL) {
                                s0 = (void *)func_800AB868(s0, (void *)func_80103CDC(actor, (s32)s2), actor->position, actor->rotation, actor->scale, arg1, arg2, arg3, arg4);
                                if (s0 != NULL) {
                                    cb = (void (*)(Unk80132ED0 *, s32))D_80132DD0[0].unk0;
                                    if (cb != NULL) {
                                        cb(s3, D_80132DD4);
                                    }
                                }
                                if (s0 != NULL) {
                                    if (func_800CB854(&sp74) == 1) {
                                        func_801039E4(s3);
                                        if (*(u16 *)((u8 *)actor + 0x80) != 0) {
                                            func_800EA400(sp74, (s32)s3, arg2, (s32)s0);
                                        }
                                    }
                                }
                                if (s0 != NULL) {
                                    ret = (s32)s0;
                                }
                            }
                            if (s2 != NULL) {
                                func_800D62E4(s3->unk14);
                            }
                        }
                    }
                }
            }
        }
    }
    return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC3810/func_800EAA2C.s")
#else
// NONMATCHING: s7/s8 swapped (ret vs arg4), local float arrays 8 bytes lower and end-pointer spill slot 8 higher, scheduling, .rodata vs D_80125E54; arg5/arg6 volatile only to stop them being promoted to registers
typedef s32 (*PropHitFn3)(Unk80132ED0 *, f32 *, f32 *, f32, s32, s32, s32);
typedef struct {
    void *unk0;
    PropHitFn3 unk4;
} PropHitTable3;
typedef PropHitTable3 *(*PropHitGetter3)(void);

extern s32 func_800AC848(void *, void *, f32 *, f32 *, f32, f32 *, f32 *, f32, s32, s32, s32);

s32 func_800EAA2C(void *arg0, f32 *arg1, f32 *arg2, f32 arg3, s32 arg4, volatile s32 arg5, volatile s32 arg6) {
    PropEnt *e;
    PropEnt *end;
    Actor *actor;
    Unk80132ED0 *s3;
    PropHitTable3 *tbl;
    void *s1;
    void *s2;
    void *s0;
    f32 *pos;
    f32 sp90[3];
    f32 sp84[3];
    s32 ret;
    s32 r;
    void (*cb)(Unk80132ED0 *, s32);
    extern void func_800D62E4();

    ret = 0;
    e = func_800E9E88(arg0);
    end = func_800E9EB4(arg0);
    for (; e < end; e++) {
        if (!((PropEntFlags *)((u8 *)e + 8))->b4) {
            continue;
        }
        if (!((PropEntFlags *)((u8 *)e + 8))->b0) {
            if (((PropEntFlags *)((u8 *)e + 8))->b1) {
                s1 = _gsproplookup_entrypoint_0(e);
                s2 = func_800BFC54(s1);
                s0 = func_800B2720(s2);
                if (s0 != NULL) {
                    sp90[0] = e->unk4;
                    sp90[1] = e->unk6;
                    sp84[0] = 0.0f;
                    sp90[2] = e->unk8;
                    sp84[1] = *((u8 *)e + 2) * 2.0f;
                    sp84[2] = *((u8 *)e + 3) * 2.0f;
                    r = func_800AC848(s0, (void *)func_800B2840(s2), sp90, sp84, e->unkA * 0.01f, arg1, arg2, arg3, arg4, arg5, arg6);
                    if (r != 0) {
                        cb = (void (*)(Unk80132ED0 *, s32))D_80132DD0[0].unk0;
                        if (cb != NULL) {
                            cb(e->unk0, D_80132DD4);
                        }
                    }
                    if (r != 0) {
                        ret = r;
                    }
                }
                if (s2 != NULL) {
                    func_800BFC74(s1);
                }
            }
        } else if (((PropEntFlags *)((u8 *)e + 8))->b3) {
            s3 = e->unk0;
            if (s3->unk18_16) {
                actor = func_80106790(s3);
                if (!actor->unk64_17) {
                    if (s3->unkC != 0) {
                        tbl = ((PropHitGetter3)s3->unkC)();
                        if (tbl->unk4 != NULL) {
                            r = tbl->unk4(s3, arg1, arg2, arg3, arg4, arg5, arg6);
                            if (r != 0) {
                                ret = r;
                            }
                            continue;
                        }
                    }
                    func_80103328(actor);
                    pos = actor->position;
                    if (!((f32)*(u16 *)((u8 *)actor + 0x6A) * actor->scale <= ml_vec3f_distance(arg2, pos) - arg3)) {
                        if (func_800CB854(NULL) == 1) {
                            func_80103508(actor);
                        }
                        s2 = (void *)func_80103AA0(s3);
                        s0 = func_800B2720(s2);
                        if (s0 != NULL) {
                            r = func_800AC848(s0, (void *)func_80103CDC(actor, (s32)s2), pos, actor->rotation, actor->scale, arg1, arg2, arg3, arg4, arg5, arg6);
                            if (r != 0) {
                                ret = r;
                            }
                        }
                        if (s2 != NULL) {
                            func_800D62E4(s3->unk14);
                        }
                    }
                }
            }
        }
    }
    return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC3810/func_800EADFC.s")
#else
// NONMATCHING: frame 0xA8 vs 0xB0 (local vectors 12 bytes lower), a delay-slot fill, .rodata vs D_80125E58 for 0.01f
s32 func_800EADFC(void *arg0, f32 *arg1, f32 arg2, f32 *arg3, s32 arg4) {
    PropEnt *e;
    PropEnt *end;
    Actor *actor;
    Unk80132ED0 *s3;
    PropHitTable *tbl;
    void *s1;
    void *s2;
    f32 *pos;
    f32 sp88[3];
    f32 sp7C[3];
    s32 ret;
    s32 r;
    extern void func_800D62E4();

    ret = 0;
    e = func_800E9E88(arg0);
    end = func_800E9EB4(arg0);
    for (; e < end; e++) {
        if (!((PropEntFlags *)((u8 *)e + 8))->b4) {
            continue;
        }
        if (!((PropEntFlags *)((u8 *)e + 8))->b0) {
            if (((PropEntFlags *)((u8 *)e + 8))->b1) {
                s2 = func_800BFC54(_gsproplookup_entrypoint_0(e));
                s1 = func_800B2720(s2);
                if (s1 != NULL) {
                    sp88[0] = e->unk4;
                    sp88[1] = e->unk6;
                    sp7C[0] = 0.0f;
                    sp88[2] = e->unk8;
                    sp7C[1] = *((u8 *)e + 2) * 2.0f;
                    sp7C[2] = *((u8 *)e + 3) * 2.0f;
                    r = func_800AD1AC(s1, (void *)func_800B2840(s2), sp88, sp7C, e->unkA * 0.01f, arg1, arg2, arg3, arg4);
                    if (r != 0) {
                        ret = r;
                    }
                }
            }
        } else if (((PropEntFlags *)((u8 *)e + 8))->b3) {
            s3 = e->unk0;
            if (s3->unk18_16) {
                actor = func_80106790(s3);
                if (!actor->unk64_17) {
                    if (s3->unkC != 0) {
                        tbl = ((PropHitGetter)s3->unkC)();
                        if (tbl->unk8 != NULL) {
                            r = tbl->unk8(s3, arg1, arg2, arg3, arg4);
                            if (r != 0) {
                                ret = r;
                            }
                            continue;
                        }
                    }
                    func_80103328(actor);
                    pos = actor->position;
                    if (!((f32)*(u16 *)((u8 *)actor + 0x6A) * actor->scale <= ml_vec3f_distance(arg1, pos) - arg2)) {
                        if (func_800CB854(NULL) == 1) {
                            func_80103508(actor);
                        }
                        s2 = (void *)func_80103AA0(s3);
                        s1 = func_800B2720(s2);
                        if (s1 != NULL) {
                            r = func_800AD1AC(s1, (void *)func_80103CDC(actor, (s32)s2), pos, actor->rotation, actor->scale, arg1, arg2, arg3, arg4);
                            if (r != 0) {
                                ret = r;
                            }
                        }
                        if (s2 != NULL) {
                            func_800D62E4(s3->unk14);
                        }
                    }
                }
            }
        }
    }
    return ret;
}
#endif

int func_800EB15C(Unk80132ED0* arg0)
{
	if (arg0->unk18_0)
	{
		return 0;
	}
	if (!arg0->unk24_22)
	{
		return 1;
	}
	if (!func_800D3948())
	{
		if (!func_800F6774(character_getActiveIndex()))
		{
			if ((arg0->unk18_16) && (func_80102F74(func_80106790(arg0), 0x88000000)))
			{
				return 1;
			}
			return 0;
		}
	}
	return 1;
}

void func_800EB210(Unk80132ED0* arg0, Unk80132ED0* arg1, s32 arg2)
{
	CallbackTable* temp_v0;

	if (func_800EB15C(arg0) != 0)
	{
		temp_v0 = func_800EC3C4(arg0);
		if (arg0) {}
		switch (arg2)
		{
		case 0:
			if (temp_v0->unk0 != 0)
			{
				temp_v0->unk0(arg0, arg1);
				return;
			}
			break;
		case 1:
			if (temp_v0->unk4 != 0)
			{
				temp_v0->unk4(arg0, arg1);
				return;
			}
			break;
		case 2:
			if (temp_v0->unk8 != 0)
			{
				temp_v0->unk8(arg0, arg1);
			}
			break;
		}
	}
}

typedef struct {
    void (*unk0)(Unk80132ED0*, Unk80132ED0*);
    void (*unk4)(Unk80132ED0*, Unk80132ED0*);
    void (*unk8)(Unk80132ED0*, Unk80132ED0*);
    void (*unkC)(Unk80132ED0*, s32, s32);
} HittableTable;

void func_800EB2DC(Unk80132ED0 *arg0, s32 arg1, s32 arg2)
{
    HittableTable *cb;

    if (func_800EB15C(arg0) != 0) {
        if (arg0->unk28_9) {
            cb = (HittableTable *)func_800EC3C4(arg0);
            if (arg0 != NULL) {
                if (cb->unkC != NULL) {
                    cb->unkC(arg0, arg1, arg2);
                }
            }
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC3810/func_800EB350.s")
#else
// NONMATCHING: instruction order, float reg and .rodata vs R_ label differ
s32 func_800EB350(Actor *arg0, s32 arg1, s32 arg2)
{
    f32 *pos;
    f32 scale;

    func_80103328(arg0);
    pos = arg0->position;
    scale = (f32)*(u16 *)((u8 *)arg0 + 0x6A) * arg0->scale * 1.1f;
    return func_800AAEF4(pos, scale, arg1, arg2) == 0;
}
#endif
