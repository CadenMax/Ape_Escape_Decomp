#include "ctx.h"

typedef struct {
    char pad0[0x4];
    s32 cursor;                         // text pointer: Step's read position, the end of the text DrawText draws
    s32 pageStart;                      // text pointer: first glyph of the current page
    char pad12[0xA];
    u8 hasText;                         // 1 once MsgWin_SetText gave it text; sliding in only finishes into state 2 when set
} Struct800F5AC0;

extern Struct800F5AC0 D_800F5AC0_msgWin;

void MsgWin_SetText_8008E000(s32 text) {
    D_800F5AC0_msgWin.hasText = 1;
    D_800F5AC0_msgWin.cursor = text;
    D_800F5AC0_msgWin.pageStart = text;
}
