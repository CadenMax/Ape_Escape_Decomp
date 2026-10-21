#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;

// Cone angle from targetDist: 0x2AA (60 deg) below 260, 0 above 3000, linear in between; used by routing to avoid links toward the target.
s32 Monkey_AvoidConeAngle_80037E0C(void) {
    s32 t;
    s32 min;
    s32 max;

    min = 260;
    max = 3000;
    t = D_800B4DC8_curMonkey->targetDist;
    if (t < min) {
        return 0x2AA;
    }

    if (t > max) {
        return 0;
    }

    return ((((max - t) * 60) / (max - min)) << 12) / 360;
}
