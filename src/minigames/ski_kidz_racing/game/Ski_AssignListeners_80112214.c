#include "ctx.h"
#include "skiracer.h"

extern u16 D_801403F8_raceFlags;
extern s16 D_801403AC_listenerCount;
extern s16 D_80179D58_gridOrder[];
extern SkiRacer D_80141E30_racers[];
extern SkiListener D_80141D80_listeners[];

void Ski_AssignListeners_80112214(void) {
    s16 i;

    if (!(D_801403F8_raceFlags & 0x400)) {
        D_801403AC_listenerCount = 5;
        for (i = 0; i < 5; i++) {
            D_80141E30_racers[i].listeners[1] = &D_80141D80_listeners[i];
            D_80141E30_racers[i].listeners[0] = &D_80141D80_listeners[i];
        }
    } else {
        D_801403AC_listenerCount = 4;
        for (i = 0; i < 2; i++) {
            D_80141E30_racers[D_80179D58_gridOrder[i]].listeners[0] = &D_80141D80_listeners[i];
            D_80141E30_racers[D_80179D58_gridOrder[i]].listeners[1] = &D_80141D80_listeners[i + 2];
        }
        for (i = 4; i < 5; i++) {
            D_80141E30_racers[i].listeners[1] = &D_80141D80_listeners[4];
            D_80141E30_racers[i].listeners[0] = &D_80141D80_listeners[4];
        }
    }
}
