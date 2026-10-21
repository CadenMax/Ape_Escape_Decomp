#include "ctx.h"
#include "card.h"
#include "pad.h"


extern Pad D_800E53E0_pad;
extern CardState D_800E3940_card;
extern s16 D_800E3946_cardSlot;
extern CardFile D_800E1940_cardFile;
extern s32 D_800E5548_padRepeat;
extern s16 D_8013AF7A_actionCursor;
extern s16 D_8013AF7C_choosingSlot;
extern s16 D_8013AF86_infoPage;
extern s16 D_8013AF8C_unformatted;
extern s16 D_8013AF8E_fadeState;
extern s16 D_8013B010_actionEnabled[];

extern void Sound_PlaySE_800878D0(s32);
extern s32 CardMenu_ConfirmPressed_8013A418(void);
extern s32 CardMenu_CancelPressed_8013A454(void);
extern void Card_Request_80010000(s32, s32);
extern void CardMenu_SetState_8013784C(s32, s16);

s32 CardMenu_FileScreenInput_80139FE0(void) {
    s32 nextState;

    if (D_8013AF8E_fadeState != 1) {
        return 0;
    }

    D_8013AF86_infoPage = 0;

    if (D_800E53E0_pad.held & 4) {
        D_8013AF86_infoPage = 1;

        if (D_800E53E0_pad.changed & D_800E53E0_pad.held & 4) {
            Sound_PlaySE_800878D0(0xB);
        }
    } else if (D_800E53E0_pad.held & 8) {
        D_8013AF86_infoPage = 2;

        if (D_800E53E0_pad.changed & D_800E53E0_pad.held & 8) {
            Sound_PlaySE_800878D0(0xB);
        }
    }

    if (D_8013AF7C_choosingSlot == 0) {
        if (D_800E5548_padRepeat == 0x1000) {
            Sound_PlaySE_800878D0(0);

            do {
                D_8013AF7A_actionCursor--;
                if (D_8013AF7A_actionCursor < 0) {
                    D_8013AF7A_actionCursor = 4;
                }
            } while (D_8013B010_actionEnabled[D_8013AF7A_actionCursor] != 1);
        } else if (D_800E5548_padRepeat == 0x4000) {
            Sound_PlaySE_800878D0(0);

            do {
                D_8013AF7A_actionCursor++;
                if (D_8013AF7A_actionCursor >= 5) {
                    D_8013AF7A_actionCursor = 0;
                }
            } while (D_8013B010_actionEnabled[D_8013AF7A_actionCursor] != 1);
        }

        if (D_8013AF7A_actionCursor == 0) {
            if (CardMenu_ConfirmPressed_8013A418() != 0) {
                Sound_PlaySE_800878D0(3);
                return -4;
            }

            return 0;
        }

        if (D_8013AF7A_actionCursor < 0) {
            return 0;
        }

        if (D_8013AF7A_actionCursor >= 5) {
            return 0;
        }

        if (CardMenu_ConfirmPressed_8013A418() != 0) {
            D_8013AF7C_choosingSlot = 1;
            D_800E3946_cardSlot = 0;
            Sound_PlaySE_800878D0(3);
        }

        return 0;
    }

    if (CardMenu_CancelPressed_8013A454() != 0) {
        D_8013AF7C_choosingSlot = 0;
        Sound_PlaySE_800878D0(1);
        return 0;
    }

    if (CardMenu_ConfirmPressed_8013A418() != 0) {
        if (D_8013AF7A_actionCursor == 1) {
            Sound_PlaySE_800878D0(3);

            if (D_800E1940_cardFile.slot[D_800E3946_cardSlot].room >= 0) {
                nextState = 0xD;
            } else if (D_8013AF8C_unformatted != 0) {
                nextState = 4;
            } else {
                Card_Request_80010000(0, 0);
                nextState = 6;
            }
        } else if (D_8013AF7A_actionCursor == 2) {
            if (D_800E1940_cardFile.slot[D_800E3946_cardSlot].room < 0) {
                goto bad;
            }

            Sound_PlaySE_800878D0(3);
            nextState = 5;
        } else if (D_8013AF7A_actionCursor == 3) {
            if (D_800E1940_cardFile.slot[D_800E3946_cardSlot].room < 0) {
                goto bad;
            }

            Sound_PlaySE_800878D0(3);
            nextState = 0xF;
        } else if (D_8013AF7A_actionCursor == 4) {
            if (D_800E1940_cardFile.slot[D_800E3946_cardSlot].room < 0) {
                goto bad;
            }

            Sound_PlaySE_800878D0(3);
            nextState = 7;
        } else {
            return 0;
        }

        CardMenu_SetState_8013784C(nextState, 0);
        return 0;
bad:
        Sound_PlaySE_800878D0(0x30);
        return 0;
    }

    if (D_800E5548_padRepeat == 0x1000) {
        Sound_PlaySE_800878D0(0);
        D_800E3940_card.slot--;
        if (D_800E3940_card.slot < 0) {
            D_800E3940_card.slot = 3;
        }
    } else if (D_800E5548_padRepeat == 0x4000) {
        Sound_PlaySE_800878D0(0);
        D_800E3940_card.slot++;
        if (D_800E3940_card.slot >= 4) {
            D_800E3940_card.slot = 0;
        }
    }

    return 0;
}
