#include "common.h"

extern void* actor_getAdditionalMem(Actor*, u32);
extern void ml_vec3f_copy(f32*, f32*);
extern void func_800C8B84(s32);
extern void func_800CF494();
extern s32 func_800BEA88(s32);
extern void _glid_entrypoint_0(s32, s32, void*, Unk80132ED0*);
extern void _chvolcanobits_entrypoint_4();
extern s32 _subaddiefind_entrypoint_10(Actor*, s32, s32);
extern s32 _chswitch_entrypoint_7(Actor*, s32);
extern void _chswitch_entrypoint_9(Actor*);
extern void* func_80101080(void);
extern Actor* func_80106790(Unk80132ED0*);
extern void _chexploder_entrypoint_6(Actor*, f32, f32);
extern void _subaddiefade_entrypoint_3(Actor*);
extern s32 func_800C8A98(void);
extern void func_800C8CB8(s32, f32*);
extern void func_800C8E54(s32, f32, f32);
extern void func_800C8E84(s32, u32*);
extern void func_800F2F60(s32*, s32*, f32);
extern f32 rand_fBounded(f32, f32);
extern f32 D_80801100_chvolcanobits[];
extern s32 D_808012EC_chvolcanobits;
extern s32 _subaddieaudioloop_entrypoint_4(Actor*, f32*, u32, u32*);
extern void _subaddieaudioloop_entrypoint_1(Actor*, s32);
extern f32 func_800F12D4(f32, f32, f32, f32, f32);

void* func_8080108C_chvolcanobits(s32* arg0);

/* prototypes for this unit */
extern void ml_vec3s_to_vec3f(f32*, s16*);
extern s32 _gccubesearch_entrypoint_9(s32, Prop**, s32);
extern s32 func_800CBC3C(f32*);
extern s32* _fxgenlist_entrypoint_2(void);
extern s32 func_800BFA1C(f32*);
extern void func_800CD08C(s32, f32*);
extern void _capod_entrypoint_13(Unk80132ED0*, Unk80132ED0*, u32, u32);
extern void _chexploder_entrypoint_3(void*, void*, u32);
extern s32 _chlightfader_entrypoint_1(s32, f32, s32);
extern s32 _glcutDll_entrypoint_19(u32);
extern void _subaddieaudioquick_entrypoint_2(Actor*, f32*, s32*);
extern void actor_mark_delete(Actor*);
extern s32 flag_getValue(s32);
extern void flag_setValueTrue(s32);
extern s32 func_8001210C(s32);
extern void func_800187B4(s32, f32, f32, f32);
extern s32 func_800B5BE4(s32);
extern s32 func_800BABB8(s32, f32*, f32*, f32, s32*);
extern s32 func_800BBCB8(f32*, f32*, f32, s32, s32*);
extern u8 func_800C2FDC(u8);
extern void func_800CF2D4(s32);
extern void func_800E1378(s32);
extern void func_800E13F0(s32, f32);
extern void func_800E1410(s32, f32, f32);
extern s32 func_800E1540(s32);
extern void func_800EFE50(f32*, f32*, f32*, f32);
extern void func_80101FDC(Actor*, u32);
extern void func_80102FDC(Actor*, f32);
extern void func_80103110(Actor*, u32);
extern Actor* func_80108528(s32, f32*, s32, Actor**);
extern void func_80108B04(Actor*, u32);
extern s32 func_8010B990(Actor*, s32);
extern s32 map_getCurrent(void);
extern f32 ml_normalizeAngle_f(f32);
extern void ml_vec3f_assign_value(f32*, f32, f32, f32);
extern void ml_vec3f_clear(f32*);
extern s32 rand_percentChance(f32);
extern f32 time_getDelta(void);
extern s32 timer_reachedZero(f32*);
extern u32 D_80801274_chvolcanobits;
extern void func_80800D6C_chvolcanobits(Actor*);
extern void func_80801040_chvolcanobits(Actor*);
extern void func_80800EF0_chvolcanobits(Actor*);
extern void func_80800914_chvolcanobits(Actor*);
extern s32 D_80801288_chvolcanobits[];
extern s32 D_8080129C_chvolcanobits[];
extern s32 D_808012AC_chvolcanobits[];

