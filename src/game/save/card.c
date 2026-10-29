// card.c: the memory card: the request state machine over Sony's libmcrd (accept, read, create, write,
// format), its callback and retry, the save slots' default names, the SYS file header and the card
// library's start and stop, 0x80010000-0x80010B44, Card_Request .. Card_Shutdown in address order. One of
// the developers' original files, recovered from the link layout: it opens the image at 0x80010000 and
// nop padding closes its text (3 words before Game_ResetActors at 0x80010B50); its rodata
// (D_800A38D0_cardSysName ..) and data (D_800A6B90_cardIconClut ..) start on 16-byte boundaries
// (build/tu-map/main.tsv).
// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_MemCardReadFile
#define DECLARES_MemCardWriteFile
#define DECLARES_MemCardCallback
#include "ctx.h"
#include "card.h"
#include "libc.h"

// Declared as returning void and taking chan as s32, adrs as void *, ofs as s32 and bytes as s32 (Sony's declaration in
// libmcrd.h: s32 MemCardReadFile(s32 chan, char *file, u32 *adrs, s32 ofs, s32 bytes)): the shipped code in this file
// needs it.
extern void MemCardReadFile(s32 arg0, char *arg1, void *arg2, s32 arg3, s32 arg4);

// Declared as returning void and taking chan as s32, adrs as void *, ofs as s32 and bytes as s32 (Sony's declaration in
// libmcrd.h: s32 MemCardWriteFile(s32 chan, char *file, u32 *adrs, s32 ofs, s32 bytes)): the shipped code in this file
// needs it.
extern void MemCardWriteFile(s32 arg0, char *arg1, void *arg2, s32 arg3, s32 arg4);

// Declared as returning void and taking func as void * (Sony's declaration in libmcrd.h: MemCB MemCardCallback(MemCB
// func)): the shipped code in this file needs it.
extern void MemCardCallback(void *arg0);

// The default slot name D_800A6CB0_defaultSaveName ("File1" ..), copied into CardSlot.name.
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 digit;                           // slot digit of "File1".. (disc font 0x6B = '1')
    u8 unk5[11];
} CardSlotName;

// A save slot as Card_ClearSlots_80010720 indexes it from the start of CardFile: element i starts at
// file + i * 0x7A0, so the slot's own fields sit 0x180 (the file header) further in.
typedef struct {
    u8 unk0[0x180];
    s16 room;                           // CardSlot.room
    s16 livesChipsPacked;               // CardSlot.livesChipsPacked
    u8 unk184[0x14];
    u8 name[0x10];                      // CardSlot.name
    u8 unk1A8[0x7A0 - 0x1A8];
} CardFileSlot;

// The 16 bytes of the "KIDZ" title, copied as one block.
typedef struct {
    s32 unk0[4];
} CardTitle16;

void Card_Callback_800104E0(s32 op, u32 result);
s32 Card_Retry_800106C4(void);
s32 Card_ClearSlots_80010720(CardFileSlot *slots);
s32 Card_BuildHeader_8001088C(void);

