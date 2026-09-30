#include "ctx.h"

typedef struct {
    u8 pad[0x80];
} Obj;

extern u16 D_800BCEC0_raceFlags;
extern s16 D_800BCE40_racerCount;
extern s16 D_80179D58_gridOrder[];
extern Obj D_80141E30_racers[];
extern void func_80112690(Obj *, s16);
extern void Ski_CollideRacers_801167E8(void);
extern void Ski_StepCpuThinkSlot_8010ED98(void);
extern void Ski_MixLoopSE_80112454(void);

void Ski_UpdateRacers_80115C48(void) {
    s16 i;

    if (D_800BCEC0_raceFlags & 0x400) {
        for (i = 0; i < D_800BCE40_racerCount; i++) {
            func_80112690(&D_80141E30_racers[D_80179D58_gridOrder[i]], D_80179D58_gridOrder[i]);
        }
    } else {
        for (i = 0; i < 5; i++) {
            func_80112690(&D_80141E30_racers[i], i);
        }
    }
    Ski_CollideRacers_801167E8();
    Ski_StepCpuThinkSlot_8010ED98();
    Ski_MixLoopSE_80112454();
}
