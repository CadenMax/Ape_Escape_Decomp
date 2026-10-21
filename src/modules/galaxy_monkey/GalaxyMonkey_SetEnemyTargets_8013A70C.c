#include "ctx.h"
#include "galaxymonkey.h"

extern GalaxyPlayers D_8013FC38_players;
extern GalaxyTargets D_8013FC18_enemyTargets;
extern s32 D_8013FC20_targetCentre;
extern s32 D_8013FDD4_ship0PosX;
extern s32 D_8013FE48_ship1PosX;

void GalaxyMonkey_SetEnemyTargets_8013A70C(void) {
    s32 i;
    void *p;

    i = 0;
    p = &D_8013FC20_targetCentre;

    if (D_8013FC38_players.pl[0].state != 0) {
        p = &D_8013FDD4_ship0PosX;
        D_8013FC18_enemyTargets.target[0] = &D_8013FDD4_ship0PosX;
        i = 1;
    }

    if (D_8013FC38_players.pl[1].state != 0) {
        p = &D_8013FE48_ship1PosX;
        D_8013FC18_enemyTargets.target[i] = &D_8013FE48_ship1PosX;
        i++;
    }

    for (; i < 2; i++) {
        D_8013FC18_enemyTargets.target[i] = p;
    }
}
