#include "ctx.h"
#include "tag24.h"

typedef struct {
    u8 tag[3], len;
    u32 mode, color;
    s16 x, y;
    u8 u, v;
    u16 clut, w, h;
} Packet;

typedef struct {
    s32 unk0;
    Packet *prim;
    u32 *ot;
} GfxState;

typedef struct {
    u16 clut;
} SparkState;

extern GfxState D_800EC410;
extern SparkState D_8013FCC0;

static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }

void func_801383A8(s32 x, s32 y, u8 *text, s32 color) {
    Packet *p = D_800EC410.prim;
    u32 *ot = D_800EC410.ot;
    u32 c;

    while ((c = *text) != 0) {
        switch (c) {
        case ' ':
            text++;
            x += 12;
            continue;
        case '0': case '1': case '2': case '3': case '4':
        case '5': case '6': case '7': case '8': case '9':
            c -= 0x30;
            break;
        case 'A': case 'B': case 'C': case 'D': case 'E': case 'F': case 'G':
        case 'H': case 'I': case 'J': case 'K': case 'L': case 'M': case 'N':
        case 'O': case 'P': case 'Q': case 'R': case 'S': case 'T': case 'U':
        case 'V': case 'W': case 'X': case 'Y': case 'Z':
            c -= 0x37;
            break;
        case 'a': case 'b': case 'c': case 'd':
            c -= 0x39;
            break;
        case '.':
            c = 0x24;
            break;
        case '?':
            c = 0x26;
            break;
        case '!':
            c = 0x27;
            break;
        }
        p->color = color;
        p->len = 5;
        p->mode = 0xE1000239;
        ((u8 *)&p->color)[3] = 0x64;
        p->x = x;
        p->y = y;
        p->u = (c % 10) * 12;
        p->v = (c / 10) * 12 + 0x88;
        p->w = 12;
        p->h = 12;
        p->clut = D_8013FCC0.clut;
        addp(ot, p);
        p++;
        text++;
        x += 12;
    }
    D_800EC410.prim = p;
}
