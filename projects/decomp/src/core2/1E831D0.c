#include "core2/1E831D0.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 pad5;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
} Struct_80127760;

extern Struct_80127760 D_80127760;
extern u8 D_80127763;
extern u8 D_8011A470[];
extern s16 D_8011A478[];
extern s16 D_8011A47C[];

void _gsattract_entrypoint_0(void);
void _gsattract_entrypoint_1(void);
void _gsattract_entrypoint_2(void);
void _gsattract_entrypoint_3(void);
void _glrecord_entrypoint_3(s32, s32);
void _glrecord_entrypoint_4(void);
void _gcgoto_entrypoint_14(s32);
void func_800E80A0(void);
void func_800E8104(void);
void func_800E8144(void);
void func_800E817C(void);
void func_800D3D28();
void func_800D3D58(void);
void func_800D39A8(void);
void func_800D39DC(s32);
void func_800D3A88(void);
void func_800D3AF0(s32);
void func_800D3A20(s32);
void func_800A1618(s32);
void func_8001608C();
s32 func_8001211C(void);
void func_800A79D4(s32, s32);
void func_800A7A90(s32);
void func_800A7B18(u32);
int func_800A8264();
s32 map_getCurrent(void);
s32 func_800EA090(void);
void func_800A9D08(void);

void func_800A98E0(void) {
    switch (D_80127760.unk0) {
    case 1:
        break;
    case 2:
        _gsattract_entrypoint_3();
        break;
    }
    D_80127763 = 1;
}

void func_800A9924(s16 arg0, u8 arg1) {
    D_80127760.unk0 = D_80127760.unk1;
    D_80127760.unk1 = 0;
    func_800D3D28();
    switch (D_80127760.unk0) {
    case 1:
    case 2:
        _glrecord_entrypoint_3(D_80127760.unk6, D_80127760.unk8);
        break;
    }
    func_800A9D08();
    func_8001608C();
}

void func_800A9998(void) {
    switch (D_80127760.unk0) {
    case 1:
        func_800E80A0();
        break;
    case 2:
        _gsattract_entrypoint_0();
        break;
    }
    if (D_80127760.unk4) {
        D_80127760.unk4 = 0;
    }
    func_800A1618(1);
}

void func_800A9A14(void) {
    func_8001211C();
    _gcgoto_entrypoint_14(1);
    if (D_80127760.unk2 && !D_80127760.unk3) {
        func_800A98E0();
    }
    switch (D_80127760.unk0) {
    case 1:
        func_800E8144();
        break;
    case 2:
        _gsattract_entrypoint_1();
        break;
    }
}

void func_800A9AA4(void) {
    switch (D_80127760.unk0) {
    case 1:
        func_800E817C();
        break;
    case 2:
        _gsattract_entrypoint_2();
        break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E831D0/func_800A9AF8.s")
#else
// NONMATCHING: the D_80127760 store after func_800D3D58 uses $at with the LO16 reloc in the
// sb instead of the original's explicit lui/addiu into $v1; scheduling only
void func_800A9AF8(void) {
    switch (D_80127760.unk0) {
    case 1:
        func_800E8104();
        break;
    case 2:
        break;
    }
    if (!D_80127760.unk4) {
        func_800D3D58();
        D_80127760.unk0 = 0;
        _glrecord_entrypoint_4();
    }
    D_80127760.unk3 = 0;
    D_80127760.unk2 = 0;
    func_800A1618(0);
}
#endif

void func_800A9B84(void) {
}

void func_800A9B8C(s32 arg0, s32 arg1) {
    D_80127760.unkA = arg0;
    D_80127760.unkC = arg1;
}

void func_800A9BA0(s32 arg0, s32 arg1, s32 arg2) {
    D_80127760.unk1 = arg0;
    if (D_80127760.unk0) {
        D_80127760.unk4 = 1;
    }
    D_80127760.unk6 = arg1;
    D_80127760.unk8 = arg2;
    func_800A79D4(arg1, arg2);
    func_800A7A90(1);
    func_800A7B18(3);
}

void func_800A9BFC(s32 arg0, s32 arg1, s32 arg2) {
    func_800A9B84();
    func_800A9B8C(map_getCurrent(), func_800EA090());
    func_800A9BA0(arg0, arg1, arg2);
}

void func_800A9C50(void) {
    if (!func_800A8264()) {
        func_800A79D4(D_80127760.unkA, D_80127760.unkC);
        func_800A7A90(1);
        func_800A7B18(1);
    }
}

s32 func_800A9C98(void) {
    return D_80127760.unk0 != 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E831D0/func_800A9CAC.s")
#else
// NONMATCHING: register numbers only (zero temp in $v0 instead of $v1, one fewer move)
s32 func_800A9CAC(void) {
    s32 ret = 0;

    if (D_80127760.unk0 != 0) {
        return 1;
    }
    return ret;
}
#endif

u8 func_800A9CD0(void) {
    return D_80127760.unk0;
}

void func_800A9CDC(void) {
    if (!D_80127760.unk2) {
        D_80127760.unk2 = 1;
    }
}

void func_800A9D00(void) {
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E831D0/func_800A9D08.s")
#else
// NONMATCHING: first loop's counter is kept as a pointer compared against D_8011A470+7
// (bne) instead of an integer with sltiu; second loop's lui/addiu order swapped
void func_800A9D08(void) {
    u32 i;
    s16 *p;

    func_800D39A8();
    func_800D39DC(0);
    func_800D3A88();
    i = 0;
    do {
        func_800D3AF0(D_8011A470[i]);
        i++;
    } while (i < 7);
    p = D_8011A478;
    do {
        func_800D3A20(*p);
        p++;
    } while (p != D_8011A47C);
}
#endif
