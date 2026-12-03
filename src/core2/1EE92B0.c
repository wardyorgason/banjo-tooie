#include "core2/1EE92B0.h"

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ PlayerState *unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ u8 unk18;
    /* 0x19 */ u8 unk19;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ u8 unk20;
    /* 0x24 */ f32 unk24[3];
    /* 0x30 */ f32 unk30[3];
    /* 0x3C */ f32 unk3C;
} Struct1EE92B0;

void func_800CA628(f32 *, s32 *, s32 *);
void func_800CA8B4(s32, f32 *, f32 *);
void func_80114C9C(s32, s32 *, s32 *);
void func_80114CB0(s32, f32);
void func_80114CC0(s32, f32);
s32 func_801150F0(s32);
s32 _ncpod_entrypoint_2(s16);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
void *heap_alloc(s32 size);
void heap_free(void *mem);
void *defrag(void *);
s32 flag_getValue(s32);
s32 func_800A9420(s32);
void func_800CA314(s32, s32);
void func_800CA6C0(s32, s32, s32);
void func_800E1A58(f32 *, f32 *);
void func_8010F9C0(Struct1EE92B0 *, s32);
void func_801104F4(PlayerState *);
PlayerState *func_80110424(Struct1EE92B0 *, s32);
void func_80110770(PlayerState *, f32 *);
void func_80110790(PlayerState *, f32 *);
PlayerState *func_80110FCC(PlayerState *, Struct1EE92B0 *);
void func_80111018(PlayerState *, PlayerState *);
void func_8011490C(s32, Struct1EE92B0 *, s32);
s32 func_80114BD4(void);
void func_80114C7C(s32);
s32 func_80114CD4(s32);
void func_80114FA4(s32, s32);
void func_801150F8(s32);
s32 func_80115118(Struct1EE92B0 *);
void func_801151C4(s32);
s32 func_80115324(s32, Struct1EE92B0 *);
void _ncfixposrot_entrypoint_6(s32, Struct1EE92B0 *);
void _ncpod_entrypoint_14(s16, Struct1EE92B0 *);
s32 _ncfixposrot_entrypoint_0(void);
void _ncfixposrot_entrypoint_1(s32);
s32 _ncpod_entrypoint_0(s32);
void _ncpod_entrypoint_1(s32);
void func_80110B68(PlayerState *, s32);
void func_8010FD08();
void func_8010FE14(Struct1EE92B0 *, s32 *, s32 *);
void func_801108A0(PlayerState *);
void func_80110928(PlayerState *);
void func_80110970(PlayerState *, f32);
void func_80110A24(PlayerState *, f32 *, f32 *);
void func_800CA5B8(f32 *, f32 *);
void func_800CA668(f32 *, f32 *);
void func_800CAF34(f32 *);
s32 _ncstart_entrypoint_0(s32, f32 *, f32 *);
extern f32 D_80137320[];
extern f32 D_80137330[];

void func_8010F9C0(Struct1EE92B0 *arg0, s32 arg1) {
    s32 v1;

    if (arg1 == arg0->unk16) {
        return;
    }
    v1 = arg0->unk16;
    switch (v1) {
        case 3:
            _ncfixposrot_entrypoint_1(arg0->unk8);
            arg0->unk8 = 0;
            break;
        case 8:
            _ncpod_entrypoint_1(arg0->unk14);
            arg0->unk14 = 0;
            break;
        case 2:
            if (arg0->unk4) {
                func_80110B68(arg0->unk4, 0);
            }
            break;
        case 1:
            break;
    }
    arg0->unk16 = arg1;
    if (arg1 == 1) {
        return;
    }
    switch (arg1) {
        case 3:
            arg0->unk8 = _ncfixposrot_entrypoint_0();
            break;
        case 2:
            if (arg0->unk4) {
                func_80110B68(arg0->unk4, 1);
            } else {
                arg0->unk4 = func_80110424(arg0, arg0->unk1C);
            }
            break;
        case 8:
            arg0->unk14 = _ncpod_entrypoint_0(arg0->unk1C);
            break;
    }
}

