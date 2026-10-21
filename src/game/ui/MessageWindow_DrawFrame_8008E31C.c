#include "ctx.h"
#include "game.h"

typedef struct OTag {
    u32 addr : 24;
    u32 len : 8;
} OTag;

typedef struct {
    u32 addr : 24;
    u32 len : 8;
    u32 w[9];
} Prim;

typedef struct Unk800F5AC0 {
    u8 state;                           // 0 closed, 1 sliding in, 2 text shown (Step jumps cursor to the next 0x00/0x0F glyph in one call), 3 waiting at a 0x0F page break, 4 end of text, 5 sliding out
    u8 blink;                           // frame counter in state 3; the page-break prompt glyph 0x104 is drawn while bit 3 is clear
    u16 clutY;                          // font CLUT row passed to the glyph drawer (arg 1 of Text_DrawGlyph_8008DAB0)
    u8 *cursor;                         // text pointer: Step's read position, the end of the text DrawText draws
    u8 *pageStart;                      // text pointer: first glyph of the current page
    u8 padC[4];
    u16 slide;                          // slide-in/out amount: 0x80, halved every frame; shifts the frame x
    u16 delay;                          // countdown gating Step's glyph read after the page is revealed: --delay != 0 returns; reset to 1 (0xD after two 0x0D glyphs in a row, which cannot happen: the scan loop before the read always leaves the cursor on a 0x00/0x0F byte)
    u16 lastGlyph;                      // the glyph processed last
    u8 hasText;                         // 1 once MessageWindow_SetText gave it text; sliding in only finishes into state 2 when set
} Unk800F5AC0;

extern Unk800F5AC0 D_800F5AC0_messageWindow;
extern Game D_800EC410_game;

#define ADDPRIM(ot, p) \
    ((OTag *)(p))->addr = ((OTag *)(ot))->addr; \
    ((OTag *)(ot))->addr = (u32)(p)

void MessageWindow_DrawFrame_8008E31C(void) {
    Prim *p;
    u32 *ot;
    s32 x;
    s32 j;
    s32 k;
    s32 y;
    s32 u;
    u32 v;

    x = 0x10;

    if ((D_800F5AC0_messageWindow.slide >>= 1), D_800F5AC0_messageWindow.state == 1) {
        if (D_800F5AC0_messageWindow.slide < 2) {
            if (D_800F5AC0_messageWindow.hasText != 0) {
                D_800F5AC0_messageWindow.state = 2;
            }
        }

        x -= D_800F5AC0_messageWindow.slide * 2;
    }

    if (D_800F5AC0_messageWindow.state == 5) {
        if (D_800F5AC0_messageWindow.slide < 2) {
            D_800F5AC0_messageWindow.state = 0;
        }

        x -= 0x80 / (D_800F5AC0_messageWindow.slide + 1);
    }

    y = 0x18;
    v = D_800EC410_game.frame;
    p = D_800EC410_game.prim;
    ot = D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    u = 0x1B - v % 28;

    for (j = 1; j >= 0; j--) {
        if (j == 0) {
            u = 0x1B - u;
        }

        for (k = 0; k < 0xC4; k += 0x1C) {
            p->len = 5;
            p->w[0] = 0xE1000217;
            p->w[1] = 0x65000000;
            p->w[2] = (y << 16) | ((x + k) & 0xFFFF);
            p->w[4] = 0x6001C;
            p->w[3] = (u + 0xC0) | 0x7EDDB000;
            ADDPRIM(ot, p);
            p = (Prim *)((u8 *)p + 0x18);
        }

        y += 0x9C;
    }

    y = 0x38;

    for (j = 7; j > 0; j--) {
        p->len = 5;
        p->w[0] = 0xE1000217;
        p->w[1] = 0x53AAB48C;
        p->w[2] = (y << 16) | ((x + 9) & 0xFFFF);
        p->w[3] = 0x503C28;
        p->w[4] = (y << 16) | ((x + 0xBB) & 0xFFFF);
        ADDPRIM(ot, p);
        p = (Prim *)((u8 *)p + 0x18);
        y += 0x12;
    }

    p->len = 9;
    p->w[0] = 0xE1000217;
    p->w[1] = 0x3AB4AA40;
    p->w[2] = (x & 0xFFFF) | 0x180000;
    p->w[3] = 0x54640C;
    p->w[4] = ((x + 0xC4) & 0xFFFF) | 0x180000;
    p->w[5] = 0x543208;
    p->w[6] = (x & 0xFFFF) | 0xBA0000;
    p->w[7] = 0x420C00;
    p->w[8] = ((x + 0xC4) & 0xFFFF) | 0xBA0000;
    ADDPRIM(ot, p);
    p = (Prim *)((u8 *)p + 0x28);
    D_800EC410_game.prim = p;
}