// Data only this file uses, defined here. The two file names and the two save titles sit in the image's
// .rodata (0x800A38D0.., ahead of this file's switch tables and in the order its functions use them), the
// icon and the default slot name in its .data (0x800A6B90-0x800A6CC0); the libmcrd data follows.
char D_800A38D0_cardSysName[] = "BESCES-01564SYS";
char D_800A38E0_cardPktName[] = "BESCES-01564PKT";
// Shift-JIS "ＡＰＥ　ＥＳＣＡＰＥ" (Ape Escape), the card header's title.
char D_800A39D8_cardTitle[] = "\202\140\202\220\202\205\201\100\202\144\202\223\202\203\202\201\202\220\202\205";
// Shift-JIS "ＫＩＤＺ （仮）" (KIDZ (provisional)) as the four words the copy moves.
CardTitle16 D_800A39F0_cardKidzTitle = {
    { 0x68826A82, 0x79826382, 0x89698120, 0x006A81BC },
};
// The icon's 16 BGR555 colours.
CardClut D_800A6B90_cardIconClut = {
    {
        0x04217FFF, 0x0466001F, 0x42DE263D, 0x03FF0509,
        0x51807B31, 0x080A28A0, 0x08271014, 0x00000828,
    },
};
// The icon's first 16x16 4-bit frame.
CardIcon D_800A6BB0_cardIconFrame1 = {
    {
        0x22222222, 0x2CC22222, 0xCCC2222B, 0xC2C22222,
        0xCC2C2B19, 0x2C2C222C, 0xC2C22B99, 0x72C222CC,
        0xCC22BBB1, 0x772C2CCC, 0xC2C2C222, 0x7772CCCC,
        0xCC2C2C21, 0x776B2CCE, 0xECC2C219, 0x7644ECC4,
        0xDCCC2199, 0x6433BB54, 0xDCC21999, 0x4388E354,
        0xECCB9999, 0x48A08834, 0xECB99999, 0x48AA8834,
        0xCC999999, 0x40AA0034, 0xCB999999, 0x40AA0034,
        0x4B999999, 0x44000055, 0x41999999, 0x44445555,
    },
};
// The icon's second frame.
CardIcon D_800A6C30_cardIconFrame2 = {
    {
        0xFFFFFFFF, 0x66666666, 0x66666666, 0xFFFFFFFF,
        0x00000000, 0xEE000000, 0xE47E0000, 0xA4C30000,
        0x01BD8000, 0x01668018, 0x014A803C, 0x017E8064,
        0x00C301E4, 0x0381E326, 0x04FF7327, 0x041D5601,
        0x077FDD27, 0x0E1415A6, 0x096A54A4, 0x1B2E52A4,
        0x10B27A9C, 0x1FFFE3CE, 0x70003FE3, 0xC0000001,
        0xC0FFFF03, 0x67C003FE, 0x3C000000, 0x00000000,
        0xFFFFFFFF, 0x66666666, 0x66666666, 0xFFFFFFFF,
    },
};
// "File1" in the disc font's codes (0x15 0x38 0x3B 0x34 = "File", digit 0x6B = '1'); the digit is
// rewritten per slot.
CardSlotName D_800A6CB0_defaultSaveName = { 0x15, 0x38, 0x3B, 0x34, 0x6B };

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
extern u16 D_800E3948_cardRetries;
CardIcon D_800E1A40_cardFileIconFrame2;

// Data other files use too (declared in their headers), defined in the file that owns it.
CardState D_800E3940_card;

