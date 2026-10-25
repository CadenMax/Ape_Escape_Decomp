#include "ctx.h"
#include "skiracer.h"

extern u16 D_801403F8_raceFlags;
extern u16 D_8014040C_options;
extern s16 Ski_PlaySEPan_8011F358(s16 idx, s16 x, s16 y, s16 z);

void Ski_PlayRacerSE_8010EE00(SkiRacer *o, s16 se) {
    s16 i;
    s16 k;
    s32 dd;
    s32 n;
    s16 a;
    s16 b;
    s32 d;

    if (!(D_801403F8_raceFlags & 0x400)) {
        n = (o->loopSounds[0]->camDist >> 6) - 8;
        d = o->loopSounds[0]->panAngle;

        if (n < 0x10) {
            n = 0x10;
        }

        if (n < 0x101) {
            if (d <= 0) {
                a = 0x10000 / n;
                b = 0x10000 / (n - d);
            } else {
                a = 0x10000 / (n + d);
                b = 0x10000 / n;
            }

            Ski_PlaySEPan_8011F358(se, a, b, 0x1000);
        }
    } else {
        for (i = 0; i < 2; i++) {
            if (D_8014040C_options & 2) {
                if (i == 0) {
                    k = -0x40;
                } else {
                    k = 0x40;
                }
            } else {
                k = 0;
            }

            n = (o->loopSounds[i]->camDist >> 6) - 8;
            dd = k;

            if (n < 0x10) {
                n = 0x10;
            }

            if (n < 0x101) {
                if (dd <= 0) {
                    a = 0x10000 / n;
                    b = 0x10000 / (n - dd);
                } else {
                    a = 0x10000 / (n + dd);
                    b = 0x10000 / n;
                }

                Ski_PlaySEPan_8011F358(se, a, b, 0x1000);
            }
        }
    }
}
