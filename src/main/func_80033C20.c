#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;

// // True in actions 0xC and 0x24 (edge flag 0x10). Those actions double Speed1, turn by interpolation (turnFrom/turnTo), use the other bone-orientation routine in Monkey_Draw, and spawn effects 0x100 (with voice 0x72, func_80039268) on entry/exit and 0x14 periodically.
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
