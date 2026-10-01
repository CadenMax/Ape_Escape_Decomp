#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;

// Cone angle from targetDist for rooms 0x29/0x43/0x35: 50 below 800, 0 above 2000, linear in between.
s32 Monkey_RoomConeAngle_80037D8C(void) {
    s32 value = D_800B4DC8_curMonkey->targetDist;

    if (value < 800)
        return 50;
    if (value > 2000)
        return 0;
    return (((2000 - value) / 24) << 12) / 360;
}
