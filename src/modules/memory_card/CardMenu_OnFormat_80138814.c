#include "ctx.h"
#include "card.h"

extern s16 D_8013AF84_formatDelay;
extern CardState D_800E3940_card;
extern void Card_Request_80010000(s32, s32);
extern void CardMenu_SetState_8013784C(s32, s32);

s32 CardMenu_OnFormat_80138814(void) {
    D_8013AF84_formatDelay++;
    if (D_8013AF84_formatDelay >= 3) {
        Card_Request_80010000(3, 0);

        if (D_800E3940_card.status == -2 || D_800E3940_card.status == -1) {
            CardMenu_SetState_8013784C(0x2A, 0);
        } else if (D_800E3940_card.status != 0) {
            CardMenu_SetState_8013784C(2, 0);
        } else {
            Card_Request_80010000(4, 0);
            CardMenu_SetState_8013784C(6, 0);
        }

        return 0;
    }

    return 0;
}
