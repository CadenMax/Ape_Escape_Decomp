#include "ctx.h"

s32 SpecterLand_Boss2_FloorSectionAt_801424A0(s16 arg0, s32 arg1) {
    s16 threshold;

    threshold = arg1 - 0x1000;
    if (arg0 > 0) {
        if (threshold > -arg0) {
            return 2;
        }
    }
    if (arg0 < 0) {
        if (arg0 < threshold) {
            return 1;
        }
    }
    return 0;
}
