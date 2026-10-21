#include "ctx.h"
#include "card.h"
extern CardState D_800E3940_card;
extern s16 D_8013C5D4_savedFileListMode;
extern void CardMenu_SetState_8013784C(s32,s32);
s32 CardMenu_OnRenameWrite_8013B420(void) {
    switch ((s16)(D_800E3940_card.status + 8)) {
    case 8: CardMenu_SetState_8013784C(1,D_8013C5D4_savedFileListMode); break;
    case 1: CardMenu_SetState_8013784C(2,0); break;
    case 6:
    case 7: CardMenu_SetState_8013784C(0x2C,0); break;
    case 0:
    case 2:
    case 3:
    case 4:
    case 5:
    case 9: break;
    }

    return 0;
}
