#include "ctx.h"
#include "zako.h"

void ZakoAI_Type3F_LocalToWorld_8013EBF4(Zako *actor, SVECTOR *vector)
{
    int sinZ = actor->dir.vx * vector->vz;
    int cosZ = actor->dir.vz * vector->vz;
    int cosX = actor->dir.vz * vector->vx;
    int sinX = -actor->dir.vx * vector->vx;

    short x = actor->posX;
    short y = actor->posY;
    short z = actor->posZ;

    vector->vy = y - vector->vy;
    x += (sinZ >> 12);
    x += (cosX >> 12);
    z += (cosZ >> 12);
    vector->vx = x;
    z += (sinX >> 12);
    vector->vz = z;
}
