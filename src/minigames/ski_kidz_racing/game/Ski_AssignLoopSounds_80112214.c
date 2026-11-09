#include "ctx.h"
#include "skiracer.h"
#include "ski.h"

// Data other files use too (declared in their headers), defined in the file that owns it.
s16 D_801403AC_loopSoundCount = 0;

void Ski_AssignLoopSounds_80112214(void) {
    s16 i;

    if (!(D_801403F8_raceFlags & SKI_RACE_MATCH_RACE)) {
        D_801403AC_loopSoundCount = 5;

        for (i = 0; i < 5; i++) {
            D_80141E30_racers[i].loopSounds[1] = &D_80141D80_loopSounds[i];
            D_80141E30_racers[i].loopSounds[0] = &D_80141D80_loopSounds[i];
        }
    } else {
        D_801403AC_loopSoundCount = 4;

        for (i = 0; i < 2; i++) {
            D_80141E30_racers[D_80179D58_gridOrder[i]].loopSounds[0] = &D_80141D80_loopSounds[i];
            D_80141E30_racers[D_80179D58_gridOrder[i]].loopSounds[1] = &D_80141D80_loopSounds[i + 2];
        }

        for (i = 4; i < 5; i++) {
            D_80141E30_racers[i].loopSounds[1] = &D_80141D80_loopSounds[4];
            D_80141E30_racers[i].loopSounds[0] = &D_80141D80_loopSounds[4];
        }
    }
}
