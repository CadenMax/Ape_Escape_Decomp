#include "ctx.h"

typedef struct Unk80140D00 {
    s8 unk0[6];
    s8 unk6;
    s8 unk7[5];
} Unk80140D00;

extern Unk80140D00 D_80140D00_lockOns[4];

void SpecterLand_Boss1_ClearLockOns_8013E8C0(void) {
    s32 i;
    Unk80140D00 *p;

    i = 3;
    p = D_80140D00_lockOns;
    do {
        p->unk6 = 0;
        i--;
        p++;
    } while (i >= 0);
}
