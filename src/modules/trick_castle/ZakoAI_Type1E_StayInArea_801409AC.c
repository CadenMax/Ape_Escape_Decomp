#include "ctx.h"

extern s32 Zako_IsOutsideArea_80055390(s32 arg0, s32 arg1);
extern void Zako_WalkSnap_80055480(s32 arg0);
extern s32 D_80145D24_type1EPowerTimer;

void ZakoAI_Type1E_StayInArea_801409AC(s32 z, s32 clampTimer) {
    if (Zako_IsOutsideArea_80055390(z, 0) == 0) {
        Zako_WalkSnap_80055480(z);
        return;
    }

    if ((clampTimer != 0) && (D_80145D24_type1EPowerTimer >= 0x1E)) {
        D_80145D24_type1EPowerTimer = 0x1D;
    }
}
