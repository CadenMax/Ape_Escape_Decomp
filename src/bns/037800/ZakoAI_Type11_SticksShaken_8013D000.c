#include "ctx.h"
#include "pad.h"


extern Pad D_800E53E0;

s32 ZakoAI_Type11_SticksShaken_8013D000(void) {
    if ((D_800E53E0.rightTravel >= 0x191) || (D_800E53E0.leftTravel >= 0x191)) {
        return 1;
    }
    return 0;
}
