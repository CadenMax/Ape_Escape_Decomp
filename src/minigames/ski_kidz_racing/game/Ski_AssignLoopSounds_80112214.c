#include "ctx.h"
#include "skiracer.h"

extern u16 D_801403F8_raceFlags;
extern s16 D_801403AC_loopSoundCount;
extern s16 D_80179D58_gridOrder[];
extern SkiRacer D_80141E30_racers[];
extern SkiLoopSound D_80141D80_loopSounds[];

void Ski_AssignLoopSounds_80112214(void) {
    s16 i;

    if (!(D_801403F8_raceFlags & 0x400)) {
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
