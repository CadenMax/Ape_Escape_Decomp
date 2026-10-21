#include "ctx.h"
#include "card.h"
extern CardState D_800E3940_card;
extern s16 D_8013AF7E_state;
extern void CardMenu_PocketSetState_8013CD3C(s32,s32);
s32 CardMenu_PocketOnPollCard_8013DA20(void) {
    switch ((s16)(D_800E3940_card.status + 8)) {
    case 1:
        if (D_8013AF7E_state == 0x26) break;
        CardMenu_PocketSetState_8013CD3C(0x12,0);
        break;
    case 6:
    case 7: CardMenu_PocketSetState_8013CD3C(0x29,0); break;
    case 0:
    case 2:
    case 3:
    case 4:
    case 5:
    case 8:
    case 9: break;
    }

    return 0;
}
