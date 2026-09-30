#include "ctx.h"
#include "zako.h"

extern s32 Zako_WalkToXZ_80055AC0(Zako *arg0, s32 arg1, s32 arg2, s32 arg3);
extern s16 Zako_WalkOnGround_80056364(Zako *arg0, s32 arg1);

// ZakoAI type 0x03 state 5: walk back home (speed 8), state 1 when within 0x20
void ZakoAI_Type03_WalkHome_80052D90(Zako *arg0) {
    s32 dx;
    s32 dy;

    Zako_WalkToXZ_80055AC0(arg0, arg0->homeX, arg0->homeZ, 8);
    Zako_WalkOnGround_80056364(arg0, 0x40);
    dx = arg0->homeX - arg0->posX;
    dy = arg0->homeZ - arg0->posZ;
    if (((dx * dx) + (dy * dy)) < 0x400) {
        arg0->state = 1;
        arg0->velZ = 0;
        arg0->velY = 0;
        arg0->velX = 0;
    }
}
