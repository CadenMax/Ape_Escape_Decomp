#include "ctx.h"
#include "card.h"

extern s16 D_8013AF7E_state;
extern CardState D_800E3940_card;
extern s32 Card_Request_80010000();

s32 CardMenu_PocketStartCheck_8013D1BC(void) {
    D_8013AF7E_state = 0x13;
    Card_Request_80010000(8, 0);
    D_800E3940_card.pktData = (void *)0x80158000;
    D_800E3940_card.status = 1;
    D_800E3940_card.retries = 0;
    Card_Request_80010000(0xA, 0, &D_800E3940_card);
    return 0;
}
