#include "ctx.h"
#include "ski.h"

void Ski_VSyncCallback_8011FDFC(void) {
    if (DrawSync(1) == 0) {
        if (D_80140502_vsyncFlags & 4) {
            PutDispEnv(&D_80179C58_dispEnvs[D_801403D0_bufIdx]);
            PutDrawEnv(&D_80179C80_drawEnvs[D_801403D0_bufIdx]);

            if (D_801403F8_raceFlags & SKI_RACE_MATCH_RACE) {
                DrawOTag(D_80140340_curOt2);
            }

            DrawOTag(D_801403A4_curOt);
            D_80140502_vsyncFlags &= ~4;
        } else if (D_80140502_vsyncFlags & 8) {
            D_801404E4_vsyncCount++;
            PutDispEnv((D_801404E4_vsyncCount & 0x10) ? &D_80179C58_dispEnvs[0] : &D_80179C58_dispEnvs[1]);
        }
    }

    Ski_StepBGMFade_8011F500();

    if (D_80140502_vsyncFlags & 2) {
        Snd_Tick_8012D298();
    }
}
