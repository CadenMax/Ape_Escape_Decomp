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

extern s16 D_8013C5C8;
extern s16 D_8013C5CA;
extern s16 D_8013C5CC;
extern s16 D_8013C5CE;
extern s16 D_8013C5D0;
extern s16 D_8013C5D2;
extern s16 D_8013C5D4;
extern s16 D_8013C560[];
extern s16 D_8013C5F0[];
extern u8 D_8013C5E0[];
extern u16 D_8013AF78;
extern Struct800E1940 D_800E1940_cardFile[];
extern Struct800E3940 D_800E3940_card;
extern u8 *MemCard_GetDefaultName_8013FD74(void);

s32 MemCard_NameEntryInit_8013B570(void) {
    s32 i;
    u8 *p;

    D_8013C5C8 = 0;
    D_8013C5CA = 0;
    D_8013C5CE = 0;
    D_8013C5CC = 4;
    D_8013C5D2 = 0xB;
    D_8013C5D0 = 0x2C;
    D_8013C560[2] = 1;
    D_8013C560[3] = -1;
    D_8013C560[4] = -1;
    D_8013C5D4 = D_8013AF78;
    if (D_800E1940_cardFile[D_800E3940_card.unk6].unk198[0] == 0) {
        p = MemCard_GetDefaultName_8013FD74();
        p[4] = i + 0x6B;
        for (i = 0; i < 16; i++) {
            D_8013C5E0[i] = p[i];
        }
    } else {
        for (i = 0; i < 16; i++) {
            D_8013C5E0[i] = D_800E1940_cardFile[D_800E3940_card.unk6].unk198[i];
        }
    }
    for (i = 4; i >= 0; i--) {
        D_8013C5F0[i] = 0;
    }
    return 0;
}
