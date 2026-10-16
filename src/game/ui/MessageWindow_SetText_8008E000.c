#include "ctx.h"

typedef struct {
    char pad0[0x4];
    s32 cursor;                         // text pointer: Step's read position, the end of the text DrawText draws
    s32 pageStart;                      // text pointer: first glyph of the current page
    char pad12[0xA];
    u8 hasText;                         // 1 once MessageWindow_SetText gave it text; sliding in only finishes into state 2 when set
} Struct800F5AC0;

extern Struct800F5AC0 D_800F5AC0_messageWindow;

void MessageWindow_SetText_8008E000(s32 text) {
    D_800F5AC0_messageWindow.hasText = 1;
    D_800F5AC0_messageWindow.cursor = text;
    D_800F5AC0_messageWindow.pageStart = text;
}