s32 Card_Request_80010000(s32 op, s32 unused) {
    s32 info;
    s32 info2;

    switch (op) {
    case CARD_OP_CLEAR_SLOTS:
        Card_ClearSlots_80010720((CardFileSlot *)&D_800E1940_cardFile);
        break;
    case CARD_OP_ACCEPT_SYS:
    case CARD_OP_ACCEPT_PKT:
    case CARD_OP_ACCEPT:
        MemCardSync(0, &info, &info2);
        D_800E3940_card.op = op;
        D_800E3940_card.status = CARD_STATUS_BUSY;
        MemCardAccept(0);
        break;
    case CARD_OP_EXIST_SYS:
    case CARD_OP_EXIST_PKT:
    case CARD_OP_EXIST:
        if (MemCardSync(1, &info, &info2) < 0) {
            D_800E3940_card.op = op;
            D_800E3940_card.status = CARD_STATUS_BUSY;
            MemCardExist(0);
        }
        break;
    case CARD_OP_READ_SYS:
        Card_ClearSlots_80010720((CardFileSlot *)&D_800E1940_cardFile);
        D_800E3940_card.op = op;
        D_800E3940_card.status = CARD_STATUS_BUSY;
        MemCardReadFile(0, D_800A38D0_cardSysName, &D_800E1940_cardFile, 0, 0x2000);
        break;
    case CARD_OP_READ_PKT:
        D_800E3940_card.op = op;
        D_800E3940_card.status = CARD_STATUS_BUSY;
        MemCardReadFile(0, D_800A38E0_cardPktName, &D_800E1940_cardFile, 0, 0x180);
        break;
    case CARD_OP_CREATE_SYS:
        MemCardSync(0, &info, &info2);
        D_800E3940_card.op = op;
        D_800E3940_card.status = CARD_STATUS_BUSY;

        switch (MemCardCreateFile(0, D_800A38D0_cardSysName, 1)) {
        case McErrNone:
            D_800E3940_card.status = CARD_STATUS_OK;
            break;
        case McErrCardNotExist:
            D_800E3940_card.status = CARD_STATUS_NO_CARD;
            break;
        case McErrCardInvalid:
            Card_Retry_800106C4();
            break;
        case McErrNotFormat:
            D_800E3940_card.status = CARD_STATUS_UNFORMATTED;
            break;
        case McErrAlreadyExist:
            D_800E3940_card.status = CARD_STATUS_FILE_EXISTS;
            break;
        case McErrBlockFull:
            D_800E3940_card.status = CARD_STATUS_FULL;
            break;
        }

        if (D_800E3940_card.status != CARD_STATUS_OK) {
            return -1;
        }

        Card_BuildHeader_8001088C();
        MemCardWriteFile(0, D_800A38D0_cardSysName, &D_800E1940_cardFile, 0, 0x100);
        break;
    case CARD_OP_WRITE_SYS:
        MemCardSync(0, &info, &info2);
        D_800E3940_card.op = op;
        D_800E3940_card.status = CARD_STATUS_BUSY;
        Card_BuildHeader_8001088C();
        MemCardWriteFile(0, D_800A38D0_cardSysName, &D_800E1940_cardFile, 0, 0x2000);
        break;
    case CARD_OP_CREATE_PKT:
        MemCardSync(0, &info, &info2);
        D_800E3940_card.op = op;
        D_800E3940_card.status = CARD_STATUS_BUSY;

        switch (MemCardCreateFile(0, D_800A38E0_cardPktName, 0xC)) {
        case McErrNone:
            D_800E3940_card.status = CARD_STATUS_OK;
            break;
        case McErrCardNotExist:
            D_800E3940_card.status = CARD_STATUS_NO_CARD;
            break;
        case McErrCardInvalid:
            Card_Retry_800106C4();
            break;
        case McErrNotFormat:
            D_800E3940_card.status = CARD_STATUS_UNFORMATTED;
            break;
        case McErrAlreadyExist:
            D_800E3940_card.status = CARD_STATUS_FILE_EXISTS;
            break;
        case McErrBlockFull:
            D_800E3940_card.status = CARD_STATUS_FULL;
            break;
        }

        if (D_800E3940_card.status != CARD_STATUS_OK) {
            return -1;
        }

        MemCardWriteFile(0, D_800A38E0_cardPktName, D_800E3940_card.pktData, 0, 0x18000);
        break;
    case CARD_OP_WRITE_PKT:
        MemCardSync(0, &info, &info2);
        D_800E3940_card.op = op;
        D_800E3940_card.status = CARD_STATUS_BUSY;
        MemCardWriteFile(0, D_800A38E0_cardPktName, D_800E3940_card.pktData, 0, 0x18000);
        break;
    case CARD_OP_WRITE_PKT_HEAD:
        MemCardSync(0, &info, &info2);
        D_800E3940_card.op = op;
        D_800E3940_card.status = CARD_STATUS_BUSY;
        MemCardWriteFile(0, D_800A38E0_cardPktName, D_800E3940_card.pktData, 0, 0x180);
        break;
    case CARD_OP_FORMAT:
        MemCardSync(0, &info, &info2);
        D_800E3940_card.op = op;
        D_800E3940_card.status = CARD_STATUS_BUSY;

        switch (MemCardFormat(0)) {
        case McErrNone:
            D_800E3940_card.status = CARD_STATUS_OK;
            break;
        case McErrCardNotExist:
            D_800E3940_card.status = CARD_STATUS_NO_CARD;
            break;
        case McErrCardInvalid:
            Card_Retry_800106C4();
            break;
        }
        break;
    case CARD_OP_SET_CALLBACK:
        MemCardSync(0, &info, &info2);
        MemCardCallback(Card_Callback_800104E0);
        break;
    case CARD_OP_CLEAR_CALLBACK:
        MemCardSync(0, &info, &info2);
        MemCardCallback(0);
        break;
    case CARD_OP_NONE:
        break;
    }

    return 0;
}

