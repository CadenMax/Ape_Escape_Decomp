#include "ctx.h"
#include "game.h"

extern Game D_800EC410;
extern u32 D_800DFE00[];
extern s32 Stage_IsTimed_80097758(void);

s32 Save_UpdateBestTime_800962B0(void) {
    if (Stage_IsTimed_80097758() != 0) {
        if ((D_800EC410.level >= 0x18) && (D_800EC410.level < 0x1E)) {
            D_800EC410.bestTime = D_800DFE00[0x18];
            if (D_800EC410.stageClock < D_800DFE00[0x18]) {
                D_800DFE00[0x18] = D_800EC410.stageClock;
                return 0;
            }
            return 0;
        }
        D_800EC410.bestTime = D_800DFE00[D_800EC410.level];
        if (D_800EC410.stageClock < D_800DFE00[D_800EC410.level]) {
            D_800DFE00[D_800EC410.level] = D_800EC410.stageClock;
        }
        return 0;
    }
    return 0;
}
