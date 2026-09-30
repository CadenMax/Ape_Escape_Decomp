#include "ctx.h"

extern u8 D_8013FC38_players[];
extern void *D_8013FC18_enemyTargets[2];
extern s32 D_8013FC20;
extern s32 D_8013FDD4;
extern s32 D_8013FE48;

void GalaxyMonkey_SetEnemyTargets_8013A70C(void) {
    s32 i;
    void *p;

    i = 0;
    p = &D_8013FC20;
    if (D_8013FC38_players[0x1D] != 0) {
        p = &D_8013FDD4;
        D_8013FC18_enemyTargets[0] = &D_8013FDD4;
        i = 1;
    }
    if (D_8013FC38_players[0x55] != 0) {
        p = &D_8013FE48;
        D_8013FC18_enemyTargets[i] = &D_8013FE48;
        i++;
    }
    for (; i < 2; i++) {
        D_8013FC18_enemyTargets[i] = p;
    }
}
