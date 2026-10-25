// card_draw.c: the memory card screens' labels and panels: menu titles, action lists, name-entry labels, slot
// panels, the current state's message lines, 0x8013FB60-0x801403D4, CardMenu_DrawMenuTitle_8013FB60 ..
// CardMenu_DrawStateMessages_8014019C in address order (12 functions). One of the developers' original files,
// recovered from the link layout: it starts right after the data of the object before it (0x8013FB38-0x8013FB60):
// this linker places each object's rodata, data and bss right behind its code, as Sony's LIBMCX objects in
// bns.00E000 show, so data between two runs of code ends an object; its object's data (CardMenu_DrawStateMessages'
// switch table at 0x801403E0, then the message lines and labels, 0x801403D4-0x80141A40) follows, and closes it
// (build/tu-map/bns.tsv). Every object starts 16-aligned here, so only 3 of its function starts could begin an
// object unseen (16-aligned, no padding before them); the rodata order ties 2 of them to the functions before it and
// the other one shows nothing either way, so it is one file as far as the layout shows. CardMenu_DrawStateMessages
// was data words in the disassembly until 2026-10-24 (docs/hidden-code.md). The file name is ours: no string in the
// module names a source file. One setting builds the whole file: GCC 2.8.1 -O2 -G0 -mhard-float with gas, pinned
// for each of its functions (tools/compiler_assignments.json).
#include "ctx.h"
#include "game.h"
#include "card.h"

typedef struct {
    s16 x;                              // row x (CardMenu_DrawText_80136000 x; -1 centres)
    s16 y;                              // row y (CardMenu_DrawText_80136000 y)
    u8  text[0x20];                     // row text in the module glyph encoding
} Elem;

typedef struct Entry {
    s16 x;
    s16 y;
    u8 data[0x20];
} Entry;

typedef struct Entry2 {
    s16 x;
    s16 y;
    u8 data[0x20];
} Entry2;

typedef struct Sub {
    u8 unk0[0x24];
} Sub;

typedef struct {
    s16 x;                              // row x (CardMenu_DrawText_80136000 x; -1 centres)
    s16 y;                              // row y (CardMenu_DrawText_80136000 y)
    u8 text[32];                        // row text in the module glyph encoding
} DrawYesNoThing;

typedef struct Data {
    u8 pad[0x24];
} Data;

typedef struct TextRange {
    s16 first;                          // first line in D_801404A0_messages
    s16 count;                          // number of lines
} TextRange;

typedef struct SlotName {
    u8 name[0x7A0];
} SlotName;

typedef struct Item {
    s16 x;
    s16 y;
    u8 data[0x20];
} Item;

typedef struct {
    u8 data[0x20];
    s16 nx;
    s16 ny;
} Buf;

typedef struct {
    s16 x;
    s16 y;
    u8 data[0x20];
} Ent;

typedef struct {
    s16 x;                              // row x (CardMenu_DrawText_80136000 x; -1 centres)
    s16 y;                              // row y (CardMenu_DrawText_80136000 y)
    u8 text[0x20];                      // row text in the module glyph encoding
} Unk80141;

extern u8 D_801414AC_menuTitles[];
extern u8 D_80141518_pocketSubtitle[];
extern u8 D_80141560_cardSubtitle[];
extern u8 D_80141584_monkeyBookSubtitle[];
extern u8 D_801415A8_actionLabels[];
extern Entry2 D_801415A4_actionPos[];
extern u8 D_80141830_defaultName[];
extern Sub D_80141734_nameEntryLabels[];
extern char D_80141854_pocketMenuItems[];
extern Data D_8014192C_pocketButtonLabels[];
extern Item D_801404A0_messages[];
extern TextRange D_80141970_stateMessages[];
extern s16 D_8013AF7E_state;
extern SlotName D_800E1AD8_cardSlotNames[];
extern u8 D_80141464_yesNoLabels[];
extern Buf D_80141680_buttonHelp[];
extern Unk80141 D_801416E8_emptySlotLabels[2];

extern void CardMenu_DrawText_80136000(void *str, s32 x, s32 y, s32 clutY);
extern s32 CardMenu_TextWidth_80136120(u8 *str);
extern u8 *Pause_DrawCursor_800821B0(s32 x, s32 y, s32 width);

