#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
} Glyph;

typedef struct {
    s16 x, y, w, h;
} Rect16;

extern s16 Boxing_TextWidth_80102034(u16 *s, Glyph *g);

void Boxing_TextRect_80102540(u16 *s, Rect16 *out, Glyph *g) {
    u16 *start = s;
    s16 x, y, minx, maxx, miny, maxy;
    u16 c;
    s16 sc;
    s32 idx;
    Glyph *gl;

    x = y = minx = maxx = miny = maxy = -0x8000;
    c = *s++;
    while ((s16)c != -1) {
        switch ((s16)c & 0xFFF0) {
        case 0xFF00:
            x = s[0];
            y = s[1];
            s += 2;
            switch (x & 0xC000) {
            case 0x8000:
                x = (x & 0x3FFF) - (Boxing_TextWidth_80102034(s, g) >> 1);
                break;
            case 0x4000:
                x = (x & 0x3FFF) - Boxing_TextWidth_80102034(s, g);
                break;
            }
            break;
        case 0xFF10:
            break;
        case 0xFF50:
            s += c & 0xF;
            break;
        case 0xFF40:
            c = start[c & 0xF];
        default:
            if (x == -0x8000) {
                y = 0;
                x = y;
            }
            sc = c;
            idx = sc - 0x20;
            gl = &g[idx];
            if (sc == 0) {
                x += gl->unk4 + 1;
            } else {
                x = gl->unk4 + (x + (s8)gl->unk0) + 1;
            }
            if (miny > y - 1) {
                miny = y - 1;
            }
            if (maxy < y + 0x11) {
                maxy = y + 0x11;
            }
            break;
        }
        if (x != -0x8000) {
            if (minx == -0x8000) {
                maxx = x;
                minx = maxx;
                maxy = y;
                miny = maxy;
            }
            if (minx > x - 2) {
                minx = x - 2;
            }
            if (maxx < x + 2) {
                maxx = x + 2;
            }
        }
        c = *s++;
    }
    out->x = minx;
    out->y = miny;
    out->w = maxx - minx;
    out->h = maxy - miny;
}
