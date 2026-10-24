// card_name_entry.c: the save-name entry screen, 0x8013B420-0x8013BC84, CardMenu_OnRenameWrite_8013B420 ..
// CardMenu_NameEntryInput_8013B6E4 in address order (4 functions). The decompiled part of one of the developers'
// original files, recovered from the link layout: it starts right after the data of the object before it
// (0x8013A9A4-0x8013B420): this linker places each object's rodata, data and bss right behind its code, as Sony's
// LIBMCX objects in bns.00E000 show, so data between two runs of code ends an object; the object goes on with a
// function the disassembly carries as data words, 0x8013BC84-0x8013C4FC (not decompiled; 0x8013BC84 is not
// 16-aligned, so it belongs to the same object), and the object's data follows that (build/tu-map/bns.tsv). Every
// object starts 16-aligned here, so only 1 of its function starts could begin an object unseen (16-aligned, no
// padding before it); the rodata order ties it to the functions before, so it is one file as far as the layout
// shows. The file name is ours: no string in the module names a source file. One setting builds the whole file: GCC
// 2.8.1 -O2 -G0 with gas.
#include "ctx.h"
#include "card.h"
#include "pad.h"

extern CardState D_800E3940_card;
extern s16 D_8013C5D4_savedFileListMode;
extern CardFile D_800E1940_cardFile;
extern u8 D_8013C5E0_name[];
extern s16 D_8013C5C8_gridCursor;
extern s16 D_8013C5CA_namePos;
extern s16 D_8013C5CC_charPage;
extern s16 D_8013C5CE_pageBase;
extern s16 D_8013C5D0_pageSize;
extern s16 D_8013C5D2_pageColumns;
extern s16 D_8013C560_nameLabelShown[];
extern s16 D_8013C5F0_buttonPressTimers[];
extern u16 D_8013AF78_fileListMode;
extern Pad D_800E53E0_pad;
extern u8 D_8013C570_charGrid[];
extern s32 D_800E5548_padRepeat;

extern void CardMenu_SetState_8013784C(s32,s32);
extern void func_8014019C(void);
extern s32 CardMenu_YesNoInput_80139F20(void);
extern void CardMenu_DrawMainWindow_80139A54(s32);
extern void CardMenu_DrawBackground_80139A80(void);
extern void Card_Request_80010000(s32, s32);
extern u8 *CardMenu_GetDefaultName_8013FD74(void);
extern void Sound_PlaySE_800878D0(s32);

s32 CardMenu_OnRenameWrite_8013B420(void) {
    switch ((s16)(D_800E3940_card.status + 8)) {
    case 8: CardMenu_SetState_8013784C(1,D_8013C5D4_savedFileListMode); break;
    case 1: CardMenu_SetState_8013784C(2,0); break;
    case 6:
    case 7: CardMenu_SetState_8013784C(0x2C,0); break;
    case 0:
    case 2:
    case 3:
    case 4:
    case 5:
    case 9: break;
    }

    return 0;
}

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

