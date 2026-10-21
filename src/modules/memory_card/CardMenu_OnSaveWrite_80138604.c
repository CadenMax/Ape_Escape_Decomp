#include "ctx.h"
#include "card.h"
typedef struct { char data[0x7A0]; } Save;
extern CardState D_800E3940_card;
extern Save D_800E1AC0_cardSaves[];
extern void CardMenu_SetState_8013784C(s32,s32);
extern void Card_StoreSave_8001078C(Save*);
extern void Card_Request_80010000(s32,s32);
s32 CardMenu_OnSaveWrite_80138604(void) {
    switch ((s16)(D_800E3940_card.status + 8)) {
    case 3: Card_Request_80010000(5,0); break;
    case 8:
        if (D_800E3940_card.op == 5) {
            Card_StoreSave_8001078C(&D_800E1AC0_cardSaves[D_800E3940_card.slot]);
            Card_Request_80010000(2,0);
            break;
        }

        CardMenu_SetState_8013784C(0xB,0);
        break;
    case 1: CardMenu_SetState_8013784C(2,0); break;
    case 0: CardMenu_SetState_8013784C(4,0); break;
    case 4: CardMenu_SetState_8013784C(9,0); break;
    case 6:
    case 7: CardMenu_SetState_8013784C(0x2B,0); break;
    case 2:
    case 5:
    case 9: break;
    }

    return 0;
}
