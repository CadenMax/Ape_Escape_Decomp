#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;

s32 func_80033C20(void) {
    s32 var_a0;
    u8 temp_v1;

    temp_v1 = D_800B4DC8_curMonkey->action;
    var_a0 = 0;
    if ((temp_v1 == 0xC) || (temp_v1 == 0x24)) {
        var_a0 = 1;
    }
    return var_a0;
}
