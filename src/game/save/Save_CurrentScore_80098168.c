#include "ctx.h"

typedef struct Unk8009824C {
    u8 unk0[0x28]; // 0x000
    u8 stageStatus[0x20];               // CardSlot.stageStatus
    u8 monkeysCaught[0x20];             // CardSlot.monkeysCaught
    u16 coinTable[0x80];                // CardSlot.coinTable
    u8 unk168[0x500]; // 0x168
    s32 raceFlags;                      // CardSlot.raceFlags
    s32 progressBytes[8];               // CardSlot.progressBytes
    s32 unk68C; // 0x68C
    s32 bestTimes[0x20];                // CardSlot.bestTimes
    u8 unk710[0x90]; // 0x710
} Unk8009824C;

extern u16 D_800DFC30_coinTable[];
extern u8 D_800DFD30_stageStatus[];
extern u8 D_800DFD58_stageMonkeysCaught[];
extern s32 D_800DFE00_bestTimes[];
extern s32 D_800DFE90_raceFlags;
extern s32 D_800DFE98_progressBytes[];

void Save_CompletionScore_8009824C(Unk8009824C *arg0);

// Declared void, but Pause_HubStatusScreen uses the result: Save_CompletionScore's return is left in v0.
void Save_CurrentScore_80098168(void) {
    Unk8009824C save;
    s32 i;

    save.raceFlags = D_800DFE90_raceFlags;

    for (i = 0; i < 0x80; i++) {
        save.coinTable[i] = D_800DFC30_coinTable[i];
    }

    for (i = 0; i < 0x20; i++) {
        save.bestTimes[i] = D_800DFE00_bestTimes[i];
        save.stageStatus[i] = D_800DFD30_stageStatus[i];
        save.monkeysCaught[i] = D_800DFD58_stageMonkeysCaught[i];
    }

    for (i = 0; i < 8; i++) {
        save.progressBytes[i] = D_800DFE98_progressBytes[i];
    }

    Save_CompletionScore_8009824C(&save);
}
