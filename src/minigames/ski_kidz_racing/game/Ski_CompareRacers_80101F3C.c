#include "ctx.h"
#include "skiracer.h"

extern s32 Ski_CompareTime_8011ED9C(u8 *a, u8 *b);

s16 Ski_CompareRacers_80101F3C(SkiRacer *a, SkiRacer *b) {
    u16 fa;
    u16 fb;

    fa = a->flags;
    fb = b->flags;
    if ((fa | fb) & 0x4000) {
        if ((fa & fb) & 0x4000) {
            return Ski_CompareTime_8011ED9C((u8 *)b->raceTime, (u8 *)a->raceTime);
        }

        if (fa & 0x4000) {
            return 1;
        }

        return -1;
    }

    if (a->lap + a->lapLineNet != b->lap + b->lapLineNet) {
        return ((u16)a->lap + (u16)a->lapLineNet) - ((u16)b->lap + (u16)b->lapLineNet);
    }

    if (a->gate != b->gate) {
        return (u16)a->gate - (u16)b->gate;
    }

    return a->gateDist - b->gateDist;
}
