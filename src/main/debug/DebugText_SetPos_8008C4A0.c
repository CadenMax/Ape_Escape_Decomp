#include "ctx.h"

typedef struct {
    s32 x;                              // print origin x
    s32 y;                              // print origin y
    s32 offsetX;                        // pixels printed on the current line
    s32 line;                           // line number; glyph y = y + line*8
} Struct_800DF898;

extern Struct_800DF898 D_800DF898_debugText;

void DebugText_SetPos_8008C4A0(s32 x, s32 y) {
    D_800DF898_debugText.x = x;
    D_800DF898_debugText.y = y;
    D_800DF898_debugText.offsetX = 0;
    D_800DF898_debugText.line = 0;
}
