#include "ctx.h"
#include "pad.h"


extern Pad D_800E53E0_pad;

s16 ZakoAI_Type00_IsStickShaken_8013D000(void) {
    if ((D_800E53E0_pad.rightTravel >= 0x321) || (D_800E53E0_pad.leftTravel >= 0x321)) {
        return 1;
    }

    return 0;
}
