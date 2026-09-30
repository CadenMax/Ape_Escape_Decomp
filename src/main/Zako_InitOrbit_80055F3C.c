#include "ctx.h"
#include "zako.h"

extern u16 D_800AE9D0_rand1;

void Zako_InitOrbit_80055F3C(Zako *arg0, s32 arg1) {
    s32 temp;
    u16 t;

    t = D_800AE9D0_rand1 * 5 + 1;
    D_800AE9D0_rand1 = t;
    temp = (s32)((t >> 8) << 12) / 255;
    arg0->orbitAngle = temp % 0x1000;
    t = D_800AE9D0_rand1 * 5 + 1;
    D_800AE9D0_rand1 = t;
    arg0->flags.bits.orbitRev = t >> 8;
    arg0->orbitStep = (arg1 * 3960) / (arg0->areaRadius * 10);
}
