#include "ctx.h"
#include "galaxymonkey.h"

extern GalaxyEnemy D_8013F458_enemies[16];

s32 GalaxyMonkey_CountEnemies_8013B538(void) {
    GalaxyEnemy *p;
    s32 count;
    s32 i;

    p = D_8013F458_enemies;
    count = 0;

    for (i = 0xF; i >= 0; i--) {
        if (p->type != 0) {
            count++;
        }

        p++;
    }

    return count;
}
