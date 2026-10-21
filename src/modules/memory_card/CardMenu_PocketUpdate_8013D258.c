#include "ctx.h"

extern s16 D_8013AF7E_state;
extern s16 D_800E3944_cardOp;
extern s32 D_8013F2C4_countAnimFrame;
extern s32 D_8013F2B8_transferRow;
extern s32 D_8013F2C0_downloadConfirmed;
extern s16 D_8013F614_counts[];
extern s16 D_8013F62C_countDeltas[];
extern u16 D_8013F644_countStart[];
extern void CardMenu_DrawChecking_8013FF2C(s32);
extern void CardMenu_DrawMainWindow_80139A54(s32);
extern void CardMenu_DrawBackground_80139A80(void);
extern void CardMenu_PocketDrawTransferScreen_8013E2B0(void);
extern s32 CardMenu_PocketTransferInput_8013E32C(void);
extern void func_8014019C(void);
extern s32 CardMenu_YesNoInput_80139F20(void);
extern void CardMenu_DrawDialogBox_80136554(s32, s32, s32, s32);
extern void CardMenu_PocketSetState_8013CD3C(s32, s32);
extern s32 CardMenu_ConfirmPressed_8013A418(void);
extern void Sound_PlaySE_800878D0(s32);
extern void func_8013ED44(void);

// Per-frame PocketStation state machine; returns 1 to leave the sub-screen.
s32 CardMenu_PocketUpdate_8013D258(void) {
    s32 r;
    s32 i;

    switch (D_8013AF7E_state) {
    case 19:
    case 28:
        CardMenu_DrawChecking_8013FF2C(0);
        CardMenu_DrawMainWindow_80139A54(4);
        CardMenu_DrawBackground_80139A80();
        break;
    case 14:
        CardMenu_DrawMainWindow_80139A54(4);
        CardMenu_DrawBackground_80139A80();
        return 1;
    case 29:
        CardMenu_PocketDrawTransferScreen_8013E2B0();

        if (CardMenu_PocketTransferInput_8013E32C()) {
            return 1;
        }
        break;
    case 31:
    case 40:
        func_8014019C();
        r = CardMenu_YesNoInput_80139F20();
        CardMenu_DrawDialogBox_80136554(0x60, 0x50, 0xC0, 0x84);
        CardMenu_PocketDrawTransferScreen_8013E2B0();

        if (r == 0) {
            break;
        }

        if (r == 2) {
            CardMenu_PocketSetState_8013CD3C(0x1D, 1);
            break;
        }

        CardMenu_PocketSetState_8013CD3C(0x20, 0);
        break;
    case 49:
        func_8014019C();
        CardMenu_DrawDialogBox_80136554(0x60, 0x50, 0xC0, 0x84);
        CardMenu_PocketDrawTransferScreen_8013E2B0();

        if (!CardMenu_ConfirmPressed_8013A418()) {
            break;
        }

        Sound_PlaySE_800878D0(3);
        CardMenu_PocketSetState_8013CD3C(0x1D, 1);
        break;
    case 34:
        if (++D_8013F2C4_countAnimFrame >= 0x5B) {
            CardMenu_PocketSetState_8013CD3C(0x1D, 1);
        } else if (D_8013F2B8_transferRow == 0) {
            D_8013F614_counts[6] = D_8013F614_counts[0] * D_8013F2C4_countAnimFrame / 90;
        } else {
            for (i = 1; i < 6; i++) {
                D_8013F614_counts[i] = D_8013F644_countStart[i] + D_8013F62C_countDeltas[i] * D_8013F2C4_countAnimFrame / 90;
            }

            for (i = 7; i < 12; i++) {
                D_8013F614_counts[i] = D_8013F644_countStart[i] - D_8013F62C_countDeltas[i] * D_8013F2C4_countAnimFrame / 90;
            }
        }
    case 32:
    case 33:
        func_8014019C();
        CardMenu_DrawDialogBox_80136554(0x60, 0x50, 0xC0, 0x84);
        CardMenu_PocketDrawTransferScreen_8013E2B0();
        break;
    case 18:
    case 30:
        if (D_800E3944_cardOp != 11) {
            CardMenu_DrawChecking_8013FF2C(0);
        } else {
            func_8014019C();
        }

        CardMenu_DrawMainWindow_80139A54(4);
        CardMenu_DrawBackground_80139A80();

        if (D_800E3944_cardOp != 11) {
            break;
        }

        if (!CardMenu_ConfirmPressed_8013A418()) {
            break;
        }

        Sound_PlaySE_800878D0(3);
        return 1;
    case 21:
    case 48:
        func_8014019C();
        func_8013ED44();
        CardMenu_DrawMainWindow_80139A54(4);
        CardMenu_DrawBackground_80139A80();
        break;
    case 20:
    case 23:
    case 36:
    case 38:
    case 41:
    case 42:
    case 46:
    case 47:
        func_8014019C();
        CardMenu_DrawMainWindow_80139A54(4);
        CardMenu_DrawBackground_80139A80();

        if (!CardMenu_ConfirmPressed_8013A418()) {
            break;
        }

        Sound_PlaySE_800878D0(3);
        return 1;
    case 24:
        func_8014019C();
        r = CardMenu_YesNoInput_80139F20();
        CardMenu_DrawMainWindow_80139A54(4);
        CardMenu_DrawBackground_80139A80();

        if (r == 0) {
            break;
        }

        if (r == 2) {
            return 1;
        }

        CardMenu_PocketSetState_8013CD3C(0x19, 0);
        return 0;
    case 26:
    case 37:
    case 39:
        func_8014019C();
        r = CardMenu_YesNoInput_80139F20();
        CardMenu_DrawMainWindow_80139A54(4);
        CardMenu_DrawBackground_80139A80();

        if (r == 0) {
            break;
        }

        if (D_8013F2C0_downloadConfirmed != 0) {
            break;
        }

        if (r == 2) {
            return 1;
        }

        D_8013F2C0_downloadConfirmed = 1;
        break;
    case 25:
        func_8014019C();
        CardMenu_DrawMainWindow_80139A54(4);
        CardMenu_DrawBackground_80139A80();
        return 0;
    }

    return 0;
}
