#include "ctx.h"

typedef struct Unk80142940 {
    u8 unk0[0xB];
    u8 unkB;
    u8 unkC[0x14];
} Unk80142940;

extern Unk80142940 D_80142940_orbs[4];

void FinalGet_OrbsClear_8013FFFC(void) {
    s32 i;
    Unk80142940 *p;

    i = 3;
    p = D_80142940_orbs;
    do {
        p->unkB = 0;
        i--;
        p++;
    } while (i >= 0);
}
