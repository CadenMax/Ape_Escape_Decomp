#include "ctx.h"

typedef struct {
    s32 x;                              // print origin x
    s32 y;                              // print origin y
    s32 offsetX;                        // pixels printed on the current line
    s32 line;                           // line number; glyph y = y + line*8
    u8 pad10[0x10];
    u8 r;                               // glyph colour r
    u8 g;                               // glyph colour g
    u8 b;                               // glyph colour b
} DebugTextState;

extern DebugTextState D_800DF898_debugText;

void DebugText_Reset_8008C470(void) {
    D_800DF898_debugText.x = 0;
    D_800DF898_debugText.y = 0x10;
    D_800DF898_debugText.offsetX = 0;
    D_800DF898_debugText.line = 0;
    D_800DF898_debugText.r = 0x80;
    D_800DF898_debugText.g = 0x80;
    D_800DF898_debugText.b = 0x80;
}
