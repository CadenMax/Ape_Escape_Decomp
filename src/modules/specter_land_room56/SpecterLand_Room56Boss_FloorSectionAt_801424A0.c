#include "ctx.h"

s32 SpecterLand_Room56Boss_FloorSectionAt_801424A0(s16 x, s32 z) {
    s16 threshold;

    threshold = z - 0x1000;

    if (x > 0) {
        if (threshold > -x) {
            return 2;
        }
    }

    if (x < 0) {
        if (x < threshold) {
            return 1;
        }
    }

    return 0;
}
