#include "ctx.h"
#include "skiracer.h"

extern s16 D_800BCE86_sessionSeed;
extern s32 Ski_ScrambleSeed_8011F004(s16);

void Ski_ResetRacer_80111B78(SkiRacer *o, s16 id) {
    s16 i;
    s32 t;

    o->velX = 0;
    o->unk14 = 0;
    o->velZ = 0;
    o->unk1C = 0;
    o->unk3C = 0;
    o->flags = 1;
    o->unk20 = 0;
    o->unk66 = 0;
    o->unk22 = 0;
    o->unk68 = 0;
    o->skiAngle0 = 0;
    o->skiAngleTarget0 = 0;
    o->skiAngle1 = 0;
    o->skiAngleTarget1 = 0;
    o->unk2C = 0;
    o->unk6A = 0;
    o->unk6C = 0;
    t = id << 8;
    o->unk6E = (Ski_ScrambleSeed_8011F004(D_800BCE86_sessionSeed + t) & 0x1F) + 4;
    o->unk2E = 0;
    o->unk32 = 0;
    o->unk30 = 0;
    o->unk2A = 0;
    o->unk28 = 0;
    o->unk42 = 0;
    o->unk40 = 0;
    o->unk44 = 0;
    o->unk46 = 0;
    o->unk48 = 0;
    o->unk4A = 0;
    o->bumpTimer = 0;
    o->unk4E = -1;
    o->lap = 0;
    o->unk54 = 0;
    o->unk52 = 0;
    o->finishTime[1] = 0;
    o->finishTime[0] = 0;
    o->unk5A = 0;
    o->node = 0;
    o->unk60 = 0;
    o->unk70 = 0;
    o->unk74 = 0;
    for (i = 0; i < 2; i++) {
        o->listeners[i]->unk8 = 0;
        o->listeners[i]->unk0 = o->listeners[i]->unk4 = -1;
        o->listeners[i]->unkA = 0;
        o->listeners[i]->unkC = 0;
    }
}
