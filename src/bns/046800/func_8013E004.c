#include "ctx.h"

typedef struct {
    unsigned char pad0[0x24];
    int x;
    int y;
    int z;
    unsigned char pad30[0x30];
    SVECTOR rotation;
    unsigned char pad68[0x40];
    short timer;
} Actor;

void func_8013E004(Actor *actor)
{
    int speed;
    int x;
    int z;

    if (actor->timer != 0)
        actor->timer -= 20;
    speed = (actor->timer >> 3) + 33;
    x = actor->rotation.vx * speed;
    z = actor->rotation.vz * speed;
    actor->x -= x >> 12;
    actor->z -= z >> 12;
}
