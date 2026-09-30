#include "ctx.h"

typedef struct {
    u8 unk0[0x198];
    u8 unk198[0x10];
    u8 unk1A8[0x7A0 - 0x1A8];
} Struct800E1940;

typedef struct {
    s16 unk0[3];
    s16 unk6;
} Struct800E3940;

extern s16 D_8013C5C8_gridCursor;
extern s16 D_8013C5CA_namePos;
extern s16 D_8013C5CC_charPage;
extern s16 D_8013C5CE_pageBase;
extern s16 D_8013C5D0_pageSize;
extern s16 D_8013C5D2_pageColumns;
extern s16 D_8013C5D4_savedFileListMode;
extern s16 D_8013C560_nameTabs[];
extern s16 D_8013C5F0_buttonFlash[];
extern u8 D_8013C5E0_name[];
extern u16 D_8013AF78_fileListMode;
extern Struct800E1940 D_800E1940_cardFile[];
extern Struct800E3940 D_800E3940_card;
extern u8 *MemCard_GetDefaultName_8013FD74(void);

s32 MemCard_NameEntryInit_8013B570(void) {
    s32 i;
    u8 *p;

    D_8013C5C8_gridCursor = 0;
    D_8013C5CA_namePos = 0;
    D_8013C5CE_pageBase = 0;
    D_8013C5CC_charPage = 4;
    D_8013C5D2_pageColumns = 0xB;
    D_8013C5D0_pageSize = 0x2C;
    D_8013C560_nameTabs[2] = 1;
    D_8013C560_nameTabs[3] = -1;
    D_8013C560_nameTabs[4] = -1;
    D_8013C5D4_savedFileListMode = D_8013AF78_fileListMode;
    if (D_800E1940_cardFile[D_800E3940_card.unk6].unk198[0] == 0) {
        p = MemCard_GetDefaultName_8013FD74();
        p[4] = i + 0x6B;
        for (i = 0; i < 16; i++) {
            D_8013C5E0_name[i] = p[i];
        }
    } else {
        for (i = 0; i < 16; i++) {
            D_8013C5E0_name[i] = D_800E1940_cardFile[D_800E3940_card.unk6].unk198[i];
        }
    }
    for (i = 4; i >= 0; i--) {
        D_8013C5F0_buttonFlash[i] = 0;
    }
    return 0;
}
