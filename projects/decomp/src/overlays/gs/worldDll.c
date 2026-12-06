#include "common.h"
#include "gs/maker.h"

/* GsWorld: the s16/u16 world-state block at D_80132DC0 (0x10 bytes) */
typedef struct {
    /* 0x0 */ s16 unk0;
    /* 0x2 */ u16 unk2;
    /* 0x4 */ s32 unk4;
    /* 0x8 */ s16 unk8;
    /* 0xA */ s16 padA;
    /* 0xC */ s16 padC;
    /* 0xE */ s16 unkE;
} GsWorld;

/* core functions (plain names) */
extern void func_8001A2B0(void);
extern void func_800A5104(s32, s32);
extern void func_800C2A5C(s32, s32);
extern void func_800FE8BC(s32, s32);
extern void func_800C7574(s32, s32);
extern void func_800B5654(s32, s32);
extern void func_800EA148(s32);
extern void func_800C00E0(void);
extern void func_800C7500(void);
extern void func_800D8800(void);
extern void func_800D743C(void);
extern void func_800A5CC4(void);
extern void func_800D8898(void);
extern void func_800F732C(void);
extern void func_800B5E04(void);
extern void func_800FA660(void);
extern void func_800E1748(void);
extern void func_800A5630(void);
extern void func_800B5AD4(void);
extern void func_800B5824(void);
extern void func_800B5054(void);
extern void func_800B7CC4(void);
extern void func_800BD5DC(void);
extern void func_800CB9AC(void);
extern void func_800C5770(void);
extern void func_800BF420(void);
extern void func_800BFCB4(void);
extern void func_800C90D0(void);
extern void func_800BFF28(void);
extern void func_80100610(void);
extern void func_80100B4C(void);
extern void func_800C7A60(void);
extern void func_800AB9D0(void);
extern void func_800FFDBC(void);
extern void func_8010D89C(void);
extern void func_800E4CE8(void);
extern void func_800E9774(void);
extern void func_800C6A60(void);
extern void func_800D2E4C(void);
extern void func_800EBC04(void);
extern void func_800FF038(u16);
extern void func_800DBB24(void);
extern void func_800E8B04(void);
extern void func_800D2970(void);
extern void func_800E86DC(void);
extern void func_800BC8A0(void);
extern void func_800A9EC0(s32);
extern void func_800BC690(void);
extern void func_800E829C(void);
extern void func_800E8A60(void);
extern void func_800EA334(s32);
extern void func_800EA34C(s32);
extern void func_800D9FFC(void);
extern void func_800A5320(void);
extern void func_800D298C(void);
extern void func_800A5AB0(void);
extern void func_8010052C(void);
extern void func_80100B3C(void);
extern void func_800C6A68(void);
extern void func_800C90AC(void);
extern void func_800BF444(void);
extern void func_800C5778(void);
extern void func_800D8870(void);
extern void func_800A5C04(void);
extern void func_800EBB94(void);
extern void func_800E9728(void);
extern void func_800C7A58(void);
extern void func_800A55E0(void);
extern void func_800B5028(void);
extern void func_800B5884(void);
extern void func_800B5B04(void);
extern void func_800B7D14(void);
extern void func_800BFCBC(void);
extern void func_800BFF4C(void);
extern void func_800AB980(void);
extern void func_800CB988(void);
extern void func_800BD570(void);
extern void func_800FA010(void);
extern void func_800BF68C(void);
extern void func_800D2CD0(void);
extern void func_800D5250(void);
extern void func_800C00BC(void);
extern void func_800DA048(void);
extern void func_800D7418(void);
extern void func_8010D790(void);
extern void func_800A5C28(void);
extern void func_800F73C4(s32);
extern void func_800E1788(void);
extern void func_800FE740(void);
extern void func_800C73A4(void);
extern void func_800A5124(s32);
extern void func_800B5DFC(void);
extern void func_800A5C94(void);
extern void func_800D8800(void);
extern void func_800BDC68(s32);
extern void func_800C90F4(s32);
extern void func_800BDC90(s32);

/* overlay call stubs (underscore names) */
extern void _sufade_entrypoint_2(void);
extern void _subaddierouteDll_entrypoint_0(void);
extern void _glcutDll_entrypoint_5(void);
extern void _chbounce_entrypoint_1(void);
extern void _gcgoto_entrypoint_12(void);
extern void _idworldmake_entrypoint_3(void);
extern void _sulights_entrypoint_8(void);
extern void _gldialog_entrypoint_3(void);
extern s32 _gcsectionDll_entrypoint_2(s32);
extern void _idworldmake_entrypoint_4(void);
extern void _gcwater_entrypoint_0(void);
extern void _gldialog_entrypoint_2(void);
extern void _gcgoto_entrypoint_13(void);
extern void _glintrosyncDll_entrypoint_6(s32);
extern void _glhittableDll_entrypoint_0(void);
extern s32 _gcstatusDll_entrypoint_11(void);
extern void _chbounce_entrypoint_0(void);
extern void _glcutDll_entrypoint_4(void);
extern void _gccollectDll_entrypoint_5(s32);
extern File* _gsmaker_entrypoint_2(s32);
extern void _gsmaker_entrypoint_0(File*);
extern s32 _gsmaker_entrypoint_16(File*, s32);
extern void _cadbio_entrypoint_0(File*);

