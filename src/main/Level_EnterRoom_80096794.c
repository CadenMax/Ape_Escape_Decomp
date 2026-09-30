#include "ctx.h"
#include "game.h"

typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    u8 b4;
    u8 pad[11];
} Entry;

extern Game D_800EC410;
extern u8 D_800DFFE0[12][0x18];
extern u8 D_800DFEC0[12][0x18];
extern u8 D_800DF8E0[][8];
extern s16 D_800B3978;
extern s32 D_801544CC;
extern u16 D_800E00A0[];
extern u8 D_800DFD48;
extern u8 D_800DFD70;
extern u8 D_800DFD30_levelStatus[];
extern u8 D_800DFD58[];
extern u16 D_800E00D0;
extern u16 D_800B396C[];

extern s32 Room_Kind_80010CA4(s32);
extern s32 Room_Level_80010CC0(s32);
extern void Monkeys_ClearSavedStates_8003319C(void);
extern void Gimmicks_ClearSavedStates_8005ADB0(void);
extern void Items_ClearCollected_80084894(void);
extern void Zako_ClearRoomKills_800509C4(void);
extern void Sound_Reset_80086220(void);
extern s32 Level_FirstRoom_8009772C(s32);
extern s32 Level_MonkeyCount_800966CC(s32);

s32 Level_EnterRoom_80096794(s32 arg0) {
    s16 i;
    s16 j;
    s32 n;
    Entry *tbl;
    u8 *hdr;
    u8 *p;

    D_800EC410.stageKind = Room_Kind_80010CA4(arg0);
    D_800EC410.level = Room_Level_80010CC0(arg0);
    if (D_800EC410.exitReason.b == 1) {
        D_800EC410.monkeysCaught = 0;
        if (D_800EC410.gameMode == 0x13) {
            for (i = 0; i < 12; i++) {
                for (j = 0; j < 8; j++) {
                    D_800DFFE0[i][j] = 0;
                }
            }
        }
    }
    D_800EC410.zakoKills = 0;
    D_800B3978 = 1;
    Monkeys_ClearSavedStates_8003319C();
    Gimmicks_ClearSavedStates_8005ADB0();
    Items_ClearCollected_80084894();
    Zako_ClearRoomKills_800509C4();
    Sound_Reset_80086220();
    n = Level_FirstRoom_8009772C(D_800EC410.level);
    if (n == arg0 && D_800EC410.level != 0x1F && D_800EC410.level != 0x20 && D_800EC410.level != 0x22 &&
        D_800EC410.level != 0x21 && D_800EC410.stageKind != 3) {
        hdr = (u8 *)0x80154000 + *(s32 *)0x801544CC;
        tbl = (Entry *)0x80102400;
        p = hdr + 0x40;
        D_800EC410.unk8194 = hdr;
        D_800EC410.roomCount = tbl[D_800EC410.level].b0;
        if (D_800EC410.gameMode == 0x13) {
            D_800EC410.monkeysToCatch = tbl[D_800EC410.level].b4;
        } else {
            D_800EC410.monkeysToCatch = tbl[D_800EC410.level].b2;
        }
        i = 0;
        D_800EC410.levelMonkeys = Level_MonkeyCount_800966CC(D_800EC410.level);
        for (; i < D_800EC410.roomCount * 2; i++) {
            D_800E00A0[i] = ((u16 *)(p + 6))[i];
        }
        if ((u16)(D_800EC410.level - 0x18) < 6) {
            D_800EC410.levelCoins = 0;
            for (i = 0x18; i < 0x1E; i++) {
                D_800EC410.levelCoins += tbl[i].b3;
            }
        } else {
            D_800EC410.levelCoins = tbl[D_800EC410.level].b3;
        }
        if (n != 0x45) {
            if (D_800EC410.gameMode == 0x13) {
                for (i = 0; i < 12; i++) {
                    for (j = 0; j < 8; j++) {
                        D_800DFEC0[i][j] = 0;
                    }
                }
                if (D_800EC410.level == 0x1C) {
                    for (j = 0; j < 8; j++) {
                        D_800DFEC0[0][j] = D_800DFFE0[0][j];
                    }
                } else if (D_800EC410.level == 0x1B) {
                    for (j = 0; j < 8; j++) {
                        D_800DFEC0[0][j] = D_800DFFE0[1][j];
                        D_800DFEC0[1][j] = D_800DFFE0[2][j];
                        D_800DFEC0[2][j] = D_800DFFE0[3][j];
                        D_800DFEC0[3][j] = D_800DFFE0[4][j];
                        D_800DFEC0[4][j] = D_800DFFE0[5][j];
                    }
                }
            } else {
                for (i = 0; i < D_800EC410.roomCount; i++) {
                    for (j = 0; j < 8; j++) {
                        D_800DFEC0[i][j] = D_800DF8E0[Level_FirstRoom_8009772C(D_800EC410.level) + i][j];
                    }
                }
            }
        } else {
            for (i = 0; i < 12; i++) {
                for (j = 0; j < 8; j++) {
                    D_800DFEC0[i][j] = 0;
                }
            }
        }
        for (i = 0; i < 8; i++) {
            D_800EC410.savedMonkeyStates[i] = D_800DFEC0[arg0 - Level_FirstRoom_8009772C(D_800EC410.level)][i];
        }
        if (D_800EC410.gameMode == 0x13) {
            D_800EC410.clearStatus = 2;
        } else if ((u16)(D_800EC410.level - 0x18) < 6) {
            D_800EC410.clearStatus = D_800DFD48;
            D_800EC410.monkeysCaught = D_800DFD70;
        } else {
            D_800EC410.clearStatus = D_800DFD30_levelStatus[D_800EC410.level];
            D_800EC410.monkeysCaught = D_800DFD58[D_800EC410.level];
        }
        D_800E00D0 = D_800EC410.clearStatus;
    } else if (D_800EC410.level == 0x21) {
        D_800EC410.roomCount = 1;
        D_800EC410.levelMonkeys = D_800B396C[D_800EC410.demoIdx];
        D_800EC410.monkeysToCatch = D_800B396C[D_800EC410.demoIdx];
        D_800EC410.levelCoins = 0;
    } else {
        D_800EC410.roomCount = 0;
        D_800EC410.levelMonkeys = 0;
        D_800EC410.monkeysToCatch = 0;
        D_800EC410.levelCoins = 0;
    }
    return 0;
}
