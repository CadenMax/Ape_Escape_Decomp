#include "ctx.h"

typedef struct {
    u8 unk0[0x12C];
    s16 roomIds[24];
} Blob;

typedef struct {
    u8 unk0[0xE];
    // volatile: keeps the load as lhu + sll/sra instead of lh; needed for the byte match
    volatile u16 coinTotal;             // Info.coinTotal of Stage_GetInfo_80097DEC: coins in the level (level table byte 3; levels 0x18-0x1D summed)
} Pad;

extern u8 D_801398F4_eraStages[];
extern Blob D_80138A00_eraTable[];

extern s32 Room_Stage_80010CC0(s32);
extern void Stage_GetInfo_80097DEC(s32, Pad *);
extern s32 Save_RaceFlags_80096590(s32);
extern s32 Save_StageCoins_80098090(s32);

// Nonzero when the level's second badge is drawn: the yellow coin face (seen in the
// running game). Save_StageCoins_80098090(id) is compared with the coin total
// Stage_GetInfo_80097DEC wrote to the scratchpad, so it means every coin collected.
// Room_Stage_80010CC0 gives the level number of the level's first room; 7 and 14
// ("Buzz Attack Part 1/2" in the level names) test race flag bit 0x10 instead,
// and 30 never shows it.
s32 LevelSelect_AllCoins_80138444(s32 era, s32 level) {
    s32 id;

    id = Room_Stage_80010CC0(D_80138A00_eraTable[era].roomIds[D_801398F4_eraStages[(level * 2) + (era * 9) + 1]]);
    Stage_GetInfo_80097DEC(id, (Pad *)0x1F800000);

    switch (id) {
    case 7:
        return Save_RaceFlags_80096590(0x13) & 0x10;
    case 14:
        return Save_RaceFlags_80096590(0x24) & 0x10;
    case 30:
        return 0;
    default:
        return Save_StageCoins_80098090(id) == (s16)((Pad *)0x1F800000)->coinTotal;
    }
}
