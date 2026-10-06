#include "ctx.h"

typedef struct {
    u8 unk0[0x12C];
    s16 roomIds[24];
} Blob;

typedef struct {
    u8 unk0[0xE];
    // volatile: keeps the load as lhu + sll/sra instead of lh; needed for the byte match
    volatile u16 coinTotal;             // Info.coinTotal of Level_GetInfo_80097DEC: coins in the level (level table byte 3; levels 0x18-0x1D summed)
} Pad;

extern u8 D_801398F4_eraLevels[];
extern Blob D_80138A00_eraTable[];

extern s32 Room_Level_80010CC0(s32);
extern void Level_GetInfo_80097DEC(s32, Pad *);
extern s32 Save_RaceFlags_80096590(s32);
extern s32 Save_LevelCoins_80098090(s32);

// Nonzero when the level's second badge is shown: the yellow coin face. The
// same icon appears on the stage briefing as "1/1" coins (PCSX-Redux), so this
// is "all coins collected": Save_LevelCoins_80098090(id) is compared with the count
// Level_GetInfo_80097DEC wrote to the scratchpad. Room_Level_80010CC0 maps a room id to what
// looks like a 1-based level number; 7 and 14 ("Buzz Attack Part 1/2") test a
// flag bit instead, and 30 never shows it.
s32 LevelSelect_AllCoins_80138444(s32 era, s32 level) {
    s32 id;

    id = Room_Level_80010CC0(D_80138A00_eraTable[era].roomIds[D_801398F4_eraLevels[(level * 2) + (era * 9) + 1]]);
    Level_GetInfo_80097DEC(id, (Pad *)0x1F800000);
    switch (id) {
    case 7:
        return Save_RaceFlags_80096590(0x13) & 0x10;
    case 14:
        return Save_RaceFlags_80096590(0x24) & 0x10;
    case 30:
        return 0;
    default:
        return Save_LevelCoins_80098090(id) == (s16)((Pad *)0x1F800000)->coinTotal;
    }
}
