#include "ctx.h"

typedef struct {
    u8 x;                               // x offset of the nameplate glyph
    u8 pad1[3];
    union { s16 h; u8 b; } e;           // union {term, w/h}: 0x202 ends one name's glyph run, else byte 0 = w
    s16 unk6;
} E;

extern E D_8012C8F0_nameplateGlyphs[];

s32 Boxing_NameplateWidth_80104D10(s16 n) {
    E *p = D_8012C8F0_nameplateGlyphs;
    s16 max;

    while (n != 0) {
        while (p->e.h != 0x202) {
            p++;
        }

        n--;
        p++;
    }

    max = 0;

    while (p->e.h != 0x202) {
        if (max < p->x + p->e.b) {
            max = p->x + p->e.b;
        }

        p++;
    }

    return max;
}

