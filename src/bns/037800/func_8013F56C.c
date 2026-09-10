#include "ctx.h"

typedef struct {
    unsigned char pad0[0x24];
    int x;
    int y;
    int z;
    unsigned char pad30[0x30];
    SVECTOR rotation;
    unsigned char pad68[0x0C];
    SVECTOR *positions[2];
    unsigned char pad7C[0x13];
    unsigned char side;
} Actor;

void func_8013F56C(Actor *actor, Actor *parent)
{
    int side = actor->side;
    SVECTOR *position = parent->positions[side];
    int x = (parent->rotation.vz * 95) >> 11;
    int z = -((parent->rotation.vx * 95) >> 11);

    if (side) {
        actor->x = position->vx - x;
        actor->z = position->vz - z;
    } else {
        actor->x = position->vx + x;
        actor->z = position->vz + z;
    }
    actor->y = position->vy + 300;
}
