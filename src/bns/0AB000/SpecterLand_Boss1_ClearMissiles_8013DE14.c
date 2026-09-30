#include "ctx.h"

typedef struct {
    u8 unk00[0x54];
    u8 unk54;
    u8 unk55[7];
} UnkStruct8013DE14;

extern UnkStruct8013DE14 D_80140948_missiles[];

void SpecterLand_Boss1_ClearMissiles_8013DE14(void) {
    s32 i;
    UnkStruct8013DE14 *p;

    i = 3;
    p = D_80140948_missiles;
    do {
        p->unk54 = 0;
        i--;
        p++;
    } while (i >= 0);
}
