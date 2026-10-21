#include "ctx.h"
#include "galaxymonkey.h"

extern GalaxyShot *D_8013FD24_enemyShots;

void GalaxyMonkey_ClearEnemyShots_801394E4(void) {
    GalaxyShot *ptr;
    s32 i;

    ptr = D_8013FD24_enemyShots;

    for (i = 0x1F; i >= 0; i--) {
        ptr->active = 0;
        ptr++;
    }
}