s32 func_8010FAE4(s32 arg0) {
    return ((Struct1EE92B0 *)arg0)->unk16;
}

void func_8010FAEC(s32 arg0, s32 arg1) {
    if (((Struct1EE92B0 *)arg1)->unkC) {
        if (func_800A9420(((Struct1EE92B0 *)arg1)->unk1C)) {
            func_80114FA4(arg0, ((Struct1EE92B0 *)arg1)->unkC);
        }
    }
}

Struct1EE92B0 *func_8010FB34(s32 arg0, s32 arg1) {
    Struct1EE92B0 *s = heap_alloc(0x40);

    s->unk0 = arg0;
    s->unk18 = 0;
    s->unk19 = 0;
    s->unk20 = 0;
    s->unk10 = func_80114BD4();
    if (flag_getValue(0x6B5)) {
        s->unkC = func_80115118(s);
    } else {
        s->unkC = 0;
    }
    s->unk1C = arg1;
    s->unk4 = func_80110424(s, arg1);
    s->unk8 = 0;
    s->unk14 = 0;
    s->unk16 = 0;
    func_8010F9C0(s, 1);
    return s;
}

void func_8010FBD4(s32 arg0) {
    Struct1EE92B0 *s = (Struct1EE92B0 *)arg0;

    func_8010F9C0(s, 1);
    if (s->unk4) {
        func_801104F4(s->unk4);
    }
    if (s->unkC) {
        func_801150F8(s->unkC);
    }
    func_80114C7C(s->unk10);
    heap_free(s);
}

#define s ((Struct1EE92B0 *)arg0)
void func_8010FC38(s32 arg0) {
    f32 sp3C[3];
    f32 sp30[3];
    s32 v;

    v = s->unk16;
    if (!s->unk18 && !s->unk19) {
        v = 0;
    }
    switch (v) {
        case 2:
            func_80110588(s->unk4);
            break;
        case 3:
            _ncfixposrot_entrypoint_6(s->unk8, s);
            break;
        case 8:
            _ncpod_entrypoint_14(s->unk14, s);
            break;
    }
    func_800CA8B4(s->unk0, sp3C, sp30);
    func_800E1A58(sp3C, sp30);
    func_800CA628((f32 *)s->unk0, (s32 *)sp3C, (s32 *)sp30);
    if (s->unkC) {
        func_801151C4(s->unkC);
    }
}
#undef s

void func_8010FD08(arg0)
    Struct1EE92B0 *arg0;
{
    arg0->unk19 = 1;
    func_8010FC38((s32)arg0);
    arg0->unk19 = 0;
}

void func_8010FD38(Struct1EE92B0 *arg0, f32 arg1) {
    func_80114CB0(arg0->unk10, arg1);
}

void func_8010FD60(Struct1EE92B0 *arg0, f32 arg1) {
    func_80114CC0(arg0->unk10, arg1);
}

void func_8010FD88()
{
    func_8010FD08();
}

void func_8010FDA8(Struct1EE92B0 *arg0, f32 arg1[3], f32 arg2[3]) {
    arg0->unk20 = 0x28;
    ml_vec3f_copy(arg0->unk24, arg1);
    ml_vec3f_copy(arg0->unk30, arg2);
}

void func_8010FDEC(Struct1EE92B0 *arg0, f32 arg1) {
    arg0->unk20 = 0x29;
    arg0->unk3C = arg1;
}

void func_8010FE00(s32 arg0, s32 arg1, s32 arg2) {
    ((Struct1EE92B0 *)arg0)->unk18 = (arg2 == 2);
}

void func_8010FE14(Struct1EE92B0 *arg0, s32 *arg1, s32 *arg2) {
    func_800CA628((f32 *)arg0->unk0, arg1, arg2);
}

