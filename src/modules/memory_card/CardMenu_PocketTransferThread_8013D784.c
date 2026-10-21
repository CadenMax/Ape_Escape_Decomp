#include "ctx.h"
#include "card.h"

extern s16 D_8013AF7E_state;
extern CardState D_800E3940_card;
extern void CardMenu_PocketOnTransferCheck_8013D94C(void);
extern void CardMenu_PocketOnLoading_8013DE10(void);
extern void CardMenu_PocketOnLoadDone_8013DED4(void);
extern void CardMenu_PocketOnTransferNoCard_8013DB68(void);
extern void CardMenu_PocketOnPollCard_8013DA20(void);
extern void Card_Request_80010000(s32, s32);

void CardMenu_PocketTransferThread_8013D784(void) {
    while (1) {
        switch (D_8013AF7E_state) {
        case 19:
            CardMenu_PocketOnTransferCheck_8013D94C();

            if (D_800E3940_card.op != 13) {
                Card_Request_80010000(11, 0);
            }
            break;
        case 32:
            CardMenu_PocketOnLoading_8013DE10();
            break;
        case 33:
            CardMenu_PocketOnLoadDone_8013DED4();
            break;
        case 18:
            CardMenu_PocketOnTransferNoCard_8013DB68();
            Card_Request_80010000(11, 0);
            break;
        case 29:
        case 30:
        case 31:
        case 34:
        case 36:
        case 40:
        case 49:
            CardMenu_PocketOnPollCard_8013DA20();
            Card_Request_80010000(11, 0);
            break;
        }
    }
}
