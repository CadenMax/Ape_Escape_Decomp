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
extern void SetSprt8(Glyph *);
extern void SetSemiTrans(void *, s32);
extern void SetShadeTex(void *, s32);
extern void SetSprt(Sprt *);
extern void SetDrawMode(E12 *, s32, s32, s32, s32);

void Ski_InitTextSprites_801012E8(void) {
    s16 i;
    s16 j;
    Glyph *g;
    Sprt *s;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 0x80; j++) {
            g = &D_80140D30_textGlyphs[i][j];
            SetSprt8(g);
            SetSemiTrans(g, 0);
            SetShadeTex(g, 1);
            D_80140D30_textGlyphs[i][j].clut = D_80140366_textClut;
        }

        for (j = 0; j < 0x40; j++) {
            s = &D_801420C8_propTextSprites[i][j];
            SetSprt(s);
            SetSemiTrans(s, 0);
            SetShadeTex(s, 1);
            D_801420C8_propTextSprites[i][j].clut = 0x78E4;
        }

        SetDrawMode(&D_8015F228_textDrawModes[i], 0, 0, D_80140344_textTpage, 0);
    }
}
