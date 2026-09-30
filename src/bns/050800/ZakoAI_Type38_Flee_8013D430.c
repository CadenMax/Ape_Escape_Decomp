#include "ctx.h"

void ZakoAI_Type38_Flee_8013D430(s32 arg0) {
    if (ZakoAI_Type38_OnGround_8013D1E0() != 0) {
        Zako_RunFromPlayer_80056148(arg0, 0x11);
        return;
    }
    Zako_WalkSnap_80055480(arg0);
}
