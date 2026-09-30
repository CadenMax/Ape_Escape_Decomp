#include "ctx.h"
#include "boxer.h"

extern s32 Boxing_Hypot_80111B30(s32, s32);

void Boxing_UpdateTrainingTarget_8010806C(Boxer *e) {
    s32 temp;

    e->y = -0x1B;
    e->unk3A -= e->unk34 / 32;
    e->unk3C -= e->unk36 / 32;
    e->unk3E -= e->unk38 / 32;
    e->unk34 += (e->unk3A - e->unk34 / 32) * 6 / 5;
    e->unk36 += (e->unk3C - e->unk36 / 32) * 6 / 5;
    e->unk38 += (e->unk3E - e->unk38 / 32) * 6 / 5;
    e->pose[0].vx = -0x400;
    e->pose[3].vz = 0x80;
    e->pose[2].vz = 0x80;
    e->pose[0].vy = 0;
    e->pose[0].vz = 0;
    e->pose[2].vx = 0x60 - (e->unk34 >> 5);
    e->pose[3].vx = -0x60 - (e->unk34 >> 5);
    temp = e->unk36 >> 5;
    e->pose[3].vy = temp;
    e->pose[2].vy = temp;
    e->pose[5].vx = -e->unk34;
    e->pose[5].vy = -e->unk36;
    e->pose[5].vz = (e->unk38 >> 3) - (Boxing_Hypot_80111B30(e->unk34, e->unk36) >> 4);
    e->pose[4].vz = 0x800;
    e->pose[4].vx = e->unk36 >> 5;
    e->pose[4].vy = e->unk34 >> 5;
}
