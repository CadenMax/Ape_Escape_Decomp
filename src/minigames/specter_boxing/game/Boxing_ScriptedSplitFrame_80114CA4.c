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

extern u16 D_80135D08_gameFlags;
extern u32 *D_80135D90_curOt;
extern u32 *D_80135D94_curOt2;
extern u32 *D_80135D50_hudOt;
extern s16 D_80135D00_frameCount;
extern s16 D_80135D1A_sceneTimer;
extern s16 D_80135D98_bufIdx;
extern E16 D_8012ED0C_splitDividers[];
extern E64 D_8016A3E8_drawEnvPrims[];
extern Pair D_8016A588_splitDrawOffsets[];
extern Pair D_8016A4A0_splitDrawAreas[];
extern void Boxing_BeginFrame_801135E8(s16 useAnalog);
extern void ClearOTag(u32 *, s32);
extern void Boxing_StepBothAnimScripts_8010A4E8(void);
extern void Boxing_UpdateParticles_80110394(void);
extern void Boxing_UpdateVibration_80113188(void);
extern void Boxing_UpdateCrowdNoise_8010D8FC(void);
extern void Boxing_CameraSweep_8010BD58(void);
extern void Boxing_DrawScene_801027E0(s32 notPaused, s16 mode);
extern void Boxing_EmptyStub_80104D08(s32);
extern void Boxing_DrawHud_80103A20(s16 advance);
extern void AddPrim(u32 *, void *);
extern void AddPrims(u32 *, u32 *, u32 *);

s32 Boxing_ScriptedSplitFrame_80114CA4(void) {
    u32 *p;

    Boxing_BeginFrame_801135E8(1);
    ClearOTag(D_80135D90_curOt, 0x400);
    ClearOTag(D_80135D94_curOt2, 0x400);
    D_80135D08_gameFlags |= 0x2000;
    D_80135D00_frameCount++;
    D_80135D1A_sceneTimer++;
    D_80135D08_gameFlags &= 0xFFDF;
    Boxing_StepBothAnimScripts_8010A4E8();
    Boxing_UpdateParticles_80110394();
    Boxing_UpdateVibration_80113188();
    Boxing_UpdateCrowdNoise_8010D8FC();
    Boxing_CameraSweep_8010BD58();
    Boxing_DrawScene_801027E0(1, 3);
    Boxing_EmptyStub_80104D08(1);
    Boxing_DrawHud_80103A20(1);
    p = D_80135D50_hudOt + 4;
    AddPrim(p, &D_8012ED0C_splitDividers[D_80135D98_bufIdx]);
    AddPrim(p, &D_8016A3E8_drawEnvPrims[D_80135D98_bufIdx]);
    AddPrims(p, D_80135D94_curOt2, D_80135D94_curOt2 + 0x3FF);
    AddPrim(p, D_8016A588_splitDrawOffsets[D_80135D98_bufIdx].b);
    AddPrim(p, D_8016A4A0_splitDrawAreas[D_80135D98_bufIdx].b);
    AddPrims(p, D_80135D90_curOt, D_80135D90_curOt + 0x3FF);
    AddPrim(p, D_8016A588_splitDrawOffsets[D_80135D98_bufIdx].a);
    AddPrim(p, D_8016A4A0_splitDrawAreas[D_80135D98_bufIdx].a);
    return 0;
}
