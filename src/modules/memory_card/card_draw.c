// card_draw.c: the memory card screens' labels and panels: menu titles, action lists, name-entry labels, slot
// panels, 0x8013FB60-0x8014019C, CardMenu_DrawMenuTitle_8013FB60 .. CardMenu_DrawEmptySlot_80140124 in address
// order (11 functions). The decompiled part of one of the developers' original files, recovered from the link
// layout: it starts right after the data of the object before it (0x8013FB38-0x8013FB60): this linker places each
// object's rodata, data and bss right behind its code, as Sony's LIBMCX objects in bns.00E000 show, so data between
// two runs of code ends an object (that object's code, 0x8013FA28-0x8013FB38, is a function the disassembly carries
// as data words, not decompiled); the object goes on with a function the disassembly carries as data words,
// 0x8014019C-0x801403D4 (not decompiled; 0x8014019C is not 16-aligned, so it belongs to the same object), and the
// object's data follows that (build/tu-map/bns.tsv). Every object starts 16-aligned here, so only 3 of its function
// starts could begin an object unseen (16-aligned, no padding before them); the rodata order ties 2 of them to the
// functions before it and the other one shows nothing either way, so it is one file as far as the layout shows. The
// file name is ours: no string in the module names a source file. One setting builds the whole file: GCC 2.8.1 -O2
// -G0 -mhard-float with gas, pinned for each of its functions (tools/compiler_assignments.json).
#include "ctx.h"
#include "game.h"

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

typedef struct Pair {
    s16 x;
    s16 y;
} Pair;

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
extern Game D_800EC410_game;
extern u8 D_80141464_yesNoLabels[];
extern Buf D_80141680_buttonHelp[];
extern Unk80141 D_801416E8_emptySlotLabels[2];

extern void CardMenu_DrawText_80136000(void *arg0, s16 arg1, s16 arg2, s32 arg3);
extern void Pause_DrawCursor_800821B0(s32, s32, s32);

s32 CardMenu_DrawMenuTitle_8013FB60(s32 menu) {
    u8 *p;
    Elem *e;

    CardMenu_DrawText_80136000(&D_801414AC_menuTitles[menu * 0x24],
                  ((Elem *)(D_801414AC_menuTitles - 4))[menu].x,
                  ((Elem *)(D_801414AC_menuTitles - 4))[menu].y, 1);

    switch (menu) {
    case 0:
        p = D_80141518_pocketSubtitle;
        e = (Elem *)(p - 4);
        CardMenu_DrawText_80136000(p, e->x, e->y, 0);
        CardMenu_DrawText_80136000(p + 0x24, e[1].x, e[1].y, 0);
        break;
    case 1: {
        u8 *q;
        Elem *f;

        q = D_80141560_cardSubtitle;
        f = (Elem *)(q - 0x4C);
        CardMenu_DrawText_80136000(q, f[2].x, f[2].y, 0);
        break;
    }
    case 2: {
        u8 *r;
        Elem *g;

        r = D_80141584_monkeyBookSubtitle;
        g = (Elem *)(r - 0x70);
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
                CardMenu_DrawText_80136000(&D_801415A8_actionLabels[sel * 0x24], ((Entry *)(D_801415A8_actionLabels - 4))[sel].x,
                              ((Entry *)(D_801415A8_actionLabels - 4))[sel].y, 1);
            } else {
                CardMenu_DrawText_80136000(&D_801415A8_actionLabels[i * 0x24], ((Entry *)(D_801415A8_actionLabels - 4))[i].x,
                              ((Entry *)(D_801415A8_actionLabels - 4))[i].y, 0);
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
    Pair *pr;

    for (i = 0; i < 7; i++) {
        if (shown[i] == 1) {
            sb = &D_80141734_nameEntryLabels[i];
            pr = (Pair *)((u8 *)&D_80141734_nameEntryLabels[i] - 4);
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
    short *coords = (short *)D_80141854_pocketMenuItems - 2;

    for (i = 0; i < 7; i++) {
        if (enabled[i] == active) {
            if (selected == i) {
                CardMenu_DrawText_80136000(text[i], coords[i * 18], coords[i * 18 + 1], 1);
            } else {
                CardMenu_DrawText_80136000(text[i], coords[i * 18], coords[i * 18 + 1], 0);
            }
        }
    }

    return 0;
}

s32 CardMenu_PocketDrawButtonLabels_8013FED0(void) {
    Data *d;
    DrawYesNoThing *p;

    d = D_8014192C_pocketButtonLabels;
    p = (DrawYesNoThing *)((u8 *)d - 4);
    CardMenu_DrawText_80136000(&d[0], p[0].x, p[0].y, 0);
    CardMenu_DrawText_80136000(&d[1], p[1].x, p[1].y, 0);
    return 0;
}

s32 CardMenu_DrawChecking_8013FF2C(s32 fileScreen) {
    s32 base;
    s32 i;
    Item *e;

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
    p = (DrawYesNoThing *)(base - 4);
    CardMenu_DrawText_80136000(base, p[0].x, p[0].y, sel == 0);
    CardMenu_DrawText_80136000(base + 0x24, p[1].x, p[1].y, sel);
    Pause_DrawCursor_800821B0(0xC0, p[0].y + sel * 20, 0x4C);
    return 0;
}

s32 CardMenu_DrawButtonHelp_801400A4(s32 choosingSlot) {
    Buf *b;
    Ent *e;

    b = D_80141680_buttonHelp;
    e = (Ent *)((u8 *)b - 4);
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
    ((void (*)(void *, s16, s32, s32))CardMenu_DrawText_80136000)(D_801416E8_emptySlotLabels[0].text, D_801416E8_emptySlotLabels[0].x, D_801416E8_emptySlotLabels[0].y + yOff, 1);
    ((void (*)(void *, s16, s32, s32))CardMenu_DrawText_80136000)(D_801416E8_emptySlotLabels[1].text, D_801416E8_emptySlotLabels[1].x, D_801416E8_emptySlotLabels[1].y + yOff, 0);
    return 0;
}
