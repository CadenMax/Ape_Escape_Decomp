#include "ctx.h"

extern s32 Save_ProgressByte_8009648C(s32);
extern s32 Mechanism_GetState_8005BB7C(s32);

s32 SpecterLand_FightOver_8013D280(void) {
    s32 over = 0;

    if ((Save_ProgressByte_8009648C(4) >= 4) || ((Mechanism_GetState_8005BB7C(over) < 4) == 0)) {
        over = 1;
    }

    return over;
}
