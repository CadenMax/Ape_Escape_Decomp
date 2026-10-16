#include "ctx.h"
#include "zako.h"

extern void Zako_SetForwardVel_80056220(Zako *, s32);
extern void ZakoAI_Type0A_CheckStopMove_8013DCF8(Zako *, s32, s32, s32);

// declared void, but CheckStopMove's v0 passes through and ZakoAI_Type0A_Update tests it
void ZakoAI_Type0A_Lunge_8013DDA8(Zako *z, s16 speed) {
    s32 vx;
    s32 vz;
    s32 newX;
    s32 newZ;

    Zako_SetForwardVel_80056220(z, speed);
    vx = z->velX;
    newX = z->posX + vx;
    vz = z->velZ;
    newZ = z->posZ + vz;
    z->posX = newX;
    z->posZ = newZ;
    ZakoAI_Type0A_CheckStopMove_8013DCF8(z, speed, vx, vz);
}
