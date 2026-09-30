#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;

extern s32 Vec_Length_80046638(s32, s32, s32, s32);
extern void Zako_OrbitPoint_80056258(Zako *, s32, s32, s32, s32);

void ZakoAI_Type14_Orbit_8013EFE4(Zako *arg0) {
    s32 dist;
    s16 h;
    s16 res;

    dist = Vec_Length_80046638(D_800EC2A0_player.posX - arg0->homeX, 0, D_800EC2A0_player.posZ - arg0->homeZ, arg0->homeX);
    h = arg0->areaRadius;
    if (h + 0x600 < dist) {
        res = 8;
    } else if (dist < h) {
        res = 0x20;
    } else {
        res = ((0x600 - dist) / 64) + 8;
    }
    Zako_OrbitPoint_80056258(arg0, arg0->homeX, arg0->homeZ, arg0->areaRadius, res);
}
