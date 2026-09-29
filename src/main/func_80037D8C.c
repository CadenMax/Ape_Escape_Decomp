#include "ctx.h"

typedef struct {
    u8 pad[0x20C];
    s32 value;
} State;

extern State *D_800B4DC8_curMonkey;

s32 func_80037D8C(void) {
    s32 value = D_800B4DC8_curMonkey->value;

    if (value < 800)
        return 50;
    if (value > 2000)
        return 0;
    return (((2000 - value) / 24) << 12) / 360;
}
