#include "ctx.h"

void ZakoAI_Type07_Walk_8013DC58(s32 z) {
    ZakoAI_Type07_FootstepShake_8013D780();
    Zako_FollowPath_800585F0(z, 0xA, 0, 0);
    Zako_WalkSnap_80055480(z);
    ZakoAI_Type07_TiltOnSlope_8013DBC4(z);
}
