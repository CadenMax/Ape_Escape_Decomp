#include "ctx.h"
#include "card.h"

typedef struct {
    s16 monkeysCaught;                  // sum of the slot's monkeysCaught[0..24]
    s16 coins;                          // slot coin count (CardMenu_SlotCoinCount_801377F8)
    s16 monkeyTotal;                    // 0xCC = 204, the total drawn after the caught count
    s16 coinTotal;                      // 0x3C = 60, the total drawn after the coin count
    s16 completion;                     // Save_CompletionScore_8009824C result in tenths of a percent (1000 = 100%)
    s16 lastStage;                      // CardMenu_SlotLastStage_801399FC(slot); -1 = empty slot
    s32 gadgetsOwned;                   // copy of CardSlot.gadgetsOwned
    u8 monkeysLine[0x10];               // text 'caught/204'; the total shows as 0x7F x3 ('???') while slot.stageStatus[0x18] is 0
    u8 coinsLine[0x10];                 // text 'coins/60'; the total shows as 0x7F x3 ('???') while slot.stageStatus[0x18] is 0
    u8 energyChipsText[0x10];           // 0x8C + two digits of the slot's energy chips
    u8 livesText[0x10];                 // 0x8C + two digits of the slot's lives - 1
    u8 monkeysCaughtText[8];            // digits of monkeysCaught
    u8 coinsText[8];                    // digits of coins
    u8 monkeyTotalText[8];              // digits of monkeyTotal ('204')
    u8 coinTotalText[8];                // digits of coinTotal (' 60')
    u8 completionText[8];               // completion as 'dd.d%' or '100%'
} Entry;

extern s16 D_8013AF7E_state;
extern s16 D_8013AF78_fileListMode;
extern s16 D_8013AF7C_choosingSlot;
extern s16 D_8013AF92_caller;
extern s16 D_8013AF82_yesNoCursor;
extern s16 D_8013AF84_formatDelay;
extern s16 D_8013AF7A_actionCursor;
extern s16 D_8013B010_actionEnabled[];
extern Entry D_8013B238_slotInfo[];
extern CardFile D_800E1940_cardFile;


extern s32 CardMenu_SlotLastStage_801399FC(s32);
extern void CardMenu_LoadSlotPicture_8013A490(s16, s16);
extern s16 CardMenu_SlotCoinCount_801377F8(void *, s32);
extern s16 Save_CompletionScore_8009824C(s16 *);
extern void CardMenu_FormatNumber_80137C9C(s32, u8 *);
extern void CardMenu_NameEntryInit_8013B570(void);