void Card_Callback_800104E0(s32 op, u32 result) {
    switch (op) {
    case McFuncExist:
        switch (result) {
        case McErrNone:
            D_800E3940_card.status = CARD_STATUS_OK;
            break;
        case McErrCardNotExist:
            D_800E3940_card.status = CARD_STATUS_NO_CARD;
            break;
        case McErrCardInvalid:
            Card_Retry_800106C4();
            break;
        case McErrNewCard:
            if (D_800E3940_card.op == CARD_OP_EXIST_SYS) {
                Card_Request_80010000(CARD_OP_ACCEPT_SYS, 0);
            } else if (D_800E3940_card.op == CARD_OP_EXIST_PKT) {
                Card_Request_80010000(CARD_OP_ACCEPT_PKT, 0);
            } else {
                Card_Request_80010000(CARD_OP_ACCEPT, 0);
            }
            break;
        }
        break;
    case McFuncAccept:
        switch (result) {
        case McErrNone:
            D_800E3940_card.status = CARD_STATUS_OK;
            break;
        case McErrCardNotExist:
            D_800E3940_card.status = CARD_STATUS_NO_CARD;
            break;
        case McErrCardInvalid:
            Card_Retry_800106C4();
            break;
        case McErrNewCard:
            if (D_800E3940_card.op == CARD_OP_ACCEPT_SYS) {
                Card_Request_80010000(CARD_OP_READ_SYS, 0);
            } else if (D_800E3940_card.op == CARD_OP_ACCEPT_PKT) {
                Card_Request_80010000(CARD_OP_READ_PKT, 0);
            } else {
                D_800E3940_card.status = CARD_STATUS_OK;
            }
            break;
        case McErrNotFormat:
            D_800E3940_card.status = CARD_STATUS_UNFORMATTED;
            break;
        }
        break;
    case McFuncReadFile:
    case McFuncReadData:
        switch (result) {
        case McErrNone:
            D_800E3940_card.status = CARD_STATUS_OK;
            MemCardClose();
            break;
        case McErrCardNotExist:
            D_800E3940_card.status = CARD_STATUS_NO_CARD;
            break;
        case McErrCardInvalid:
            Card_Retry_800106C4();
            break;
        case McErrNewCard:
            if (D_800E3940_card.op == CARD_OP_READ_SYS) {
                Card_Request_80010000(CARD_OP_READ_SYS, 0);
            } else {
                Card_Request_80010000(CARD_OP_READ_PKT, 0);
            }
            break;
        case McErrNotFormat:
            break;
        case McErrFileNotExist:
            D_800E3940_card.status = CARD_STATUS_NO_FILE;
            break;
        }
        break;
    case McFuncWriteFile:
    case McFuncWriteData:
        switch (result) {
        case McErrNone:
            D_800E3940_card.status = CARD_STATUS_OK;
            MemCardClose();
            break;
        case McErrCardNotExist:
            D_800E3940_card.status = CARD_STATUS_NO_CARD;
            break;
        case McErrCardInvalid:
            Card_Retry_800106C4();
            break;
        case McErrNewCard:
            Card_Request_80010000(CARD_OP_READ_SYS, 0);
            break;
        case McErrNotFormat:
            break;
        case McErrFileNotExist:
            D_800E3940_card.status = CARD_STATUS_NO_FILE;
            break;
        }
        break;
    }
}

s32 Card_Retry_800106C4(void) {
    s16 tries;

    tries = D_800E3940_card.retries + 1;
    D_800E3940_card.retries = tries;

    if (tries >= 6) {
        D_800E3940_card.status = CARD_STATUS_FAILED;
        D_800E3940_card.retries = 0;
    } else {
        Card_Request_80010000(D_800E3940_card.op, 0);
    }

    return 0;
}

