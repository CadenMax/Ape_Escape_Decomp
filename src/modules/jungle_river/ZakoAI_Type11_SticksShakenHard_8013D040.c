#include "ctx.h"
#include "pad.h"

extern Pad D_800E53E0_pad;

s32 ZakoAI_Type11_SticksShakenHard_8013D040(void) {
    if ((D_800E53E0_pad.rightTravel >= 0x641) || (D_800E53E0_pad.leftTravel >= 0x641)) {
        return 1;
    }

    return 0;
}
