#include "common.h"
#include "core1/1E2B200.h"
#include "core2/1EB3750.h"
#include "core2/1EC8070.h"
#include "core2/1ED8C80.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC7B0.h"
#include "core2/1EDCA30.h"
#include "core2/1EE27C0.h"
#include "su/baddiefade.h"

typedef struct {
    s16 unk0;
    u8 unk2;
    u8 unk3;
    u16 unk4_15 : 1;
    u16 unk4_0 : 15;
    s16 unk6;
} DoorMakeEntry;

typedef struct {
    u32 unk0;
    s16 unk4;
    u8 pad6[2];
    u8 unk8_2 : 6;
    u8 unk8_0 : 2;
    u8 pad9;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10[3];
    s16 unk16[3];
    s16 unk1C;
    DoorMakeEntry unk1E[2];
    u8 unk2E[6];
    u8 unk34[10];
    u8 unk3E[10];
} DoorMakeMem;

void *func_80800000_chdoormake(Actor *this, s32 arg1, s32 arg2, s32 arg3);
void func_808000B8_chdoormake(Actor *this);
int func_808008C4_chdoormake(Actor *this);
void ml_translateAngleDist_3D(f32 *arg0, f32 pitchAngle, f32 yawAngle, f32 dist);
void func_80103014(Actor *arg0);

void *func_80800000_chdoormake(Actor *this, s32 arg1, s32 arg2, s32 arg3) {
    DoorMakeMem *mem = (DoorMakeMem *)func_80100074(this, 0, 0x48);
    s32 i;

    mem->unk8_2 = arg1;
    mem->unk0 = arg2;
    mem->unk4 = arg3;
    mem->unkA = 0x200;
    mem->unkC = 0;
    mem->unkE = 0;
    for (i = 0; i < 2; i++) {
        mem->unk1E[i].unk4_15 = 0;
        mem->unk1E[i].unk2 = 0;
    }
    if (arg2 & 4) {
        func_80103110(this, 1);
    }
    return mem;
}

void func_808000B8_chdoormake(Actor *this) {
    DoorMakeMem *mem = (DoorMakeMem *)actor_getAdditionalMem(this, 0);

    switch (this->unk70_10) {
        case 4:
            if (mem->unk0 & 0x800) {
                func_8010A624(this);
            }
            if (mem->unk0 & 0x2000) {
                this->unk64_16 = 0;
            }
            break;
        case 1:
            if (mem->unk0 & 0x800) {
                func_8010A63C(this);
            }
            if (mem->unk0 & 0x2000) {
                this->unk64_16 = 1;
            }
            break;
    }
}

s32 chdoormake_entrypoint_0(Actor *this, f32 arg1, s32 arg2, s32 arg3) {
    DoorMakeMem *mem = func_80800000_chdoormake(this, 1, arg2, arg3);

    mem->unk10[0] = ml_normalizeAngle_f(this->rotation[1] + arg1);
    mem->unk10[1] = this->rotation[1];
    if (func_808008C4_chdoormake(this) || this->unk70_10 == 4) {
        if (arg2 & 1) {
            actor_mark_delete(this);
            return 0;
        }
        this->rotation[1] = mem->unk10[0];
        func_80101FDC(this, 4);
        func_808000B8_chdoormake(this);
        return 2;
    }
    func_808000B8_chdoormake(this);
    return 1;
}

s32 chdoormake_entrypoint_1(Actor *this, f32 arg1, s32 arg2, s32 arg3) {
    DoorMakeMem *mem = func_80800000_chdoormake(this, 3, arg2, arg3);

    mem->unk10[0] = ml_normalizeAngle_f(this->rotation[0] + arg1);
    mem->unk10[1] = this->rotation[0];
    if (func_808008C4_chdoormake(this) || this->unk70_10 == 4) {
        if (arg2 & 1) {
            actor_mark_delete(this);
            return 0;
        }
        this->rotation[0] = mem->unk10[0];
        func_80101FDC(this, 4);
        func_808000B8_chdoormake(this);
        return 2;
    }
    func_808000B8_chdoormake(this);
    return 1;
}

s32 chdoormake_entrypoint_2(Actor *this, f32 arg1, f32 arg2, f32 arg3, s32 arg4, s32 arg5) {
    DoorMakeMem *mem;
    f32 sp28[3];
    f32 dist;

    mem = func_80800000_chdoormake(this, 4, arg4, arg5);
    ml_vec3f_to_vec3s(mem->unk10, this->position);
    ml_vec3f_copy(sp28, this->position);
    ml_translateAngleDist_3D(sp28, arg2, arg1, arg3);
    ml_vec3f_to_vec3s(mem->unk16, sp28);
    dist = ml_vec3f_distance(this->position, sp28);
    mem->unk1C = dist / (func_80103EAC(this) * 6.2831855f) * -360.0f * 256.0f;
    if (func_808008C4_chdoormake(this) || this->unk70_10 == 4) {
        if (arg4 & 1) {
            actor_mark_delete(this);
            return 0;
        }
        ml_vec3f_copy(this->position, sp28);
        this->rotation[2] = mem->unk1C * 0.00390625f;
        func_80101FDC(this, 4);
        func_80103014(this);
        func_808000B8_chdoormake(this);
        return 2;
    }
    func_808000B8_chdoormake(this);
    return 1;
}

