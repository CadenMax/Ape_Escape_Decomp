#include "ctx.h"
#include "galaxymonkey.h"

extern GalaxyPowerUp D_8013FD30_powerUps[];

void GalaxyMonkey_ClearPowerUps_8013B8D0(void) {
    s32 i;

    for (i = 4; i >= 0; i--) {
        D_8013FD30_powerUps[i].kind = 0;
    }
}
