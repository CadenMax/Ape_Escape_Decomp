#include "ctx.h"

void ZakoAI_Type38_Flee_8013EBE8(s32 arg0) {
    if (ZakoAI_Type38_OnGround_8013E998() != 0) {
        Zako_RunFromPlayer_80056148(arg0, 0x11);
        return;
    }
    Zako_WalkSnap_80055480(arg0);
}
