#include "ctx.h"

typedef struct {
    unsigned char pad0[0x24];
    int x;
    int y;
    int z;
    unsigned char pad30[0x30];
    SVECTOR rotation;                   // read as a direction (vx, vz) scaled by 0x1000
} Actor;

void ZakoAI_Type01_LocalToWorld_8013DF3C(Actor *actor, SVECTOR *vector)
{
    int rxVz = (actor->rotation.vx * vector->vz) >> 12;
    int rzVz = (actor->rotation.vz * vector->vz) >> 12;
    int rzVx = (actor->rotation.vz * vector->vx) >> 12;
    int rxVx = (actor->rotation.vx * vector->vx) >> 12;

    vector->vx = actor->x + rxVz - rzVx;
    vector->vy = actor->y + vector->vy;
    vector->vz = actor->z + rzVz + rxVx;
}
