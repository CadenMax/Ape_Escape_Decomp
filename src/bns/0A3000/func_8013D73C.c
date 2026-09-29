#include "ctx.h"

typedef struct {
    unsigned char pad0[0x24];
    int x, y, z;
    unsigned char pad30[0x7C];
    short angle;
} Actor;

extern unsigned short D_800AE9D0, D_800AE9D2;
extern int func_8002FC40(int);
extern int func_8002FB70(int);
extern void Effect_Spawn_80069918(int, SVECTOR *);

void func_8013D73C(Actor *actor)
{
    int angle;
    SVECTOR position;
    angle = (actor->angle + (((D_800AE9D0 = D_800AE9D0 * 5 + 1) >> 8) * 4096) / 510 + 3072) % 4096;
    position.vx = actor->x + ((func_8002FC40(angle) * 256) >> 12);
    position.vy = actor->y - ((D_800AE9D2 = D_800AE9D2 * 5 + 1) >> 8) - 300;
    position.vz = actor->z + ((func_8002FB70(angle) * 256) >> 12);
    Effect_Spawn_80069918(7, &position);
}
