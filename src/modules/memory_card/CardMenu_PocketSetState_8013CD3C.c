#include "ctx.h"
#include "game.h"
#include "gadget.h"

typedef struct {
    u8 pad[0x110];
    s32 counts[7];                      // PocketStation counts (same layout as D_800E1A50_cardFilePocketCounts = card buffer +0x110): [0] lives, [1] slingAmmoGuided, [2] slingAmmoFlash, [3] slingGuidedMax, [4] slingFlashMax, [5] unknown (copied through), [6] monkeys caught
} Unk394C;

extern s16 D_8013AF7E_state;
extern s32 D_8013F2C8_downloadStartTime;
extern s32 D_800E1A50_cardFilePocketCounts[];
extern Unk394C *D_800E394C_cardPocketImage;
extern s32 D_8013F2B8_transferRow;
extern s16 D_8013F620;
extern s16 D_8013F614_counts[];
extern s16 D_8013F62C_countDeltas[];
extern s16 D_8013F644_countStart[];
extern s32 D_8013F2C4_countAnimFrame;
extern s32 D_8013F2C0_downloadConfirmed;
extern s16 D_8013AF82_yesNoCursor;
extern s16 D_8013F2BC_pocketFormatDelay;
extern s16 D_800E3944_cardOp;
extern Game D_800EC410_game;
extern Gadgets D_800F51E0_gadgets;

extern s32 VSync(s32);

s32 CardMenu_PocketSetState_8013CD3C(s32 state, s32 arg1) {
    s32 i;
    s32 *p;
    s32 *q;
    Unk394C *u;

    D_8013AF7E_state = state;

    switch (state) {
    case 21:
        D_8013F2C8_downloadStartTime = VSync(-1);
        break;
    case 32:
        q = D_800E1A50_cardFilePocketCounts;
        u = D_800E394C_cardPocketImage;
        p = u->counts;

        if (D_8013F2B8_transferRow == 0) {
            D_8013F620 = 0;

            for (i = 0; i < 6; i++) {
                p[i] = q[i];
            }

            p[6] = D_8013F614_counts[0];
            break;
        }

        for (i = 0; i < 12; i++) {
            D_8013F644_countStart[i] = D_8013F614_counts[i];
        }

        if (D_8013F614_counts[1] + D_8013F614_counts[7] > 100) {
            D_8013F62C_countDeltas[1] = 100 - D_8013F614_counts[1];
        } else {
            D_8013F62C_countDeltas[1] = D_8013F614_counts[7];
        }

        D_8013F62C_countDeltas[7] = D_8013F62C_countDeltas[1];

        for (i = 2; i < 4; i++) {
            if (D_8013F614_counts[i] + D_8013F614_counts[i + 6] >= 100) {
                D_8013F62C_countDeltas[i] = 99 - D_8013F614_counts[i];

                if (i != 1) {
                    D_8013F62C_countDeltas[i + 6] = D_8013F644_countStart[i + 6];
                } else {
                    D_8013F62C_countDeltas[7] = D_8013F62C_countDeltas[1];
                }
            } else {
                D_8013F62C_countDeltas[i + 6] = D_8013F62C_countDeltas[i] = D_8013F614_counts[i + 6];
            }
        }

        for (i = 4; i < 6; i++) {
            if (D_8013F614_counts[i] + D_8013F614_counts[i + 6] > D_8013F614_counts[i - 2] + D_8013F62C_countDeltas[i - 2]) {
                D_8013F62C_countDeltas[i] = (D_8013F614_counts[i - 2] + D_8013F62C_countDeltas[i - 2]) - D_8013F614_counts[i];
            } else if (D_8013F614_counts[i] + D_8013F614_counts[i + 6] >= 100) {
                D_8013F62C_countDeltas[i] = 99 - D_8013F614_counts[i];
            } else {
                D_8013F62C_countDeltas[i] = D_8013F614_counts[i + 6];
            }

            D_8013F62C_countDeltas[i + 6] = D_8013F62C_countDeltas[i];
        }

        p[0] = D_8013F644_countStart[7] - D_8013F62C_countDeltas[7];
        p[1] = D_8013F644_countStart[11] - D_8013F62C_countDeltas[11];
        p[2] = D_8013F644_countStart[10] - D_8013F62C_countDeltas[10];
        p[3] = D_8013F644_countStart[9] - D_8013F62C_countDeltas[9];
        p[4] = D_8013F644_countStart[8] - D_8013F62C_countDeltas[8];
        p[5] = q[5];
        p[6] = q[6];
        break;
    case 29:
        if (arg1 == 0) {
            q = D_800E1A50_cardFilePocketCounts;
            D_8013F614_counts[6] = q[6];
            D_8013F614_counts[7] = q[0];
            D_8013F614_counts[8] = q[4];
            D_8013F614_counts[9] = q[3];
            D_8013F614_counts[10] = q[2];
            D_8013F614_counts[11] = q[1];
            D_8013F2B8_transferRow = 0;
        }
        break;
    case 34:
        D_8013F2C4_countAnimFrame = 0;

        if (D_8013F2B8_transferRow != 0) {
            D_800EC410_game.lives += D_8013F62C_countDeltas[1];
            D_800EC410_game.slingFlashMax += D_8013F62C_countDeltas[2];
            D_800EC410_game.slingGuidedMax += D_8013F62C_countDeltas[3];
            D_800F51E0_gadgets.slingAmmoFlash += D_8013F62C_countDeltas[4];
            D_800F51E0_gadgets.slingAmmoGuided += D_8013F62C_countDeltas[5];
        }

        u = D_800E394C_cardPocketImage;
        p = u->counts;

        for (i = 0; i < 7; i++) {
            D_800E1A50_cardFilePocketCounts[i] = p[i];
        }
        break;
    case 24:
    case 31:
    case 40:
        D_8013AF82_yesNoCursor = 1;
        break;
    case 26:
    case 37:
    case 39:
        D_8013F2C0_downloadConfirmed = 0;
        D_8013AF82_yesNoCursor = 1;
        break;
    case 25:
        D_8013F2BC_pocketFormatDelay = 0;
        break;
    case 18:
    case 30:
    case 36:
    case 38:
        D_800E3944_cardOp = 0xB;
        break;
    case 14: case 15: case 16: case 17: case 19: case 20: case 22: case 23:
    case 27: case 28: case 33: case 35: case 41: case 42: case 43: case 44:
    case 45: case 46: case 47: case 48: case 49:
        break;
    }

    return 0;
}