#define s ((Struct1EE92B0 *)arg0)
void func_8010FE34(s32 arg0, s32 arg1) {
    s32 v;

    v = s->unk20;
    if (v) {
        s->unk20 = 0;
        if (s->unk16 == 2) {
            switch (v) {
                case 0x28:
                    func_8010FE14(s, (s32 *)s->unk24, (s32 *)s->unk30);
                    func_801108A0(s->unk4);
                    break;
                case 0x29:
                    func_80110970(s->unk4, s->unk3C);
                    break;
            }
            func_8010FD08(arg0);
            return;
        }
    }
    if (_ncstart_entrypoint_0(arg1, D_80137320, D_80137330) == 0) {
        if (s->unk16 == 2) {
            func_80110928(s->unk4);
        }
        func_8010FD08(arg0);
        return;
    }
    if (s->unk16 == 2) {
        func_80110A24(s->unk4, D_80137330, D_80137320);
    }
    func_800CA5B8((f32 *)s->unk0, D_80137320);
    func_800CA668((f32 *)s->unk0, D_80137330);
    func_800CAF34((f32 *)s->unk0);
    if (s->unk16 == 2) {
        func_801108A0(s->unk4);
        func_8010FD08(arg0);
    }
}
#undef s

s32 func_8010FF80(s32* arg0) {
    return *arg0;
}

void func_8010FF88(Struct1EE92B0 *arg0, s32 *arg1, s32 *arg2) {
    func_80114C9C(arg0->unk10, arg1, arg2);
}

s32 func_8010FFA8(Struct1EE92B0 *arg0) {
    return arg0->unk16;
}

void func_8010FFB0(s32 arg0, s32 arg1, s32 arg2) {
    func_800CA8B4(((Struct1EE92B0 *)arg0)->unk0, (f32 *)arg1, (f32 *)arg2);
}

s32 func_8010FFD0(Struct1EE92B0 *arg0) {
    return arg0->unk19;
}

s32 func_8010FFD8(Struct1EE92B0 *arg0) {
    s32 ret;

    if (arg0->unkC) {
        ret = func_801150F0(arg0->unkC);
    } else {
        ret = 0;
    }
    return ret;
}

PlayerState *func_80110014(s32 arg0) {
    return ((Struct1EE92B0 *)arg0)->unk4;
}

s32 func_8011001C(Struct1EE92B0 *arg0) {
    return arg0->unk8;
}

s32 func_80110024(Struct1EE92B0 *arg0) {
    if (arg0->unk14) {
        return _ncpod_entrypoint_2(arg0->unk14);
    }
    return 0;
}

s32 func_80110060(Struct1EE92B0 *arg0) {
    return arg0->unk10;
}

Struct1EE92B0 *func_80110068(Struct1EE92B0 *arg0, s32 arg1) {
    Struct1EE92B0 *s = defrag(arg0);

    s->unk0 = arg1;
    if (s->unk4) {
        s->unk4 = func_80110FCC(s->unk4, s);
    }
    if (s->unkC) {
        s->unkC = func_80115324(s->unkC, s);
    }
    if (s->unk10) {
        s->unk10 = func_80114CD4(s->unk10);
    }
    return s;
}

#define a ((Struct1EE92B0 *)arg0)
#define b ((Struct1EE92B0 *)arg1)
void func_801100E4(s32 arg0, s32 arg1) {
    f32 sp2C[3];
    f32 sp20[3];

    if (a != b) {
        func_800CA314(a->unk0, b->unk0);
        if (a->unk4) {
            func_8010FFB0((s32)b, (s32)sp2C, (s32)sp20);
            func_80110770(a->unk4, sp2C);
            func_80110790(a->unk4, sp20);
            func_80111018(a->unk4, b->unk4);
        }
    }
}
#undef a
#undef b

#define s ((Struct1EE92B0 *)arg0)
void func_80110164(s32 arg0) {
    s32 sp1C;
    s32 sp18;

    func_8011490C(s->unk10, s, s->unk1C);
    func_80114C9C(s->unk10, &sp1C, &sp18);
    func_800CA6C0(s->unk0, sp1C, sp18);
}
#undef s
