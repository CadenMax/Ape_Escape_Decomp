#include "ctx.h"

extern void Card_Request_80010000(s32, s32);
extern s16 D_800E3940_card[];
extern s16 D_8013AF7E_state;

s32 MemCard_StartCheck_80137DC0(s32 arg0) {
    s32 var_a0;

    Card_Request_80010000(8, 0);
    Card_Request_80010000(7, 0);
    D_800E3940_card[3] = 0;
    D_800E3940_card[4] = 0;
    D_800E3940_card[0] = 1;
    if (arg0 == 0) {
        D_8013AF7E_state = 0;
        var_a0 = 0;
    } else {
        var_a0 = 0x11;
    }
    Card_Request_80010000(var_a0, 0);
    return 0;
}
