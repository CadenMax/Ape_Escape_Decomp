#include "ctx.h"
#include "player.h"

typedef struct {
    unsigned char pad0[0x74];
    SVECTOR *position1;
    SVECTOR *position2;
} Actor;

typedef struct {
    short x, y, z;
    SVECTOR direction;
} Effect;

extern Effect D_801418F8;
extern Player D_800EC2A0_player;
extern void func_80030200(SVECTOR *, SVECTOR *);

void func_8013E3B4(Actor *actor)
{
    SVECTOR *a = actor->position1;
    SVECTOR *b = actor->position2;
    short x, y, z;
    short step;

    x = (a->vx + b->vx) / 2;
    D_801418F8.x = x;
    y = (a->vy + b->vy) / 2;
    D_801418F8.y = y;
    z = (a->vz + b->vz) / 2;
    D_801418F8.z = z;
    y += 125;
    D_801418F8.direction.vx = D_800EC2A0_player.posX - x;
    D_801418F8.direction.vy = D_800EC2A0_player.posY - y;
    D_801418F8.direction.vz = D_800EC2A0_player.posZ - z;
    func_80030200(&D_801418F8.direction, &D_801418F8.direction);
    step = (D_801418F8.direction.vx * 15) >> 10;
    D_801418F8.direction.vx = step;
    D_801418F8.direction.vy = (step * 15) >> 10;
    D_801418F8.direction.vz = (step * 15) >> 10;
}
