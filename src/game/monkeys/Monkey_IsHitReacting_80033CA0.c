#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;

int Monkey_IsHitReacting_80033CA0(void)
{
    int result = 0;
    int state = D_800B4DC8_curMonkey->action;

    if (state == 0x40 || state == 5 || state == 0x41 ||
        state == 0x25 || state == 6) {
        result = 1;
    }

    return result;
}
