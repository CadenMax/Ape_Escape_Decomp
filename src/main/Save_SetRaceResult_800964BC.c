#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;
extern s32 D_800DFE90_raceFlags;

s32 Save_SetRaceResult_800964BC(s32 arg0, s32 arg1) {
    u16 flags;

    if (arg0 == 0x13) {
        flags = 1;
        if (arg1 == 8) {
            if (!(D_800DFE90_raceFlags & 0x10)) {
                D_800EC410_game.coins = D_800EC410_game.coins + 5;
                flags = 9;
            }
            flags |= 0x10;
        }
        D_800DFE90_raceFlags &= 0xFFF7;
    } else {
        flags = 0x100;
        if (arg1 == 8) {
            if (!(D_800DFE90_raceFlags & 0x1000)) {
                D_800EC410_game.coins = D_800EC410_game.coins + 5;
                flags = 0x900;
            }
            flags |= 0x1000;
        }
        D_800DFE90_raceFlags &= 0xF7FF;
    }
    D_800DFE90_raceFlags |= flags;
    return 0;
}
