// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_80135D08_gameFlags
#include "ctx.h"
#include "boxer.h"
#include "boxing.h"

// Declared as `s16 D_80135D08_gameFlags` (boxing.h declares `u16 D_80135D08_gameFlags`): the shipped code in this file
// needs it.
extern s16 D_80135D08_gameFlags;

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
