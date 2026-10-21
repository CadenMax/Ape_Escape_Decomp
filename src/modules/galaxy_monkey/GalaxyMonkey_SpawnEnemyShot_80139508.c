#include "ctx.h"
#include "galaxymonkey.h"

typedef struct Vec2 {
    s16 x;
    s16 y;
} Vec2;

extern s32 D_8013F430_level;
extern GalaxyShot *D_8013FD24_enemyShots;

void GalaxyMonkey_SpawnEnemyShot_80139508(u16 *pos, Vec2 *dir, s8 owner) {
    GalaxyShot *shot;
    s32 i;
    s32 n;

    shot = D_8013FD24_enemyShots;
    n = (D_8013F430_level * 32) / 100;
    if (n > 32) {
        n = 32;
    }

    for (i = 0; i < n; i++, shot++) {
        if (shot->active == 0) {
            shot->vel.w = *(s32 *)dir;
            shot->active = 1;
            shot->owner = owner;
            shot->x = pos[0];
            shot->y = pos[2];
            shot->z = 0xA40;
            shot->vel.v.vx = dir->x;
            shot->vel.v.vy = dir->y;

            if (dir->x == 0 && dir->y == 0) {
                shot->vel.v.vy = 0x1000;
            }

            return;
        }
    }
}