/* same-overlay calls */
extern void gsworldDll_entrypoint_0(GsWorld *, s32);
extern void gsworldDll_entrypoint_1(GsWorld *);
extern void func_8080054C_gsworldDll(s32, s32, s32);

void gsworldDll_entrypoint_0(GsWorld *arg0, s32 arg1) {
    File *file;

    func_8001A2B0();
    file = _gsmaker_entrypoint_2((s32)arg0);
    while (!_gsmaker_entrypoint_16(file, 0)) {
        if (_gsmaker_entrypoint_16(file, 2)) {
        } else if (_gsmaker_entrypoint_16(file, 1)) {
            func_800BDC68((s32)file);
        } else if (_gsmaker_entrypoint_16(file, 4)) {
            func_800C90F4((s32)file);
        } else if (_gsmaker_entrypoint_16(file, 5)) {
        } else if (_gsmaker_entrypoint_16(file, 6)) {
            _cadbio_entrypoint_0(file);
        } else if (_gsmaker_entrypoint_16(file, 7)) {
            func_800BDC90((s32)file);
        }
    }
    _gsmaker_entrypoint_0(file);
}

void gsworldDll_entrypoint_1(GsWorld *arg0) {
    _gccollectDll_entrypoint_5((s32)arg0);
    func_800EA148(3);
    func_800C00E0();
    _sufade_entrypoint_2();
    _subaddierouteDll_entrypoint_0();
    func_800C7500();
    func_800D8800();
    func_800D743C();
    func_800A5CC4();
    func_800D8898();
    _glcutDll_entrypoint_5();
    func_800F732C();
    func_800B5E04();
    func_800FA660();
    _chbounce_entrypoint_1();
    func_800E1748();
    func_800A5630();
    func_800B5AD4();
    func_800B5824();
    func_800B5054();
    func_800B7CC4();
    _gcgoto_entrypoint_12();
    func_800BD5DC();
    func_800CB9AC();
    func_800C5770();
    func_800BF420();
    func_800BFCB4();
    func_800C90D0();
    func_800BFF28();
    _idworldmake_entrypoint_3();
    func_80100610();
    func_80100B4C();
    _sulights_entrypoint_8();
    func_800C7A60();
    func_800AB9D0();
    func_800FFDBC();
    func_8010D89C();
    func_800E4CE8();
    func_800E9774();
    func_800C6A60();
    func_800D2E4C();
    func_800EBC04();
    _gldialog_entrypoint_3();
    func_800FF038(arg0->unk2);
    func_800DBB24();
    func_800E8B04();
    func_800D2970();
    func_800E86DC();
    func_800BC8A0();
}

void gsworldDll_entrypoint_2(GsWorld *arg0, s32 arg1, s32 arg2, s32 arg3) {
    arg0->unkE = arg0->unk2;
    arg0->unk0 = 3;
    arg0->unk2 = arg1;
    arg0->unk4 = _gcsectionDll_entrypoint_2(arg1);
    arg0->unk8 = arg2;
    func_800A9EC0(arg1);
    func_800D8800();
    func_800BC690();
    func_800E829C();
    func_800E8A60();
    func_800EA334(1);
    func_800EA34C(1);
    func_800D9FFC();
    func_800A5320();
    func_800D298C();
    func_800A5AB0();
    func_8010052C();
    func_80100B3C();
    func_800C6A68();
    _idworldmake_entrypoint_4();
    func_800C90AC();
    func_800BF444();
    _gcwater_entrypoint_0();
    func_800C5778();
    _gldialog_entrypoint_2();
    func_800D8870();
    func_800A5C04();
    func_800EBB94();
    func_800E9728();
    _gcgoto_entrypoint_13();
    func_800C7A58();
    func_800A55E0();
    func_800B5028();
    func_800B5884();
    func_800B5B04();
    func_800B7D14();
    func_800BFCBC();
    func_800BFF4C();
    func_800AB980();
    func_800CB988();
    func_800BD570();
    func_800FA010();
    if (arg3 != 0xF) {
        gsworldDll_entrypoint_0((GsWorld *)arg1, arg3);
    }
    func_800BF68C();
    func_800D2CD0();
    func_800D5250();
    func_800C00BC();
    func_800DA048();
    _glintrosyncDll_entrypoint_6(arg1);
    func_800D7418();
    _glhittableDll_entrypoint_0();
    func_8010D790();
    func_800A5C28();
    func_800F73C4(_gcstatusDll_entrypoint_11());
    func_800E1788();
    func_800FE740();
    func_800C73A4();
    _chbounce_entrypoint_0();
    func_800A5124(arg0->unk8);
    func_800B5DFC();
    func_800A5C94();
    _glcutDll_entrypoint_4();
}

void gsworldDll_entrypoint_3(GsWorld *arg0, s32 arg1) {
    func_8001A2B0();
    func_800A5104(arg0->unk0, arg1);
    func_800C2A5C(arg0->unk0, arg1);
    func_800FE8BC(arg0->unk0, arg1);
    func_800C7574(arg0->unk0, arg1);
    func_800B5654(arg0->unk0, arg1);
    arg0->unk0 = arg1;
}

void func_8080054C_gsworldDll(s32 arg0, s32 arg1, s32 arg2) {
}

void gsworldDll_entrypoint_4(GsWorld *arg0) {
    func_8080054C_gsworldDll(1, arg0->unk2, (s32)"world.gs");
}
