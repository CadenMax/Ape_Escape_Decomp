#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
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
                w += gl->unk4 + 1;
            } else {
                w++;
                w += (s8)gl->unk0 + gl->unk4;
            }
            break;
        }
        c = *s++;
    }
    return w;
}
