#include "ctx.h"

extern s32 Save_CountCoins_80084AD4(void);
extern s32 Save_RaceFlags_80096590(s32);

// Specter coins plus 5 for each of rooms 0x13 and 0x24 (the Buzz Attack races) whose race flags have bit 0x10: the count TimeStation_ArcadePadUpdate_8013DEFC (room 0x5B) and TimeStation_CoinModelInit_8013E280 (listed in the mechanism tables of rooms 0x58 and 0x5B) test.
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
