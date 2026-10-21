#include "ctx.h"
#include "zakoshots.h"

extern ZakoType28Shot D_801411A0_type28Shots[];

s32 ZakoAI_Type28_FindFreeShot_80140140(void) {
    s32 i;

    for (i = 7; i >= 0; i--) {
        if (D_801411A0_type28Shots[i].timer == 0) {
            return i;
        }
    }

    return -1;
}
