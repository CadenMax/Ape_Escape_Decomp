#include "ctx.h"
#include "card.h"

extern CardState D_800E3940_card;
extern CardFile D_800E1940_cardFile;
extern char D_800A38D0_cardSysName[];
extern char D_800A38E0_cardPktName[];
extern void Card_ClearSlots_80010720(CardFile *arg0);
extern s32 MemCardSync(s32 arg0, s32 *arg1, s32 *arg2);
extern void MemCardAccept(s32 arg0);
extern void MemCardExist(s32 arg0);
extern void MemCardReadFile(s32 arg0, char *arg1, void *arg2, s32 arg3, s32 arg4);
extern s32 MemCardCreateFile(s32 arg0, char *arg1, s32 arg2);
extern s32 Card_Retry_800106C4(void);
extern void Card_BuildHeader_8001088C(void);
extern void MemCardWriteFile(s32 arg0, char *arg1, void *arg2, s32 arg3, s32 arg4);
extern s32 MemCardFormat(s32 arg0);
extern void MemCardCallback(void *arg0);
extern void Card_Callback_800104E0(s32 arg0, u32 arg1);

s32 Card_Request_80010000(s32 op, s32 arg1) {
    s32 info;
    s32 info2;

    switch (op) {
    case 7:
        Card_ClearSlots_80010720(&D_800E1940_cardFile);
        break;
    case 0:
    case 10:
    case 17:
        MemCardSync(0, &info, &info2);
        D_800E3940_card.op = op;
        D_800E3940_card.status = 1;
        MemCardAccept(0);
        break;
    case 4:
    case 11:
    case 16:
        if (MemCardSync(1, &info, &info2) < 0) {
            D_800E3940_card.op = op;
            D_800E3940_card.status = 1;
            MemCardExist(0);
        }
        break;
    case 1:
        Card_ClearSlots_80010720(&D_800E1940_cardFile);
        D_800E3940_card.op = op;
        D_800E3940_card.status = 1;
        MemCardReadFile(0, D_800A38D0_cardSysName, &D_800E1940_cardFile, 0, 0x2000);
        break;
    case 12:
        D_800E3940_card.op = op;
        D_800E3940_card.status = 1;
        MemCardReadFile(0, D_800A38E0_cardPktName, &D_800E1940_cardFile, 0, 0x180);
        break;
    case 5:
        MemCardSync(0, &info, &info2);
        D_800E3940_card.op = op;
        D_800E3940_card.status = 1;

        switch (MemCardCreateFile(0, D_800A38D0_cardSysName, 1)) {
        case 0:
            D_800E3940_card.status = 0;
            break;
        case 1:
            D_800E3940_card.status = -7;
            break;
        case 2:
            Card_Retry_800106C4();
            break;
        case 4:
            D_800E3940_card.status = -8;
            break;
        case 6:
            D_800E3940_card.status = -6;
            break;
        case 7:
            D_800E3940_card.status = -4;
            break;
        }

        if (D_800E3940_card.status != 0) {
            return -1;
        }

        Card_BuildHeader_8001088C();
        MemCardWriteFile(0, D_800A38D0_cardSysName, &D_800E1940_cardFile, 0, 0x100);
        break;
    case 2:
        MemCardSync(0, &info, &info2);
        D_800E3940_card.op = op;
        D_800E3940_card.status = 1;
        Card_BuildHeader_8001088C();
        MemCardWriteFile(0, D_800A38D0_cardSysName, &D_800E1940_cardFile, 0, 0x2000);
        break;
    case 13:
        MemCardSync(0, &info, &info2);
        D_800E3940_card.op = op;
        D_800E3940_card.status = 1;

        switch (MemCardCreateFile(0, D_800A38E0_cardPktName, 0xC)) {
        case 0:
            D_800E3940_card.status = 0;
            break;
        case 1:
            D_800E3940_card.status = -7;
            break;
        case 2:
            Card_Retry_800106C4();
            break;
        case 4:
            D_800E3940_card.status = -8;
            break;
        case 6:
            D_800E3940_card.status = -6;
            break;
        case 7:
            D_800E3940_card.status = -4;
            break;
        }

        if (D_800E3940_card.status != 0) {
            return -1;
        }

        MemCardWriteFile(0, D_800A38E0_cardPktName, (void *)D_800E3940_card.pktData, 0, 0x18000);
        break;
    case 14:
        MemCardSync(0, &info, &info2);
        D_800E3940_card.op = op;
        D_800E3940_card.status = 1;
        MemCardWriteFile(0, D_800A38E0_cardPktName, (void *)D_800E3940_card.pktData, 0, 0x18000);
        break;
    case 15:
        MemCardSync(0, &info, &info2);
        D_800E3940_card.op = op;
        D_800E3940_card.status = 1;
        MemCardWriteFile(0, D_800A38E0_cardPktName, (void *)D_800E3940_card.pktData, 0, 0x180);
        break;
    case 3:
        MemCardSync(0, &info, &info2);
        D_800E3940_card.op = op;
        D_800E3940_card.status = 1;

        switch (MemCardFormat(0)) {
        case 0:
            D_800E3940_card.status = 0;
            break;
        case 1:
            D_800E3940_card.status = -7;
            break;
        case 2:
            Card_Retry_800106C4();
            break;
        }
        break;
    case 8:
        MemCardSync(0, &info, &info2);
        MemCardCallback(Card_Callback_800104E0);
        break;
    case 9:
        MemCardSync(0, &info, &info2);
        MemCardCallback(0);
        break;
    case 6:
        break;
    }

    return 0;
}
