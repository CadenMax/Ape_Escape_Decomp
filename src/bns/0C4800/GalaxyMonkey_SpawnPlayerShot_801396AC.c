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

extern Particle *D_8013FD20;

void GalaxyMonkey_SpawnPlayerShot_801396AC(Point16 *arg0, Vec16 *arg1, u8 arg2)
{
    Particle *p;
    s32 i;
    s32 vel;

    p = D_8013FD20;
    i = 0;
    do {
        i++;
        if (p->active == 0) {
            vel = *(s32 *)arg1;
            p->active = 1;
            p->unk6 = arg2;
            p->vel = vel;
            p->x = arg0->x + (arg1->vx >> 5);
            p->y = arg0->y + (arg1->vy >> 5);
            p->flags = 0xA40;
            return;
        }
        p++;
    } while (i < 24);
}
