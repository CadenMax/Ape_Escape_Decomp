#include "ctx.h"
#include "room46boss.h"

extern Room46BossFlungDriver D_801421C0_flungDriver;

void SpecterLand_Room46Boss_FlungDriverLaunch_8013EC94(s16 x, s16 y, s16 z) {
    D_801421C0_flungDriver.timer = 0x14;
    D_801421C0_flungDriver.pos.vx = x;
    D_801421C0_flungDriver.pos.vy = y;
    D_801421C0_flungDriver.pos.vz = z;
    D_801421C0_flungDriver.velY = -0x5A;
}
