#include "ctx.h"
#include "card.h"


extern CardSlot D_800E00D8_save;
extern u8 D_800DF8E0_roomMonkeyStates[][8];
extern u8 D_800DFD30_stageStatus[];
extern u8 D_800DFD58_stageMonkeysCaught[];
extern s32 D_800DFE00_bestTimes[];
extern s32 D_800DFD80_saveFlags[];

typedef struct { s32 a; s32 b; s32 c; s32 arr[8]; s32 d; s32 e; } S8C;
extern s32 D_800DFE8C_trainingDone;
extern s32 D_800DFE90_raceFlags;
extern s32 D_800DFE98_progressBytes[];
extern s32 D_800DFEB8_briefedEras;
extern s32 D_800DFEBC_seenCutscenes;




extern void Save_ClearCoins_80084990(void);
extern s32 Save_PackHeader_80095E24(void);

s32 Save_NewGame_80095A40(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 0x6A; i++) {
        for (j = 0; j < 8; j++) {
            D_800DF8E0_roomMonkeyStates[i][j] = 0;
        }
    }

    for (i = 0; i < 0x23; i++) {
        D_800DFD30_stageStatus[i] = 0;
        D_800DFD58_stageMonkeysCaught[i] = 0;
        D_800DFE00_bestTimes[i] = -1;
    }

    Save_ClearCoins_80084990();
    D_800E00D8_save.room = 1;
    Save_PackHeader_80095E24();

    for (i = 0; i < 0x10; i++) {
        D_800E00D8_save.name[i] = 0;
    }

    for (i = 0; i < 0x2F0; i++) {
        D_800E00D8_save.roomMonkeyStates[i] = 0;
    }

    for (i = 0; i < 0x20; i++) {
        D_800E00D8_save.stageStatus[i] = 0;
        D_800E00D8_save.monkeysCaught[i] = 0;
        D_800E00D8_save.bestTimes[i] = -1;
    }

    for (i = 0; i < 0x80; i++) {
        D_800E00D8_save.coinTable[i] = 0xFFFF;
    }

    for (i = 0; i < 0x63; i++) {
        D_800E00D8_save.minigameData[i] = 0;
    }

    ((CardSlotGameOverWord *)&D_800E00D8_save)->gameOvers = 0;
    D_800E00D8_save.stageCursor = 0;
    D_800E00D8_save.unk794 = 0;

    for (i = 0; i < 0x20; i++) {
        D_800DFD80_saveFlags[i] = 0;
    }

    for (i = 0; i < 8; i++) {
        D_800DFE98_progressBytes[i] = 0;
    }

    D_800DFE8C_trainingDone = 0;
    D_800DFE90_raceFlags = 0;
    D_800DFEB8_briefedEras = 0;
    D_800DFEBC_seenCutscenes = 0;
    return 0;
}
