#include "ctx.h"
#include "card.h"

extern void Card_Request_80010000(s32, s32);
extern CardState D_800E3940_card;
extern s16 D_8013AF7E_state;

s32 CardMenu_StartCheck_80137DC0(s32 arg0) {
    s32 request;

    Card_Request_80010000(8, 0);
    Card_Request_80010000(7, 0);
    D_800E3940_card.slot = 0;
    D_800E3940_card.retries = 0;
    D_800E3940_card.status = 1;

    if (arg0 == 0) {
        D_8013AF7E_state = 0;
        request = 0;
    } else {
        request = 0x11;
    }

    Card_Request_80010000(request, 0);
    return 0;
}
