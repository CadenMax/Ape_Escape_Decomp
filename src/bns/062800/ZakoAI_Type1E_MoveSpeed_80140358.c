#include "ctx.h"

extern s32 D_80145D24_type1EPowerTimer;
extern s16 Zako_AnimPhaseWave_80056030(s32, s32, s32, s32);

s16 ZakoAI_Type1E_MoveSpeed_80140358(s32 arg0) {
    if (D_80145D24_type1EPowerTimer != 0) {
        return Zako_AnimPhaseWave_80056030(arg0, 0x28, 4, 0);
    }
    return Zako_AnimPhaseWave_80056030(arg0, 0x14, 4, 0);
}
