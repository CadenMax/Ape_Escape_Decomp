#include "ctx.h"
#include "game.h"

typedef struct {
    u8 roomCount;                       // roomCount
    u8 b1;
    u8 monkeysToCatch;                  // monkeysToCatch
    u8 stageCoins;                      // stageCoins
    u8 monkeysToCatchTimeAttack;        // Time Attack monkeys to catch (level table byte 4; Game.monkeysToCatch in mode 0x13)
    u8 pad[11];
} Entry;

extern Game D_800EC410_game;
extern u8 D_800DFFE0_timeAttackMonkeyStates[12][0x18];
extern u8 D_800DFEC0_stageMonkeyStates[12][0x18];
extern u8 D_800DF8E0_roomMonkeyStates[][8];
extern s16 D_800B3978_entryShowsHud;
extern s32 D_801544CC;
extern u16 D_800E00A0_roomMonkeyCounts[];
extern u8 D_800DFD48_specterLandStatus;
extern u8 D_800DFD70_specterLandMonkeysCaught;
extern u8 D_800DFD30_stageStatus[];
extern u8 D_800DFD58_stageMonkeysCaught[];
extern u16 D_800E00D0_entryClearStatus;
extern u16 D_800B396C_demoMonkeyCounts[];

extern s32 Room_Kind_80010CA4(s32);
extern s32 Room_Stage_80010CC0(s32);
extern void Monkeys_ClearSavedStates_8003319C(void);
extern void Mechanisms_ClearSavedStates_8005ADB0(void);
extern void Items_ClearCollected_80084894(void);
extern void Zako_ClearRoomKills_800509C4(void);
extern void Sound_Reset_80086220(void);
extern s32 Stage_FirstRoom_8009772C(s32);
extern s32 Stage_MonkeyCount_800966CC(s32);

