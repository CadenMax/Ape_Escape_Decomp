#include "ctx.h"
#include "amusec1boss.h"
#include "zako.h"
#include "game.h"

extern s32 D_80140CF4_satelliteCount;
extern Game D_800EC410_game;
extern s32 rcos(s32);
extern s32 rsin(s32);

void ZakoAI_Type56_SatelliteOrbit_8013DDAC(Type56Satellite *a, Zako *b) {
    s32 ang;
    s32 y;
    s32 *p;

    p = &a->posX;
    ang = (b->orbitAngle + ((a->id << 12) / D_80140CF4_satelliteCount)) % 4096;
    p[0] = b->posX + ((rcos(ang) * 300) >> 12);
    p[2] = b->posZ + ((rsin(ang) * 300) >> 12);
    y = ((rsin((ang + (((D_800EC410_game.frame % 60) << 12) / 60)) & 0xFFF) * 100) >> 12) - 600;
    p[1] = b->posY + y;
}
