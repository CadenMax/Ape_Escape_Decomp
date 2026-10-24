// card_name_entry.c: the save-name entry screen, 0x8013B420-0x8013C4FC, CardMenu_OnRenameWrite_8013B420 ..
// CardMenu_DrawNameEntry_8013BC84 in address order (5 functions). One of the developers' original files, recovered
// from the link layout: it starts right after the data of the object before it (0x8013A9A4-0x8013B420): this linker
// places each object's rodata, data and bss right behind its code, as Sony's LIBMCX objects in bns.00E000 show, so
// data between two runs of code ends an object; its object's data (the switch tables at 0x8013C500, then the
// character grid and the entry state, 0x8013C4FC-0x8013C600) follows, and closes it (build/tu-map/bns.tsv). Every object starts 16-aligned
// here, so only 1 of its function starts could begin an object unseen (16-aligned, no padding before it); the rodata
// order ties it to the functions before, so it is one file as far as the layout shows. CardMenu_DrawNameEntry was
// data words in the disassembly until 2026-10-24 (docs/hidden-code.md). The file name is ours: no string in the
// module names a source file. One setting builds the whole file: GCC 2.8.1 -O2 -G0 -mhard-float with gas, pinned
// for each of its functions (tools/compiler_assignments.json; CardMenu_DrawNameEntry alone needs -mhard-float, the
// others also build without it).
#include "ctx.h"
#include "card.h"
#include "pad.h"
#include "game.h"
#include "libgpu.h"
#include "tag24.h"

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
    u8 r2, g2, b2, p2;
    s16 x2, y2;
} POLY_G3;

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

// The packet being built, at the game's packet cursor.
#define G4 ((POLY_G4 *)D_800EC410_game.prim)
#define G3 ((POLY_G3 *)D_800EC410_game.prim)

// Links the packet at the cursor in front of the current draw buffer's ordering table.
#define LINK_PRIM() { \
        Tag *ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot; \
        u32 t = getaddr24(ot); \
        setaddr24m(ot, (u32)D_800EC410_game.prim << 8); \
        setaddr24(D_800EC410_game.prim, t); \
    }

extern Game D_800EC410_game;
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
extern s32 CardMenu_DrawStateMessages_8014019C(void);
extern s32 CardMenu_YesNoInput_80139F20(void);
extern void CardMenu_DrawMainWindow_80139A54(s32);
extern void CardMenu_DrawBackground_80139A80(void);
extern void Card_Request_80010000(s32, s32);
extern u8 *CardMenu_GetDefaultName_8013FD74(void);
extern void Sound_PlaySE_800878D0(s32);
extern void Pause_DrawCursor_800821B0(s32, s32, s32);
extern s32 CardMenu_DrawNameEntryLabels_8013FD80(s16 *shown);
extern void CardMenu_DrawText_80136000(u8 *str, s32 x, s32 y, s32 clutY);
extern s32 CardMenu_DrawIcon_80139484(s32 texture, s32 x, s32 y);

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

    CardMenu_DrawStateMessages_8014019C();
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