// Sets the file-screen state D_8013AF7E_state; the message shown for each state is in docs/memory-card.md.
s32 CardMenu_SetState_8013784C(s32 state, s32 fileListMode) {
    s32 i;
    s32 j;
    s16 v;
    Entry *p;
    CardSlot *q;
    u8 t0, t1;

    D_8013AF7E_state = state;

    switch (state) {
    case 1:
        j = 1;
        D_8013AF78_fileListMode = fileListMode;
        D_8013AF7C_choosingSlot = 0;

        for (i = 4; i >= 0; i--) {
            D_8013B010_actionEnabled[i] = j;
        }

        if (D_8013AF92_caller < 0) {
            D_8013B010_actionEnabled[4] = -1;
            D_8013B010_actionEnabled[3] = -1;
            D_8013B010_actionEnabled[1] = -1;
        } else if (D_8013AF92_caller == 0x23 || fileListMode == 2) {
            D_8013B010_actionEnabled[4] = -1;
            D_8013B010_actionEnabled[3] = -1;
            D_8013B010_actionEnabled[2] = -1;
        }
    case 11:
        D_8013AF82_yesNoCursor = 0;

        for (i = 0; i < 4; i++) {
            D_8013B238_slotInfo[i].monkeyTotal = 0xCC;
            D_8013B238_slotInfo[i].coinTotal = 0x3C;
            D_8013B238_slotInfo[i].monkeysCaught = 0;
            D_8013B238_slotInfo[i].lastStage = -1;

            if (D_800E1940_cardFile.slot[i].room >= 0) {
                D_8013B238_slotInfo[i].lastStage = CardMenu_SlotLastStage_801399FC(i);
                CardMenu_LoadSlotPicture_8013A490(i, D_800E1940_cardFile.slot[i].room);
            }

            for (j = 0; j < 25; j++) {
                D_8013B238_slotInfo[i].monkeysCaught += D_800E1940_cardFile.slot[i].monkeysCaught[j];
            }

            D_8013B238_slotInfo[i].coins = CardMenu_SlotCoinCount_801377F8(D_800E1940_cardFile.slot[i].coinTable, D_800E1940_cardFile.slot[i].raceFlags);
            v = Save_CompletionScore_8009824C(&D_800E1940_cardFile.slot[i].room);
            D_8013B238_slotInfo[i].completion = v;

            if (v == 1000) {
                D_8013B238_slotInfo[i].completionText[0] = 0x6B;
                D_8013B238_slotInfo[i].completionText[1] = 0x6A;
                D_8013B238_slotInfo[i].completionText[2] = 0x6A;
                D_8013B238_slotInfo[i].completionText[3] = 0xBC;
                D_8013B238_slotInfo[i].completionText[4] = 0;
            } else {
                CardMenu_FormatNumber_80137C9C(v, D_8013B238_slotInfo[i].completionText);

                if (D_8013B238_slotInfo[i].completionText[0] == 0xEF && D_8013B238_slotInfo[i].completionText[1] == D_8013B238_slotInfo[i].completionText[0]) {
                    D_8013B238_slotInfo[i].completionText[1] = 0x6A;
                }

                { u8 t = D_8013B238_slotInfo[i].completionText[2];
                D_8013B238_slotInfo[i].completionText[2] = 0xAC;
                D_8013B238_slotInfo[i].completionText[4] = 0xBC;
                D_8013B238_slotInfo[i].completionText[5] = 0;
                D_8013B238_slotInfo[i].completionText[3] = t; }
            }

            CardMenu_FormatNumber_80137C9C(D_8013B238_slotInfo[i].monkeysCaught, D_8013B238_slotInfo[i].monkeysCaughtText);
            CardMenu_FormatNumber_80137C9C(D_8013B238_slotInfo[i].monkeyTotal, D_8013B238_slotInfo[i].monkeyTotalText);
            CardMenu_FormatNumber_80137C9C(D_8013B238_slotInfo[i].coins, D_8013B238_slotInfo[i].coinsText);
            CardMenu_FormatNumber_80137C9C(D_8013B238_slotInfo[i].coinTotal, D_8013B238_slotInfo[i].coinTotalText);
            CardMenu_FormatNumber_80137C9C(D_8013B238_slotInfo[i].monkeysCaught, D_8013B238_slotInfo[i].monkeysLine);
            D_8013B238_slotInfo[i].monkeysLine[3] = 0x8D;

            if (D_800E1940_cardFile.slot[i].stageStatus[0x18] != 0) {
                D_8013B238_slotInfo[i].monkeysLine[4] = D_8013B238_slotInfo[i].monkeyTotalText[0];
                D_8013B238_slotInfo[i].monkeysLine[5] = D_8013B238_slotInfo[i].monkeyTotalText[1];
                D_8013B238_slotInfo[i].monkeysLine[6] = D_8013B238_slotInfo[i].monkeyTotalText[2];
            } else {
                D_8013B238_slotInfo[i].monkeysLine[4] = 0x7F;
                D_8013B238_slotInfo[i].monkeysLine[5] = 0x7F;
                D_8013B238_slotInfo[i].monkeysLine[6] = 0x7F;
            }

            D_8013B238_slotInfo[i].monkeysLine[7] = 0;
            CardMenu_FormatNumber_80137C9C(D_8013B238_slotInfo[i].coins, D_8013B238_slotInfo[i].coinsLine);
            D_8013B238_slotInfo[i].coinsLine[3] = 0x8D;

            if (D_800E1940_cardFile.slot[i].stageStatus[0x18] != 0) {
                D_8013B238_slotInfo[i].coinsLine[4] = D_8013B238_slotInfo[i].coinTotalText[0];
                D_8013B238_slotInfo[i].coinsLine[5] = D_8013B238_slotInfo[i].coinTotalText[1];
                D_8013B238_slotInfo[i].coinsLine[6] = D_8013B238_slotInfo[i].coinTotalText[2];
            } else {
                D_8013B238_slotInfo[i].coinsLine[4] = 0x7F;
                D_8013B238_slotInfo[i].coinsLine[5] = 0x7F;
                D_8013B238_slotInfo[i].coinsLine[6] = 0x7F;
            }

            D_8013B238_slotInfo[i].coinsLine[7] = 0;
            D_8013B238_slotInfo[i].energyChipsText[0] = 0x8C;
            CardMenu_FormatNumber_80137C9C(D_800E1940_cardFile.slot[i].livesChipsPacked >> 8, &D_8013B238_slotInfo[i].energyChipsText[1]);
            D_8013B238_slotInfo[i].energyChipsText[1] = D_8013B238_slotInfo[i].energyChipsText[2];
            D_8013B238_slotInfo[i].energyChipsText[2] = D_8013B238_slotInfo[i].energyChipsText[3];
            D_8013B238_slotInfo[i].energyChipsText[3] = 0;
            D_8013B238_slotInfo[i].livesText[0] = 0x8C;
            CardMenu_FormatNumber_80137C9C((D_800E1940_cardFile.slot[i].livesChipsPacked - 1) & 0xFF, &D_8013B238_slotInfo[i].livesText[1]);
            D_8013B238_slotInfo[i].livesText[1] = D_8013B238_slotInfo[i].livesText[2];
            D_8013B238_slotInfo[i].livesText[2] = D_8013B238_slotInfo[i].livesText[3];
            D_8013B238_slotInfo[i].livesText[3] = 0;
            D_8013B238_slotInfo[i].gadgetsOwned = D_800E1940_cardFile.slot[i].gadgetsOwned;
        }

        D_8013AF7A_actionCursor = 0;
        break;
    case 4:
    case 5:
    case 7:
    case 13:
    case 16:
        D_8013AF82_yesNoCursor = 1;
        break;
    case 10:
        D_8013AF84_formatDelay = 0;
        break;
    case 15:
        CardMenu_NameEntryInit_8013B570();
        break;
    case 0: case 2: case 3: case 6: case 8: case 9: case 12: case 14:
    case 17: case 18: case 19: case 20: case 21: case 22: case 23: case 24:
    case 25: case 26: case 27: case 28: case 29: case 30: case 31: case 32:
    case 33: case 34: case 35: case 36: case 37: case 38: case 39: case 40:
    case 41: case 42: case 43: case 44: case 45:
        break;
    }

    return 0;
}
