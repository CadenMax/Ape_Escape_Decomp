#include "ctx.h"
#include "zako.h"

extern u16 D_800AE9D0_rand1;

void Zako_InitOrbit_80055F3C(Zako *z, s32 speed) {
    s32 angle;
    u16 r;

    r = D_800AE9D0_rand1 * 5 + 1;
    D_800AE9D0_rand1 = r;
    angle = (s32)((r >> 8) << 12) / 255;
    z->orbitAngle = angle % 0x1000;
    r = D_800AE9D0_rand1 * 5 + 1;
    D_800AE9D0_rand1 = r;
    z->flags.bits.orbitRev = r >> 8;
    z->orbitStep = (speed * 3960) / (z->areaRadius * 10);
}
