#include "ctx.h"
#include "card.h"

extern s16 D_8013AF7E_state;
extern CardState D_800E3940_card;
extern s16 D_8013AF92_caller;
extern s16 D_8013AF80;
extern CardFile D_800E1940_cardFile;

extern void CardMenu_DrawChecking_8013FF2C(s32);
extern void CardMenu_DrawMainWindow_80139A54(s32);
extern void CardMenu_DrawBackground_80139A80(void);
extern void CardMenu_DrawFileScreen_801388A4(void);
extern s32 CardMenu_FileScreenInput_80139FE0(void);
extern void func_8014019C(void);
extern s32 CardMenu_ConfirmPressed_8013A418(void);
extern s32 CardMenu_YesNoInput_80139F20(void);
extern void CardMenu_SetState_8013784C(s32, s32);
extern void Card_Request_80010000(s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void Save_Load_80095F60(void);
extern void CardMenu_DrawSavedSlot_801391C8(void);
extern void Card_StoreSave_8001078C(s16 *);
extern void func_8013BC84(void);
extern s32 CardMenu_NameEntryInput_8013B6E4(void);
extern void CardMenu_ConfirmName_8013B49C(void);

// Per-frame file-screen state machine; the card thread (CardMenu_CardThread) advances the states that wait on a card result.
s32 CardMenu_FileScreenStep_80137E64(void) {
    s32 r;
    s32 k;

    // L1/L2/L3/L5 are tails shared with later cases through goto; writing each case out in full lays the
    // blocks out differently. Needed for the byte match
    switch (D_8013AF7E_state) {
    case 0:
        if (D_800E3940_card.op == 1) {
            CardMenu_DrawChecking_8013FF2C(1);
        }

        CardMenu_DrawMainWindow_80139A54(4);
        CardMenu_DrawBackground_80139A80();
        break;
    case 1:
        CardMenu_DrawFileScreen_801388A4();
        {
            s32 q = CardMenu_FileScreenInput_80139FE0();
            if (q < 0) {
                return q;
            }
        }
        break;
    case 2:
        if (D_800E3940_card.op != 4) {
            CardMenu_DrawChecking_8013FF2C(1);
        } else {
            func_8014019C();
        }

        CardMenu_DrawMainWindow_80139A54(4);
        CardMenu_DrawBackground_80139A80();

        if (D_800E3940_card.op == 4 && CardMenu_ConfirmPressed_8013A418() != 0) {
            Sound_PlaySE_800878D0(3);
            return -4;
        }
        break;
    case 4:
        if (D_800E3940_card.op != 4 && D_800E3940_card.status != 1) {
            CardMenu_DrawChecking_8013FF2C(1);
            r = 0;
        } else {
            func_8014019C();
            r = CardMenu_YesNoInput_80139F20();
        }

        CardMenu_DrawMainWindow_80139A54(4);
        CardMenu_DrawBackground_80139A80();

        if (r == 0) {
            break;
        }

        if (r != 2) {
            k = 0xA;
            goto L3;
        }

    L1:
        CardMenu_SetState_8013784C(1, 2);
        k = 7;
    L2:
        Card_Request_80010000(k, 0);
        break;
    L3:
        CardMenu_SetState_8013784C(k, 0);
        break;
    case 9:
    case 41:
    case 42:
    case 43:
    case 44:
    case 45:
        if (D_800E3940_card.op != 4 && D_800E3940_card.status != 1) {
            CardMenu_DrawChecking_8013FF2C(1);
            r = 0;
        } else {
            func_8014019C();
            r = CardMenu_ConfirmPressed_8013A418();
        }

        CardMenu_DrawMainWindow_80139A54(4);
        CardMenu_DrawBackground_80139A80();

        if (r == 0) {
            break;
        }

        Sound_PlaySE_800878D0(3);

        if (D_8013AF7E_state != 0x29) {
            goto L1;
        }

        Sound_PlaySE_800878D0(3);
        return -4;
    case 5:
        func_8014019C();
        r = CardMenu_YesNoInput_80139F20();
        CardMenu_DrawMainWindow_80139A54(4);
        CardMenu_DrawBackground_80139A80();

        if (r == 0) {
            break;
        }

        if (r == 1) {
            Save_Load_80095F60();
            return -1;
        }

    L5:
        CardMenu_SetState_8013784C(1, 5);
        break;
    case 11:
        if (D_8013AF92_caller == 0x23) {
            CardMenu_DrawMainWindow_80139A54(4);
            CardMenu_DrawBackground_80139A80();
            return -5;
        }

        func_8014019C();
        CardMenu_DrawSavedSlot_801391C8();
        r = CardMenu_YesNoInput_80139F20();
        CardMenu_DrawMainWindow_80139A54(4);
        CardMenu_DrawBackground_80139A80();

        if (r == 0) {
            break;
        }

        if (r == 1) {
            return -1;
        }

        return -2;
    case 7:
        func_8014019C();
        r = CardMenu_YesNoInput_80139F20();
        CardMenu_DrawMainWindow_80139A54(4);
        CardMenu_DrawBackground_80139A80();

        if (r == 0) {
            break;
        }

        if (r == 1) {
            D_800E1940_cardFile.slot[D_800E3940_card.slot].room = -1;
            D_800E1940_cardFile.slot[D_800E3940_card.slot].name[0] = 0;
            Card_Request_80010000(2, 0);
            k = 0xC;
            goto L3;
        }

        goto L5;

    case 6:
    case 8:
    case 10:
    case 12:
    case 17:
        func_8014019C();
        CardMenu_DrawMainWindow_80139A54(4);
        CardMenu_DrawBackground_80139A80();
        break;
    case 13:
        func_8014019C();
        r = CardMenu_YesNoInput_80139F20();
        CardMenu_DrawMainWindow_80139A54(4);
        CardMenu_DrawBackground_80139A80();

        if (r == 0) {
            break;
        }

        if (r == 1) {
            CardMenu_SetState_8013784C(8, 0);
            Card_StoreSave_8001078C(&D_800E1940_cardFile.slot[D_800E3940_card.slot].room);
            k = 2;
            goto L2;
        }

        goto L5;

    case 15:
        func_8013BC84();

        if (CardMenu_NameEntryInput_8013B6E4() == 0) {
            break;
        }

        CardMenu_SetState_8013784C(0x10, D_8013AF80);
        break;
    case 16:
        CardMenu_ConfirmName_8013B49C();
        break;
    }

    return 0;
}
