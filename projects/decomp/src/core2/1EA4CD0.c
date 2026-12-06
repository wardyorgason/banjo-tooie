#include "common.h"
#include "core2/1EC8070.h"

typedef struct {
    s32 (*unk0)();
    s32 (*unk4)();
} Struct_8012AB70_Funcs;

typedef struct {
    u8 unk0;
    u8 unk1;
    s16 unk2;
    Struct_8012AB70_Funcs *(*unk4)();
    f32 unk8[3];
    f32 unk14;
    s16 unk18;
    s16 unk1A;
    f32 unk1C[3];
    f32 unk28;
    s16 unk2C;
    s16 unk2E;
} Struct_8012AB70;

typedef struct { u8 v; u8 pad[0x2F]; } Struct_8012AB71;
typedef struct { s16 v; u8 pad[0x2E]; } Struct_8012AB72;
typedef struct { Struct_8012AB70_Funcs *(*v)(); u8 pad[0x2C]; } Struct_8012AB74;
typedef struct { f32 v[3]; u8 pad[0x24]; } Struct_8012AB78;

extern Struct_8012AB70 D_8012AB70[];
extern Struct_8012AB71 D_8012AB71[];
extern Struct_8012AB72 D_8012AB72[];
extern Struct_8012AB74 D_8012AB74[];
extern Struct_8012AB78 D_8012AB78[];

void func_800FC63C(u32, u32);
void func_800CB534(s32, s32, s32);
void func_800CB698(s32, s32);

s32 func_800CB3E0(s32 arg0) {
    return D_8012AB71[arg0].v;
}

f32 func_800CB3FC(s32 arg0, f32 *arg1, s32 *arg2) {
    ml_vec3f_copy(arg1, D_8012AB70[arg0].unk1C);
    *arg2 = D_8012AB70[arg0].unk2C;
    return D_8012AB70[arg0].unk28;
}

f32 func_800CB45C(s32 arg0, f32 *arg1, s32 *arg2, s32 *arg3) {
    ml_vec3f_copy(arg1, D_8012AB70[arg0].unk8);
    *arg2 = D_8012AB70[arg0].unk18;
    *arg3 = D_8012AB70[arg0].unk1A;
    return D_8012AB70[arg0].unk14;
}

s32 func_800CB4D0(s32 arg0, Struct_8012AB70_Funcs *(*arg1)(), s32 arg2) {
    Struct_8012AB70 *s = &D_8012AB70[arg0];

    if (s->unk1 == 0) {
        s->unk1 = 1;
        s->unk4 = arg1;
        s->unk2 = arg2;
        return 1;
    }
    return 0;
}

s32 func_800CB518(s32 arg0) {
    return D_8012AB72[arg0].v;
}

void func_800CB534(s32 arg0, s32 arg1, s32 arg2) {
    D_8012AB70[arg0].unk4()->unk4(arg0, arg1, arg2, D_8012AB70[arg0].unk1A);
}

void func_800CB598(s32 arg0, s32 arg1, s32 arg2) {
    func_800CB698(arg0, 4);
    func_800CB534(arg0, arg1, arg2);
}

void func_800CB5D4(s32 arg0, s32 arg1, s32 arg2) {
    func_800CB698(arg0, 3);
    func_800CB534(arg0, arg1, arg2);
}

void func_800CB610(void) {
}

void func_800CB618(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        D_8012AB70[i].unk0 = i;
        D_8012AB70[i].unk1 = 0;
        D_8012AB70[i].unk4 = NULL;
        D_8012AB70[i].unk14 = 0.0f;
        ml_vec3f_clear(D_8012AB78[i].v);
    }
}

void func_800CB698(s32 arg0, s32 arg1) {
    D_8012AB71[arg0].v = arg1;
}

void func_800CB6B4(s32 arg0, f32 *arg1, f32 arg2, s32 arg3) {
    ml_vec3f_copy(D_8012AB70[arg0].unk1C, arg1);
    D_8012AB70[arg0].unk28 = arg2;
    D_8012AB70[arg0].unk2C = arg3;
}

void func_800CB70C(s32 arg0) {
    ml_vec3f_copy(D_8012AB70[arg0].unk1C, D_8012AB70[arg0].unk8);
    D_8012AB70[arg0].unk28 = D_8012AB70[arg0].unk14;
    D_8012AB70[arg0].unk2C = D_8012AB70[arg0].unk18;
    D_8012AB70[arg0].unk2E = D_8012AB70[arg0].unk1A;
}

void func_800CB764(s32 arg0, f32 *arg1, f32 arg2, s32 arg3, s32 arg4) {
    ml_vec3f_copy(D_8012AB70[arg0].unk8, arg1);
    D_8012AB70[arg0].unk14 = arg2;
    D_8012AB70[arg0].unk18 = arg3;
    D_8012AB70[arg0].unk1A = arg4;
}

s32 func_800CB7C4(s32 arg0, f32 *arg1, f32 *arg2) {
    s32 ret;

    ret = D_8012AB74[arg0].v()->unk0(arg0, arg1, arg2);
    if (ret == 2) {
        func_800FC63C(0xE, 0x7FFF);
    }
    return ret;
}
