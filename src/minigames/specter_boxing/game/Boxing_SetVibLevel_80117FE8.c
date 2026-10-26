#include "ctx.h"
#include "boxer.h"
#include "pad.h"

extern s16 D_80135E3C_vibLevel[2];
extern s16 D_80135E2C_padState[2];
extern PadRecv D_8016A3A0_padBufs[];
extern s16 D_80135E20_loadedModel[2];
// D_8012EE60_bxsaruPackEntry: "..BXSARU.BIN;1", a Boxing_LoadFile_801112FC name: a leading 0 marks an entry of the pack file named
// from +2, and [1] is the entry's index
extern char D_8012EE60_bxsaruPackEntry[];
extern u8 D_8014B7A0_boxerModelBufs[][0x7400];
extern s32 D_80135D04_options;
extern u32 *D_80135D90_curOt;
extern u32 *D_80135D94_curOt2;
extern u16 D_80135D08_gameFlags;
extern s16 D_80135E4A_notPaused;
extern u32 *D_80135D50_hudOt;
extern u16 D_80135D00_frameCount;
extern u16 D_80135D1A_sceneTimer;
extern Boxer D_80146380_boxers[];

extern void Boxing_DrawScene_801027E0(s32 notPaused, s16 mode);
extern void Boxing_DrawHud_80103A20(s16 advance);
extern void Boxing_EmptyStub_80104D08(s32);
extern void Boxing_StepAnimScript_8010A02C(Boxer *);
extern void Boxing_DrawParticles_8010C420(s32);
extern void Boxing_LoadFile_801112FC(void *, void *);
extern void Boxing_BeginFrame_801135E8(s16 useAnalog);
extern void ClearOTag(u32 *, s32);
extern void AddPrims(u32 *, u32 *, u32 *);
extern void Boxing_ApplySoundMode_8011218C(void);
extern void Boxing_UpdateFight_80114818(void);
extern void Boxing_CameraOrbit_8010BC14(void);
extern void Boxing_UpdateParticles_80110394(void);
extern void Boxing_UpdateVibration_80113188(void);
extern void Boxing_UpdateCrowdNoise_8010D8FC(void);

void Boxing_SetVibLevel_80117FE8(s16 i, s16 v) {
    D_80135E3C_vibLevel[i] = v;
}

s32 Boxing_GetPadButtons_80118000(s32 i) {
    i &= 1;
    if (D_80135E2C_padState[i] != 2) {
        return 0;
    }

    return ~((D_8016A3A0_padBufs[i].btn[0] << 8) | D_8016A3A0_padBufs[i].btn[1]);
}

void Boxing_WaitFrames_80118050(s16 n) {
    for (; n != 0; n--) {
        Boxing_BeginFrame_801135E8(0);
    }
}

void Boxing_LoadBoxerModel_80118094(s16 i, s16 v) {
    if (D_80135E20_loadedModel[i] != v) {
        D_80135E20_loadedModel[i] = v;
        D_8012EE60_bxsaruPackEntry[0] = 0;
        D_8012EE60_bxsaruPackEntry[1] = v;
        Boxing_LoadFile_801112FC(D_8012EE60_bxsaruPackEntry, D_8014B7A0_boxerModelBufs[i]);
    }
}

// No caller in MINI2.
void Unused_CallApplySoundMode_8011810C(void) {
    Boxing_ApplySoundMode_8011218C();
}

// No caller in MINI2; 0x10003 is also the value Boxing_Main_80113A6C stores before it reads the save.
void Unused_SetOptions10003_8011812C(void) {
    D_80135D04_options = 0x10003;
}

// No caller in MINI2: one frame of BeginFrame(1), clear both OTs, Boxing_UpdateFight, the camera orbit, the scene in
// DrawScene mode 2 and the particles, then the scene OT into the HUD OT. What it was for is not known.
s32 func_80118140(void) {
    Boxing_BeginFrame_801135E8(1);
    ClearOTag(D_80135D90_curOt, 0x400);
    ClearOTag(D_80135D94_curOt2, 0x400);
    D_80135D08_gameFlags &= 0xDFFF;
    Boxing_UpdateFight_80114818();
    Boxing_CameraOrbit_8010BC14();
    Boxing_DrawScene_801027E0(D_80135E4A_notPaused, 2);
    Boxing_DrawParticles_8010C420(D_80135E4A_notPaused);
    Boxing_EmptyStub_80104D08(D_80135E4A_notPaused);
    AddPrims(D_80135D50_hudOt + 4, D_80135D90_curOt, D_80135D90_curOt + 0x2FF);
    return 0;
}

// No caller in MINI2: one frame that steps the boxers' anim scripts, particles, vibration and crowd noise and draws
// DrawScene mode 4 and the HUD, without Boxing_UpdateFight. What it was for is not known.
s32 func_801181D0(void) {
    Boxing_BeginFrame_801135E8(1);
    ClearOTag(D_80135D90_curOt, 0x400);
    ClearOTag(D_80135D94_curOt2, 0x400);
    {
        u16 f = D_80135D08_gameFlags;
        u16 a = D_80135D00_frameCount;
        u16 b = D_80135D1A_sceneTimer;
        f &= 0xDFFF;
        D_80135D08_gameFlags = f;
        D_80135D00_frameCount = a + 1;
        D_80135D1A_sceneTimer = b + 1;
        D_80135D08_gameFlags = f & 0xDFDF;
    }

    Boxing_StepAnimScript_8010A02C(D_80146380_boxers);
    Boxing_UpdateParticles_80110394();
    Boxing_UpdateVibration_80113188();
    Boxing_UpdateCrowdNoise_8010D8FC();
    Boxing_CameraOrbit_8010BC14();
    Boxing_DrawScene_801027E0(1, 4);
    Boxing_EmptyStub_80104D08(1);
    Boxing_DrawHud_80103A20(1);
    AddPrims(D_80135D50_hudOt + 4, D_80135D90_curOt, D_80135D90_curOt + 0x2FF);
    return 0;
}
