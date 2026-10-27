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

// Data only this file uses. It lives in the image's disassembly: the game's data is not decompiled yet.
extern char D_800A38D0_cardSysName[];
extern char D_800A38E0_cardPktName[];
extern CardSlotName D_800A6CB0_defaultSaveName;
extern u16 D_800E3948_cardRetries;
extern s32 D_800A39D8_cardTitle[6];
extern CardTitle16 D_800A39F0_cardKidzTitle;
extern CardClut D_800A6B90_cardIconClut;
extern CardIcon D_800A6BB0_cardIconFrame1;
extern CardIcon D_800A6C30_cardIconFrame2;
extern CardIcon D_800E1A40_cardFileIconFrame2;

s32 Card_Request_80010000(s32 op, s32 unused) {
    s32 info;
    s32 info2;

    switch (op) {
    case 7:
        Card_ClearSlots_80010720((CardFileSlot *)&D_800E1940_cardFile);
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
        Card_ClearSlots_80010720((CardFileSlot *)&D_800E1940_cardFile);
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
        case McErrNone:
            D_800E3940_card.status = 0;
            break;
        case McErrCardNotExist:
            D_800E3940_card.status = -7;
            break;
        case McErrCardInvalid:
            Card_Retry_800106C4();
            break;
        case McErrNotFormat:
            D_800E3940_card.status = -8;
            break;
        case McErrAlreadyExist:
            D_800E3940_card.status = -6;
            break;
        case McErrBlockFull:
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
        case McErrNone:
            D_800E3940_card.status = 0;
            break;
        case McErrCardNotExist:
            D_800E3940_card.status = -7;
            break;
        case McErrCardInvalid:
            Card_Retry_800106C4();
            break;
        case McErrNotFormat:
            D_800E3940_card.status = -8;
            break;
        case McErrAlreadyExist:
            D_800E3940_card.status = -6;
            break;
        case McErrBlockFull:
            D_800E3940_card.status = -4;
            break;
        }

        if (D_800E3940_card.status != 0) {
            return -1;
        }

        MemCardWriteFile(0, D_800A38E0_cardPktName, D_800E3940_card.pktData, 0, 0x18000);
        break;
    case 14:
        MemCardSync(0, &info, &info2);
        D_800E3940_card.op = op;
        D_800E3940_card.status = 1;
        MemCardWriteFile(0, D_800A38E0_cardPktName, D_800E3940_card.pktData, 0, 0x18000);
        break;
    case 15:
        MemCardSync(0, &info, &info2);
        D_800E3940_card.op = op;
        D_800E3940_card.status = 1;
        MemCardWriteFile(0, D_800A38E0_cardPktName, D_800E3940_card.pktData, 0, 0x180);
        break;
    case 3:
        MemCardSync(0, &info, &info2);
        D_800E3940_card.op = op;
        D_800E3940_card.status = 1;

        switch (MemCardFormat(0)) {
        case McErrNone:
            D_800E3940_card.status = 0;
            break;
        case McErrCardNotExist:
            D_800E3940_card.status = -7;
            break;
        case McErrCardInvalid:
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

void Card_Callback_800104E0(s32 op, u32 result) {
    switch (op) {
    case McFuncExist:
        switch (result) {
        case McErrNone:
            D_800E3940_card.status = 0;
            break;
        case McErrCardNotExist:
            D_800E3940_card.status = -7;
            break;
        case McErrCardInvalid:
            Card_Retry_800106C4();
            break;
        case McErrNewCard:
            if (D_800E3940_card.op == 4) {
                Card_Request_80010000(0, 0);
            } else if (D_800E3940_card.op == 0xB) {
                Card_Request_80010000(0xA, 0);
            } else {
                Card_Request_80010000(0x11, 0);
            }
            break;
        }
        break;
    case McFuncAccept:
        switch (result) {
        case McErrNone:
            D_800E3940_card.status = 0;
            break;
        case McErrCardNotExist:
            D_800E3940_card.status = -7;
            break;
        case McErrCardInvalid:
            Card_Retry_800106C4();
            break;
        case McErrNewCard:
            if (D_800E3940_card.op == 0) {
                Card_Request_80010000(1, 0);
            } else if (D_800E3940_card.op == 0xA) {
                Card_Request_80010000(0xC, 0);
            } else {
                D_800E3940_card.status = 0;
            }
            break;
        case McErrNotFormat:
            D_800E3940_card.status = -8;
            break;
        }
        break;
    case McFuncReadFile:
    case McFuncReadData:
        switch (result) {
        case McErrNone:
            D_800E3940_card.status = 0;
            MemCardClose();
            break;
        case McErrCardNotExist:
            D_800E3940_card.status = -7;
            break;
        case McErrCardInvalid:
            Card_Retry_800106C4();
            break;
        case McErrNewCard:
            if (D_800E3940_card.op == 1) {
                Card_Request_80010000(1, 0);
            } else {
                Card_Request_80010000(0xC, 0);
            }
            break;
        case McErrNotFormat:
            break;
        case McErrFileNotExist:
            D_800E3940_card.status = -5;
            break;
        }
        break;
    case McFuncWriteFile:
    case McFuncWriteData:
        switch (result) {
        case McErrNone:
            D_800E3940_card.status = 0;
            MemCardClose();
            break;
        case McErrCardNotExist:
            D_800E3940_card.status = -7;
            break;
        case McErrCardInvalid:
            Card_Retry_800106C4();
            break;
        case McErrNewCard:
            Card_Request_80010000(1, 0);
            break;
        case McErrNotFormat:
            break;
        case McErrFileNotExist:
            D_800E3940_card.status = -5;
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
        D_800E3940_card.status = -1;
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
