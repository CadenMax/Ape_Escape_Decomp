#include "ctx.h"
#include "amusec1boss.h"
#include "zako.h"
#include "game.h"

extern s32 D_80140CF4_satelliteCount;
extern Game D_800EC410_game;
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);

void ZakoAI_Type56_SatelliteOrbit_8013DDAC(Type56Satellite *a, Zako *b) {
    s32 ang;
    s32 y;
    volatile s32 *p;

    p = &a->posX;
    ang = (b->orbitAngle + ((a->id << 12) / D_80140CF4_satelliteCount)) % 4096;
    a->posX = b->posX + ((func_8002FC40(ang) * 300) >> 12);
    p[2] = b->posZ + ((func_8002FB70(ang) * 300) >> 12);
    y = ((func_8002FB70((ang + (((D_800EC410_game.frame % 60) << 12) / 60)) & 0xFFF) * 100) >> 12) - 600;
    p[1] = b->posY + y;
}
