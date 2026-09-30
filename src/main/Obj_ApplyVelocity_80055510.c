#include "ctx.h"
#include "zako.h"

// Adds the object's velocity (+0x94/96/98) to its position (+0x24/28/2C).
void Obj_ApplyVelocity_80055510(Zako *arg0) {
    arg0->posX += arg0->velX;
    arg0->posY += arg0->velY;
    arg0->posZ += arg0->velZ;
}
