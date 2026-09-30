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
            return Ski_CompareTime_8011ED9C((u8 *)b->finishTime, (u8 *)a->finishTime);
        }
        if (fa & 0x4000) {
            return 1;
        }
        return -1;
    }
    if (a->lap + a->unk4E != b->lap + b->unk4E) {
        return ((u16)a->lap + (u16)a->unk4E) - ((u16)b->lap + (u16)b->unk4E);
    }
    if (a->node != b->node) {
        return (u16)a->node - (u16)b->node;
    }
    return a->unk5E - b->unk5E;
}
