#include "ctx.h"
#include "zakoshots.h"

extern ZakoType26Shot D_801412E0_type26Shots[];

s32 ZakoAI_Type26_FindFreeShot_8013F49C(void) {
    s32 i;

    for (i = 7; i >= 0; i--) {
        if (D_801412E0_type26Shots[i].timer == 0) {
            return i;
        }
    }

    return -1;
}