s32 CardMenu_DrawMenuTitle_8013FB60(s32 menu) {
    u8 *p;
    Elem *e;

    CardMenu_DrawText_80136000(&D_801414AC_menuTitles[menu * 0x24],
                  ((Elem *)(D_801414AC_menuTitles - offsetof(Elem, text)))[menu].x,
                  ((Elem *)(D_801414AC_menuTitles - offsetof(Elem, text)))[menu].y, 1);

    // the subtitles are rows of one Elem table from 0x80141514: pocket rows 0-1, card row 2, monkey book row 3;
    // cases 1 and 2 find the table's start from their own row's text
    switch (menu) {
    case 0:
        p = D_80141518_pocketSubtitle;
        e = (Elem *)(p - offsetof(Elem, text));
        CardMenu_DrawText_80136000(p, e->x, e->y, 0);
        CardMenu_DrawText_80136000(e[1].text, e[1].x, e[1].y, 0);
        break;
    case 1: {
        u8 *q;
        Elem *f;

        q = D_80141560_cardSubtitle;
        f = (Elem *)(q - offsetof(Elem, text)) - 2;
        CardMenu_DrawText_80136000(q, f[2].x, f[2].y, 0);
        break;
    }
    case 2: {
        u8 *r;
        Elem *g;

        r = D_80141584_monkeyBookSubtitle;
        g = (Elem *)(r - offsetof(Elem, text)) - 3;
        CardMenu_DrawText_80136000(r, g[3].x, g[3].y, 0);
        break;
    }
    }

    return 0;
}

u8 *CardMenu_GetMonkeyBookText_8013FC50(void) {
    return D_80141584_monkeyBookSubtitle;
}

s32 CardMenu_DrawActionList_8013FC5C(s32 sel, s16 *avail) {
    s32 i;
    s32 one;

    i = 0;
    one = 1;

    for (; i < 5; i++) {
        if (avail[i] == one) {
            if (i == sel) {
                CardMenu_DrawText_80136000(&D_801415A8_actionLabels[sel * 0x24], ((Entry *)(D_801415A8_actionLabels - offsetof(Entry, data)))[sel].x,
                              ((Entry *)(D_801415A8_actionLabels - offsetof(Entry, data)))[sel].y, 1);
            } else {
                CardMenu_DrawText_80136000(&D_801415A8_actionLabels[i * 0x24], ((Entry *)(D_801415A8_actionLabels - offsetof(Entry, data)))[i].x,
                              ((Entry *)(D_801415A8_actionLabels - offsetof(Entry, data)))[i].y, 0);
            }
        }
    }

    Pause_DrawCursor_800821B0(D_801415A4_actionPos[sel].x + 0x1C, D_801415A4_actionPos[sel].y, 0x50);
    return 0;
}

u8 *CardMenu_GetDefaultName_8013FD74(void) {
    return D_80141830_defaultName;
}

s32 CardMenu_DrawNameEntryLabels_8013FD80(s16 *shown) {
    s32 i;
    Sub *sb;
    Elem *pr;

    for (i = 0; i < 7; i++) {
        if (shown[i] == 1) {
            sb = &D_80141734_nameEntryLabels[i];
            pr = (Elem *)((u8 *)&D_80141734_nameEntryLabels[i] - offsetof(Elem, text));
            CardMenu_DrawText_80136000(sb, pr->x, pr->y, 0);
        }
    }

    return 0;
}

int CardMenu_PocketDrawMenu_8013FE14(int selected, short *enabled)
{
    int i;
    short active = 1;
    char (*text)[36] = (char (*)[36])D_80141854_pocketMenuItems;
    Elem *coords = (Elem *)(D_80141854_pocketMenuItems - offsetof(Elem, text));

    for (i = 0; i < 7; i++) {
        if (enabled[i] == active) {
            if (selected == i) {
                CardMenu_DrawText_80136000(text[i], coords[i].x, coords[i].y, 1);
            } else {
                CardMenu_DrawText_80136000(text[i], coords[i].x, coords[i].y, 0);
            }
        }
    }

    return 0;
}

s32 CardMenu_PocketDrawButtonLabels_8013FED0(void) {
    Data *d;
    DrawYesNoThing *p;

    d = D_8014192C_pocketButtonLabels;
    p = (DrawYesNoThing *)((u8 *)d - offsetof(DrawYesNoThing, text));
    CardMenu_DrawText_80136000(&d[0], p[0].x, p[0].y, 0);
    CardMenu_DrawText_80136000(&d[1], p[1].x, p[1].y, 0);
    return 0;
}

