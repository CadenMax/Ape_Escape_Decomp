#include "ctx.h"
#include "card.h"
typedef struct { char data[0x7A0]; } Save;
extern CardState D_800E3940_card;
extern s16 D_800E3946_cardSlot;
extern Save D_800E1AC0_cardSaves[];
extern void CardMenu_SetState_8013784C(s32,s32);
extern void Card_StoreSave_8001078C(Save*);
extern void Card_Request_80010000(s32,s32);
s32 CardMenu_OnSaveCheck_8013853C(void) {
    switch ((s16)(D_800E3940_card.status + 8)) {
    case 8:
        CardMenu_SetState_8013784C(8,0);
        Card_StoreSave_8001078C(&D_800E1AC0_cardSaves[D_800E3946_cardSlot]);
        Card_Request_80010000(2,0);
        break;
    case 1: CardMenu_SetState_8013784C(2,0); break;
    case 0: CardMenu_SetState_8013784C(4,0); break;
    case 4: CardMenu_SetState_8013784C(9,0); break;
    case 6:
    case 7: CardMenu_SetState_8013784C(0x2B,0); break;
    case 2:
    case 3:
    case 5:
    case 9: break;
    }

    return 0;
}
