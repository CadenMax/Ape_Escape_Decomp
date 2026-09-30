#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;

// // True in the swim actions 0xC and 0x24 (edge flag 0x10): Speed1 doubled, interpolated turning, the other bone-orientation routine in Monkey_Draw, splash (effect 0x100 + voice 0x72) on entry/exit and wake effect 0x14 periodically.
s32 Monkey_IsSwimming_80033C20(void) {
    s32 var_a0;
    u8 temp_v1;

    temp_v1 = D_800B4DC8_curMonkey->action;
    var_a0 = 0;
    if ((temp_v1 == 0xC) || (temp_v1 == 0x24)) {
        var_a0 = 1;
    }
    return var_a0;
}
