#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;

int Monkey_IsLookEnd_80033BBC(void)
{
    int result = 0;
    int state = D_800B4DC8_curMonkey->action;

    if (state == 0xF || state == 0x12 || state == 0x15 || state == 0x3C) {
        result = 1;
    }

    return result;
}
