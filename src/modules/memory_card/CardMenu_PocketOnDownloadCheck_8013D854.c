#include "ctx.h"
#include "card.h"
extern CardState D_800E3940_card;
extern s16 D_800E3944_cardOp, D_8013F2B4_notPocketStation;
extern void Card_Request_80010000(s32,s32);
extern void CardMenu_PocketCheckType_8013E0B8(void);
extern void CardMenu_PocketSetState_8013CD3C(s32,s32);
s32 CardMenu_PocketOnDownloadCheck_8013D854(void) {
    switch ((s16)(D_800E3940_card.status + 8)) {
    case 3:
        CardMenu_PocketCheckType_8013E0B8();

        if (D_8013F2B4_notPocketStation != 0) { CardMenu_PocketSetState_8013CD3C(0x24,0); break; }
        CardMenu_PocketSetState_8013CD3C(0x25,0);
        break;
    case 8:
        if (D_800E3944_cardOp == 0xA) { Card_Request_80010000(0xC,0); break; }
        CardMenu_PocketCheckType_8013E0B8();

        if (D_8013F2B4_notPocketStation != 0) { CardMenu_PocketSetState_8013CD3C(0x24,0); break; }
        CardMenu_PocketSetState_8013CD3C(0x27,0);
        break;
    case 1: CardMenu_PocketSetState_8013CD3C(0x12,0); break;
    case 0:
        CardMenu_PocketCheckType_8013E0B8();

        if (D_8013F2B4_notPocketStation != 0) { CardMenu_PocketSetState_8013CD3C(0x24,0); break; }
        CardMenu_PocketSetState_8013CD3C(0x18,0);
        break;
    case 6:
    case 7: CardMenu_PocketSetState_8013CD3C(0x29,0); break;
    case 2:
    case 4:
    case 5:
    case 9: break;
    }

    return 0;
}