s32 Stage_EnterRoom_80096794(s32 room) {
    s16 i;
    s16 j;
    s32 firstRoom;
    Entry *tbl;
    u8 *hdr;
    u8 *p;

    D_800EC410_game.stageKind = Room_Kind_80010CA4(room);
    D_800EC410_game.stage = Room_Stage_80010CC0(room);

    if (D_800EC410_game.transitionReq.b == 1) {
        D_800EC410_game.monkeysCaught = 0;

        if (D_800EC410_game.gameMode == 0x13) {
            for (i = 0; i < 12; i++) {
                for (j = 0; j < 8; j++) {
                    D_800DFFE0_timeAttackMonkeyStates[i][j] = 0;
                }
            }
        }
    }

    D_800EC410_game.zakoKills = 0;
    D_800B3978_entryShowsHud = 1;
    Monkeys_ClearSavedStates_8003319C();
    Mechanisms_ClearSavedStates_8005ADB0();
    Items_ClearCollected_80084894();
    Zako_ClearRoomKills_800509C4();
    Sound_Reset_80086220();
    firstRoom = Stage_FirstRoom_8009772C(D_800EC410_game.stage);
    if (firstRoom == room && D_800EC410_game.stage != 0x1F && D_800EC410_game.stage != 0x20 && D_800EC410_game.stage != 0x22 &&
        D_800EC410_game.stage != 0x21 && D_800EC410_game.stageKind != 3) {
        hdr = (u8 *)0x80154000 + *(s32 *)0x801544CC;
        tbl = (Entry *)0x80102400;
        p = hdr + 0x40;
        D_800EC410_game.unk8194 = hdr;
        D_800EC410_game.roomCount = tbl[D_800EC410_game.stage].roomCount;

        if (D_800EC410_game.gameMode == 0x13) {
            D_800EC410_game.monkeysToCatch = tbl[D_800EC410_game.stage].monkeysToCatchTimeAttack;
        } else {
            D_800EC410_game.monkeysToCatch = tbl[D_800EC410_game.stage].monkeysToCatch;
        }

        i = 0;
        D_800EC410_game.stageMonkeys = Stage_MonkeyCount_800966CC(D_800EC410_game.stage);

        for (; i < D_800EC410_game.roomCount * 2; i++) {
            D_800E00A0_roomMonkeyCounts[i] = ((u16 *)(p + 6))[i];
        }

        if ((u16)(D_800EC410_game.stage - 0x18) < 6) {
            D_800EC410_game.stageCoins = 0;

            for (i = 0x18; i < 0x1E; i++) {
                D_800EC410_game.stageCoins += tbl[i].stageCoins;
            }
        } else {
            D_800EC410_game.stageCoins = tbl[D_800EC410_game.stage].stageCoins;
        }

        if (firstRoom != 0x45) {
            if (D_800EC410_game.gameMode == 0x13) {
                for (i = 0; i < 12; i++) {
                    for (j = 0; j < 8; j++) {
                        D_800DFEC0_stageMonkeyStates[i][j] = 0;
                    }
                }

                if (D_800EC410_game.stage == 0x1C) {
                    for (j = 0; j < 8; j++) {
                        D_800DFEC0_stageMonkeyStates[0][j] = D_800DFFE0_timeAttackMonkeyStates[0][j];
                    }
                } else if (D_800EC410_game.stage == 0x1B) {
                    for (j = 0; j < 8; j++) {
                        D_800DFEC0_stageMonkeyStates[0][j] = D_800DFFE0_timeAttackMonkeyStates[1][j];
                        D_800DFEC0_stageMonkeyStates[1][j] = D_800DFFE0_timeAttackMonkeyStates[2][j];
                        D_800DFEC0_stageMonkeyStates[2][j] = D_800DFFE0_timeAttackMonkeyStates[3][j];
                        D_800DFEC0_stageMonkeyStates[3][j] = D_800DFFE0_timeAttackMonkeyStates[4][j];
                        D_800DFEC0_stageMonkeyStates[4][j] = D_800DFFE0_timeAttackMonkeyStates[5][j];
                    }
                }
            } else {
                for (i = 0; i < D_800EC410_game.roomCount; i++) {
                    for (j = 0; j < 8; j++) {
                        D_800DFEC0_stageMonkeyStates[i][j] = D_800DF8E0_roomMonkeyStates[Stage_FirstRoom_8009772C(D_800EC410_game.stage) + i][j];
                    }
                }
            }
        } else {
            for (i = 0; i < 12; i++) {
                for (j = 0; j < 8; j++) {
                    D_800DFEC0_stageMonkeyStates[i][j] = 0;
                }
            }
        }

        for (i = 0; i < 8; i++) {
            D_800EC410_game.savedMonkeyStates[i] = D_800DFEC0_stageMonkeyStates[room - Stage_FirstRoom_8009772C(D_800EC410_game.stage)][i];
        }

        if (D_800EC410_game.gameMode == 0x13) {
            D_800EC410_game.clearStatus = 2;
        } else if ((u16)(D_800EC410_game.stage - 0x18) < 6) {
            D_800EC410_game.clearStatus = D_800DFD48_specterLandStatus;
            D_800EC410_game.monkeysCaught = D_800DFD70_specterLandMonkeysCaught;
        } else {
            D_800EC410_game.clearStatus = D_800DFD30_stageStatus[D_800EC410_game.stage];
            D_800EC410_game.monkeysCaught = D_800DFD58_stageMonkeysCaught[D_800EC410_game.stage];
        }

        D_800E00D0_entryClearStatus = D_800EC410_game.clearStatus;
    } else if (D_800EC410_game.stage == 0x21) {
        D_800EC410_game.roomCount = 1;
        D_800EC410_game.stageMonkeys = D_800B396C_demoMonkeyCounts[D_800EC410_game.demoIdx];
        D_800EC410_game.monkeysToCatch = D_800B396C_demoMonkeyCounts[D_800EC410_game.demoIdx];
        D_800EC410_game.stageCoins = 0;
    } else {
        D_800EC410_game.roomCount = 0;
        D_800EC410_game.stageMonkeys = 0;
        D_800EC410_game.monkeysToCatch = 0;
        D_800EC410_game.stageCoins = 0;
    }

    return 0;
}
