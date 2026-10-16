#include "ctx.h"

typedef struct {
    s32 x; s32 y; s32 offsetX; s32 line; // line number; glyph y = y + line*8
    s32 savedX; s32 savedY; s32 savedOffsetX; s32 savedLine; // x, y, offsetX, line saved by DebugText_SavePos
} UnkStruct_800DF898;

extern UnkStruct_800DF898 D_800DF898_debugText;

void DebugText_SavePos_8008C4BC(void) {
    UnkStruct_800DF898 *p;
    s32 a, b, c, d;

    p = &D_800DF898_debugText;
    a = p->x;
    b = p->y;
    c = p->offsetX;
    d = p->line;
    p->savedX = a;
    p->savedY = b;
    p->savedOffsetX = c;
    p->savedLine = d;
}
