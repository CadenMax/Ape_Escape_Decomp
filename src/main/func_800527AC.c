#include "ctx.h"
#include "zako.h"

typedef struct {
    unsigned char pad0[0x82A0];
    short field82A0;
} Engine;

extern Engine D_800EC410;
extern int func_80056C78(Zako *, int, int, int);

short func_800527AC(Zako *actor)
{
    actor->posX += actor->velX;
    actor->posZ += actor->velZ;
    actor->posY += actor->velY;
    D_800EC410.field82A0 = 1;
    return func_80056C78(actor, 0, 0, 0);
}
