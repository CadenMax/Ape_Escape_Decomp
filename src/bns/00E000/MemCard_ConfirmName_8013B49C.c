#include "ctx.h"

typedef struct Entry {
    u8 unk0[0x198];
    u8 unk198[0x10];
    u8 unk1A8[0x7A0 - 0x1A8];
} Entry;

typedef struct Ctrl {
    u8 unk0[6];
    s16 unk6;
} Ctrl;

extern void func_8014019C(void);
extern s32 MemCard_YesNoInput_80139F20(void);
extern void MemCard_DrawMainWindow_80139A54(s32);
extern void MemCard_DrawBackground_80139A80(void);
extern void Card_Request_80010000(s32, s32);
extern void MemCard_SetState_8013784C(s32, s16);

extern Entry D_800E1940_cardFile[];
extern Ctrl D_800E3940_card;
extern u8 D_8013C5E0_name[];
extern s16 D_8013C5D4_savedFileListMode;

s32 MemCard_ConfirmName_8013B49C(void) {
    s32 temp;
    s32 i;

    func_8014019C();
    temp = MemCard_YesNoInput_80139F20();
    MemCard_DrawMainWindow_80139A54(4);
    MemCard_DrawBackground_80139A80();
    switch (temp) {
    case 0:
        return 0;
    case 1:
        for (i = 0; i < 0x10; i++) {
            D_800E1940_cardFile[D_800E3940_card.unk6].unk198[i] = D_8013C5E0_name[i];
        }
        Card_Request_80010000(2, 0);
        MemCard_SetState_8013784C(0x11, 0);
        break;
    default:
        MemCard_SetState_8013784C(1, D_8013C5D4_savedFileListMode);
        break;
    }
    return 0;
}
