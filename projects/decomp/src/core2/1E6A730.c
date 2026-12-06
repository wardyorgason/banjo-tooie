#include "core2/1E6A730.h"
#include "core2/1E93440.h"

typedef struct ba_swim_s {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 unkF;
    f32 unk10;
    f32 unk14;
    f32 unk18[3];
    f32 unk24;
    f32 unk28[3];
} BaSwim;

s32 func_80090E40(void)
{
	return 0x18;
}

extern f32 D_80124D00;
extern f32 D_80124D04;
extern s32 D_80117DB0[];

s32 activePlayer_getTransformation(void);
void func_80092DE4(PlayerState*, f32*);
void func_80092E5C(PlayerState*, f32*);
s32 func_8009FBB0(PlayerState*, f32*, f32);
s32 func_800BABB8(s32, f32*, f32*, f32, s32*);
void func_8009DF94(PlayerState*, s32, f32, s32);
f32 rand_fBounded(f32, f32);
f32 rand_f(void);
s32 rand_iBounded(s32, s32);

void func_80090E48(PlayerState* self)
{
    f32 sp34[3];
    BaSwim* swim;

    if (((BaSwim*)self->unk30)->unkD == 0 || activePlayer_getTransformation() != 1) {
        func_80092E5C(self, sp34);
    } else {
        func_80092DE4(self, sp34);
    }
    func_800BABB8(func_8009FBB0(self, sp34, 0.0f), NULL, NULL, 1.0f, D_80117DB0);
    swim = (BaSwim*)self->unk30;
    if (swim->unkF != 0 && swim->unk0 == 0.0f) {
        swim->unk0 = D_80124D00;
        func_8009DF94(self, 0x3ED, rand_fBounded(0.5f, D_80124D04), 0x1770);
    }
}

extern f32 D_80124D08;
extern f32 D_80124D0C;
extern f32 D_80124D10;
extern f32 D_80124D14;
extern f32 D_80124D18;
extern f32 D_80124D1C;

void func_80090F38(PlayerState* self)
{
    f32 r;

    ((BaSwim*)self->unk30)->unk8 = 0.0f;
    r = rand_f();
    if (r < 0.5f) {
        ((BaSwim*)self->unk30)->unk4 = rand_fBounded(D_80124D08, D_80124D0C);
        ((BaSwim*)self->unk30)->unkC = 1;
    } else if (r < D_80124D10) {
        ((BaSwim*)self->unk30)->unk4 = rand_fBounded(D_80124D14, 1.0f);
        ((BaSwim*)self->unk30)->unkC = rand_iBounded(1, 4);
    } else {
        ((BaSwim*)self->unk30)->unk4 = rand_fBounded(D_80124D18, D_80124D1C);
        ((BaSwim*)self->unk30)->unkC = rand_iBounded(6, 15);
    }
}

void func_80091030(PlayerState* self)
{
    ((BaSwim*)self->unk30)->unk8 = 0.0f;
    ((BaSwim*)self->unk30)->unk4 = 0.0f;
    ((BaSwim*)self->unk30)->unkC = 1;
}

void func_80091054(PlayerState* self)
{

}

void func_8009105C(PlayerState* self)
{
    ((BaSwim*)self->unk30)->unkC = 0;
    ((BaSwim*)self->unk30)->unk4 = 2.0f;
    ((BaSwim*)self->unk30)->unkE = 0;
    ((BaSwim*)self->unk30)->unk10 = 0.0f;
    ((BaSwim*)self->unk30)->unk14 = 0.0f;
    ((BaSwim*)self->unk30)->unkF = 1;
    func_800910BC(self, 1);
}

void func_800910BC(PlayerState* self, s32 arg1)
{
    if (((BaSwim*)self->unk30)->unkE == 4) {
        ((BaSwim*)self->unk30)->unk4 = 0.0f;
        ((BaSwim*)self->unk30)->unkC = 0;
        ((BaSwim*)self->unk30)->unk14 = 0.0f;
        ((BaSwim*)self->unk30)->unk10 = ((BaSwim*)self->unk30)->unk14;
    }
    ((BaSwim*)self->unk30)->unkE = arg1;
}

