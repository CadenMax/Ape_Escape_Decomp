#include "ctx.h"
#include "card.h"

extern CardState D_800E3940_card;
extern void Card_Request_80010000(s16 arg0, s32 arg1);
extern s32 Card_Retry_800106C4(void);
extern void func_8002139C(void);

void Card_Callback_800104E0(s32 op, u32 result) {
    switch (op) {
    case 1:
        switch (result) {
        case 0:
            D_800E3940_card.status = 0;
            break;
        case 1:
            D_800E3940_card.status = -7;
            break;
        case 2:
            Card_Retry_800106C4();
            break;
        case 3:
            if (D_800E3940_card.op == 4) {
                Card_Request_80010000(0, 0);
            } else if (D_800E3940_card.op == 0xB) {
                Card_Request_80010000(0xA, 0);
            } else {
                Card_Request_80010000(0x11, 0);
            }
            break;
        }
        break;
    case 2:
        switch (result) {
        case 0:
            D_800E3940_card.status = 0;
            break;
        case 1:
            D_800E3940_card.status = -7;
            break;
        case 2:
            Card_Retry_800106C4();
            break;
        case 3:
            if (D_800E3940_card.op == 0) {
                Card_Request_80010000(1, 0);
            } else if (D_800E3940_card.op == 0xA) {
                Card_Request_80010000(0xC, 0);
            } else {
                D_800E3940_card.status = 0;
            }
            break;
        case 4:
            D_800E3940_card.status = -8;
            break;
        }
        break;
    case 3:
    case 5:
        switch (result) {
        case 0:
            D_800E3940_card.status = 0;
            func_8002139C();
            break;
        case 1:
            D_800E3940_card.status = -7;
            break;
        case 2:
            Card_Retry_800106C4();
            break;
        case 3:
            if (D_800E3940_card.op == 1) {
                Card_Request_80010000(1, 0);
            } else {
                Card_Request_80010000(0xC, 0);
            }
            break;
        case 4:
            break;
        case 5:
            D_800E3940_card.status = -5;
            break;
        }
        break;
    case 4:
    case 6:
        switch (result) {
        case 0:
            D_800E3940_card.status = 0;
            func_8002139C();
            break;
        case 1:
            D_800E3940_card.status = -7;
            break;
        case 2:
            Card_Retry_800106C4();
            break;
        case 3:
            Card_Request_80010000(1, 0);
            break;
        case 4:
            break;
        case 5:
            D_800E3940_card.status = -5;
            break;
        }
        break;
    }
}
