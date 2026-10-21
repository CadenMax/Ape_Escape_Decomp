#include "ctx.h"

void ZakoAI_Type38_Flee_8013EBE8(s32 z) {
    if (ZakoAI_Type38_OnGround_8013E998() != 0) { // called without z: a0 still holds it
        Zako_RunFromPlayer_80056148(z, 0x11);
        return;
    }

    Zako_WalkSnap_80055480(z);
}
