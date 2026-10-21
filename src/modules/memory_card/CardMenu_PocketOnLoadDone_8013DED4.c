#include "ctx.h"
#include "card.h"
extern CardState D_800E3940_card;
extern s32 D_8013F2B8_transferRow;
extern void CardMenu_PocketHideTransfer_8013E24C(s32);
extern void CardMenu_PocketSetState_8013CD3C(s32,s32);
s32 CardMenu_PocketOnLoadDone_8013DED4(void) {
    switch ((s16)(D_800E3940_card.status + 8)) {
    case 8:
        if (D_8013F2B8_transferRow == 0) CardMenu_PocketHideTransfer_8013E24C(0);
        CardMenu_PocketSetState_8013CD3C(0x22,0); break;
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
