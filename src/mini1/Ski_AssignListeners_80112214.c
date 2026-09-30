#include "ctx.h"

typedef struct {
    u8 pad[0x1C];
} E;

typedef struct {
    u8 pad[0x78];
    E *unk78;
    E *unk7C;
} Obj;

extern u16 D_800BCEC0_raceFlags;
extern s16 D_800BCE74_listenerCount;
extern s16 D_80179D58_gridOrder[];
extern Obj D_80141E30_racers[];
extern E D_80141D80_listeners[];

void Ski_AssignListeners_80112214(void) {
    s16 i;

    if (!(D_800BCEC0_raceFlags & 0x400)) {
        D_800BCE74_listenerCount = 5;
        for (i = 0; i < 5; i++) {
            D_80141E30_racers[i].unk7C = &D_80141D80_listeners[i];
            D_80141E30_racers[i].unk78 = &D_80141D80_listeners[i];
        }
    } else {
        D_800BCE74_listenerCount = 4;
        for (i = 0; i < 2; i++) {
            D_80141E30_racers[D_80179D58_gridOrder[i]].unk78 = &D_80141D80_listeners[i];
            D_80141E30_racers[D_80179D58_gridOrder[i]].unk7C = &D_80141D80_listeners[i + 2];
        }
        for (i = 4; i < 5; i++) {
            D_80141E30_racers[i].unk7C = &D_80141D80_listeners[4];
            D_80141E30_racers[i].unk78 = &D_80141D80_listeners[4];
        }
    }
}
