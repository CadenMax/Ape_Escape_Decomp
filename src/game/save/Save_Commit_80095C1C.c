#include "ctx.h"
#include "game.h"
#include "card.h"


extern CardSlot D_800E00D8_save;
extern Game D_800EC410_game;
extern u16 D_800DFC30_coinTable[];
extern s32 D_800DFE90_raceFlags;
extern s32 D_800DFE00_bestTimes[];
extern u8 D_800DF8E0_roomMonkeyStates[];
extern u8 D_800DFD30_stageStatus[];
extern u8 D_800DFD58_stageMonkeysCaught[];
extern s32 D_800DFE98_progressBytes[];
extern s32 D_800DFE8C_trainingDone;
extern s32 D_800DFEB8_briefedEras;
extern s32 D_800DFEBC_seenCutscenes;

extern s32 Stage_IsTimed_80097758(void);
extern s32 Stage_FirstRoom_8009772C(s32);
extern void Save_PackHeader_80095E24(void);
extern void Save_StoreFlags_80095DCC(void);

s32 Save_Commit_80095C1C(void) {
    s32 i;
    u8 *src;

    D_800E00D8_save.room = Stage_FirstRoom_8009772C(D_800EC410_game.stage);
    ((CardSlotGameOverWord *)&D_800E00D8_save)->gameOvers = D_800EC410_game.gameOvers;
    Save_PackHeader_80095E24();

    D_800E00D8_save.raceFlags = D_800DFE90_raceFlags;

    for (i = 0; i < 0x80; i++) {
        D_800E00D8_save.coinTable[i] = D_800DFC30_coinTable[i];
    }

    if (Stage_IsTimed_80097758() != 0) {
        for (i = 0; i < 0x20; i++) {
            D_800E00D8_save.bestTimes[i] = D_800DFE00_bestTimes[i];
        }

        return 0;
    }

    Save_StoreFlags_80095DCC();
    src = D_800DF8E0_roomMonkeyStates;

    for (i = 0; i < 0x2F0; i++) {
        D_800E00D8_save.roomMonkeyStates[i] = src[i];
    }

    for (i = 0; i < 0x20; i++) {
        D_800E00D8_save.stageStatus[i] = D_800DFD30_stageStatus[i];
        D_800E00D8_save.monkeysCaught[i] = D_800DFD58_stageMonkeysCaught[i];
    }

    for (i = 0; i < 8; i++) {
        D_800E00D8_save.progressBytes[i] = D_800DFE98_progressBytes[i];
    }

    D_800E00D8_save.trainingDone = D_800DFE8C_trainingDone;
    D_800E00D8_save.briefedEras = D_800DFEB8_briefedEras;
    D_800E00D8_save.seenCutscenes = D_800DFEBC_seenCutscenes;
    return 0;
}
