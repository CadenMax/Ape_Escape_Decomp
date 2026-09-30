#include "ctx.h"
#include "zako.h"

void Zako_StepOrbitAngle_80055A08(Zako *arg0, s16 arg1) {
    if ((arg0->flags.w >> 19) & 1) {
        arg0->orbitAngle = (arg0->orbitAngle - (arg1 << 12) / 1440 + 0x1000) % 0x1000;
    } else {
        arg0->orbitAngle = (arg0->orbitAngle + (arg1 << 12) / 1440) % 0x1000;
    }
}
