#include "ctx.h"
#include "zakoshots.h"

extern ZakoType42Shot D_80141738_type42Shots[];

s32 ZakoAI_Type42_FindFreeShot_8013D4C0(void) {
    s32 i;

    for (i = 3; i >= 0; i--) {
        if (D_80141738_type42Shots[i].timer == 0) {
            return i;
        }
    }

    return -1;
}
