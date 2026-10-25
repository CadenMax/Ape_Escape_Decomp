#include "ctx.h"

extern s16 Ski_PlaySEPan_8011F358(s16 idx, s16 x, s16 y, s16 z);

void Ski_PlaySEAtDistance_80117104(s16 id, s32 pan, s32 dist) {
    s16 l, r;

    dist = (dist >> 6) - 8;
    if (dist < 16) {
        dist = 16;
    }

    if (dist <= 256) {
        if (pan <= 0) {
            l = 0x10000 / dist;
            r = 0x10000 / (dist - pan);
        } else {
            l = 0x10000 / (dist + pan);
            r = 0x10000 / dist;
        }

        Ski_PlaySEPan_8011F358(id, l, r, 0x1000);
    }
}