s32 CardMenu_NameEntryInput_8013B6E4(void) {
    s32 i;
    s32 m;

    for (i = 0; i < 5; i++) {
        if (D_8013C5F0_buttonPressTimers[i] > 0) {
            D_8013C5F0_buttonPressTimers[i]--;
        } else {
            D_8013C5F0_buttonPressTimers[i] = 0;
        }
    }

    m = D_800E53E0_pad.changed & D_800E53E0_pad.held;
    if (m & 0x800) {
        Sound_PlaySE_800878D0(2);
        return 1;
    }

    if (m & 0x60) {
        Sound_PlaySE_800878D0(3);
        D_8013C5E0_name[D_8013C5CA_namePos] = D_8013C570_charGrid[D_8013C5C8_gridCursor + D_8013C5CE_pageBase];

        if (++D_8013C5CA_namePos >= 5) {
            D_8013C5CA_namePos = 4;
        }

        if (D_800E53E0_pad.changed & D_800E53E0_pad.held & 0x20) {
            D_8013C5F0_buttonPressTimers[1] = 4;
        } else {
            D_8013C5F0_buttonPressTimers[0] = 4;
        }
    } else if (m & 0x80) {
        Sound_PlaySE_800878D0(1);
        D_8013C5E0_name[D_8013C5CA_namePos] = 0xEF;

        if (--D_8013C5CA_namePos < 0) {
            D_8013C5CA_namePos = 0;
        }

        D_8013C5F0_buttonPressTimers[4] = 4;
    } else if (m & 0x8) {
        Sound_PlaySE_800878D0(0xB);
        D_8013C5F0_buttonPressTimers[3] = 4;

        switch (D_8013C5CC_charPage) {
        case 0:
            D_8013C5CC_charPage = 1;
            D_8013C5CE_pageBase = 0x5A;
            D_8013C5D0_pageSize = 0x5A;
            D_8013C5D2_pageColumns = 0xF;
            D_8013C560_nameLabelShown[2] = -1;
            D_8013C560_nameLabelShown[3] = 1;
            D_8013C5C8_gridCursor = 0;
            break;
        case 1:
            D_8013C5CC_charPage = 2;
            D_8013C5CE_pageBase = 0xB4;
            D_8013C5D0_pageSize = 0x2C;
            D_8013C5D2_pageColumns = 0xB;
            D_8013C560_nameLabelShown[3] = -1;
            D_8013C560_nameLabelShown[4] = 1;
            D_8013C5C8_gridCursor = 0;
            break;
        case 2:
            D_8013C5CC_charPage = 0;
            D_8013C5CE_pageBase = 0;
            D_8013C5D0_pageSize = 0x5A;
            D_8013C5D2_pageColumns = 0xF;
            D_8013C560_nameLabelShown[4] = -1;
            D_8013C560_nameLabelShown[2] = 1;
            D_8013C5C8_gridCursor = 0;
            break;
        case 3:
            D_8013C5CC_charPage = 4;
            D_8013C5CE_pageBase = 0;
            D_8013C560_nameLabelShown[2] = 1;
            D_8013C560_nameLabelShown[3] = -1;
            break;
        case 4:
            D_8013C5CC_charPage = 3;
            D_8013C5CE_pageBase = 0x2C;
            D_8013C560_nameLabelShown[2] = -1;
            D_8013C560_nameLabelShown[3] = 1;
            break;
        }
    } else if (m & 0x4) {
        Sound_PlaySE_800878D0(0xB);
        D_8013C5F0_buttonPressTimers[2] = 4;

        switch (D_8013C5CC_charPage) {
        case 2:
            D_8013C5CC_charPage = 1;
            D_8013C5CE_pageBase = 0x5A;
            D_8013C5D0_pageSize = 0x5A;
            D_8013C5D2_pageColumns = 0xF;
            D_8013C560_nameLabelShown[4] = -1;
            D_8013C560_nameLabelShown[3] = 1;
            D_8013C5C8_gridCursor = 0;
            break;
        case 0:
            D_8013C5CC_charPage = 2;
            D_8013C5CE_pageBase = 0xB4;
            D_8013C5D0_pageSize = 0x2C;
            D_8013C5D2_pageColumns = 0xB;
            D_8013C560_nameLabelShown[2] = -1;
            D_8013C560_nameLabelShown[4] = 1;
            D_8013C5C8_gridCursor = 0;
            break;
        case 1:
            D_8013C5CC_charPage = 0;
            D_8013C5CE_pageBase = 0;
            D_8013C5D0_pageSize = 0x5A;
            D_8013C5D2_pageColumns = 0xF;
            D_8013C560_nameLabelShown[3] = -1;
            D_8013C560_nameLabelShown[2] = 1;
            D_8013C5C8_gridCursor = 0;
            break;
        case 3:
            D_8013C5CC_charPage = 4;
            D_8013C5CE_pageBase = 0;
            D_8013C560_nameLabelShown[2] = 1;
            D_8013C560_nameLabelShown[3] = -1;
            break;
        case 4:
            D_8013C5CC_charPage = 3;
            D_8013C5CE_pageBase = 0x2C;
            D_8013C560_nameLabelShown[2] = -1;
            D_8013C560_nameLabelShown[3] = 1;
            break;
        }
    }

    if (D_800E5548_padRepeat == 0x1000) {
        Sound_PlaySE_800878D0(0);

        if ((D_8013C5C8_gridCursor -= D_8013C5D2_pageColumns) < 0) {
            D_8013C5C8_gridCursor += D_8013C5D0_pageSize;
        }
    }

    if (D_800E5548_padRepeat == 0x4000) {
        Sound_PlaySE_800878D0(0);

        if ((D_8013C5C8_gridCursor += D_8013C5D2_pageColumns) >= D_8013C5D0_pageSize) {
            D_8013C5C8_gridCursor -= D_8013C5D0_pageSize;
        }
    }

    if (D_800E5548_padRepeat == 0x2000) {
        Sound_PlaySE_800878D0(0);

        if (++D_8013C5C8_gridCursor >= D_8013C5D0_pageSize) {
            D_8013C5C8_gridCursor = 0;
        }
    }

    if (D_800E5548_padRepeat == 0x8000) {
        Sound_PlaySE_800878D0(0);

        if (--D_8013C5C8_gridCursor < 0) {
            D_8013C5C8_gridCursor = D_8013C5D0_pageSize - 1;
        }
    }

    return 0;
}
