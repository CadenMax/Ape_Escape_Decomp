#include "ctx.h"

typedef struct StageInfo {
    u8 unk0;
    u8 unk1[0xF];
} StageInfo;

extern s32 Level_FirstRoom_8009772C(s32);
extern s32 Save_RoomCoinTaken_800849D4(s32);

// Coins collected in level `arg0`: the level's rooms (first room +
// room count from the per-level table at 0x80102400) that pass
// Save_RoomCoinTaken. Levels 0x18..0x1D (Specter Land) count together.
// LevelSelect_AllCoins compares this with the level's coin total.
s32 Save_LevelCoins_80098090(s32 arg0) {
    StageInfo *tbl;
    s32 start;
    s32 total;
    s32 i;
    s32 count;

    tbl = (StageInfo *)0x80102400;
    if ((u32)(arg0 - 0x18) < 6U) {
        start = Level_FirstRoom_8009772C(0x18);
        total = tbl[0x18].unk0;
        for (i = 0x19; i < 0x1E; i++) {
            total += tbl[i].unk0;
        }
        count = 0;
    } else {
        start = Level_FirstRoom_8009772C(arg0);
        total = tbl[arg0].unk0;
        count = 0;
    }
    for (i = start; i < start + total; i++) {
        if (Save_RoomCoinTaken_800849D4(i) != 0) {
            count++;
        }
    }
    return count;
}
