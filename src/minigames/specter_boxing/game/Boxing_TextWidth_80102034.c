#include "ctx.h"

typedef struct {
    u8 x;                               // s8 x offset from the pen
    u8 y;                               // s8 y offset
    u8 u;                               // u within the font
    u8 v;                               // v within the font
    u8 w;                               // glyph width (pen advances w + 1)
    u8 h;                               // glyph height
} Glyph;

s16 Boxing_TextWidth_80102034(u16 *s, Glyph *g) {
    u16 *start = s;
    s16 w = 0;
    u16 c;
    s16 sc;
    s32 idx;
    Glyph *gl;

    c = *s++;
    while ((s16)c != -1) {
        if (((s16)c & 0xFFF0) == 0xFF00) {
            break;
        }

        switch ((s16)c & 0xFFF0) {
        case 0xFF30:
            break;
        case 0xFF10:
            break;
        case 0xFF20:
            s += 4;
            break;
        case 0xFF50:
            s += c & 0xF;
            break;
        case 0xFF40:
            c = start[c & 0xF];
        default:
            sc = c;
            idx = sc - 0x20;
            gl = &g[idx];

            if (sc == 0) {
                w += gl->w + 1;
            } else {
                w++;
                w += (s8)gl->x + gl->w;
            }
            break;
        }

        c = *s++;
    }

    return w;
}
