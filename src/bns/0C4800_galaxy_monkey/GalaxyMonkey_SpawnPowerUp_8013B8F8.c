#include "ctx.h"
#include "galaxymonkey.h"

extern GalaxyPowerUp D_8013FD30_powerUps[5];

void GalaxyMonkey_SpawnPowerUp_8013B8F8(s16 kind, s16 *pos, s16 *vel) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (D_8013FD30_powerUps[i].kind == 0) {
            D_8013FD30_powerUps[i].kind = kind;
            D_8013FD30_powerUps[i].x = pos[0];
            D_8013FD30_powerUps[i].y = pos[2];
            D_8013FD30_powerUps[i].z = 0xA40;
            D_8013FD30_powerUps[i].vx = -vel[0];
            D_8013FD30_powerUps[i].vy = -vel[1];
            return;
        }
    }
}
