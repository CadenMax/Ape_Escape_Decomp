// Monkey_IsFlying_800339EC - verified byte-identical
#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;

int Monkey_IsFlying_800339EC(void) {
    return (unsigned int)(D_800B4DC8_curMonkey->action - 0x1E) < 3;
}