s32 chdoormake_entrypoint_3(Actor *this, f32 arg1, f32 arg2, f32 arg3, s32 arg4, s32 arg5) {
    DoorMakeMem *mem;
    f32 sp28[3];

    mem = func_80800000_chdoormake(this, 2, arg4, arg5);
    ml_vec3f_to_vec3s(mem->unk10, this->position);
    ml_vec3f_copy(sp28, this->position);
    ml_translateAngleDist_3D(sp28, arg2, arg1, arg3);
    ml_vec3f_to_vec3s(mem->unk16, sp28);
    if (func_808008C4_chdoormake(this) || this->unk70_10 == 4) {
        if (arg4 & 1) {
            actor_mark_delete(this);
            return 0;
        }
        ml_vec3f_copy(this->position, sp28);
        func_80101FDC(this, 4);
        func_80103014(this);
        func_808000B8_chdoormake(this);
        return 2;
    }
    func_808000B8_chdoormake(this);
    return 1;
}

s32 chdoormake_entrypoint_4(Actor *this, s32 arg1, s32 arg2) {
    func_80800000_chdoormake(this, 5, arg1, arg2);
    if (func_808008C4_chdoormake(this) || this->unk70_10 == 4) {
        if (arg1 & 1) {
            actor_mark_delete(this);
            return 0;
        }
        _subaddiefade_entrypoint_1(this, 0);
        func_80101FDC(this, 4);
        func_808000B8_chdoormake(this);
        return 2;
    }
    func_808000B8_chdoormake(this);
    return 1;
}

void chdoormake_entrypoint_5(Actor *this, f32 arg1) {
    DoorMakeMem *mem = (DoorMakeMem *)actor_getAdditionalMem(this, 0);
    mem->unkA = 256.0f * arg1;
}

void chdoormake_entrypoint_6(Actor *this, f32 arg1) {
    DoorMakeMem *mem = (DoorMakeMem *)actor_getAdditionalMem(this, 0);
    mem->unkC = 256.0f * arg1;
}

void chdoormake_entrypoint_7(Actor *this, f32 arg1) {
    DoorMakeMem *mem = (DoorMakeMem *)actor_getAdditionalMem(this, 0);
    mem->unkE = 256.0f * arg1;
}

void rare_memcpy(void *dst, void *src, int length);
extern u8 D_808009A0_chdoormake[];
extern u8 D_80800A0C_chdoormake[];
extern u8 D_80800AC0_chdoormake[];

void chdoormake_entrypoint_8(Actor *this, s32 arg1) {
    DoorMakeMem *mem;

    mem = (DoorMakeMem *)actor_getAdditionalMem(this, 0);
    rare_memcpy(mem->unk2E, D_808009A0_chdoormake + arg1 * 6, 6);
    rare_memcpy(mem->unk34, D_80800A0C_chdoormake + arg1 * 10, 10);
    rare_memcpy(mem->unk3E, D_80800AC0_chdoormake + arg1 * 10, 10);
}

void chdoormake_entrypoint_9(Actor *this, s32 arg1, u16 arg2, s32 arg3) {
    DoorMakeMem *mem = (DoorMakeMem *)actor_getAdditionalMem(this, 0);
    DoorMakeEntry *e = &mem->unk1E[arg1];
    e->unk3 = arg2;
    e->unk0 = arg3;
    e->unk4_15 = 1;
    e->unk4_0 = 0;
}

void chdoormake_entrypoint_10(Actor *this, s32 arg1, s32 arg2) {
    DoorMakeMem *mem = (DoorMakeMem *)actor_getAdditionalMem(this, 0);
    mem->unk1E[arg1].unk4_0 = arg2;
}

void chdoormake_entrypoint_11(Actor *this, s32 arg1, f32 arg2) {
    DoorMakeMem *mem = (DoorMakeMem *)actor_getAdditionalMem(this, 0);
    mem->unk1E[arg1].unk6 = 256.0f * arg2;
}

int func_808008C4_chdoormake(Actor *this) {
    DoorMakeMem *mem = (DoorMakeMem *)actor_getAdditionalMem(this, 0);

    if (mem->unk4 == -1) {
        return 0;
    }
    if (mem->unk0 & 0x10) {
        return flag_getValue(mem->unk4) == 0;
    }
    return flag_getValue(mem->unk4) && flag_getValue(0x9CC);
}

void chdoormake_entrypoint_12(Actor *this, s32 arg1, u16 arg2) {
    DoorMakeMem *mem = (DoorMakeMem *)actor_getAdditionalMem(this, 0);
    mem->unk1E[arg1].unk2 = arg2;
}
