#include "ctx.h"
#include "zako.h"

// Adds the object's velocity (+0x94/96/98) to its position (+0x24/28/2C).
void Obj_ApplyVelocity_80055510(Zako *z) {
    z->posX += z->velX;
    z->posY += z->velY;
    z->posZ += z->velZ;
}
