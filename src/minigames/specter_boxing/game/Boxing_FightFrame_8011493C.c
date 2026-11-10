#include "ctx.h"
#include "libgpu.h"
#include "boxing.h"

// Data other files use too (declared in their headers), defined in the file that owns it.
Bytes16 D_8012ED0C_splitDividers[] = {
    { { 0, 0, 0, 3, 0, 0, 0, 96, 159, 0, 0, 0, 2, 0, 0, 1 } },
    { { 0, 0, 0, 3, 0, 0, 0, 96, 159, 0, 0, 0, 2, 0, 0, 1 } },
};

s32 Boxing_FightFrame_8011493C(void) {
    u32 *p;

    Boxing_BeginFrame_801135E8(1);
    ClearOTag(D_80135D90_curOt, 0x400);
    ClearOTag(D_80135D94_curOt2, 0x400);

    if (D_80135D0A_playerFlags & 0x8000) {
        D_80135D08_gameFlags |= BOXING_GAME_SPLIT_VIEW;
    } else {
        D_80135D08_gameFlags &= ~BOXING_GAME_SPLIT_VIEW;
    }

    Boxing_UpdateFight_80114818();
    Boxing_CameraFight_8010BE34();
    Boxing_DrawScene_801027E0(D_80135E4A_notPaused, 0);
    Boxing_DrawParticles_8010C420(D_80135E4A_notPaused);
    Boxing_EmptyStub_80104D08(D_80135E4A_notPaused);
    Boxing_DrawHud_80103A20(D_80135E4A_notPaused);

    if (D_80135D08_gameFlags & BOXING_GAME_TRAINING) {
        Boxing_DrawTrainingHud_8010EAFC(D_80135E4A_notPaused);
    }

    if (!(D_80135D08_gameFlags & BOXING_GAME_SPLIT_VIEW)) {
        AddPrims(D_80135D50_hudOt + 4, D_80135D90_curOt, D_80135D90_curOt + 0x3FF);
    } else {
        p = D_80135D50_hudOt + 4;
        AddPrim(p, &D_8012ED0C_splitDividers[D_80135D98_bufIdx]);
        AddPrim(p, &D_8016A3E8_drawEnvPrims[D_80135D98_bufIdx]);
        AddPrims(p, D_80135D94_curOt2, D_80135D94_curOt2 + 0x3FF);
        AddPrim(p, &D_8016A588_splitDrawOffsets[D_80135D98_bufIdx][1]);
        AddPrim(p, &D_8016A4A0_splitDrawAreas[D_80135D98_bufIdx][1]);
        AddPrims(p, D_80135D90_curOt, D_80135D90_curOt + 0x3FF);
        AddPrim(p, &D_8016A588_splitDrawOffsets[D_80135D98_bufIdx][0]);
        AddPrim(p, &D_8016A4A0_splitDrawAreas[D_80135D98_bufIdx][0]);
    }

    return 0;
}
