#include "ctx.h"

typedef struct {
    unsigned char pad0[0x24];
    int x;
    int y;
    int z;
    unsigned char pad30[0x30];
    SVECTOR rotation;
} Actor;

void ZakoAI_Type01_LocalToWorld_8013DF3C(Actor *actor, SVECTOR *vector)
{
    int sinZ = (actor->rotation.vx * vector->vz) >> 12;
    int cosZ = (actor->rotation.vz * vector->vz) >> 12;
    int cosX = (actor->rotation.vz * vector->vx) >> 12;
    int sinX = (actor->rotation.vx * vector->vx) >> 12;

    vector->vx = actor->x + sinZ - cosX;
    vector->vy = actor->y + vector->vy;
    vector->vz = actor->z + cosZ + sinX;
}
