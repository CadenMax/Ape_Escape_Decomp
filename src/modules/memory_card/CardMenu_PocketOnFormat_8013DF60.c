#include "ctx.h"
#include "card.h"

typedef struct Unk8013E034 {
    u8 unk00[0x70];
    u8 unk70;
    u8 unk71[0xC];
    u8 unk7D;
} Unk8013E034;

extern s16 D_8013F2BC_pocketFormatDelay;
extern s16 D_8013F2B4_notPocketStation;
extern CardState D_800E3940_card;

extern void Card_Request_80010000(s32, s32);
extern void CardMenu_PocketSetState_8013CD3C(s32, s32);
extern void CardMenu_SetState_8013784C(s32, s16);
extern void CardMenu_PocketCheckType_8013E0B8(void);
extern s32 CardMenu_PocketAppRunning_8013E134(void);
extern void CardMenu_PocketShowTransfer_8013E1A8(s32);
extern void CardMenu_PocketHideTransfer_8013E24C(s32);

s32 CardMenu_PocketOnFormat_8013DF60(Unk8013E034 *arg0) {
    D_8013F2BC_pocketFormatDelay = D_8013F2BC_pocketFormatDelay + 1;
    if (D_8013F2BC_pocketFormatDelay < 3) {
        return 0;
    }

    Card_Request_80010000(3, 0);

    if ((u16) (D_800E3940_card.status + 2) < 2) {
        CardMenu_SetState_8013784C(0x2A, 0);
        return 0;
    }

    if (D_800E3940_card.status != 0) {
        CardMenu_PocketSetState_8013CD3C(0x12, 0);
        return 0;
    }

    CardMenu_PocketCheckType_8013E0B8();

    if (D_8013F2B4_notPocketStation != 0) {
        CardMenu_PocketSetState_8013CD3C(0x24, 0);
        return 0;
    }

    if (CardMenu_PocketAppRunning_8013E134() != 0) {
        CardMenu_PocketSetState_8013CD3C(0x14, 0);
        return 0;
    }

    CardMenu_PocketShowTransfer_8013E1A8(1);
    CardMenu_PocketSetState_8013CD3C(0x30, 0);
    Card_Request_80010000(0xD, 0);

    if (D_800E3940_card.status == 0) {
        D_800E3940_card.status = 1;
    } else if (D_800E3940_card.status == -4) {
        CardMenu_PocketHideTransfer_8013E24C(-4);
        CardMenu_PocketSetState_8013CD3C(0x17, 0);
        return 0;
    } else if (D_800E3940_card.status == -7) {
        CardMenu_PocketHideTransfer_8013E24C(-7);
        CardMenu_PocketSetState_8013CD3C(0x12, 0);
        return 0;
    } else if ((u16) (D_800E3940_card.status + 2) < 2) {
        CardMenu_PocketHideTransfer_8013E24C(-1);
        CardMenu_PocketSetState_8013CD3C(0x2E, 0);
        return 0;
    }

    CardMenu_PocketSetState_8013CD3C(0x15, 0);
    return 0;
}
