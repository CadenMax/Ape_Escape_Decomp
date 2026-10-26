#include "ctx.h"
#include "boxing.h"

extern BoxingNameplateGlyph D_8012C8F0_nameplateGlyphs[];

s32 Boxing_NameplateWidth_80104D10(s16 n) {
    BoxingNameplateGlyph *p = D_8012C8F0_nameplateGlyphs;
    s16 max;

    while (n != 0) {
        while (p->e.term != 0x202) {
            p++;
        }

        n--;
        p++;
    }

    max = 0;

    while (p->e.term != 0x202) {
        if (max < p->x + p->e.s.w) {
            max = p->x + p->e.s.w;
        }

        p++;
    }

    return max;
}

