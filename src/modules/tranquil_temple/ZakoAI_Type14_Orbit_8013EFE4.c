#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;

extern s32 Vec_Length_80046638(s32, s32, s32, s32);
extern void Zako_OrbitPoint_80056258(Zako *, s32, s32, s32, s32);

void ZakoAI_Type14_Orbit_8013EFE4(Zako *z) {
    s32 dist;
    s16 h;
    s16 speed;

    dist = Vec_Length_80046638(D_800EC2A0_player.posX - z->homeX, 0, D_800EC2A0_player.posZ - z->homeZ, z->homeX);
    h = z->areaRadius;
    if (h + 0x600 < dist) {
        speed = 8;
    } else if (dist < h) {
        speed = 0x20;
    } else {
        speed = ((0x600 - dist) / 64) + 8;
    }

    Zako_OrbitPoint_80056258(z, z->homeX, z->homeZ, z->areaRadius, speed);
}