extern ActorData D_80801154_chvolcanobits;
ActorData* chvolcanobits_entrypoint_0()
{
    return &D_80801154_chvolcanobits;
}
extern ActorData D_8080119C_chvolcanobits;
ActorData* chvolcanobits_entrypoint_1()
{
    return &D_8080119C_chvolcanobits;
}
extern ActorData D_808011E4_chvolcanobits;
ActorData* chvolcanobits_entrypoint_2()
{
    return &D_808011E4_chvolcanobits;
}
extern ActorData D_8080122C_chvolcanobits;
ActorData* chvolcanobits_entrypoint_3()
{
    return &D_8080122C_chvolcanobits;
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/volcanobits/func_80800030_chvolcanobits.s")
#else
// NONMATCHING: frame 8 bytes small, props[] 12 bytes low, vec 4 high; 6.4f from .rodata not R_808010C0
void func_80800030_chvolcanobits(Actor* arg0)
{
    void* p;
    Prop* props[8];
    f32 vec[3];
    Prop** pp;
    Prop** end;
    s32 n;
    s32 id;

    p = actor_getAdditionalMem(arg0, 0);
    n = _gccubesearch_entrypoint_9(0x154, props, 8);
    *(s32*)((u8*)p + 0x60) = 0;
    if (n > 0) {
        end = props + n;
        pp = props;
        do {
            ml_vec3s_to_vec3f(vec, (s16*)*pp);
            id = func_800CBC3C(vec);
            if (id != -1) {
                *(f32*)((u8*)p + *(s32*)((u8*)p + 0x60) * 0xC + 8) = vec[1];
                *(f32*)((u8*)p + *(s32*)((u8*)p + 0x60) * 0xC + 4) = rand_fBounded(3.0f, 5.0f);
                *(s32*)((u8*)p + *(s32*)((u8*)p + 0x60) * 0xC) = id;
                *(s32*)((u8*)p + 0x60) += 1;
            }
            pp++;
        } while (pp < end);
    }
    *(f32*)((u8*)p + 0x64) = 6.4f;
}
#endif

void func_80800170_chvolcanobits(Actor* arg0)
{
    u8* p;
    s32 i;
    s16 a[2];
    s16 b[2];

    p = actor_getAdditionalMem(arg0, 0);
    for (i = 0; i < *(s32*)(p + 0x60); i++) {
        if (timer_reachedZero((f32*)(p + 4 + i * 0xC))) {
            a[0] = i;
            a[1] = 0;
            func_80108B04(arg0, *(s32*)a);
        }
    }
    _subaddieaudioloop_entrypoint_4(arg0, NULL, 1, &D_80801274_chvolcanobits);
    switch (map_getCurrent()) {
    case 0x129:
        if (!_glcutDll_entrypoint_19(0x70)) {
            break;
        }
        if (timer_reachedZero((f32*)(p + 0x64))) {
            b[0] = -1;
            b[1] = 1;
            func_80108B04(arg0, *(s32*)b);
        }
        break;
    case 0x133:
        break;
    }
}

typedef struct {
    /* 0x0 */ s32 unk0;
    /* 0x4 */ f32 unk4;
    /* 0x8 */ f32 unk8;
} VolcBit;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/volcanobits/func_8080027C_chvolcanobits.s")
#else
// NONMATCHING: stack frame 88 vs 80 (local slots +8), registers (t6/t7 vs v0/t7), .rodata vs R_ float labels, delay-slot scheduling of the default/exit branches
s32 func_8080027C_chvolcanobits(Actor* arg0, s32 arg1, s32 arg2)
{
    u8* extra;
    f32 tmp;
    s16* ap;
    Actor* a;
    f32 vec[3];
    f32 sign;
    f32 fy;
    f32 fx;
    VolcBit* e;

    extra = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
    case 0x3D:
        ap = (s16*)&arg2;
        switch (ap[1]) {
        case 0:
            e = (VolcBit*)(extra + ap[0] * 12);
            func_800CD08C(e->unk0, vec);
            vec[1] = e->unk8;
            e->unk4 = rand_fBounded(3.0f, 5.0f);
            a = func_80108528(0x425, vec, 0, (Actor**)&arg0);
            fx = rand_fBounded(-200.0f, 200.0f);
            fy = rand_fBounded(600.0f, 1200.0f);
            ml_vec3f_assign_value((f32*)((u8*)a + 0x28), fx, fy, rand_fBounded(-200.0f, 200.0f));
            func_80102FDC(a, rand_fBounded(0.8f, 1.2f));
            if (rand_percentChance(0.5f)) {
                sign = 1.0f;
            } else {
                sign = -1.0f;
            }
            *(f32*)((u8*)a + 0x54) = rand_fBounded(100.0f, 200.0f) * sign;
            if (rand_percentChance(0.5f)) {
                sign = 1.0f;
            } else {
                sign = -1.0f;
            }
            *(f32*)((u8*)a + 0x50) = rand_fBounded(60.0f, 120.0f) * sign;
            a->unk64_20 = rand_percentChance(0.6f);
            *(f32*)((u8*)a + 0x58) = rand_fBounded(0.8f, 1.2f);
            return 1;
        case 1:
            ml_vec3f_assign_value(vec, 250.0f, -815.0f, -400.0f);
            a = func_80108528(0x425, vec, 0, (Actor**)&arg0);
            ml_vec3f_assign_value((f32*)((u8*)a + 0x28), 0.0f, 1200.0f, 0.0f);
            func_80102FDC(a, rand_fBounded(0.8f, 1.2f));
            if (rand_percentChance(0.5f)) {
                sign = 1.0f;
            } else {
                sign = -1.0f;
            }
            *(f32*)((u8*)a + 0x54) = rand_fBounded(100.0f, 200.0f) * sign;
            if (rand_percentChance(0.5f)) {
                sign = 1.0f;
            } else {
                sign = -1.0f;
            }
            tmp = rand_fBounded(60.0f, 120.0f) * sign;
            a->unk64_20 = 1;
            a->unk64_19 = 1;
            *(f32*)((u8*)a + 0x58) = 2.0f;
            *(f32*)((u8*)a + 0x50) = tmp;
            return 1;
        default:
            return 1;
        }
    case 0x95:
        if (map_getCurrent() == 0x133) {
            func_800CF2D4(5);
            arg0->unk64_20 = 1;
        }
        return 1;
    default:
        return 0;
    }
}
#endif

