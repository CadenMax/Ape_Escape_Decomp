#include "ctx.h"
#include "pad.h"

typedef struct {
    u8 unk00[0x180];
    s16 unk180;
    u8 unk182[0x61E];
} Entity;


typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} MenuState;

extern Pad D_800E53E0_pad;
extern MenuState D_800E3940_card;
extern s16 D_800E3946_cardSlot;
extern Entity D_800E1940_cardFile[];
extern s32 D_800E5548_padRepeat;
extern s16 D_8013AF7A_actionCursor;
extern s16 D_8013AF7C_choosingSlot;
extern s16 D_8013AF86_infoPage;
extern s16 D_8013AF8C_unformatted;
extern s16 D_8013AF8E_fadeState;
extern s16 D_8013B010_actionEnabled[];

extern void Sound_PlaySE_800878D0(s32);
extern s32 MemCard_ConfirmPressed_8013A418(void);
extern s32 MemCard_CancelPressed_8013A454(void);
extern void Card_Request_80010000(s32, s32);
extern void MemCard_SetState_8013784C(s32, s16);

s32 MemCard_FileScreenInput_80139FE0(void) {
    s32 sfx;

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
            if (MemCard_ConfirmPressed_8013A418() != 0) {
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
        if (MemCard_ConfirmPressed_8013A418() != 0) {
            D_8013AF7C_choosingSlot = 1;
            D_800E3946_cardSlot = 0;
            Sound_PlaySE_800878D0(3);
        }
        return 0;
    }

    if (MemCard_CancelPressed_8013A454() != 0) {
        D_8013AF7C_choosingSlot = 0;
        Sound_PlaySE_800878D0(1);
        return 0;
    }

    if (MemCard_ConfirmPressed_8013A418() != 0) {
        if (D_8013AF7A_actionCursor == 1) {
            Sound_PlaySE_800878D0(3);
            if (D_800E1940_cardFile[D_800E3946_cardSlot].unk180 >= 0) {
                sfx = 0xD;
            } else if (D_8013AF8C_unformatted != 0) {
                sfx = 4;
            } else {
                Card_Request_80010000(0, 0);
                sfx = 6;
            }
        } else if (D_8013AF7A_actionCursor == 2) {
            if (D_800E1940_cardFile[D_800E3946_cardSlot].unk180 < 0) {
                goto bad;
            }
            Sound_PlaySE_800878D0(3);
            sfx = 5;
        } else if (D_8013AF7A_actionCursor == 3) {
            if (D_800E1940_cardFile[D_800E3946_cardSlot].unk180 < 0) {
                goto bad;
            }
            Sound_PlaySE_800878D0(3);
            sfx = 0xF;
        } else if (D_8013AF7A_actionCursor == 4) {
            if (D_800E1940_cardFile[D_800E3946_cardSlot].unk180 < 0) {
                goto bad;
            }
            Sound_PlaySE_800878D0(3);
            sfx = 7;
        } else {
            return 0;
        }
        MemCard_SetState_8013784C(sfx, 0);
        return 0;
bad:
        Sound_PlaySE_800878D0(0x30);
        return 0;
    }

    if (D_800E5548_padRepeat == 0x1000) {
        Sound_PlaySE_800878D0(0);
        D_800E3940_card.unk6--;
        if (D_800E3940_card.unk6 < 0) {
            D_800E3940_card.unk6 = 3;
        }
    } else if (D_800E5548_padRepeat == 0x4000) {
        Sound_PlaySE_800878D0(0);
        D_800E3940_card.unk6++;
        if (D_800E3940_card.unk6 >= 4) {
            D_800E3940_card.unk6 = 0;
        }
    }
    return 0;
}