// State 15's screen: the cursor box on the character grid, the five name characters with an underline bar each (the
// one at D_8013C5CA_namePos lit), the grid page (15 columns in groups of five on pages 0-1, 11 columns otherwise;
// the character under the cursor raised 2 pixels), two triangles (pointing left at x 0x37 and right at x 0x9B), the button icons (pushed down by
// D_8013C5F0_buttonPressTimers) and the window.
s32 CardMenu_DrawNameEntry_8013BC84(void) {
    u8 buf[2];
    s16 row;
    s16 col;
    s32 i;
    s32 x;
    s32 y;

    if (D_8013C5CC_charPage < 2) {
        row = D_8013C5C8_gridCursor / 15;
        col = D_8013C5C8_gridCursor % 15;
        x = col * 16 + (s16)(col / 5) * 20 + 0x32;
        y = row * 20 + 0x3E;
    } else {
        row = D_8013C5C8_gridCursor / 11;
        col = D_8013C5C8_gridCursor % 11;
        x = col * 16 + 0x64;
        y = row * 20 + 0x52;
    }

    Pause_DrawCursor_800821B0(x + 8, y - 2, 0x20);
    CardMenu_DrawNameEntryLabels_8013FD80(D_8013C560_nameLabelShown);

    for (i = 0; i < 5; i++) {
        buf[0] = D_8013C5E0_name[i];
        buf[1] = 0;
        CardMenu_DrawText_80136000(buf, i * 16 + 0xAE, 0x20, 1);
    }

    for (i = 0; i < D_8013C5D0_pageSize; i++) {
        if (D_8013C5CC_charPage < 2) {
            x = (i % 15) * 16 + ((i % 15) / 5) * 20 + 0x32;
            y = (i / 15) * 20 + 0x3E;
        } else {
            x = (i % 11) * 16 + 0x64;
            y = (i / 11) * 20 + 0x52;
        }

        buf[0] = D_8013C570_charGrid[i + D_8013C5CE_pageBase];
        buf[1] = 0;

        if (i == D_8013C5C8_gridCursor) {
            CardMenu_DrawText_80136000(buf, x, y - 2, 0);
        } else {
            CardMenu_DrawText_80136000(buf, x, y, 1);
        }
    }

    for (i = 0; i < 5; i++) {
        setlen(G4, 8);
        setcode(G4, 0x38);
        G4->x0 = i * 16 + 0xB0;
        G4->y0 = 0x30;
        G4->x1 = i * 16 + 0xBC;
        G4->y1 = 0x30;
        G4->x2 = i * 16 + 0xB0;
        G4->y2 = 0x34;
        G4->x3 = i * 16 + 0xBC;
        G4->y3 = 0x34;

        if (D_8013C5CA_namePos == i) {
            G4->r0 = 0xF5;
            G4->g0 = 0xDC;
            G4->b0 = 0xC8;
            G4->r1 = 0xE6;
            G4->g1 = 0x46;
            G4->b1 = 0x28;
            G4->r2 = 0xC4;
            G4->g2 = 0x46;
            G4->b2 = 0x3C;
            G4->r3 = 0x5F;
            G4->g3 = 0x0A;
            G4->b3 = 0x08;
        } else {
            G4->r0 = 0xC8;
            G4->g0 = 0xDC;
            G4->b0 = 0xF5;
            G4->r1 = 0x28;
            G4->g1 = 0x46;
            G4->b1 = 0xE6;
            G4->r2 = 0x3C;
            G4->g2 = 0x46;
            G4->b2 = 0xC4;
            G4->r3 = 0x08;
            G4->g3 = 0x0A;
            G4->b3 = 0x5F;
        }

        LINK_PRIM();
        D_800EC410_game.prim += sizeof(POLY_G4);
    }

    setlen(G3, 6);
    setcode(G3, 0x31);
    G3->x0 = 0x37;
    G3->x1 = 0x3F;
    G3->x2 = 0x3F;
    G3->y0 = 0xD8;
    G3->y1 = 0xD0;
    G3->y2 = 0xE0;
    G3->r0 = 0xC8;
    G3->g0 = 0xDC;
    G3->b0 = 0xF5;
    G3->r1 = 0x28;
    G3->g1 = 0x46;
    G3->b1 = 0xE6;
    G3->r2 = 0x3C;
    G3->g2 = 0x46;
    G3->b2 = 0xC4;
    LINK_PRIM();
    D_800EC410_game.prim += sizeof(POLY_G3);

    setlen(G3, 6);
    setcode(G3, 0x31);
    G3->x0 = 0x9B;
    G3->x1 = 0x93;
    G3->x2 = 0x93;
    G3->y0 = 0xD8;
    G3->y1 = 0xE0;
    G3->y2 = 0xD0;
    G3->r0 = 0xC8;
    G3->g0 = 0xDC;
    G3->b0 = 0xF5;
    G3->r1 = 0x28;
    G3->g1 = 0x46;
    G3->b1 = 0xE6;
    G3->r2 = 0x3C;
    G3->g2 = 0x46;
    G3->b2 = 0xC4;
    LINK_PRIM();
    D_800EC410_game.prim += sizeof(POLY_G3);

    CardMenu_DrawIcon_80139484(0, 0x10C, D_8013C5F0_buttonPressTimers[0] + 0x20);
    CardMenu_DrawIcon_80139484(1, 0x120, D_8013C5F0_buttonPressTimers[1] + 0x20);
    CardMenu_DrawIcon_80139484(3, 0xC2, D_8013C5F0_buttonPressTimers[4] + 0xD0);
    CardMenu_DrawIcon_80139484(4, 0x22, D_8013C5F0_buttonPressTimers[2] + 0xD0);
    CardMenu_DrawIcon_80139484(5, 0x9C, D_8013C5F0_buttonPressTimers[3] + 0xD0);
    CardMenu_DrawIcon_80139484(6, 0x10F, 0xD0);

    setlen(D_800EC410_game.prim, 1);
    ((u32 *)D_800EC410_game.prim)[1] = 0xE1000217;
    LINK_PRIM();
    D_800EC410_game.prim += 8;

    CardMenu_DrawMainWindow_80139A54(3);
    CardMenu_DrawBackground_80139A80();
    return 0;
}
