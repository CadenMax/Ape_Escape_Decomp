#include "ctx.h"

typedef struct {
    unsigned short start;
    unsigned short end;
} Animation;

typedef struct {
    unsigned char pad0[0x5C];
    unsigned short frame;
    unsigned char pad5E[0x21];
    unsigned char animation;
    unsigned char pad80[8];
    Animation *animations;
} Actor;

void func_8013FD9C(Actor *actor, int animation)
{
    if (actor->animation != animation &&
        actor->frame == actor->animations[actor->animation].end) {
        actor->animation = animation;
        actor->frame = actor->animations[actor->animation].start;
    }
}
