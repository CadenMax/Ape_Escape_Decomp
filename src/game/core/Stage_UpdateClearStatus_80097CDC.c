#include "ctx.h"
#include "game.h"

typedef struct Entry {
    u8 unk0;
    u8 unk1;
    u8 monkeysToCatch;                  // Game.monkeysToCatch source
    u8 stageCoins;                      // Specter Coins in the level
    u8 monkeysToCatchTimeAttack;        // Time Attack monkeys to catch (level table byte 4; Game.monkeysToCatch in mode 0x13)
    u8 pad5[0xB];
} Entry;

typedef struct Info {
    s32 bestTime;                       // bestTime
    u16 monkeysCaught;                  // monkeysCaught
    u16 monkeysToCatch;                 // monkeysToCatch
    u16 stageMonkeys;                   // stageMonkeys
    u16 monkeysToCatchTimeAttack;       // Time Attack monkeys to catch (level table byte 4; Game.monkeysToCatch in mode 0x13)
    u16 coins;                          // Game.coins in modes 0xB / 0x13, else 0
    u16 coinTotal;                      // coins in the level (level table byte 3; levels 0x18-0x1D summed)
    u16 clearStatus;                    // clearStatus
} Info;

extern Game D_800EC410_game;
extern u8 D_800DFD70_specterLandMonkeysCaught;
extern u8 D_800DFD58_stageMonkeysCaught[];
extern s32 Save_BestTime_80096694(s32);
extern u16 Stage_MonkeyCount_800966CC(s32);
extern s32 Save_StageStatus_80096660(s32);

s32 Stage_UpdateClearStatus_80097CDC(void) {
    if (D_800EC410_game.gameMode != 0xB || D_800EC410_game.stageKind == 3) {
        return 0;
    }

    switch (D_800EC410_game.stage) {
    case 0x11:
    case 0x16:
    case 0x18:
    case 0x19:
    case 0x1A:
    case 0x1B:
    case 0x1C:
    case 0x1D:
        if (D_800EC410_game.monkeysCaught >= D_800EC410_game.monkeysToCatch) {
            D_800EC410_game.clearStatus = 2;
        } else {
            D_800EC410_game.clearStatus = 1;
        }
        break;
    case 0x1E:
        D_800EC410_game.clearStatus = 2;
        break;
    default:
        if (D_800EC410_game.monkeysCaught >= D_800EC410_game.monkeysToCatch) {
            D_800EC410_game.clearStatus = 1;
        }

        if (D_800EC410_game.monkeysCaught >= D_800EC410_game.stageMonkeys) {
            D_800EC410_game.clearStatus = 2;
        }
        break;
    }

    return 0;
}

// Fills *out with a level's info record (best time, monkeys caught / to catch / total, Time Attack count, coins, coin total, clear status); -1 if idx >= 0x20, else 0
s32 Stage_GetInfo_80097DEC(u32 idx, Info *out) {
    Entry *e;
    s32 i;
    Entry *q;

    if (idx >= 0x20) {
        return -1;
    }

    e = (Entry *)0x80102400;
    out->bestTime = Save_BestTime_80096694(idx);
    out->stageMonkeys = Stage_MonkeyCount_800966CC(idx);
    out->monkeysToCatchTimeAttack = e[idx].monkeysToCatchTimeAttack;
    out->monkeysToCatch = e[idx].monkeysToCatch;
    out->clearStatus = Save_StageStatus_80096660(idx);

    if (idx - 0x18 < 6) {
        out->coinTotal = 0;

        for (i = 0x18; i < 0x1E; i++) {
            out->coinTotal += ((Entry *)0x80102400)[i].stageCoins;
        }
    } else {
        out->coinTotal = e[idx].stageCoins;
    }

    if (D_800EC410_game.gameMode == 0xB || D_800EC410_game.gameMode == 0x13) {
        out->coins = D_800EC410_game.coins;
        out->monkeysCaught = D_800EC410_game.monkeysCaught;
    } else {
        out->coins = 0;

        if (idx - 0x18 < 6) {
            out->monkeysCaught = D_800DFD70_specterLandMonkeysCaught;
        } else {
            out->monkeysCaught = D_800DFD58_stageMonkeysCaught[idx];
        }
    }

    return 0;
}
