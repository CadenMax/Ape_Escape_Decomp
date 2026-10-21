#include "ctx.h"
#include "card.h"

extern CardState D_800E3940_card;
extern void Card_Request_80010000(s16 arg0, s32 arg1);

s32 Card_Retry_800106C4(void) {
    s16 tries;

    tries = D_800E3940_card.retries + 1;
    D_800E3940_card.retries = tries;

    if (tries >= 6) {
        D_800E3940_card.status = -1;
        D_800E3940_card.retries = 0;
    } else {
        Card_Request_80010000(D_800E3940_card.op, 0);
    }

    return 0;
}
