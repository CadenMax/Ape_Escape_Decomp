#include "ctx.h"
#include "skiracer.h"

extern s16 D_801403BE_sessionSeed;
extern s16 Ski_ScrambleSeed_8011F004(s16 seed);

void Ski_ResetRacer_80111B78(SkiRacer *o, s16 id) {
    s16 i;
    s32 t;

    o->velX = 0;
    o->velY = 0;
    o->velZ = 0;
    o->headingVel = 0;
    o->ySpringVel = 0;
    o->flags = 1;
    o->push0 = 0;
    o->cpuPush0 = 0;
    o->push1 = 0;
    o->cpuPush1 = 0;
    o->angle0 = 0;
    o->angleTarget0 = 0;
    o->angle1 = 0;
    o->angleTarget1 = 0;
    o->skiSpread = 0;
    o->skiSpreadTarget = 0;
    o->wobblePhase = 0;
    t = id << 8;
    o->wobbleStep = (Ski_ScrambleSeed_8011F004(D_801403BE_sessionSeed + t) & 0x1F) + 4;
    o->pushBoostCharge = 0;
    o->pushBoostPulse = 0;
    o->pushBoost = 0;
    o->angleSmooth1 = 0;
    o->angleSmooth0 = 0;
    o->groundSlope1 = 0;
    o->groundSlope0 = 0;
    o->groundSlopeAcross = 0;
    o->unk46 = 0;
    o->lateralVel = 0;
    o->wallHitTimer = 0;
    o->bumpTimer = 0;
    o->lapLineNet = -1;
    o->lap = 0;
    o->lapTicks = 0;
    o->lapSeconds = 0;
    o->raceTime[1] = 0;
    o->raceTime[0] = 0;
    o->cpuNode = 0;
    o->gate = 0;
    o->gateSearchOfs = 0;
    o->wrongWayTimer = 0;
    o->rumbleCounter = 0;

    for (i = 0; i < 2; i++) {
        o->loopSounds[i]->panAngle = 0;
        o->loopSounds[i]->camDist = o->loopSounds[i]->prevCamDist = -1;
        o->loopSounds[i]->voice0Level = 0;
        o->loopSounds[i]->mixDist = 0;
    }
}
