#include "ctx.h"

typedef struct {
    unsigned char pad0[0x24];
    int x;
    int y;
    int z;
    unsigned char pad30[0x64];
    SVECTOR velocity;
} Actor;

typedef struct {
    unsigned char pad0[0x82A0];
    short field82A0;
} Engine;

extern Engine D_800EC410;
extern int func_80056C78(Actor *, int, int, int);

short func_800527AC(Actor *actor)
{
    actor->x += actor->velocity.vx;
    actor->z += actor->velocity.vz;
    actor->y += actor->velocity.vy;
    D_800EC410.field82A0 = 1;
    return func_80056C78(actor, 0, 0, 0);
}
