#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 pad1[3];
    union { s16 h; u8 b; } unk4;
    s16 unk6;
} E;

extern E D_8012C8F0_nameplateGlyphs[];

s32 Boxing_NameplateWidth_80104D10(s16 n) {
    E *p = D_8012C8F0_nameplateGlyphs;
    s16 max;

    while (n != 0) {
        while (p->unk4.h != 0x202) {
            p++;
        }
        n--;
        p++;
    }
    max = 0;
    while (p->unk4.h != 0x202) {
        if (max < p->unk0 + p->unk4.b) {
            max = p->unk0 + p->unk4.b;
        }
        p++;
    }
    return max;
}

