#include "ctx.h"
#include "zako.h"

extern s32 func_8002FC40(s16);
extern s32 func_8002FB70(s16);
extern void Zako_SetMoveDir_80055544(Zako *, s16 *, s32, s32);
extern void Zako_WalkOnGround_80056364(Zako *, s32);

void ZakoAI_Type0F_Circle_8013D938(Zako *arg0) {
    s16 angle;
    s32 c;
    s32 s;

    angle = (arg0->orbitAngle + 0x22) % 0x1000;
    arg0->orbitAngle = angle;
    c = (func_8002FC40(angle) * arg0->areaRadius) >> 12;
    arg0->velX = (arg0->homeX + c) - arg0->posX;
    s = (func_8002FB70(arg0->orbitAngle) * arg0->areaRadius) >> 12;
    arg0->velY = arg0->homeY - arg0->posY;
    arg0->velZ = (arg0->homeZ + s) - arg0->posZ;
    Zako_SetMoveDir_80055544(arg0, &arg0->velX, 0x3C, 0);
    Zako_WalkOnGround_80056364(arg0, 0x40);
}
