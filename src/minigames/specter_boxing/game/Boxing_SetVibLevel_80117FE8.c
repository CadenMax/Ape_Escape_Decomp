#include "ctx.h"
#include "boxer.h"

typedef struct Pad22 {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    u8 pad[0x1E];
} Pad22;

typedef struct Msg {
    u8 b0;
    u8 b1;
} Msg;

extern s16 D_800BCF38_vibLevel[2];
extern s16 D_800BCF28_padState[2];
extern Pad22 D_8016A3A0_padBufs[];
extern s16 D_800BCF1C_loadedModel[2];
extern Msg D_8012EE60_bxsaruRecord[];
extern u8 D_8014B7A0_boxerModelBufs[][0x7400];
extern s32 D_800BCE00_options;
extern u8 *D_800BCE8C_curOt;
extern u8 *D_800BCE90_curOt2;
extern u16 D_800BCE04_gameFlags;
extern s16 D_800BCF46_notPaused;
extern u8 *D_800BCE4C_hudOt;
extern u16 D_800BCDFC_frameCount;
extern u16 D_800BCE16_sceneTimer;
extern Boxer D_80146380_boxers[];

extern void Boxing_DrawScene_801027E0(s32, s32);
extern void Boxing_DrawHud_80103A20(s32);
extern void func_80104D08(s32);
extern void Boxing_StepAnimScript_8010A02C(Boxer *);
extern void Boxing_DrawParticles_8010C420(s32);
extern void Boxing_LoadFile_801112FC(void *, void *);
extern void Boxing_BeginFrame_801135E8(s32);
extern void func_80119B08(u8 *, s32);
extern void func_8011C408(u8 *, u8 *, u8 *);
extern void Boxing_ApplySoundMode_8011218C(void);
extern void Boxing_UpdateFight_80114818(void);
extern void Boxing_CameraOrbit_8010BC14(void);
extern void Boxing_UpdateParticles_80110394(void);
extern void Boxing_UpdateVibration_80113188(void);
extern void Boxing_UpdateCrowdNoise_8010D8FC(void);

void Boxing_SetVibLevel_80117FE8(s16 i, s16 v) {
    D_800BCF38_vibLevel[i] = v;
}

s32 func_80118000(s32 i) {
    i &= 1;
    if (D_800BCF28_padState[i] != 2) {
        return 0;
    }
    return ~((D_8016A3A0_padBufs[i].b2 << 8) | D_8016A3A0_padBufs[i].b3);
}

void func_80118050(s16 n) {
    for (; n != 0; n--) {
        Boxing_BeginFrame_801135E8(0);
    }
}

void func_80118094(s16 i, s16 v) {
    if (D_800BCF1C_loadedModel[i] != v) {
        D_800BCF1C_loadedModel[i] = v;
        D_8012EE60_bxsaruRecord[0].b0 = 0;
        D_8012EE60_bxsaruRecord[0].b1 = v;
        Boxing_LoadFile_801112FC(D_8012EE60_bxsaruRecord, D_8014B7A0_boxerModelBufs[i]);
    }
}

void func_8011810C(void) {
    Boxing_ApplySoundMode_8011218C();
}

void func_8011812C(void) {
    D_800BCE00_options = 0x10003;
}

s32 func_80118140(void) {
    Boxing_BeginFrame_801135E8(1);
    func_80119B08(D_800BCE8C_curOt, 0x400);
    func_80119B08(D_800BCE90_curOt2, 0x400);
    D_800BCE04_gameFlags &= 0xDFFF;
    Boxing_UpdateFight_80114818();
    Boxing_CameraOrbit_8010BC14();
    Boxing_DrawScene_801027E0(D_800BCF46_notPaused, 2);
    Boxing_DrawParticles_8010C420(D_800BCF46_notPaused);
    func_80104D08(D_800BCF46_notPaused);
    func_8011C408(D_800BCE4C_hudOt + 0x10, D_800BCE8C_curOt, D_800BCE8C_curOt + 0xBFC);
    return 0;
}

s32 func_801181D0(void) {
    Boxing_BeginFrame_801135E8(1);
    func_80119B08(D_800BCE8C_curOt, 0x400);
    func_80119B08(D_800BCE90_curOt2, 0x400);
    {
        u16 f = D_800BCE04_gameFlags;
        u16 a = D_800BCDFC_frameCount;
        u16 b = D_800BCE16_sceneTimer;
        f &= 0xDFFF;
        D_800BCE04_gameFlags = f;
        D_800BCDFC_frameCount = a + 1;
        D_800BCE16_sceneTimer = b + 1;
        D_800BCE04_gameFlags = f & 0xDFDF;
    }
    Boxing_StepAnimScript_8010A02C(D_80146380_boxers);
    Boxing_UpdateParticles_80110394();
    Boxing_UpdateVibration_80113188();
    Boxing_UpdateCrowdNoise_8010D8FC();
    Boxing_CameraOrbit_8010BC14();
    Boxing_DrawScene_801027E0(1, 4);
    func_80104D08(1);
    Boxing_DrawHud_80103A20(1);
    func_8011C408(D_800BCE4C_hudOt + 0x10, D_800BCE8C_curOt, D_800BCE8C_curOt + 0xBFC);
    return 0;
}
