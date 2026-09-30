#include "ctx.h"

void ZakoAI_Type07_Walk_8013DC58(s32 arg0) {
    ZakoAI_Type07_FootstepShake_8013D780();
    Zako_FollowPath_800585F0(arg0, 0xA, 0, 0);
    Zako_WalkSnap_80055480(arg0);
    ZakoAI_Type07_TiltOnSlope_8013DBC4(arg0);
}
