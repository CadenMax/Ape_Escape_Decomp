#include "ctx.h"

typedef struct StageInfo {
    u8 roomCount;                       // rooms in the level
    u8 unk1[0xF];
} StageInfo;

extern s32 Stage_FirstRoom_8009772C(s32);
extern s32 Save_RoomCoinTaken_800849D4(s32);

// Coins collected in `level`: the level's rooms (first room +
// room count from the per-level table at 0x80102400) that pass
// Save_RoomCoinTaken. Levels 0x18..0x1D (Specter Land) count together.
// Callers: LevelSelect_AllCoins (compares it with the level's coin total), Briefing_DrawCounts
// and Pause_StatusScreen (draw it).
s32 Save_StageCoins_80098090(s32 level) {
    StageInfo *tbl;
    s32 start;
    s32 total;
    s32 i;
    s32 count;

    tbl = (StageInfo *)0x80102400;

    if ((u32)(level - 0x18) < 6U) {
        start = Stage_FirstRoom_8009772C(0x18);
        total = tbl[0x18].roomCount;

        for (i = 0x19; i < 0x1E; i++) {
            total += tbl[i].roomCount;
        }

        count = 0;
    } else {
        start = Stage_FirstRoom_8009772C(level);
        total = tbl[level].roomCount;
        count = 0;
    }

    for (i = start; i < start + total; i++) {
        if (Save_RoomCoinTaken_800849D4(i) != 0) {
            count++;
        }
    }

    return count;
}
