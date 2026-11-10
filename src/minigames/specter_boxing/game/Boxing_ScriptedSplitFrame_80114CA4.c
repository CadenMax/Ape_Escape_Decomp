#include "ctx.h"
#include "libgpu.h"
#include "boxing.h"

s32 Boxing_ScriptedSplitFrame_80114CA4(void) {
    u32 *p;

    Boxing_BeginFrame_801135E8(1);
    ClearOTag(D_80135D90_curOt, 0x400);
    ClearOTag(D_80135D94_curOt2, 0x400);
    D_80135D08_gameFlags |= BOXING_GAME_SPLIT_VIEW;
    D_80135D00_frameCount++;
    D_80135D1A_sceneTimer++;
    D_80135D08_gameFlags &= ~BOXING_GAME_DOWN_COUNT;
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
    AddPrim(p, &D_8016A588_splitDrawOffsets[D_80135D98_bufIdx][1]);
    AddPrim(p, &D_8016A4A0_splitDrawAreas[D_80135D98_bufIdx][1]);
    AddPrims(p, D_80135D90_curOt, D_80135D90_curOt + 0x3FF);
    AddPrim(p, &D_8016A588_splitDrawOffsets[D_80135D98_bufIdx][0]);
    AddPrim(p, &D_8016A4A0_splitDrawAreas[D_80135D98_bufIdx][0]);
    return 0;
}
