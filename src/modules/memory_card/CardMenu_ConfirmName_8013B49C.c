#include "ctx.h"
#include "card.h"

extern void func_8014019C(void);
extern s32 CardMenu_YesNoInput_80139F20(void);
extern void CardMenu_DrawMainWindow_80139A54(s32);
extern void CardMenu_DrawBackground_80139A80(void);
extern void Card_Request_80010000(s32, s32);
extern void CardMenu_SetState_8013784C(s32, s16);

extern CardFile D_800E1940_cardFile;
extern CardState D_800E3940_card;
extern u8 D_8013C5E0_name[];
extern s16 D_8013C5D4_savedFileListMode;

s32 CardMenu_ConfirmName_8013B49C(void) {
    s32 temp;
    s32 i;

    func_8014019C();
    temp = CardMenu_YesNoInput_80139F20();
    CardMenu_DrawMainWindow_80139A54(4);
    CardMenu_DrawBackground_80139A80();

    switch (temp) {
    case 0:
        return 0;
    case 1:
        for (i = 0; i < 0x10; i++) {
            D_800E1940_cardFile.slot[D_800E3940_card.slot].name[i] = D_8013C5E0_name[i];
        }

        Card_Request_80010000(2, 0);
        CardMenu_SetState_8013784C(0x11, 0);
        break;
    default:
        CardMenu_SetState_8013784C(1, D_8013C5D4_savedFileListMode);
        break;
    }

    return 0;
}
