#include "ctx.h"

typedef struct Unk8013E020 {
    u8 unk0[0xA];
    u8 unkA;
    u8 unkB[0x11];
} Unk8013E020;

extern Unk8013E020 D_801427A0_shockwave[1];

void FinalGet_ShockwaveClear_8013E020(void) {
    Unk8013E020 *p;
    s32 i;

    i = 0;
    p = D_801427A0_shockwave;
    do {
        p->unkA = 0;
        i--;
        p++;
    } while (i >= 0);
}
