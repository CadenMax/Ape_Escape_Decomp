#include "ctx.h"

typedef struct {
    unsigned char pad0[0x24];
    int x;
    int y;
    int z;
    unsigned char pad30[0x30];
    SVECTOR rotation;
    unsigned char pad68[0x44];
    unsigned short fieldAC;
} Actor;

void func_8013EE80(Actor *destination, Actor *source)
{
    destination->x = source->x;
    destination->y = source->y;
    destination->z = source->z;
    destination->rotation = source->rotation;
    destination->fieldAC = source->fieldAC;
}
