#include "ctx.h"
#include "boxer.h"
#include "boxing.h"

extern s32 Boxing_Hypot_80111B30(s32, s32);

void Boxing_UpdateTrainingTarget_8010806C(Boxer *e) {
    s32 temp;

    e->y = -0x1B;
    e->headSwayVelX -= e->headSwayX / 32;
    e->headSwayVelY -= e->headSwayY / 32;
    e->headSwayVelZ -= e->headSwayZ / 32;
    e->headSwayX += (e->headSwayVelX - e->headSwayX / 32) * 6 / 5;
    e->headSwayY += (e->headSwayVelY - e->headSwayY / 32) * 6 / 5;
    e->headSwayZ += (e->headSwayVelZ - e->headSwayZ / 32) * 6 / 5;
    e->pose[0].vx = -0x400;
    e->pose[3].vz = 0x80;
    e->pose[2].vz = 0x80;
    e->pose[0].vy = 0;
    e->pose[0].vz = 0;
    e->pose[2].vx = 0x60 - (e->headSwayX >> 5);
    e->pose[3].vx = -0x60 - (e->headSwayX >> 5);
    temp = e->headSwayY >> 5;
    e->pose[3].vy = temp;
    e->pose[2].vy = temp;
    e->pose[5].vx = -e->headSwayX;
    e->pose[5].vy = -e->headSwayY;
    e->pose[5].vz = (e->headSwayZ >> 3) - (Boxing_Hypot_80111B30(e->headSwayX, e->headSwayY) >> 4);
    e->pose[4].vz = 0x800;
    e->pose[4].vx = e->headSwayY >> 5;
    e->pose[4].vy = e->headSwayX >> 5;
}