void func_8080061C_chvolcanobits(Actor* arg0)
{
    if (arg0->unk64_20) {
        func_800CF494();
        *(u8*)((u8*)arg0 + 0x65) &= ~0x10;
    }
}

void func_8080065C_chvolcanobits(s32 arg0) 
{
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/volcanobits/func_80800664_chvolcanobits.s")
#else
// NONMATCHING: only the stack slot of the spilled position pointer differs (sp+0x28 vs sp+0x2C)
void func_80800664_chvolcanobits(Actor* arg0)
{
    f32 dt;
    f32 pos[3];
    f32* pp;
    u32 flags;

    dt = time_getDelta();
    arg0->rotation[1] = ml_normalizeAngle_f(arg0->rotation[1] + arg0->unk54 * dt);
    arg0->rotation[0] = ml_normalizeAngle_f(arg0->rotation[0] + arg0->unk50 * dt);
    if ((((u32)*(u16*)((u8*)arg0 + 0x72)) >> 10) != 1) {
        return;
    }
    pp = arg0->position;
    if (!func_800BFA1C(pp)) {
        if (*(f32*)((u8*)arg0 + 0x2C) < 0.0f) {
            actor_mark_delete(arg0);
            return;
        }
    }
    *(f32*)((u8*)arg0 + 0x2C) = *(f32*)((u8*)arg0 + 0x2C) - dt * 800.0f;
    func_80800914_chvolcanobits(arg0);
    flags = func_8010B990(arg0, 0x400007);
    if ((flags & 0x20) || (arg0->unk64_20 && timer_reachedZero(&arg0->unk58))) {
        func_800C8E54(*(s32*)((u8*)arg0 + 0x18), 400.0f, 1000.0f);
        func_800C8E84(*(s32*)((u8*)arg0 + 0x18), D_80801100_chvolcanobits);
        *(s32*)((u8*)arg0 + 0x18) = _chlightfader_entrypoint_1(*(s32*)((u8*)arg0 + 0x18), 1.8f, 2);
        func_800BBCB8(pp, NULL, 1.0f, 1, _fxgenlist_entrypoint_2());
        _subaddieaudioquick_entrypoint_2(arg0, pp,
            arg0->unk64_19 ? D_8080129C_chvolcanobits : D_80801288_chvolcanobits);
        ml_vec3f_copy(pos, pp);
        pos[1] = pos[1] - arg0->scale * 10.0f;
        _chexploder_entrypoint_3(arg0, pos, 0x1C);
        func_80101FDC(arg0, 2);
    }
    if (func_8001210C(1)) {
        return;
    }
    func_800BABB8(func_800B5BE4(0x18), pp, NULL, 1.0f, D_808012AC_chvolcanobits);
}
#endif

void func_8080086C_chvolcanobits(Actor* arg0)
{
    if (*(s32*)((u8*)arg0 + 0x18) != 0) {
        func_800C8B84(*(s32*)((u8*)arg0 + 0x18));
        *(s32*)((u8*)arg0 + 0x18) = 0;
    }
}

s32 func_808008A4_chvolcanobits(Actor* arg0, s32 arg1, s32 arg2)
{
    Actor* a;

    if (arg1 == 0x90) {
        a = func_80106790(func_80101080());
        _chexploder_entrypoint_6(a, 1200.0f, 1400.0f);
        _subaddiefade_entrypoint_3(a);
        return 1;
    }
    if (arg1 == 0x95) {
        *(s32*)((u8*)arg0 + 0x18) = 0;
        return 1;
    }
    return 0;
}

void func_80800914_chvolcanobits(Actor* arg0)
{
    u32 buf[3];
    s32 tmp;

    tmp = *(s32*)((u8*)arg0 + 0x18);
    if (tmp == 0) {
        tmp = func_800C8A98();
        *(s32*)((u8*)arg0 + 0x18) = tmp;
        func_800C8E54(tmp, 200.0f, 800.0f);
        tmp = *(s32*)((u8*)arg0 + 0x18);
    }
    func_800C8CB8(tmp, arg0->position);
    func_800F2F60((s32*)buf, (s32*)D_80801100_chvolcanobits, rand_fBounded(0.8f, 1.0f));
    func_800C8E84(*(s32*)((u8*)arg0 + 0x18), buf);
}

void func_808009A8_chvolcanobits(Actor* arg0)
{
    void* p = func_8080108C_chvolcanobits((s32*)arg0);

    _subaddiefind_entrypoint_10(arg0, 0x42A, ((u32)*(u16*)((u8*)arg0 + 0x76)) >> 7);
    _chswitch_entrypoint_7(arg0, *(s16*)((u8*)p + 6));
    _chswitch_entrypoint_9(arg0);
}

s32 func_80800A04_chvolcanobits(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 i;
    s32 idx;

    switch (arg1) {
    case 7:
        if (arg0->unk74_7 == 0x37) {
            collectable_spawnItem(0x3E, 1, 0, 1, 0);
        }
        func_8010114C(arg0->unk3C, 0xA, 0);
        break;
    case 0x1F:
        idx = arg0->unk74_7 - 0x32;
        func_801015D0(arg0);
        for (i = 0; i < 6; i++) {
            func_800DF744(i + 1, idx == i);
        }
        break;
    default:
        return _chswitch_entrypoint_10(arg0, arg1, arg2);
    }
    return 1;
}

void func_80800AEC_chvolcanobits(Actor* arg0)
{
    ml_vec3f_copy(actor_getAdditionalMem(arg0, 0), arg0->position);
}

void func_80800B20_chvolcanobits(Actor* arg0)
{
    u8* p;
    s32 flag;
    Actor* a;

    p = func_8080108C_chvolcanobits((s32*)arg0);
    switch (((u32)*(u16*)((u8*)arg0 + 0x72)) >> 10) {
    case 1:
    case 3:
        if (--arg0->unk79_4 == 0) {
            func_80103110(arg0, 0);
        }
        break;
    case 2:
        flag = timer_reachedZero(&arg0->unk58);
        func_800EFE50(arg0->position, (f32*)((u8*)arg0 + 0x28), (f32*)((u8*)arg0 + 0x18),
                      func_800F12D4(arg0->unk58, 0.0f, *(f32*)p, 1.0f, 0.0f));
        if (arg0->unk3C != NULL) {
            a = func_80106790(arg0->unk3C);
            a->position[1] = arg0->position[1] + arg0->unk54;
        }
        if (flag) {
            flag_setValueTrue(*(s16*)(p + 6));
            arg0->unk79_4 = 2;
            func_80101FDC(arg0, 3);
            func_800C2FDC(arg0->unk5F);
            arg0->unk5F = 0;
        } else {
            func_80800D6C_chvolcanobits(arg0);
        }
        break;
    }
    func_80801040_chvolcanobits(arg0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/volcanobits/func_80800C5C_chvolcanobits.s")
#else
// NONMATCHING: 0.95f literals from .rodata not R_808010E4/E8; one reg (a2 vs v0)
s32 func_80800C5C_chvolcanobits(Actor* arg0, s32 arg1, s32 arg2)
{
    u8* p;
    s32 h;

    if (arg1 == 0xA) {
        p = func_8080108C_chvolcanobits((s32*)arg0);
        h = func_800E1540(0);
        func_800E1378(h);
        func_800E13F0(h, 5.0f);
        func_800E1410(h, -5.0f, *(f32*)p * 0.95f);
        func_800187B4(0, 3.0f, 1.0f, *(f32*)p * 0.95f);
        func_80101FDC(arg0, 2);
        func_80103110(arg0, 1);
        arg0->unk58 = *(f32*)p;
        if (*(s16*)(p + 8) != -1) {
            _capod_entrypoint_13(arg0->unk0, NULL, *(s16*)(p + 8), 0x10);
        }
        return 1;
    }
    if (arg1 == 0x95) {
        func_80800EF0_chvolcanobits(arg0);
        return 1;
    }
    return 0;
}
#endif

void func_80800D6C_chvolcanobits(Actor* arg0)
{
    f32* v0;

    if (_subaddieaudioloop_entrypoint_4(arg0, actor_getAdditionalMem(arg0, 0), 1, &D_808012EC_chvolcanobits) == 0) {
        return;
    }
    v0 = func_8080108C_chvolcanobits((s32*)arg0);
    _subaddieaudioloop_entrypoint_1(arg0, (s32)func_800F12D4(arg0->unk58, 0.0f, v0[0] * 0.6f, 32767.0f, 22000.0f));
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/volcanobits/chvolcanobits_entrypoint_4.s")
#else
// NONMATCHING: only addu operand order differs (addu t0,s0,t7 vs addu t0,t7,s0)
void chvolcanobits_entrypoint_4(Actor* arg0, s16* arg1, s16* arg2, s32 arg3, Unk80132ED0* arg4)
{
    Actor* a = func_80106790(arg4);
    s16* end = (s16*)((u8*)arg2 + (arg3 << 4));
    s32 i;

    for (; arg2 < end; arg2 += 8, arg1 += 8) {
        for (i = 0; i < 3; i++) {
            arg2[i] = (s16)((f32)arg1[i] + a->position[i]);
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/volcanobits/func_80800EF0_chvolcanobits.s")
#else
// NONMATCHING: all stack slots 4 bytes low, frame 8 bytes big; code otherwise identical
void func_80800EF0_chvolcanobits(Actor* arg0)
{
    f32* pos;
    f32* rot;
    f32* vel;
    u8* p;
    Actor* a;

    p = func_8080108C_chvolcanobits((s32*)arg0);
    a = NULL;
    _subaddiefind_entrypoint_10(arg0, 0x429, (((u32)*(u16*)((u8*)arg0 + 0x76)) >> 7) + 1);
    pos = arg0->position;
    ml_vec3f_clear(pos);
    rot = (f32*)((u8*)arg0 + 0x18);
    ml_vec3f_clear(rot);
    vel = (f32*)((u8*)arg0 + 0x28);
    ml_vec3f_clear(vel);
    *(f32*)((u8*)arg0 + 0x2C) = *(f32*)((u8*)arg0 + 0x2C) - (f32)*(s16*)(p + 4);
    if (arg0->unk3C != NULL) {
        a = func_80106790(arg0->unk3C);
    }
    if (a != NULL) {
        arg0->unk54 = a->position[1] - arg0->position[1];
    }
    if (flag_getValue(*(s16*)(p + 6))) {
        ml_vec3f_copy(pos, rot);
        func_80101FDC(arg0, 3);
        actor_mark_delete(arg0);
    } else {
        ml_vec3f_copy(pos, vel);
        func_80101FDC(arg0, 1);
        func_80103110(arg0, 1);
        arg0->unk79_4 = 2;
    }
    if (a != NULL) {
        a->position[1] = arg0->position[1] + arg0->unk54;
    }
    arg0->unk5F = 0;
    func_80801040_chvolcanobits(arg0);
}
#endif

void func_80801040_chvolcanobits(Actor* arg0)
{
    Unk80132ED0* v0 = (Unk80132ED0*)func_800BEA88(0);

    if (v0 != NULL) {
        _glid_entrypoint_0((s32)v0, ((u32)*(u16*)((u8*)arg0 + 0x76) >> 7) - 0x31, _chvolcanobits_entrypoint_4, arg0->unk0);
    }
}

u8 D_8080110C_chvolcanobits[];

void* func_8080108C_chvolcanobits(s32* arg0)
{
    s32 idx = ((u32)(*(u16*)((u8*)arg0 + 0x76)) >> 7) - 0x32;
    return &D_8080110C_chvolcanobits[idx * 0xC];
}
