#include "ctx.h"
#include "zakoshots.h"

extern ZakoType1AShot D_80141418_type1AShots[];

s32 ZakoAI_Type1A_FindFreeShot_8013DC3C(void) {
    s32 i;

    for (i = 31; i >= 0; i--) {
        if (D_80141418_type1AShots[i].life == 0) {
            return i;
        }
    }

    return -1;
}
