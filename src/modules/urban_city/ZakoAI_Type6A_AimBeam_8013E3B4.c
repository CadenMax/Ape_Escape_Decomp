#include "ctx.h"
#include "zako.h"
#include "player.h"

typedef struct {
    short x, y, z;
    SVECTOR direction;
} Effect;

extern Effect D_801418F8_type6ABeam;
extern Player D_800EC2A0_player;
extern void VectorNormalSS(SVECTOR *, SVECTOR *);

void ZakoAI_Type6A_AimBeam_8013E3B4(Zako *actor)
{
    SVECTOR *a = ((SVECTOR *)actor->attach0);
    SVECTOR *b = ((SVECTOR *)actor->attach1);
    short x, y, z;
    short step;

    x = (a->vx + b->vx) / 2;
    D_801418F8_type6ABeam.x = x;
    y = (a->vy + b->vy) / 2;
    D_801418F8_type6ABeam.y = y;
    z = (a->vz + b->vz) / 2;
    D_801418F8_type6ABeam.z = z;
    y += 125;
    D_801418F8_type6ABeam.direction.vx = D_800EC2A0_player.posX - x;
    D_801418F8_type6ABeam.direction.vy = D_800EC2A0_player.posY - y;
    D_801418F8_type6ABeam.direction.vz = D_800EC2A0_player.posZ - z;
    VectorNormalSS(&D_801418F8_type6ABeam.direction, &D_801418F8_type6ABeam.direction);
    // only the x component survives: vy/vz are rewritten from it, and UpdateBeam adds all three to x
    step = (D_801418F8_type6ABeam.direction.vx * 15) >> 10;
    D_801418F8_type6ABeam.direction.vx = step;
    D_801418F8_type6ABeam.direction.vy = (step * 15) >> 10;
    D_801418F8_type6ABeam.direction.vz = (step * 15) >> 10;
}
