#include "ctx.h"

typedef struct {
    s16 x;                              // pen x: where the next glyph is drawn; advanced by each glyph width
    s16 y;                              // pen y
    s16 lineStartX;                     // x a new line returns to
} Struct800DF8D0;

extern Struct800DF8D0 D_800DF8D0_textPos;

// Sets the pen position (and the line start) that Text_DrawGlyph_8008DAB0 draws at; callers include Text_Print users, the message window and the pause screens.
void Text_SetPos_8008DE90(s16 x, s16 y) {
    D_800DF8D0_textPos.x = x;
    D_800DF8D0_textPos.lineStartX = x;
    D_800DF8D0_textPos.y = y;
}
