#include "ctx.h"

extern void Card_Request_80010000(s32, s32);
extern s16 D_800E3940_card[];
extern s16 D_8013AF94_pocketEnabled;

void MemCard_MenuPollThread_80138388(void) {
    for (;;) {
        switch ((s16)(D_800E3940_card[0] + 8)) {
        case 0:
        case 1:
        case 3:
        case 4:
        case 6:
        case 7:
        case 8:
            D_8013AF94_pocketEnabled = 0;
        case 2:
        case 5:
        case 9:
            break;
        }
        Card_Request_80010000(0x10, 0);
    }
}
