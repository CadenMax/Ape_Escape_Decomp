#include "ctx.h"
#include "card.h"

extern s16 D_8013C5C8_gridCursor;
extern s16 D_8013C5CA_namePos;
extern s16 D_8013C5CC_charPage;
extern s16 D_8013C5CE_pageBase;
extern s16 D_8013C5D0_pageSize;
extern s16 D_8013C5D2_pageColumns;
extern s16 D_8013C5D4_savedFileListMode;
extern s16 D_8013C560_nameLabelShown[];
extern s16 D_8013C5F0_buttonPressTimers[];
extern u8 D_8013C5E0_name[];
extern u16 D_8013AF78_fileListMode;
extern CardFile D_800E1940_cardFile;
extern CardState D_800E3940_card;
extern u8 *CardMenu_GetDefaultName_8013FD74(void);

s32 CardMenu_NameEntryInit_8013B570(void) {
    s32 i;
    u8 *p;

    D_8013C5C8_gridCursor = 0;
    D_8013C5CA_namePos = 0;
    D_8013C5CE_pageBase = 0;
    D_8013C5CC_charPage = 4;
    D_8013C5D2_pageColumns = 0xB;
    D_8013C5D0_pageSize = 0x2C;
    D_8013C560_nameLabelShown[2] = 1;
    D_8013C560_nameLabelShown[3] = -1;
    D_8013C560_nameLabelShown[4] = -1;
    D_8013C5D4_savedFileListMode = D_8013AF78_fileListMode;

    if (D_800E1940_cardFile.slot[D_800E3940_card.slot].name[0] == 0) {
        p = CardMenu_GetDefaultName_8013FD74();
        p[4] = i + 0x6B; // i is not set yet here (the loop below assigns it)

        for (i = 0; i < 16; i++) {
            D_8013C5E0_name[i] = p[i];
        }
    } else {
        for (i = 0; i < 16; i++) {
            D_8013C5E0_name[i] = D_800E1940_cardFile.slot[D_800E3940_card.slot].name[i];
        }
    }

    for (i = 4; i >= 0; i--) {
        D_8013C5F0_buttonPressTimers[i] = 0;
    }

    return 0;
}
