#include "ctx.h"
#include "amuseb1boss.h"

extern B1BossFlung D_801421C0_flungPart;

void SpecterLand_BossFlungPartLaunch_8013EC94(s16 x, s16 y, s16 z) {
    D_801421C0_flungPart.timer = 0x14;
    D_801421C0_flungPart.pos.vx = x;
    D_801421C0_flungPart.pos.vy = y;
    D_801421C0_flungPart.pos.vz = z;
    D_801421C0_flungPart.velY = -0x5A;
}
