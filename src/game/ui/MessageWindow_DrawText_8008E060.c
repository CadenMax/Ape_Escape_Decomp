#include "ctx.h"

typedef struct Unk800F5AC0 {
    u16 state;                          // 0 closed, 1 sliding in, 2 text shown (Step jumps cursor to the next 0x00/0x0F glyph in one call), 3 waiting at a 0x0F page break, 4 end of text, 5 sliding out
    u16 clutY;                          // font CLUT row passed to the glyph drawer (arg 1 of Text_DrawGlyph_8008DAB0)
    void *cursor;                       // text pointer: Step's read position, the end of the text DrawText draws
    void *pageStart;                    // text pointer: first glyph of the current page
} Unk800F5AC0;

extern Unk800F5AC0 D_800F5AC0_messageWindow;
extern void Text_SetPos_8008DE90(s32 arg0, s32 arg1);
extern void *Text_NextGlyph_8008DE48(void *arg0, u16 *arg1);
extern void Text_DrawGlyph_8008DAB0(u16 arg0, s32 arg1, s32 arg2);

void MessageWindow_DrawText_8008E060(void) {
    u16 glyph;
    void *p;
    void *end;
    s32 val;

    Text_SetPos_8008DE90(0x20, 0x28);
    p = D_800F5AC0_messageWindow.pageStart;
    end = D_800F5AC0_messageWindow.cursor;
    val = D_800F5AC0_messageWindow.clutY;

    for (;;) {
        if (p >= end) {
            return;
        }

        p = Text_NextGlyph_8008DE48(p, &glyph);
        Text_DrawGlyph_8008DAB0(glyph, val, 1);
    }
}
