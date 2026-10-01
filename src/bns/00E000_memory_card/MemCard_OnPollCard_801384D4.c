#include "ctx.h"
#include "card.h"
extern CardState D_800E3940_card;
extern void MemCard_SetState_8013784C(s32,s32);
s32 MemCard_OnPollCard_801384D4(void) {
    switch ((s16)(D_800E3940_card.status + 8)) {
    case 1: MemCard_SetState_8013784C(2,0); break;
    case 6:
    case 7: MemCard_SetState_8013784C(0x29,0); break;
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
