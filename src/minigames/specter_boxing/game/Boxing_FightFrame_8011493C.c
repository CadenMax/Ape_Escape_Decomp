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

extern s16 D_80135D0A_playerFlags;
extern u16 D_80135D08_gameFlags;
extern u32 *D_80135D90_curOt;
extern u32 *D_80135D94_curOt2;
extern u32 *D_80135D50_hudOt;
extern s16 D_80135E4A_notPaused;
extern s16 D_80135D98_bufIdx;
extern E16 D_8012ED0C_splitDividers[];
extern E64 D_8016A3E8_drawEnvPrims[];
extern Pair D_8016A588_splitDrawOffsets[];
extern Pair D_8016A4A0_splitDrawAreas[];
extern void Boxing_BeginFrame_801135E8(s16 useAnalog);
extern void ClearOTag(u32 *, s32);
extern void Boxing_UpdateFight_80114818(void);
extern void Boxing_CameraFight_8010BE34(void);
extern void Boxing_DrawScene_801027E0(s32 notPaused, s16 mode);
extern void Boxing_DrawParticles_8010C420(s32);
extern void Boxing_EmptyStub_80104D08(s32);
extern void Boxing_DrawHud_80103A20(s16 advance);
extern void Boxing_DrawTrainingHud_8010EAFC(s32);
extern void AddPrim(u32 *, void *);
extern void AddPrims(u32 *, u32 *, u32 *);

s32 Boxing_FightFrame_8011493C(void) {
    u32 *p;

    Boxing_BeginFrame_801135E8(1);
    ClearOTag(D_80135D90_curOt, 0x400);
    ClearOTag(D_80135D94_curOt2, 0x400);

    if (D_80135D0A_playerFlags & 0x8000) {
        D_80135D08_gameFlags |= 0x2000;
    } else {
        D_80135D08_gameFlags &= 0xDFFF;
    }

    Boxing_UpdateFight_80114818();
    Boxing_CameraFight_8010BE34();
    Boxing_DrawScene_801027E0(D_80135E4A_notPaused, 0);
    Boxing_DrawParticles_8010C420(D_80135E4A_notPaused);
    Boxing_EmptyStub_80104D08(D_80135E4A_notPaused);
    Boxing_DrawHud_80103A20(D_80135E4A_notPaused);

    if (D_80135D08_gameFlags & 0x10) {
        Boxing_DrawTrainingHud_8010EAFC(D_80135E4A_notPaused);
    }

    if (!(D_80135D08_gameFlags & 0x2000)) {
        AddPrims(D_80135D50_hudOt + 4, D_80135D90_curOt, D_80135D90_curOt + 0x3FF);
    } else {
        p = D_80135D50_hudOt + 4;
        AddPrim(p, &D_8012ED0C_splitDividers[D_80135D98_bufIdx]);
        AddPrim(p, &D_8016A3E8_drawEnvPrims[D_80135D98_bufIdx]);
        AddPrims(p, D_80135D94_curOt2, D_80135D94_curOt2 + 0x3FF);
        AddPrim(p, D_8016A588_splitDrawOffsets[D_80135D98_bufIdx].b);
        AddPrim(p, D_8016A4A0_splitDrawAreas[D_80135D98_bufIdx].b);
        AddPrims(p, D_80135D90_curOt, D_80135D90_curOt + 0x3FF);
        AddPrim(p, D_8016A588_splitDrawOffsets[D_80135D98_bufIdx].a);
        AddPrim(p, D_8016A4A0_splitDrawAreas[D_80135D98_bufIdx].a);
    }

    return 0;
}
