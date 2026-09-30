#include "ctx.h"
#include "boxer.h"

extern MATRIX D_8012CC88_identityMatrix;

void Boxing_ResetBoxerState_80104DC8(Boxer *o) {
    s16 i;

    o->unkA = o->unkC = 0;
    o->unkE = o->unk10 = 0;
    o->unk14 = o->unk18 = 0;
    o->unk1C = o->unk20 = 0;
    o->unk24 = o->unk28 = 0;
    o->unk2C = o->unk30 = 0;
    o->unk34 = o->unk36 = o->unk38 = 0;
    o->unk3A = o->unk3C = o->unk3E = 0;
    o->clashCooldown[0] = o->clashCooldown[1] = 0;
    o->hitCooldown[0] = o->hitCooldown[1] = 0;
    o->bodyMat = D_8012CC88_identityMatrix;
    o->bodyMatInv = D_8012CC88_identityMatrix;

    for (i = 0; i < 2; i++) {
        o->head[i].vx = o->head[i].vy = o->head[i].vz = 0;
        o->glove[0][i] = o->head[i];
        o->glove[1][i] = o->head[i];
    }

    for (i = 0; i < 17; i++) {
        o->pose[i].vx = 0;
        o->pose[i].vy = 0;
        o->pose[i].vz = 0;
    }

    o->stunTimer = 0;
    o->stunLevel = 0;
    o->downTimer = 0;
    o->damageBuildup = 0;
    o->unk330 = 0;
    o->unk36E = o->unk370 = 0;

    for (i = 0; i < 2; i++) {
        o->unk372[i] = 0;
        o->unk376[i] = 0;
        o->unk37A[i] = 0;
    }

    for (i = 0; i < 8; i++) {
        o->unk37E[i] = o->unk38E[i] = 0;
    }

    o->unk39E = 0;
    o->stick[0] = o->stick[1] = o->stick[2] = o->stick[3] = 0;
}
