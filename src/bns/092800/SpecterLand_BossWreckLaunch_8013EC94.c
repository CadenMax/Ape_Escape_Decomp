#include "ctx.h"
#include "amuseb1boss.h"

extern B1BossWreck D_801421C0_wreck;

void SpecterLand_BossWreckLaunch_8013EC94(s16 x, s16 y, s16 z) {
    D_801421C0_wreck.timer = 0x14;
    D_801421C0_wreck.pos.vx = x;
    D_801421C0_wreck.pos.vy = y;
    D_801421C0_wreck.pos.vz = z;
    D_801421C0_wreck.velY = -0x5A;
}
