#include "ctx.h"
#include "pad.h"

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
} Unk800F5AC0;

extern Unk800F5AC0 D_800F5AC0_messageWindow;
extern Pad D_800E53E0_pad;
extern void Text_SetPos_8008DE90(s32 arg0, s32 arg1);
extern u8 *Text_NextGlyph_8008DE48(u8 *arg0, u16 *arg1);
extern void Text_DrawGlyph_8008DAB0(u16 arg0, s32 arg1, s32 arg2);
extern void MessageWindow_DrawText_8008E060(void);
extern void Sound_PlaySE_800878D0(s32);

void MessageWindow_Step_8008E0DC(void) {
    u16 glyph;
    u8 state;
    s32 btn;
    u8 *p;
    u8 *q;
    u16 old;

    if (D_800F5AC0_messageWindow.state == 1 || D_800F5AC0_messageWindow.state == 5) {
        return;
    }

    MessageWindow_DrawText_8008E060();
    state = D_800F5AC0_messageWindow.state;
    btn = (D_800E53E0_pad.held & D_800E53E0_pad.changed & 0xEA) != 0;

    if (state == 4) {
        Text_SetPos_8008DE90(0xB8, 0xA0);
        Text_DrawGlyph_8008DAB0(0x104, 0x1F0, 1);
    }

    if ((state == 4 && D_800F5AC0_messageWindow.state == state && btn) || (D_800E53E0_pad.held & D_800E53E0_pad.changed & 0x800)) {
        D_800F5AC0_messageWindow.state = 5;
        D_800F5AC0_messageWindow.slide = 0x80;
        Sound_PlaySE_800878D0(0);
        return;
    }

    if (D_800F5AC0_messageWindow.state == 3) {
        if (!(++D_800F5AC0_messageWindow.blink & 8)) {
            Text_SetPos_8008DE90(0xB8, 0xA0);
            Text_DrawGlyph_8008DAB0(0x104, 0x1F0, 1);
        }

        if (btn) {
            D_800F5AC0_messageWindow.state = 2;
            D_800F5AC0_messageWindow.pageStart = ++D_800F5AC0_messageWindow.cursor;
            Sound_PlaySE_800878D0(0);
        }

        return;
    }

    // the end-of-text (c0) and page-break (cF) exits sit here, ahead of the scan loop, reached by goto from the
    // glyph checks at the end: that block order is needed for the byte match (inline returns place them last)
    goto L;
c0:
    D_800F5AC0_messageWindow.state = 4;
    D_800F5AC0_messageWindow.cursor = p - 1;
    return;
cF:
    D_800F5AC0_messageWindow.state = 3;
    D_800F5AC0_messageWindow.cursor = p - 1;
    D_800F5AC0_messageWindow.blink = 0;
    return;
L:
    while (1) {
        q = Text_NextGlyph_8008DE48(D_800F5AC0_messageWindow.cursor, &glyph);
        D_800F5AC0_messageWindow.cursor = q;
        old = glyph;
        if (old == 0 || old == 0xF) {
            D_800F5AC0_messageWindow.cursor = q - 1;
            break;
        }
    }

    if (--D_800F5AC0_messageWindow.delay != 0) {
        return;
    }

    // volatile store and load: keep the delay store ahead of the cursor load (not in the jal delay slot); needed for the byte match
    *(volatile u16 *)&D_800F5AC0_messageWindow.delay = 1;
    p = Text_NextGlyph_8008DE48(*(u8 * volatile *)&D_800F5AC0_messageWindow.cursor, &glyph);
    { u16 prev = D_800F5AC0_messageWindow.lastGlyph;
    old = glyph;
    D_800F5AC0_messageWindow.cursor = p;
    D_800F5AC0_messageWindow.lastGlyph = glyph;

    if ((u8)glyph < 0x10) {
        if (old == 0) goto c0;

        if (old == 0xF) goto cF;

        if (old == 0xD) {
            if (prev == 0xD) {
                D_800F5AC0_messageWindow.delay = 0xD;
            }
        }
    } }
}
