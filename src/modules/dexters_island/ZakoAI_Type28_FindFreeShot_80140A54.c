#include "ctx.h"
#include "zakoshots.h"

extern ZakoType28Shot D_801440F0_type28Shots[];

s32 ZakoAI_Type28_FindFreeShot_80140A54(void) {
    s32 i;

    for (i = 7; i >= 0; i--) {
        if (D_801440F0_type28Shots[i].timer == 0) {
            return i;
        }
    }

    return -1;
}
