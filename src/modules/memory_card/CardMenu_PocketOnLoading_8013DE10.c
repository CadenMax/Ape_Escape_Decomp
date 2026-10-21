#include "ctx.h"
#include "card.h"
extern CardState D_800E3940_card;
extern s16 D_8013F2B4_notPocketStation;
extern s32 D_8013F2B8_transferRow;
extern void CardMenu_PocketShowTransfer_8013E1A8(s32);
extern void CardMenu_PocketCheckType_8013E0B8(void);
extern s32 CardMenu_PocketAppRunning_8013E134(void);
extern void Card_Request_80010000(s32,s32);
extern void CardMenu_PocketSetState_8013CD3C(s32,s32);
s32 CardMenu_PocketOnLoading_8013DE10(void) {
    switch ((s16)(D_800E3940_card.status + 8)) {
    case 8:
        CardMenu_PocketCheckType_8013E0B8();

        if (D_8013F2B4_notPocketStation != 0) { CardMenu_PocketSetState_8013CD3C(0x24,0); break; }

        if (CardMenu_PocketAppRunning_8013E134() != 0) { CardMenu_PocketSetState_8013CD3C(0x14,0); break; }

        if (D_8013F2B8_transferRow == 0) CardMenu_PocketShowTransfer_8013E1A8(0);
        Card_Request_80010000(0xF,0);
        CardMenu_PocketSetState_8013CD3C(0x21,0); break;
    case 1: CardMenu_PocketSetState_8013CD3C(0x12,0); break;
    case 6:
    case 7: CardMenu_PocketSetState_8013CD3C(0x2F,0); break;
    case 0:
    case 2:
    case 3:
    case 4:
    case 5:
    case 9: break;
    }

    return 0;
}
