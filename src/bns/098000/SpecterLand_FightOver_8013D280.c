#include "ctx.h"

extern s32 Save_ProgressByte_8009648C(s32);
extern s32 Gimmick_GetState_8005BB7C(s32);

s32 SpecterLand_FightOver_8013D280(void) {
    s32 var_v0 = 0;

    if ((Save_ProgressByte_8009648C(4) >= 4) || ((Gimmick_GetState_8005BB7C(var_v0) < 4) == 0)) {
        var_v0 = 1;
    }
    return var_v0;
}
