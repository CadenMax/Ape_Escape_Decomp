#include "ctx.h"

typedef struct Vec16 {
    s16 vx;
    s16 vy;
} Vec16;

typedef struct Particle {
    s16 x;
    s16 y;
    s16 flags;
    u8  unk6;
    u8  active;
    s32 vel;
} Particle;

typedef struct Point16 {
    s16 x;
    s16 pad2;
    s16 y;
    s16 pad6;
} Point16;

extern Particle *D_8013FD20_playerShots;

void GalaxyMonkey_SpawnPlayerShot_801396AC(Point16 *pos, Vec16 *dir, u8 player)
{
    Particle *shot;
    s32 i;
    s32 vel;

    shot = D_8013FD20_playerShots;
    i = 0;
    do {
        i++;
        if (shot->active == 0) {
            vel = *(s32 *)dir;
            shot->active = 1;
            shot->unk6 = player;
            shot->vel = vel;
            shot->x = pos->x + (dir->vx >> 5);
            shot->y = pos->y + (dir->vy >> 5);
            shot->flags = 0xA40;
            return;
        }
        shot++;
    } while (i < 24);
}
