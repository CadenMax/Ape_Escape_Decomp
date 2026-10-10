// True while the current monkey's action is 0x1E, 0x1F or 0x20.
#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;

int Monkey_IsFlying_800339EC(void) {
    return (unsigned int)(D_800B4DC8_curMonkey->action - 0x1E) < 3;
}
