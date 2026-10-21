#include "ctx.h"

void ZakoAI_Type38_Flee_8013E92C(s32 z) {
    if (ZakoAI_Type38_OnGround_8013E6DC() != 0) {
        Zako_RunFromPlayer_80056148(z, 0x11);
        return;
    }

    Zako_WalkSnap_80055480(z);
}
