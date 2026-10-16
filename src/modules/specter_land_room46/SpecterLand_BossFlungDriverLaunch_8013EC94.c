#include "ctx.h"
#include "amuseb1boss.h"

extern B1BossFlungDriver D_801421C0_flungDriver;

void SpecterLand_BossFlungDriverLaunch_8013EC94(s16 x, s16 y, s16 z) {
    D_801421C0_flungDriver.timer = 0x14;
    D_801421C0_flungDriver.pos.vx = x;
    D_801421C0_flungDriver.pos.vy = y;
    D_801421C0_flungDriver.pos.vz = z;
    D_801421C0_flungDriver.velY = -0x5A;
}
