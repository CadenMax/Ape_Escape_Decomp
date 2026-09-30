#include "ctx.h"

typedef struct Unk80141D20 {
    u8 unk00[0x84];
    u8 unk84;
    u8 unk85[0x0F];
} Unk80141D20;

extern Unk80141D20 D_80141D20_seekers[8];

void SpecterLand_BossSeekersClear_8013E1AC(void) {
    s32 i;
    Unk80141D20 *p;

    i = 7;
    p = D_80141D20_seekers;
    do {
        p->unk84 = 0;
        i--;
        p++;
    } while (i >= 0);
}
