#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;

// // True in the swim actions 0xC and 0x24 (edge flag 0x10): Speed1 doubled, interpolated turning, the other bone-orientation routine in Monkey_Draw, splash (effect 0x100 + voice 0x72) on entry/exit and wake effect 0x14 periodically.
s32 Monkey_IsSwimming_80033C20(void) {
    s32 ret;
    u8 act;

    act = D_800B4DC8_curMonkey->action;
    ret = 0;
    if ((act == 0xC) || (act == 0x24)) {
        ret = 1;
    }
    return ret;
}
