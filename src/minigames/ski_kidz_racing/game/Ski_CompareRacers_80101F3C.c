#include "ctx.h"
#include "skiracer.h"
#include "ski.h"

s16 Ski_CompareRacers_80101F3C(SkiRacer *a, SkiRacer *b) {
    u16 fa;
    u16 fb;

    fa = a->flags;
    fb = b->flags;
    if ((fa | fb) & 0x4000) {
        if ((fa & fb) & 0x4000) {
            return Ski_CompareTime_8011ED9C((SkiTime *)b->raceTime, (SkiTime *)a->raceTime);
        }

        if (fa & 0x4000) {
            return 1;
        }

        return -1;
    }

    if (a->lap + a->lapLineNet != b->lap + b->lapLineNet) {
        return (a->lap + a->lapLineNet) - (b->lap + b->lapLineNet);
    }

    if (a->gate != b->gate) {
        return a->gate - b->gate;
    }

    return a->gateDist - b->gateDist;
}
