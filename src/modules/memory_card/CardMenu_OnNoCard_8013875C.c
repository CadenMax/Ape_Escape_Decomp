#include "ctx.h"
#include "card.h"
extern CardState D_800E3940_card;
extern s16 D_8013AF8C_unformatted;
extern void CardMenu_SetState_8013784C(s32,s32);
extern void Card_Request_80010000(s32,s32);
s32 CardMenu_OnNoCard_8013875C(void) {
    switch ((s16)(D_800E3940_card.status + 8)) {
    case 8:
        D_8013AF8C_unformatted=0;
        CardMenu_SetState_8013784C(1,5);
        break;
    case 3:
        D_8013AF8C_unformatted=0;
        CardMenu_SetState_8013784C(1,2);
        Card_Request_80010000(7,0);
        break;
    case 0:
        D_8013AF8C_unformatted=1;
        CardMenu_SetState_8013784C(1,2);
        Card_Request_80010000(7,0);
        break;
    case 6:
    case 7:
        D_8013AF8C_unformatted=0;
        CardMenu_SetState_8013784C(0x29,0);
        break;
    case 1:
    case 2:
    case 4:
    case 5:
    case 9: break;
    }

    return 0;
}
