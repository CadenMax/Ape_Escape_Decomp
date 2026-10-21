#include "ctx.h"
#include "galaxymonkey.h"

extern GalaxyEnemy D_8013F458_enemies[16];
extern s32 D_8013FC30_kills;

void GalaxyMonkey_ClearEnemies_8013A2DC(void) {
    s32 i;

    for (i = 15; i >= 0; i--) {
        D_8013F458_enemies[i].type = 0;
    }

    D_8013FC30_kills = 0;
}
