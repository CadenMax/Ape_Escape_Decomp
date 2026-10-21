#include "ctx.h"
#include "card.h"

extern s16 D_8013AF7E_state;
extern CardState D_800E3940_card;
extern void CardMenu_PocketOnDownloadCheck_8013D854(void);
extern void CardMenu_PocketOnPollCard_8013DA20(void);
extern void CardMenu_PocketOnDownloadConfirm_8013DC98(void);
extern void CardMenu_PocketOnDownloadNoCard_8013DA9C(void);
extern void CardMenu_PocketOnDownloading_8013DC10(void);
extern void CardMenu_PocketOnFormat_8013DF60(void);
extern void Card_Request_80010000(s32, s32);

void CardMenu_PocketDownloadThread_8013D6A8(void) {
    while (1) {
        switch (D_8013AF7E_state) {
        case 19:
            CardMenu_PocketOnDownloadCheck_8013D854();

            if (D_800E3940_card.op != 13) {
                Card_Request_80010000(11, 0);
            }
            break;
        case 14:
        case 20:
        case 23:
        case 24:
        case 36:
            CardMenu_PocketOnPollCard_8013DA20();
            Card_Request_80010000(11, 0);
            break;
        case 26:
        case 37:
        case 39:
        case 48:
            CardMenu_PocketOnDownloadConfirm_8013DC98();
            Card_Request_80010000(11, 0);
            break;
        case 18:
            CardMenu_PocketOnDownloadNoCard_8013DA9C();

            if (D_800E3940_card.op != 13) {
                Card_Request_80010000(11, 0);
            }
            break;
        case 21:
            CardMenu_PocketOnDownloading_8013DC10();
            break;
        case 25:
            CardMenu_PocketOnFormat_8013DF60();
            break;
        }
    }
}