void func_80091104(PlayerState* self, s32 arg1)
{
    ((BaSwim*)self->unk30)->unkF = arg1;
}

extern f32 D_80124D20;
extern f32 D_80124D24;

s32 timer_reachedZero(f32*);
s32 func_800F40EC(PlayerState*);
f32 time_getDelta(void);

void func_80091110(PlayerState* self)
{
    f32 delta;

    timer_reachedZero((f32*)self->unk30);
    if (func_800F40EC(self) == 2 && ((BaSwim*)self->unk30)->unkE != 4) {
        delta = time_getDelta();
        if (((BaSwim*)self->unk30)->unkC != 0) {
            ((BaSwim*)self->unk30)->unk8 -= delta;
            if (((BaSwim*)self->unk30)->unk8 < 0.0f) {
                ((BaSwim*)self->unk30)->unk8 = rand_fBounded(D_80124D20, D_80124D24);
                ((BaSwim*)self->unk30)->unkC--;
                func_80090E48(self);
            }
        }
        ((BaSwim*)self->unk30)->unk4 -= delta;
        if (0.0f < ((BaSwim*)self->unk30)->unk4) {
            return;
        }
        if (((BaSwim*)self->unk30)->unkE == 3) {
            func_80091030(self);
        } else {
            func_80090F38(self);
        }
        if (((BaSwim*)self->unk30)->unkE == 2) {
            ((BaSwim*)self->unk30)->unkD = 1;
        } else if (0.5f <= rand_f()) {
            ((BaSwim*)self->unk30)->unkD = 0;
        } else {
            ((BaSwim*)self->unk30)->unkD = 1;
        }
    }
}

extern f32 D_80124D28;
extern f32 D_80124D2C;
extern f32 D_80124D30;
extern f32 D_80124D34;

f32 ml_map_f(f32, f32, f32, f32, f32);
void func_80092C90(PlayerState*, f32*, s32);

void func_80091290(PlayerState* self, f32 arg1, s32 arg2, s32 arg3)
{
    f32 sp54;
    f32 sp48[3];
    s32 s2;
    s32 handle;
    f32 tmp;

    sp54 = ml_map_f(arg1, 5.0f, 20.0f, 4.0f, D_80124D28);
    func_80092C90(self, sp48, arg3);
    ((BaSwim*)self->unk30)->unk10 += arg1 * time_getDelta();
    s2 = (s32)((BaSwim*)self->unk30)->unk10;
    ((BaSwim*)self->unk30)->unk10 -= (f32)s2;
    handle = func_8009FBB0(self, sp48, 40.0f);
    func_800BA930((unkStruct800BA198*)handle, -60, -50, -60, 60, 100, 60);
    if (arg2 != 0) {
        func_800BA6B0(handle, -50, -70, -50, 50, 70, 50);
        tmp = D_80124D2C;
        func_800BA7C4((unkStruct800BA198*)handle, tmp, 0.1f);
        func_800BA7FC((unkStruct800BA198*)handle, 0.2f, 0.22f);
    } else {
        func_800BA7C4((unkStruct800BA198*)handle, D_80124D30, D_80124D30);
        func_800BA7FC((unkStruct800BA198*)handle, D_80124D34, D_80124D34);
    }
    func_800BA8F8((unkStruct800BA198*)handle, sp54, sp54);
    for (arg3 = 0; arg3 < s2; arg3++) {
        func_800BA22C(handle, 1);
    }
    if (3.0f < arg1) {
        arg1 = ml_map_f(arg1, 3.0f, 60.0f, 3.0f, 8.0f);
    }
    ((BaSwim*)self->unk30)->unk14 += arg1 * time_getDelta();
    s2 = (s32)((BaSwim*)self->unk30)->unk14;
    ((BaSwim*)self->unk30)->unk14 -= (f32)s2;
}

void func_800914FC(PlayerState* self, f32 arg1, s32 arg2)
{
    func_80091290(self, arg1, arg2, 4);
}