s32 CardMenu_DrawChecking_8013FF2C(s32 fileScreen) {
    s32 base;
    s32 i;

    base = 0x2A;

    if (fileScreen == 1) {
        base = 0;
    }

    for (i = 0; i < 3; i++) {
        if (D_801404A0_messages[base + i].x != -2 || D_800EC410_game.frame % 20 < 11) {
            CardMenu_DrawText_80136000(D_801404A0_messages[base + i].data, D_801404A0_messages[base + i].x, D_801404A0_messages[base + i].y, 0);
        }
    }

    return 0;
}

s32 CardMenu_DrawYesNo_8014001C(s32 sel) {
    u8 *base;
    DrawYesNoThing *p;

    base = D_80141464_yesNoLabels;
    p = (DrawYesNoThing *)(base - offsetof(DrawYesNoThing, text));
    CardMenu_DrawText_80136000(base, p[0].x, p[0].y, sel == 0);
    CardMenu_DrawText_80136000(p[1].text, p[1].x, p[1].y, sel);
    Pause_DrawCursor_800821B0(0xC0, p[0].y + sel * 20, 0x4C);
    return 0;
}

s32 CardMenu_DrawButtonHelp_801400A4(s32 choosingSlot) {
    Buf *b;
    Ent *e;

    b = D_80141680_buttonHelp;
    e = (Ent *)((u8 *)b - offsetof(Ent, data));
    CardMenu_DrawText_80136000(&b[0], e[0].x, e[0].y, 0);

    if (choosingSlot == 1) {
        CardMenu_DrawText_80136000(&b[2], e[2].x, e[2].y, 0);
    } else {
        CardMenu_DrawText_80136000(&b[1], e[1].x, e[1].y, 0);
    }

    return 0;
}

s32 CardMenu_DrawEmptySlot_80140124(s32 slot) {
    s32 yOff;

    yOff = slot * 0x30;
    D_801416E8_emptySlotLabels[0].text[4] = slot + 0x6B;
    CardMenu_DrawText_80136000(D_801416E8_emptySlotLabels[0].text, D_801416E8_emptySlotLabels[0].x, D_801416E8_emptySlotLabels[0].y + yOff, 1);
    CardMenu_DrawText_80136000(D_801416E8_emptySlotLabels[1].text, D_801416E8_emptySlotLabels[1].x, D_801416E8_emptySlotLabels[1].y + yOff, 0);
    return 0;
}

// Draws the message lines of the current screen state: D_80141970_stateMessages[D_8013AF7E_state] gives a run of
// lines in D_801404A0_messages (states 3, 14, 15, 19, 22 and 27-29 draw none). A line at x -2 is centred and blinks
// (hidden while frame % 20 > 10); a line at x -3 is the selected slot's save name followed by the line's text,
// centred together; any other line is drawn as it is (x -1 centres it, CardMenu_DrawText).
s32 CardMenu_DrawStateMessages_8014019C(void) {
    s32 first;
    s32 i;
    s32 x;

    switch (D_8013AF7E_state) {
    case 2:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 16:
    case 17:
    case 18:
    case 20:
    case 21:
    case 23:
    case 24:
    case 25:
    case 26:
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
    case 40:
    case 41:
    case 42:
    case 43:
    case 44:
    case 45:
    case 46:
    case 47:
    case 48:
    case 49:
        first = D_80141970_stateMessages[D_8013AF7E_state].first;

        for (i = 0; i < D_80141970_stateMessages[D_8013AF7E_state].count; i++) {
            if (D_801404A0_messages[first + i].x == -2 && D_800EC410_game.frame % 20 > 10) {
                continue;
            }

            if (D_801404A0_messages[first + i].x == -3) {
                x = 0xC0 - (CardMenu_TextWidth_80136120(D_800E1AD8_cardSlotNames[D_800E3940_card.slot].name)
                            + CardMenu_TextWidth_80136120(D_801404A0_messages[first + i].data)) / 2;
                CardMenu_DrawText_80136000(D_800E1AD8_cardSlotNames[D_800E3940_card.slot].name, x,
                                           D_801404A0_messages[first + i].y, 0);
                CardMenu_DrawText_80136000(D_801404A0_messages[first + i].data,
                                           x + CardMenu_TextWidth_80136120(D_800E1AD8_cardSlotNames[D_800E3940_card.slot].name),
                                           D_801404A0_messages[first + i].y, 0);
            } else {
                CardMenu_DrawText_80136000(D_801404A0_messages[first + i].data, D_801404A0_messages[first + i].x,
                                           D_801404A0_messages[first + i].y, 0);
            }
        }
        break;
    }

    return 0;
}
