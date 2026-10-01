#include "ctx.h"

typedef struct {
    u8 b[16];
} E16;

typedef struct {
    u8 b[64];
} E64;

typedef struct {
    u8 a[12];
    u8 b[12];
} Pair;

extern u16 D_800BCE04_gameFlags;
extern u8 *D_800BCE8C_curOt;
extern u8 *D_800BCE90_curOt2;
extern u8 *D_800BCE4C_hudOt;
extern s16 D_800BCDFC_frameCount;
extern s16 D_800BCE16_sceneTimer;
extern s16 D_800BCE94_bufIdx;
extern E16 D_8012ED0C_splitDividers[];
extern E64 D_8016A3E8_drawEnvPrims[];
extern Pair D_8016A588_splitDrawOffsets[];
extern Pair D_8016A4A0_splitDrawAreas[];
extern void Boxing_BeginFrame_801135E8(s32);
extern void func_80119B08(u8 *, s32);
extern void Boxing_StepBothAnimScripts_8010A4E8(void);
extern void Boxing_UpdateParticles_80110394(void);
extern void Boxing_UpdateVibration_80113188(void);
extern void Boxing_UpdateCrowdNoise_8010D8FC(void);
extern void Boxing_CameraSweep_8010BD58(void);
extern void Boxing_DrawScene_801027E0(s32, s32);
extern void func_80104D08(s32);
extern void Boxing_DrawHud_80103A20(s32);
extern void func_8011C3C8(u8 *, void *);
extern void func_8011C408(u8 *, u8 *, u8 *);

s32 Boxing_ScriptedSplitFrame_80114CA4(void) {
    u8 *p;

    Boxing_BeginFrame_801135E8(1);
    func_80119B08(D_800BCE8C_curOt, 0x400);
    func_80119B08(D_800BCE90_curOt2, 0x400);
    D_800BCE04_gameFlags |= 0x2000;
    D_800BCDFC_frameCount++;
    D_800BCE16_sceneTimer++;
    D_800BCE04_gameFlags &= 0xFFDF;
    Boxing_StepBothAnimScripts_8010A4E8();
    Boxing_UpdateParticles_80110394();
    Boxing_UpdateVibration_80113188();
    Boxing_UpdateCrowdNoise_8010D8FC();
    Boxing_CameraSweep_8010BD58();
    Boxing_DrawScene_801027E0(1, 3);
    func_80104D08(1);
    Boxing_DrawHud_80103A20(1);
    p = D_800BCE4C_hudOt + 0x10;
    func_8011C3C8(p, &D_8012ED0C_splitDividers[D_800BCE94_bufIdx]);
    func_8011C3C8(p, &D_8016A3E8_drawEnvPrims[D_800BCE94_bufIdx]);
    func_8011C408(p, D_800BCE90_curOt2, D_800BCE90_curOt2 + 0xFFC);
    func_8011C3C8(p, D_8016A588_splitDrawOffsets[D_800BCE94_bufIdx].b);
    func_8011C3C8(p, D_8016A4A0_splitDrawAreas[D_800BCE94_bufIdx].b);
    func_8011C408(p, D_800BCE8C_curOt, D_800BCE8C_curOt + 0xFFC);
    func_8011C3C8(p, D_8016A588_splitDrawOffsets[D_800BCE94_bufIdx].a);
    func_8011C3C8(p, D_8016A4A0_splitDrawAreas[D_800BCE94_bufIdx].a);
    return 0;
}
