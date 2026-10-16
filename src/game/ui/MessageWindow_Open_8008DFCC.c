#include "ctx.h"

typedef struct {
    u8 state;                           // 0 closed, 1 sliding in, 2 text shown (Step jumps cursor to the next 0x00/0x0F glyph in one call), 3 waiting at a 0x0F page break, 4 end of text, 5 sliding out
    u8 blink;                           // frame counter in state 3; the page-break prompt glyph 0x104 is drawn while bit 3 is clear
    s16 clutY;                          // font CLUT row passed to the glyph drawer (arg 1 of Text_DrawGlyph_8008DAB0)
    u8 pad4[12];
    s16 slide;                          // slide-in/out amount: 0x80, halved every frame; shifts the frame x
    s16 delay;                          // countdown gating Step's glyph read after the page is revealed: --delay != 0 returns; reset to 1 (0xD after two 0x0D glyphs in a row, which cannot happen: the scan loop before the read always leaves the cursor on a 0x00/0x0F byte)
    s16 lastGlyph;                      // the glyph processed last
    u8 hasText;                         // 1 once MessageWindow_SetText gave it text; sliding in only finishes into state 2 when set
} Struct800F5AC0;

extern Struct800F5AC0 D_800F5AC0_messageWindow;

void MessageWindow_Open_8008DFCC(void) {
    D_800F5AC0_messageWindow.hasText = 0;
    D_800F5AC0_messageWindow.state = 1;
    D_800F5AC0_messageWindow.clutY = 0x1F0;
    D_800F5AC0_messageWindow.slide = 0x80;
    D_800F5AC0_messageWindow.delay = 1;
    D_800F5AC0_messageWindow.lastGlyph = 0;
}
