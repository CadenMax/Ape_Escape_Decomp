#include "ctx.h"
#include "zako.h"

extern s32 func_8002FC40(s16);
extern s32 func_8002FB70(s16);
extern void Zako_SetMoveDir_80055544(Zako *, s16 *, s32, s32);
extern void Zako_WalkOnGround_80056364(Zako *, s32);

void ZakoAI_Type0F_Circle_8013D938(Zako *z) {
    s16 angle;
    s32 offX;
    s32 offZ;

    angle = (z->orbitAngle + 0x22) % 0x1000;
    z->orbitAngle = angle;
    offX = (func_8002FC40(angle) * z->areaRadius) >> 12;
    z->velX = (z->homeX + offX) - z->posX;
    offZ = (func_8002FB70(z->orbitAngle) * z->areaRadius) >> 12;
    z->velY = z->homeY - z->posY;
    z->velZ = (z->homeZ + offZ) - z->posZ;
    Zako_SetMoveDir_80055544(z, &z->velX, 0x3C, 0);
    Zako_WalkOnGround_80056364(z, 0x40);
}
