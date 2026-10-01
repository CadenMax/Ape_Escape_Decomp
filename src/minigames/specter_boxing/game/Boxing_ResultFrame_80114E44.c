#include "ctx.h"
#include "boxer.h"

extern s16 D_800BCE04_gameFlags;
extern s16 D_800BCDFC_frameCount;
extern s16 D_800BCE16_sceneTimer;
extern u8 *D_800BCE8C_curOt;
extern u8 *D_800BCE90_curOt2;
extern u8 *D_800BCE4C_hudOt;
extern s16 D_800BCF46_notPaused;
extern Boxer D_80146380_boxers[];
extern void Boxing_BeginFrame_801135E8(s32);
extern void func_80119B08(u8 *, s32);
extern void Boxing_UpdateBoxer_80108468(Boxer *);
extern void Boxing_StepAnimScript_8010A02C(Boxer *);
extern void Boxing_UpdateParticles_80110394(void);
extern void Boxing_UpdateVibration_80113188(void);
extern void Boxing_UpdateCrowdNoise_8010D8FC(void);
extern void Boxing_CameraOrbit_8010BC14(void);
extern void Boxing_DrawScene_801027E0(s32, s32);
extern void func_80104D08(s32);
extern void Boxing_DrawHud_80103A20(s32);
extern void func_8011C408(u8 *, u8 *, u8 *);

s32 Boxing_ResultFrame_80114E44(void) {
    s16 i;

    Boxing_BeginFrame_801135E8(1);
    func_80119B08(D_800BCE8C_curOt, 0x400);
    func_80119B08(D_800BCE90_curOt2, 0x400);
    D_800BCE04_gameFlags &= 0xDFFF;
    D_800BCDFC_frameCount++;
    D_800BCE16_sceneTimer++;
    D_800BCE04_gameFlags &= 0xDFDF;
    for (i = 0; i < 2; i++) {
        if (!(D_800BCE04_gameFlags & (0x4000 << i))) {
            Boxing_StepAnimScript_8010A02C(&D_80146380_boxers[i]);
        } else {
            Boxing_UpdateBoxer_80108468(&D_80146380_boxers[i]);
        }
    }
    Boxing_UpdateParticles_80110394();
    Boxing_UpdateVibration_80113188();
    Boxing_UpdateCrowdNoise_8010D8FC();
    Boxing_CameraOrbit_8010BC14();
    Boxing_DrawScene_801027E0(D_800BCF46_notPaused, 2);
    func_80104D08(D_800BCF46_notPaused);
    Boxing_DrawHud_80103A20(D_800BCF46_notPaused);
    func_8011C408(D_800BCE4C_hudOt + 0x10, D_800BCE8C_curOt, D_800BCE8C_curOt + 0xBFC);
    return 0;
}
