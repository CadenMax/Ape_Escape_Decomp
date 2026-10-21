#include "ctx.h"

void ZakoAI_Type38_Flee_8013D430(s32 z) {
    if (ZakoAI_Type38_OnGround_8013D1E0() != 0) {
        Zako_RunFromPlayer_80056148(z, 0x11);
        return;
    }

    Zako_WalkSnap_80055480(z);
}
