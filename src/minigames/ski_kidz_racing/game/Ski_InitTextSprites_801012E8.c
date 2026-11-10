#include "ctx.h"
#include "sprt.h"
#include "libgpu.h"
#include "ski.h"

// Data other files use too (declared in their headers), defined in the file that owns it.
SPRT_8 D_80140D30_textGlyphs[2][0x80];
SPRT D_801420C8_propTextSprites[2][0x40];
DR_MODE D_8015F228_textDrawModes[2];

void Ski_InitTextSprites_801012E8(void) {
    s16 i;
    s16 j;
    SPRT_8 *g;
    SPRT *s;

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
