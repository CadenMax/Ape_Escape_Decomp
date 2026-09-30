#include "ctx.h"
#include "card.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s32 unkC;
} Struct800E3940;

extern Struct800E3940 D_800E3940_card;
extern CardFile D_800E1940_cardFile;
extern char D_800A38D0_cardSysName[];
extern char D_800A38E0_cardPktName[];
extern void Card_ClearSlots_80010720(CardFile *arg0);
extern s32 func_80021EE8(s32 arg0, s32 *arg1, s32 *arg2);
extern void func_80020F04(s32 arg0);
extern void func_80020B80(s32 arg0);
extern void func_800217C8(s32 arg0, char *arg1, void *arg2, s32 arg3, s32 arg4);
extern s32 func_80022004(s32 arg0, char *arg1, s32 arg2);
extern s32 Card_Retry_800106C4(void);
extern void Card_BuildHeader_8001088C(void);
extern void func_80021A20(s32 arg0, char *arg1, void *arg2, s32 arg3, s32 arg4);
extern s32 func_8002256C(s32 arg0);
extern void func_80021ED4(void *arg0);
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
        func_80021EE8(0, &info, &info2);
        D_800E3940_card.unk4 = op;
        D_800E3940_card.unk0 = 1;
        func_80020F04(0);
        break;
    case 4:
    case 11:
    case 16:
        if (func_80021EE8(1, &info, &info2) < 0) {
            D_800E3940_card.unk4 = op;
            D_800E3940_card.unk0 = 1;
            func_80020B80(0);
        }
        break;
    case 1:
        Card_ClearSlots_80010720(&D_800E1940_cardFile);
        D_800E3940_card.unk4 = op;
        D_800E3940_card.unk0 = 1;
        func_800217C8(0, D_800A38D0_cardSysName, &D_800E1940_cardFile, 0, 0x2000);
        break;
    case 12:
        D_800E3940_card.unk4 = op;
        D_800E3940_card.unk0 = 1;
        func_800217C8(0, D_800A38E0_cardPktName, &D_800E1940_cardFile, 0, 0x180);
        break;
    case 5:
        func_80021EE8(0, &info, &info2);
        D_800E3940_card.unk4 = op;
        D_800E3940_card.unk0 = 1;
        switch (func_80022004(0, D_800A38D0_cardSysName, 1)) {
        case 0:
            D_800E3940_card.unk0 = 0;
            break;
        case 1:
            D_800E3940_card.unk0 = -7;
            break;
        case 2:
            Card_Retry_800106C4();
            break;
        case 4:
            D_800E3940_card.unk0 = -8;
            break;
        case 6:
            D_800E3940_card.unk0 = -6;
            break;
        case 7:
            D_800E3940_card.unk0 = -4;
            break;
        }
        if (D_800E3940_card.unk0 != 0) {
            return -1;
        }
        Card_BuildHeader_8001088C();
        func_80021A20(0, D_800A38D0_cardSysName, &D_800E1940_cardFile, 0, 0x100);
        break;
    case 2:
        func_80021EE8(0, &info, &info2);
        D_800E3940_card.unk4 = op;
        D_800E3940_card.unk0 = 1;
        Card_BuildHeader_8001088C();
        func_80021A20(0, D_800A38D0_cardSysName, &D_800E1940_cardFile, 0, 0x2000);
        break;
    case 13:
        func_80021EE8(0, &info, &info2);
        D_800E3940_card.unk4 = op;
        D_800E3940_card.unk0 = 1;
        switch (func_80022004(0, D_800A38E0_cardPktName, 0xC)) {
        case 0:
            D_800E3940_card.unk0 = 0;
            break;
        case 1:
            D_800E3940_card.unk0 = -7;
            break;
        case 2:
            Card_Retry_800106C4();
            break;
        case 4:
            D_800E3940_card.unk0 = -8;
            break;
        case 6:
            D_800E3940_card.unk0 = -6;
            break;
        case 7:
            D_800E3940_card.unk0 = -4;
            break;
        }
        if (D_800E3940_card.unk0 != 0) {
            return -1;
        }
        func_80021A20(0, D_800A38E0_cardPktName, (void *)D_800E3940_card.unkC, 0, 0x18000);
        break;
    case 14:
        func_80021EE8(0, &info, &info2);
        D_800E3940_card.unk4 = op;
        D_800E3940_card.unk0 = 1;
        func_80021A20(0, D_800A38E0_cardPktName, (void *)D_800E3940_card.unkC, 0, 0x18000);
        break;
    case 15:
        func_80021EE8(0, &info, &info2);
        D_800E3940_card.unk4 = op;
        D_800E3940_card.unk0 = 1;
        func_80021A20(0, D_800A38E0_cardPktName, (void *)D_800E3940_card.unkC, 0, 0x180);
        break;
    case 3:
        func_80021EE8(0, &info, &info2);
        D_800E3940_card.unk4 = op;
        D_800E3940_card.unk0 = 1;
        switch (func_8002256C(0)) {
        case 0:
            D_800E3940_card.unk0 = 0;
            break;
        case 1:
            D_800E3940_card.unk0 = -7;
            break;
        case 2:
            Card_Retry_800106C4();
            break;
        }
        break;
    case 8:
        func_80021EE8(0, &info, &info2);
        func_80021ED4(Card_Callback_800104E0);
        break;
    case 9:
        func_80021EE8(0, &info, &info2);
        func_80021ED4(0);
        break;
    case 6:
        break;
    }
    return 0;
}
