#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;

int Monkey_IsJumping_80033C54(void)
{
    int result = 0;
    int state = D_800B4DC8_curMonkey->action;

    if (state == 4 || state == 0x2C || state == 0x2D ||
        state == 0x2E || state == 0x31) {
        result = 1;
    }

    return result;
}
