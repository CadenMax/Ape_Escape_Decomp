#include "ctx.h"
#include "galaxymonkey.h"

extern GalaxyTargets D_8013FC18_enemyTargets;
extern GalaxyBody D_8013FDB0_ships[2];

extern void GalaxyMonkey_ClearEnemies_8013A2DC(void);
extern void GalaxyMonkey_ClearPlayerShots_801394C0(void);
extern void GalaxyMonkey_ClearEnemyShots_801394E4(void);
extern void Effects_Init_80069560(void);
extern void Effects_ClearPools_8006AA10(void);
extern void GalaxyMonkey_ClearEdgeWarnings_8013C830(void);

void GalaxyMonkey_ResetRound_801388A0(void) {
    s32 i;
    GalaxyBody *p;
    void *q;

    D_8013FC18_enemyTargets.centre[0] = 0;
    D_8013FC18_enemyTargets.centre[1] = 0;
    D_8013FC18_enemyTargets.centre[2] = 0xA40;
    q = &D_8013FC18_enemyTargets.centre[0];

    for (i = 1; i >= 0; i--) {
        D_8013FC18_enemyTargets.target[i] = q;
    }

    GalaxyMonkey_ClearEnemies_8013A2DC();
    GalaxyMonkey_ClearPlayerShots_801394C0();
    GalaxyMonkey_ClearEnemyShots_801394E4();
    Effects_Init_80069560();
    Effects_ClearPools_8006AA10();
    GalaxyMonkey_ClearEdgeWarnings_8013C830();

    for (i = 0; i < 2; i++) {
        p = D_8013FDB0_ships;
        p->posX = 0;
        p->posY = 0;
        p->posZ = 0xA40;
        p->animFrame = 0;
        p->anim = 0;
        p->dir.vx = 0;
        p->dir.vy = -0x1000;
        p->dir.vz = 0;
        p->up.vx = 0;
        p->up.vy = 0;
        p->up.vz = 0x1000;
        p++;
    }
}
