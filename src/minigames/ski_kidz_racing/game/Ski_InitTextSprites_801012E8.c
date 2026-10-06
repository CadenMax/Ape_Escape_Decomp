#include "ctx.h"
#include "sprt.h"

typedef struct {
    u8 pad0[8];
    s16 unk8;
    s16 unkA;
    u8 unkC;
    u8 unkD;
    s16 clut;                           // SPRT_8 clut, D_80140366_textClut at init
} Glyph;

typedef struct {
    u8 b[12];
} E12;

extern Glyph D_80140D30_textGlyphs[][0x80];
extern Sprt D_801420C8_propTextSprites[][0x40];
extern E12 D_8015F228_textDrawModes[];
extern s16 D_80140366_textClut;
extern s16 D_80140344_textTpage;
extern void func_80128078(Glyph *);
extern void func_80127FD8(void *, s32);
extern void func_80128008(void *, s32);
extern void func_80128098(Sprt *);
extern void func_80128148(E12 *, s32, s32, s32, s32);

void Ski_InitTextSprites_801012E8(void) {
    s16 i;
    s16 j;
    Glyph *g;
    Sprt *s;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 0x80; j++) {
            g = &D_80140D30_textGlyphs[i][j];
            func_80128078(g);
            func_80127FD8(g, 0);
            func_80128008(g, 1);
            D_80140D30_textGlyphs[i][j].clut = D_80140366_textClut;
        }
        for (j = 0; j < 0x40; j++) {
            s = &D_801420C8_propTextSprites[i][j];
            func_80128098(s);
            func_80127FD8(s, 0);
            func_80128008(s, 1);
            D_801420C8_propTextSprites[i][j].clut = 0x78E4;
        }
        func_80128148(&D_8015F228_textDrawModes[i], 0, 0, D_80140344_textTpage, 0);
    }
}
