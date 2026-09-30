#include "ctx.h"

typedef struct Unk8013F544 {
    u8 unk00[0x7C];
    u8 unk7C[8];
    u8 unk84;
    u8 unk85[0xB];
} Unk8013F544;

extern Unk8013F544 D_801418A0_bombs[8];

extern void SpecterLand_BindModel_8013D440(s32, Unk8013F544 *, u8 *);

void SpecterLand_BossBombsInit_8013F544(void) {
    Unk8013F544 *p;
    s32 i;

    i = 0;
    p = D_801418A0_bombs;
    do {
        SpecterLand_BindModel_8013D440(1, p, p->unk7C);
        p->unk84 = 0;
        i++;
        p++;
    } while (i < 8);
}
