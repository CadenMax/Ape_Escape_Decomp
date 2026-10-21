#include "ctx.h"
#include "galaxymonkey.h"
#include "game.h"
#include "tag24.h"

typedef struct {
    u8 tag[3], len;
    u32 mode;
    u32 color;
    s16 x, y;
    u8 u, v;
    u16 clut, w, h;
} Packet;

extern Game D_800EC410_game;
extern GalaxyText D_8013FCC0_text;

static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }

void GalaxyMonkey_DrawSmallText_8013850C(s32 x, s32 y, u8 *text, s32 color) {
    Packet *p = D_800EC410_game.prim;
    u32 *ot = D_800EC410_game.ot;
    u32 c;

    // two nested do/while(0) plus the c++; c--; below: loop depth and extra uses set the register order of c and p; needed for the byte match
    do {
    do {
    while ((c = *text) != 0) {
        switch (c) {
        case ' ':
            text++;
            x += 8;
            continue;
        case '-':
            break;
        case '0': case '1': case '2': case '3': case '4':
        case '5': case '6': case '7': case '8': case '9':
            c -= 0x30;
            break;
        case 'A': case 'B': case 'C': case 'D': case 'E': case 'F': case 'G':
        case 'H': case 'I': case 'J': case 'K': case 'L': case 'M': case 'N':
        case 'O': case 'P': case 'Q': case 'R': case 'S': case 'T': case 'U':
        case 'V': case 'W': case 'X': case 'Y': case 'Z':
            c++;
            c--;
            c -= 0x36;
            break;
        }

        p->color = color;
        p->len = 5;
        p->mode = 0xE1000239;
        ((u8 *)&p->color)[3] = 0x64;
        p->x = x;
        p->y = y;
        p->u = (c & 15) << 3;
        p->v = ((c >> 4) << 3) + 0x70;
        p->w = 8;
        p->h = 8;
        p->clut = D_8013FCC0_text.clut;
        addp(ot, p);
        p++;
        text++;
        x += 8;
    }
    } while (0);
    } while (0);

    D_800EC410_game.prim = p;
}
