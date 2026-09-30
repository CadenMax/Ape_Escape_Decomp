#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;

extern s32 Vec_Length_80046638(s32, s32, s32);
extern void Zako_OrbitPoint_80056258(Zako *, s32, s32, s32, s32);

void ZakoAI_Type14_Circle_8013F738(Zako *arg0) {
    s32 angle;
    s16 var;
    s32 t;

    angle = Vec_Length_80046638(D_800EC2A0_player.posX - arg0->homeX, 0, D_800EC2A0_player.posZ - arg0->homeZ);
    if ((arg0->areaRadius + 0x600) < angle) {
        var = 8;
    } else if (angle < arg0->areaRadius) {
        var = 0x20;
    } else {
        t = 0x600 - angle;
        var = (t / 64) + 8;
    }
    Zako_OrbitPoint_80056258(arg0, arg0->homeX, arg0->homeZ, arg0->areaRadius, var);
}
