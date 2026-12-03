#include "common.h"
#include "core2/1E9A960.h"
#include "core2/1EB3750.h"
#include "core2/1EB57A0.h"
#include "core2/1ECB0F0.h"
#include "core2/1EDFED0.h"
#include "core2/1EE92B0.h"

extern s16 D_80801478_indrv_audio[];
extern s32 func_8008FFE8(void);
void func_800C3AE0(u8, f32);

void func_80800000_indrv_audio(Unk80132ED0 *arg0, s32 arg1, s16 *arg2)
{
    f32 sp3C[3];
    u8 id;
    f32 sp2C[3];
    f32 sp20[3];

    if (arg1 >= 0) {
        func_800DBEFC((UNKfunc_800DBEB0_ARG0 *)arg0->unk4, arg1, sp3C);
    } else {
        ml_vec3s_to_vec3f(sp3C, &arg0->unk0->unk4);
    }
    id = func_800C4350(0, sp3C, D_80801478_indrv_audio);
    func_800C4350(id, sp3C, arg2);
    func_8010FFB0(func_8008FFE8(), (s32)sp2C, (s32)sp20);
    if (!func_800F20BC(sp20[1], func_800F1DF4(sp3C, sp2C), 50.0f)) {
        func_800C3AE0(id, 0.25f);
    }
    func_800C3BDC(id);
}

void func_808000BC_indrv_audio(s32 arg0, s16 *arg1)
{
    u8 id;

    id = func_800C4350(0, 0, D_80801478_indrv_audio);
    func_800C4350(id, 0, arg1);
    func_800C3BDC(id);
}

typedef struct {
    u16 unk0;
    u16 pad2;
    s16 *unk4;
} DrvAudioEntry;

extern DrvAudioEntry D_808014A4_indrv_audio[];

void indrv_audio_entrypoint_0(Unk80132ED0 *arg0, s32 arg1, s32 arg2)
{
    s32 i;

    for (i = 0; i < 181; i++) {
        if (arg1 == D_808014A4_indrv_audio[i].unk0) {
            switch (arg2) {
            case -3:
                if (func_80106790(arg0)->unk7C_12) {
                    func_80800000_indrv_audio(arg0, -2, D_808014A4_indrv_audio[i].unk4);
                }
                break;
            case -2:
                func_808000BC_indrv_audio(arg0, D_808014A4_indrv_audio[i].unk4);
                break;
            case -4:
                if (flag_getValue(0xE)) {
                    func_80800000_indrv_audio(arg0, -1, D_808014A4_indrv_audio[i].unk4);
                }
                break;
            default:
                func_80800000_indrv_audio(arg0, arg2, D_808014A4_indrv_audio[i].unk4);
                break;
            }
        }
    }
}
