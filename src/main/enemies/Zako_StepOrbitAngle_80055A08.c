#include "ctx.h"
#include "zako.h"

void Zako_StepOrbitAngle_80055A08(Zako *z, s16 speed) {
    if ((z->flags.w >> 19) & 1) {
        z->orbitAngle = (z->orbitAngle - (speed << 12) / 1440 + 0x1000) % 0x1000;
    } else {
        z->orbitAngle = (z->orbitAngle + (speed << 12) / 1440) % 0x1000;
    }
}