s32 Card_ClearSlots_80010720(CardFileSlot *slots) {
    s32 i;
    s32 j;
    s32 ofs;

    for (i = 0; i < 4; i++) {
        slots[i].room = -1;
        slots[i].livesChipsPacked = 0;
        D_800A6CB0_defaultSaveName.digit = i + 0x6B;
        ofs = i * 0x7A0;

        for (j = 0; j < 0x10; j++) {
            *((j + ofs) + (u8 *)slots + offsetof(CardFileSlot, name)) = ((u8 *)&D_800A6CB0_defaultSaveName)[j];
        }
    }

    return 0;
}

s32 Card_StoreSave_8001078C(CardSlot *slot) {
    u8 buf[0x10];
    s32 i;

    if (slot->name[0] == 0) {
        D_800A6CB0_defaultSaveName.digit = D_800E3946_cardSlot + 0x6B;

        for (i = 0; i < 0x10; i++) {
            buf[i] = ((u8 *)&D_800A6CB0_defaultSaveName)[i];
        }
    } else {
        for (i = 0; i < 0x10; i++) {
            buf[i] = slot->name[i];
        }
    }

    *slot = *Save_GetBlock_8009636C();

    for (i = 0; i < 0x10; i++) {
        slot->name[i] = buf[i];
    }

    return 0;
}

s32 Card_BuildHeader_8001088C(void) {
    s32 i;
    u8 *p;

    i = 11;
    p = (u8 *)&D_800E1940_cardFile + i;

    D_800E1940_cardFile.hdr.magic[0] = 0x53;
    D_800E1940_cardFile.hdr.magic[1] = 0x43;
    D_800E1940_cardFile.hdr.iconFlag = 0x11;
    D_800E1940_cardFile.hdr.blocks = 1;
    memcpy(D_800E1940_cardFile.hdr.title, D_800A39D8_cardTitle, 0x15);

    do {
        p[offsetof(CardFile, hdr.reserved44)] = 0;
        p--;
    } while (--i >= 0);

    D_800E1940_cardFile.hdr.mcIconCount = 1;
    D_800E1940_cardFile.hdr.pocketId[0] = 0x43;
    D_800E1940_cardFile.hdr.pocketId[1] = 0x52;
    D_800E1940_cardFile.hdr.pocketId[2] = 0x44;
    D_800E1940_cardFile.hdr.pocketId[3] = 0x30;
    D_800E1940_cardFile.hdr.apIconCount[0] = 0;
    D_800E1940_cardFile.hdr.apIconCount[1] = 0;
    D_800E1940_cardFile.hdr.reserved58 = 0;
    D_800E1940_cardFile.hdr.reserved5C = 0;
    D_800E1940_cardFile.hdr.clut = D_800A6B90_cardIconClut;
    D_800E1940_cardFile.hdr.icon[0] = D_800A6BB0_cardIconFrame1;
    D_800E1A40_cardFileIconFrame2 = D_800A6C30_cardIconFrame2;
    return 0;
}

// Builds a 3-block card file header in D_800E1940_cardFile ('S','C', 0x11, 3, title D_800A39F0_cardKidzTitle = SJIS "ＫＩＤＺ（仮）", "KIDZ (provisional)", the project codename; same icon data as Card_BuildHeader). No callers. The title is the second save-title string in both the Feb 1999 prototype (after "さるげっちゅ（仮）") and retail (after "Ape Escape"), so this is not the prototype's header.
s32 Card_BuildKidzHeader_80010A10(void) {
    D_800E1940_cardFile.hdr.magic[0] = 0x53;
    D_800E1940_cardFile.hdr.magic[1] = 0x43;
    D_800E1940_cardFile.hdr.iconFlag = 0x11;
    *(CardTitle16 *)D_800E1940_cardFile.hdr.title = D_800A39F0_cardKidzTitle;
    D_800E1940_cardFile.hdr.blocks = 3;
    D_800E1940_cardFile.hdr.clut = D_800A6B90_cardIconClut;
    D_800E1940_cardFile.hdr.icon[0] = D_800A6BB0_cardIconFrame1;
    return 0;
}

void Card_Init_80010AF0(void) {
    MemCardInit(0);
    MemCardStart();
    D_800E3948_cardRetries = 0;
}

void Card_Shutdown_80010B1C(void) {
    MemCardStop();
    MemCardEnd();
}
