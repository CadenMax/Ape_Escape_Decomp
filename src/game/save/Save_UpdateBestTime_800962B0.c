#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;
extern u32 D_800DFE00_bestTimes[];
extern s32 Stage_IsTimed_80097758(void);

s32 Save_UpdateBestTime_800962B0(void) {
    if (Stage_IsTimed_80097758() != 0) {
        if ((D_800EC410_game.stage >= 0x18) && (D_800EC410_game.stage < 0x1E)) {
            D_800EC410_game.bestTime = D_800DFE00_bestTimes[0x18];

            if (D_800EC410_game.stageClock < D_800DFE00_bestTimes[0x18]) {
                D_800DFE00_bestTimes[0x18] = D_800EC410_game.stageClock;
                return 0;
            }

            return 0;
        }

        D_800EC410_game.bestTime = D_800DFE00_bestTimes[D_800EC410_game.stage];

        if (D_800EC410_game.stageClock < D_800DFE00_bestTimes[D_800EC410_game.stage]) {
            D_800DFE00_bestTimes[D_800EC410_game.stage] = D_800EC410_game.stageClock;
        }

        return 0;
    }

    return 0;
}
