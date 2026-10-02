#include "ctx.h"

typedef struct {
    s32 x;                              // print origin x
    s32 y;                              // print origin y
    s32 offsetX;                        // pixels printed on the current line
    s32 line;                           // line number; glyph y = y + line*8
    s32 savedX;                         // x saved by DebugText_SavePos
    s32 savedY;                         // y saved by DebugText_SavePos
    s32 savedOffsetX;                   // offsetX saved by DebugText_SavePos
    s32 savedLine;                      // line saved by DebugText_SavePos
} UnkStruct_800DF898;

extern UnkStruct_800DF898 D_800DF898_debugText;

void DebugText_RestorePos_8008C4E8(void) {
    s32 a = D_800DF898_debugText.savedX;
    s32 b = D_800DF898_debugText.savedY;
    s32 c = D_800DF898_debugText.savedOffsetX;
    s32 d = D_800DF898_debugText.savedLine;
    D_800DF898_debugText.x = a;
    D_800DF898_debugText.y = b;
    D_800DF898_debugText.offsetX = c;
    D_800DF898_debugText.line = d;
}
