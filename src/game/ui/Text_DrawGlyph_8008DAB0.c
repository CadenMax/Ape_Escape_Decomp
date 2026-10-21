#include "ctx.h"
#include "game.h"

typedef struct OTag {
    u32 addr : 24;
    u32 len : 8;
} OTag;

typedef struct Prim {
    u32 addr : 24;
    u32 len : 8;
    u32 mode;
    u32 code;
    u32 xy;
    u32 uvclut;
    u32 wh;
} Prim;

typedef struct {
    s16 x;                              // pen x
    s16 y;                              // pen y
    s16 lineStartX;                     // x a new line returns to
} Struct800DF8D0;

typedef struct {
    u16 clut;
    u16 uv;
    u16 w;
    u16 h;
} Glyph;

extern Game D_800EC410_game;
extern Struct800DF8D0 D_800DF8D0_textPos;
extern Glyph D_800B37F8_esc0AGlyphs[];
extern Glyph D_800B3860_esc0BGlyph1to10;
extern Glyph D_800B3880_esc0BGlyphOther;
extern u8 D_800B3700_textWidths[];

// Draws one glyph at the text pen D_800DF8D0_textPos and advances the pen. Plain chars: the font glyph twice as SPRT
// code 0x67, at x and x+1, advancing by D_800B3700_textWidths + 1 (no +1 for 0xCC / 0xCE); other bytes below 0x10 draw
// nothing. 0x100 / 0x200 codes: one SPRT code 0x65 from the glyph tables D_800B37F8_esc0AGlyphs / D_800B3860_esc0BGlyph1to10-D_800B3880_esc0BGlyphOther. 0x0D returns
// the pen to lineStartX and moves down 0x12. Text_Print_8008DEA8, the message window, the cutscene module (bns.000000)
// and Galaxy Monkey (bns.0C4800) call it once per glyph.
void Text_DrawGlyph_8008DAB0(u16 ch, s32 pal) {
    Prim *p;
    OTag *ot;
    Glyph *e;
    s16 x;
    u16 y;
    s16 yy;
    s32 c;
    s32 i;
    s32 n;
    OTag *oo;

    if (ch == 0xD) {
        D_800DF8D0_textPos.x = D_800DF8D0_textPos.lineStartX;
        D_800DF8D0_textPos.y += 0x12;
        return;
    }

    if (!(ch & 0xFF00)) {
        // the four empty loops raise ch's loop-depth-weighted ref count so it
        // gets its register first; needed for the byte match (fewer = different regs)
        do { do { do { do { if ((u8)ch < 0x10) return; } while (0); } while (0); } while (0); } while (0);
    }

    x = D_800DF8D0_textPos.x;
    p = D_800EC410_game.prim;
    y = D_800DF8D0_textPos.y;
    ot = (OTag *)&D_800EC410_game.db[D_800EC410_game.bufIdx].otTerm;
    // oo is dead: the copy inside an empty loop only adds weight to ot's
    // register priority; needed for the byte match
    do { oo = ot; } while (0);

    if (ch & 0x100) {
        c = ch & 0xFF;
        e = &D_800B37F8_esc0AGlyphs[c];
        yy = y;

        if (c == 0xB) {
            yy = y - 5;

            if (D_800EC410_game.frame & 8) {
                e++;
            }
        }

        { u32 lm, hm, hh; s32 ty;
        ty = yy;
        p->len = 5;
        p->mode = 0xE1000217;
        // ((u16)yy >> 16) is always 0. cse cannot see that, so it cannot fold
        // n | 0xFFFF into one 0xFFFFFF constant; combine can, and leaves
        // n = 0xFF0000 here as its own lui, with the ori below as a separate insn
        n = 0xFF0000 | ((u16)yy >> 16);
        p->code = 0x65000000;
        lm = n | 0xFFFF;
        hm = 0xFF000000;
        hh = (u32)(e->h - 0x10) >> 1;
        p->xy = ((ty - hh) << 16) | (u16)x;
        // empty loop = scheduling barrier: splits this block so the stores
        // above and below are scheduled separately; needed for the byte match
        do { } while (0);
        p->wh = *(u32 *)&e->w;
        p->uvclut = e->uv | (e->clut << 16);
        *(u32 *)p = (*(u32 *)p & hm) | (*(u32 *)ot & lm);
        *(u32 *)ot = (*(u32 *)ot & hm) | ((u32)p & lm);
        p++;
        // n >> 24 is 0. This keeps n live past the ori (so combine can't merge
        // the lui into it) and gives n a second set, so sched1 doesn't hoist the lui
        n = (u32)n >> 24;
        x = x + (e->w + 2 + n); }
    } else if (ch & 0x200) {
        if ((ch & 0xFF) - 1 < 10U) {
            e = &D_800B3860_esc0BGlyph1to10;
        } else {
            e = &D_800B3880_esc0BGlyphOther;
        }

        p->len = 5;
        p->mode = 0xE1000217;
        p->code = 0x65000000;
        p->xy = ((y << 16) + 0xFFFF0000) | ((x - 4) & 0xFFFF);
        p->wh = *(u32 *)&e->w;
        p->uvclut = e->uv | (e->clut << 16);
        p->addr = ot->addr;
        ot->addr = (u32)p;
        p++;
        x = x + (e->w + 1);
    } else {
        for (i = 0; i < 2; i++) {
            p->len = 5;
            p->mode = 0xE1000257;
            p->code = 0x67000000;
            p->xy = (y << 16) | ((x + i) & 0xFFFF);
            p->wh = D_800B3700_textWidths[ch] | 0x100000;
            p->uvclut = ((ch << 8) & 0x7000) | ((ch % 16) << 4) | ((((pal + (ch >> 7)) << 6) | 0x1C) << 16);
            p->addr = ot->addr;
            ot->addr = (u32)p;
            p++;
        }

        x += D_800B3700_textWidths[ch];

        if (ch != 0xCC && ch != 0xCE) {
            x++;
        }
    }

    D_800DF8D0_textPos.x = x;
    D_800EC410_game.prim = p;
}
