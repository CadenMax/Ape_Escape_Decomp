#include "ctx.h"
#include "stageobj.h"

extern StageObj *D_800B4E84_stageObj;

void SpecterFactory_TankReset_801407B4(void) {
    StageObj *p;

    p = D_800B4E84_stageObj;
    p->posX = p->roomObj->x = p->savedX;
    p->posY = p->roomObj->y = p->savedY;
    p->posZ = p->roomObj->z = p->savedZ;
    p->roomObj->flags &= 0x7FFF;
    p->dir = p->savedDir;
    p->yAxis.vy = 0x1000;
    p->yAxis.vx = 0;
    p->yAxis.vz = 0;
    p->hp = 6;
}
