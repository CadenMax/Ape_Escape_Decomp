#include "ctx.h"

typedef struct {
    unsigned char pad0[0x24];
    int x;
    int y;
    int z;
    unsigned char pad30[0x30];
    SVECTOR rotation;
    unsigned char pad68[0x0C];
    SVECTOR *position;
    unsigned char pad78[0x34];
    unsigned short fieldAC;
} Actor;

void func_8013FF44(Actor *destination, Actor *source)
{
    SVECTOR *position = source->position;

    destination->x = position->vx;
    destination->y = position->vy;
    destination->z = position->vz;
    destination->rotation = source->rotation;
    destination->fieldAC = source->fieldAC;
}
