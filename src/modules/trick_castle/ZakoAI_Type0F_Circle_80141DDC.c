#include "ctx.h"
#include "zako.h"

extern s32 rcos(s32);
extern s32 rsin(s32);
extern void Zako_SetMoveDir_80055544(Zako *, s16 *, s32, s32);
extern void Zako_WalkOnGround_80056364(Zako *, s32);

void ZakoAI_Type0F_Circle_80141DDC(Zako *z) {
    s16 angle;

    angle = (z->orbitAngle + 0x22) % 0x1000;
    z->orbitAngle = angle;
    z->velX = z->homeX + ((rcos(angle) * z->areaRadius) >> 12) - z->posX;
    z->velZ = z->homeZ + ((rsin(z->orbitAngle) * z->areaRadius) >> 12) - z->posZ;
    z->velY = z->homeY - z->posY;
    Zako_SetMoveDir_80055544(z, &z->velX, 0x3C, 0);
    Zako_WalkOnGround_80056364(z, 0x40);
}
