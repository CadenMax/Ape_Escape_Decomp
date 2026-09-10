#include "ctx.h"

typedef struct {
    unsigned char pad0[0x24];
    int x;
    int y;
    int z;
    unsigned char pad30[0x30];
    SVECTOR rotation;
} Actor;

void func_8013EBF4(Actor *actor, SVECTOR *vector)
{
    int sinZ = actor->rotation.vx * vector->vz;
    int cosZ = actor->rotation.vz * vector->vz;
    int cosX = actor->rotation.vz * vector->vx;
    int sinX = -actor->rotation.vx * vector->vx;

    short x = actor->x;
    short y = actor->y;
    short z = actor->z;

    vector->vy = y - vector->vy;
    x += (sinZ >> 12);
    x += (cosX >> 12);
    z += (cosZ >> 12);
    vector->vx = x;
    z += (sinX >> 12);
    vector->vz = z;
}
