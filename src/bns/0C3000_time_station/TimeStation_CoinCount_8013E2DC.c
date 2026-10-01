#include "ctx.h"

extern s32 Save_CountCoins_80084AD4(void);
extern s32 Save_RaceFlags_80096590(s32);

// Specter coins plus 5 for each finished Buzz Attack race (19 and 36): the count the room 0x5B arcade pads and the room 0x58 unlock models test.
s32 TimeStation_CoinCount_8013E2DC(void) {
    s32 n = Save_CountCoins_80084AD4();

    if (Save_RaceFlags_80096590(0x13) & 0x10) {
        n += 5;
    }
    if (Save_RaceFlags_80096590(0x24) & 0x10) {
        n += 5;
    }
    return n;
}
