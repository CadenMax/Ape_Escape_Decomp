#include "ctx.h"
#include "banana.h"

extern void Banana_DispAddPrim_8010141C(BananaDisp *, void *, s32);

void Banana_DebugTextDraw_8010754C(BananaDebugText *o, BananaDisp *a) {
    s32 i;
    POLY_FT4 (*r)[2];

    i = 0;
    r = o->glyphs;

    while (1) {
        if (i >= o->count) {
            break;
        }

        Banana_DispAddPrim_8010141C(a, &(*r)[a->bufIndex], 0);
        i++;
        r++;
    }

    Banana_DispAddPrim_8010141C(a, &o->bg[a->bufIndex], 0);
    o->count = 0;
}
