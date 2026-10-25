#include "ctx.h"
#include "boxer.h"

extern s16 D_80135D08_gameFlags;
extern s16 D_80135D00_frameCount;
extern s16 D_80135D1A_sceneTimer;
extern u32 *D_80135D90_curOt;
extern u32 *D_80135D94_curOt2;
extern u32 *D_80135D50_hudOt;
extern s16 D_80135E4A_notPaused;
extern Boxer D_80146380_boxers[];
extern void Boxing_BeginFrame_801135E8(s16 useAnalog);
extern void ClearOTag(u32 *, s32);
extern void Boxing_UpdateBoxer_80108468(Boxer *);
extern void Boxing_StepAnimScript_8010A02C(Boxer *);
extern void Boxing_UpdateParticles_80110394(void);
extern void Boxing_UpdateVibration_80113188(void);
extern void Boxing_UpdateCrowdNoise_8010D8FC(void);
extern void Boxing_CameraOrbit_8010BC14(void);
extern void Boxing_DrawScene_801027E0(s32 notPaused, s16 mode);
extern void Boxing_EmptyStub_80104D08(s32);
extern void Boxing_DrawHud_80103A20(s16 advance);
extern void AddPrims(u32 *, u32 *, u32 *);

s32 Boxing_ResultFrame_80114E44(void) {
    s16 i;

    Boxing_BeginFrame_801135E8(1);
    ClearOTag(D_80135D90_curOt, 0x400);
    ClearOTag(D_80135D94_curOt2, 0x400);
    D_80135D08_gameFlags &= 0xDFFF;
    D_80135D00_frameCount++;
    D_80135D1A_sceneTimer++;
    D_80135D08_gameFlags &= 0xDFDF;

    for (i = 0; i < 2; i++) {
        if (!(D_80135D08_gameFlags & (0x4000 << i))) {
            Boxing_StepAnimScript_8010A02C(&D_80146380_boxers[i]);
        } else {
            Boxing_UpdateBoxer_80108468(&D_80146380_boxers[i]);
        }
    }

    Boxing_UpdateParticles_80110394();
    Boxing_UpdateVibration_80113188();
    Boxing_UpdateCrowdNoise_8010D8FC();
    Boxing_CameraOrbit_8010BC14();
    Boxing_DrawScene_801027E0(D_80135E4A_notPaused, 2);
    Boxing_EmptyStub_80104D08(D_80135E4A_notPaused);
    Boxing_DrawHud_80103A20(D_80135E4A_notPaused);
    AddPrims(D_80135D50_hudOt + 4, D_80135D90_curOt, D_80135D90_curOt + 0x2FF);
    return 0;
}
