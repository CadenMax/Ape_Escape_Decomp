#include "ctx.h"
#include "zako.h"

extern s32 Zako_WalkToXZ_80055AC0(Zako *arg0, s32 arg1, s32 arg2, s32 arg3);
extern s16 Zako_WalkOnGround_80056364(Zako *arg0, s32 arg1);

// ZakoAI types 0x03/0x0E/0x49 state 5: walk back home (speed 8), state 1 when within 0x20
void ZakoAI_Type03_0E_49_WalkHome_80052D90(Zako *z) {
    s32 dx;
    s32 dz;

    Zako_WalkToXZ_80055AC0(z, z->homeX, z->homeZ, 8);
    Zako_WalkOnGround_80056364(z, 0x40);
    dx = z->homeX - z->posX;
    dz = z->homeZ - z->posZ;
    if (((dx * dx) + (dz * dz)) < 0x400) {
        z->state = 1;
        z->velZ = 0;
        z->velY = 0;
        z->velX = 0;
    }
}
