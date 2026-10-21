#include "ctx.h"

typedef struct TimeEntry {
    u8 pad0[0x8];
    s16 bronzeTime;                     // rank time [0] (Bronze); a best time under it scores 5
    s16 silverTime;                     // rank time [1] (Silver); a best time under it scores 7
    s16 goldTime;                       // rank time [2] (Gold); a best time under it scores 8
    u8 padE[0x2];
} TimeEntry;

typedef struct Pair {
    u8 room;                            // coin-table room id; 0xFF ends
    u8 unk1;
} Pair;

typedef struct Save {
    u8 pad0[0x28];
    u8 stageStatus[0x19];               // CardSlot.stageStatus
    u8 pad41[0x5];
    u8 stageStatus1E;                   // stageStatus[0x1E] (outside the local 0x19-entry stageStatus)
    u8 pad47;
    u8 monkeysCaught[0x20];             // CardSlot.monkeysCaught
    Pair coinTable[0x80];               // CardSlot.coinTable
    u8 pad168[0x668 - 0x168];
    u32 raceFlags;                      // CardSlot.raceFlags
    u8 pad66C[0x4];
    u32 progressBytes4to7;              // progress bytes 4-7 as one word (bytes 4 and 5 tested)
    u8 progressByte8;                   // progress byte 8
    u8 pad675[0x690 - 0x675];
    u32 bestTimes[0x19];                // CardSlot.bestTimes
} Save;

extern s32 Save_TotalMonkeysCaught_80096390(u8 *);

s32 Save_CompletionScore_8009824C(Save *save) {
    s32 score;
    s32 i;
    Pair *p;

    score = Save_TotalMonkeysCaught_80096390(save->monkeysCaught);

    for (i = 0; i < 25; i++) {
        if (i != 0 && i != 7 && i != 14 && i != 18 && i != 19 && i != 23) {
            if (save->stageStatus[i] == 1) {
                score += 15;
            } else if (save->stageStatus[i] == 2) {
                score += 25;
            }

            if (save->bestTimes[i] < ((TimeEntry *) 0x80102400)[i].goldTime) {
                score += 8;
            } else if (save->bestTimes[i] < ((TimeEntry *) 0x80102400)[i].silverTime) {
                score += 7;
            } else if (save->bestTimes[i] < ((TimeEntry *) 0x80102400)[i].bronzeTime) {
                score += 5;
            }
        }
    }

    if (save->stageStatus1E == 2) {
        score += 15;
    }

    if (save->raceFlags & 0x10) {
        score += 15;
    }

    if (save->raceFlags & 0x1000) {
        score += 15;
    }

    p = save->coinTable;

    for (i = 0; i < 0x80; i++) {
        if (p[i].room == 0xFF) {
            break;
        }

        score += 2;
    }

    if ((save->progressBytes4to7 & 0xFF) == 5) {
        score += 8;
    }

    if (((save->progressBytes4to7 >> 8) & 0xFF) == 5) {
        score += 8;
    }

    if (save->progressByte8 == 5) {
        score += 8;
    }

    return score;
}
