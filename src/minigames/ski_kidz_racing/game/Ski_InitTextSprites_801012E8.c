// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_SetSprt
#include "ctx.h"
#include "sprt.h"
#include "libgpu.h"
#include "ski.h"

// Declared as taking p as Sprt * (Sony's declaration in libgpu.h: void SetSprt(SPRT *p)): the shipped code in this file
// needs it.
extern void SetSprt(Sprt *);

void Ski_InitTextSprites_801012E8(void) {
    s16 i;
    s16 j;
    SPRT_8 *g;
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
